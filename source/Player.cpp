#include "Player.h"
#include "Grenade.h"
#include "Gun.h"
#include "ScopeOverlay.h"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cmath>
#include <iostream>

void Player::Init()
{
    m_audioComponent = GetComponent<eng::AudioComponent>();
    m_playerControllerComponent = GetComponent<eng::PlayerControllerComponent>();

    m_cameraComponent = GetComponent<eng::CameraComponent>();
    if (m_cameraComponent)
    {
        m_normalFov = m_cameraComponent->GetFov();
    }

    m_grenades.emplace("FragGrenade", 0);
    //PickUpGun("scenes/prefabs/guns/sten_gun.prefab");
}

void Player::Update(float deltaTime) 
{
    auto& input = eng::Engine::GetInstance().GetInputManager();
    UpdateAim(input, deltaTime);
    UpdateStance(input);
    UpdateSprint(input, deltaTime);
    UpdateGunPose();
    UpdateScope();
    UpdateRecoil(deltaTime);
    UpdateMoveSpeed();

    eng::GameObject::Update(deltaTime);

    FireGun(input);

    if (m_gun && input.IsKeyPressed(GLFW_KEY_R))
    {
        m_gun->Reload();
    }

    bool grenadePressed = input.IsKeyPressed(GLFW_KEY_Q);
    if (grenadePressed && !m_grenadeHeld)
    {
        ThrowGrenade();
    }
    m_grenadeHeld = grenadePressed;

    if (input.IsKeyPressed(GLFW_KEY_G))
    {
        DropGun();
    }

    if (m_playerControllerComponent && m_playerControllerComponent->HasJumped())
    {
        Jump();
    }

    CheckForInteraction(input);

    UpdateAmmoText();
    
    PlayWalkAudio(input);
}

Gun* Player::PickUpGun(const std::string& prefabPath)
{
    DropGun();

    const glm::quat noRotation(1.0f, 0.0f, 0.0f, 0.0f);
    m_gun = m_scene->SpawnPrefab<Gun>(prefabPath, glm::vec3(0.0f), noRotation, this);
    if (m_gun)
    {
        m_gun->SetPosition(m_gun->GetStats().holdPosition);
        m_gun->SetHeld(true);
    }
    return m_gun;
}

void Player::DropGun()
{
    if (!m_gun)
    {
        return;
    }

    glm::vec3 eye = GetWorldPosition();
    glm::vec3 lookDir = m_rotation * glm::vec3(0.0f, 0.0f, -1.0f);
    const auto& stats = m_gun->GetStats();
    glm::vec3 pos = eye + m_rotation * stats.holdPosition;

    // Don't drop it through a wall, pull it back until the muzzle is in front
    glm::vec3 muzzle = pos + m_rotation * stats.muzzlePosition;
    eng::RaycastHit hit;
    if (eng::Engine::GetInstance().GetPhysicsManager().Raycast(eye, muzzle, hit))
    {
        pos = hit.position + lookDir * (stats.muzzlePosition.z - 0.1f);
    }

    if (auto dropped = m_scene->SpawnPrefab<Gun>(m_gun->GetPrefabPath(), pos, m_rotation, m_parent))
    {
        dropped->SetAmmo(m_gun->GetAmmo(), m_gun->GetReserveAmmo());
        dropped->SetNeedsCycle(m_gun->NeedsCycle());
        if (auto physics = dropped->GetComponent<eng::PhysicsComponent>())
        {
            physics->GetRigidBody()->ApplyImpulse(lookDir * 15.0f);
        }
    }

    m_gun->MarkForDestroy();
    m_gun = nullptr;
}

void Player::AddGrenade(std::string name)
{
    m_grenades[name]++;
}

void Player::UpdateStance(eng::InputManager& input)
{
    if (!m_playerControllerComponent || !m_playerControllerComponent->OnGround())
    {
        return;
    }
    auto stance = m_playerControllerComponent->GetStance();

    bool crouchPressed = input.IsKeyPressed(GLFW_KEY_C);
    if (crouchPressed && !m_crouchHeld)
    {
        m_playerControllerComponent->SetStance(
            stance == eng::Stance::Crouching ? eng::Stance::Standing : eng::Stance::Crouching);
    }
    m_crouchHeld = crouchPressed;

    bool pronePressed = input.IsKeyPressed(GLFW_KEY_LEFT_CONTROL);
    if (pronePressed && !m_proneHeld)
    {
        m_playerControllerComponent->SetStance(
            stance == eng::Stance::Prone ? eng::Stance::Standing : eng::Stance::Prone);
    }
    m_proneHeld = pronePressed;
}

void Player::UpdateSprint(eng::InputManager& input, float deltaTime)
{
    if (!m_playerControllerComponent)
    {
        return;
    }

    // Shooting or aiming stops the sprint, and it can't start again right away
    bool usingGun = m_gun &&
        (input.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT) || input.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT));
    m_sprintDelay = usingGun ? 0.3f : std::max(m_sprintDelay - deltaTime, 0.0f);

    bool onGround = m_playerControllerComponent->OnGround();
    bool sprintPressed = input.IsKeyPressed(GLFW_KEY_LEFT_SHIFT);
    bool forward = input.IsKeyPressed(GLFW_KEY_W) && !input.IsKeyPressed(GLFW_KEY_S);
    if (sprintPressed && !m_sprintHeld && forward && onGround)
    {
        m_playerControllerComponent->SetStance(eng::Stance::Standing);
    }
    m_sprintHeld = sprintPressed;

    bool standing = m_playerControllerComponent->GetStance() == eng::Stance::Standing;
    bool canSprint = onGround || m_isSprinting; // can't start in the air, but a jump doesn't stop it
    m_isSprinting = sprintPressed && forward && standing && canSprint && m_sprintDelay <= 0.0f;

    // Keep the gun up while reloading or working the bolt, so the animation is visible
    bool lowerGun = m_isSprinting && !(m_gun && (m_gun->IsReloading() || m_gun->IsCycling()));
    float step = deltaTime / m_sprintTime;
    m_sprintAmount = std::clamp(m_sprintAmount + (lowerGun ? step : -step), 0.0f, 1.0f);
}

void Player::UpdateGunPose()
{
    if (!m_gun)
    {
        return;
    }

    float aim = glm::smoothstep(0.0f, 1.0f, m_aimAmount);
    float sprint = glm::smoothstep(0.0f, 1.0f, m_sprintAmount) * (1.0f - aim);

    const auto& stats = m_gun->GetStats();
    glm::vec3 position = glm::mix(stats.holdPosition, stats.aimPosition, aim);
    position = glm::mix(position, stats.holdPosition + m_gunSprintOffset, sprint);
    if (IsScoped())
    {
        // Out of view instead of hidden, so its animations keep playing
        position.y -= 1.0f;
    }
    m_gun->SetPosition(position);

    const glm::quat noRotation(1.0f, 0.0f, 0.0f, 0.0f);
    m_gun->SetRotation(glm::slerp(noRotation, m_gunSprintRotation, sprint));
}

void Player::UpdateScope()
{
    if (!m_scopeOverlay)
    {
        if (auto scopeObject = m_scene->FindObjectByName("ScopeOverlay"))
        {
            m_scopeOverlay = scopeObject->GetComponent<ScopeOverlay>();
        }
    }
    if (m_scopeOverlay)
    {
        m_scopeOverlay->SetVisible(IsScoped());
    }
}

bool Player::IsScoped() const
{
    return m_gun && m_gun->GetStats().hasScope && m_aimAmount >= 1.0f;
}

void Player::UpdateAim(eng::InputManager& input, float deltaTime)
{
    bool aiming = m_gun && m_gun->CanAim() && input.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT);
    if (!aiming && m_aimAmount <= 0.0f)
    {
        return;
    }

    if (m_gun)
    {
        m_aimTime = m_gun->GetStats().aimTime;
        m_aimFov = m_gun->GetStats().aimFov;
    }

    float step = deltaTime / m_aimTime;
    m_aimAmount = std::clamp(m_aimAmount + (aiming ? step : -step), 0.0f, 1.0f);

    // Start and stop gently
    float blend = m_aimAmount * m_aimAmount * (3.0f - 2.0f * m_aimAmount);

    float fov = glm::mix(m_normalFov, m_aimFov, blend);
    if (m_cameraComponent)
    {
        m_cameraComponent->SetFov(fov);
    }
    if (m_playerControllerComponent)
    {
        m_playerControllerComponent->SetSensitivityScale(fov / m_normalFov);
    }
}

void Player::UpdateRecoil(float deltaTime)
{
    // The kick fades back to 0, and the view quickly follows it
    m_recoilTarget *= std::exp(-m_recoilRecovery * deltaTime);
    glm::vec2 newRecoil = glm::mix(m_recoil, m_recoilTarget, 1.0f - std::exp(-m_recoilSpeed * deltaTime));

    // Only add the change, so the player can still move the mouse freely
    glm::vec2 change = newRecoil - m_recoil;
    m_recoil = newRecoil;
    if (m_playerControllerComponent)
    {
        m_playerControllerComponent->AddLook(change.x, change.y);
    }
}

void Player::UpdateMoveSpeed()
{
    if (!m_playerControllerComponent)
    {
        return;
    }

    float speed = m_gun ? m_gun->GetStats().mobility : 1.0f;
    speed *= glm::mix(1.0f, m_aimMoveScale, m_aimAmount);

    auto stance = m_playerControllerComponent->GetStance();
    if (stance == eng::Stance::Crouching)
    {
        speed *= m_crouchMoveScale;
    }
    else if (stance == eng::Stance::Prone)
    {
        speed *= m_proneMoveScale;
    }
    else if (m_isSprinting)
    {
        speed *= m_sprintMoveScale;
    }
    m_playerControllerComponent->SetSpeedScale(speed);
}

void Player::UpdateAmmoText()
{
    if (!m_ammoText)
    {
        if (auto ammoObject = m_scene->FindObjectByName("AmmoText"))
        {
            m_ammoText = ammoObject->GetComponent<eng::TextComponent>();
        }
    }
    if (m_ammoText)
    {
        m_ammoText->SetText(m_gun
            ? std::to_string(m_gun->GetAmmo()) + " / " + std::to_string(m_gun->GetReserveAmmo())
            : "");
    }
}

void Player::FireGun(eng::InputManager& input)
{
    if (!m_gun)
    {
        return;
    }

    bool pressed = input.WasMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT);
    bool held = input.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT);
    m_gun->SetTrigger(pressed, held);

    if (m_gun->Shoot(GetWorldPosition(), m_rotation, m_aimAmount))
    {
        m_recoilTarget += m_gun->GetRecoil();
    }
}

void Player::ThrowGrenade()
{
    if (m_grenades["FragGrenade"] <= 0)
    {
        return;
    }

    glm::vec3 pos = GetWorldPosition() + m_rotation * glm::vec3(0.3f, -0.2f, -1.0f);
    auto front = m_rotation * glm::vec3(0.0f, 0.0f, -1.0f);
    if (auto grenade = m_scene->SpawnPrefab<Grenade>("scenes/prefabs/grenades/frag_grenade.prefab", pos, m_rotation, m_parent))
    {
        grenade->LaunchGrenade(front);
        m_grenades["FragGrenade"]--;
    }
}

void Player::Jump()
{
    if (m_audioComponent && !m_audioComponent->IsPlaying("jump"))
    {
        m_audioComponent->Play("jump");
    }
}

void Player::PlayWalkAudio(eng::InputManager& input)
{
    bool walking =
        input.IsKeyPressed(GLFW_KEY_W) ||
        input.IsKeyPressed(GLFW_KEY_A) ||
        input.IsKeyPressed(GLFW_KEY_S) ||
        input.IsKeyPressed(GLFW_KEY_D);

    // Crouching and crawling are silent
    if (walking && m_playerControllerComponent && m_playerControllerComponent->OnGround()
        && m_playerControllerComponent->GetStance() == eng::Stance::Standing)
    {
        if (m_audioComponent && !m_audioComponent->IsPlaying("step"))
        {
            m_audioComponent->Play("step", true);
        }
    }
    else
    {
        if (m_audioComponent && m_audioComponent->IsPlaying("step"))
        {
            m_audioComponent->Stop("step");
        }
    }
}

void Player::CheckForInteraction(eng::InputManager& input)
{
    auto interaction = FindInteraction();
    if (!m_promptText)
    {
        if (auto prompt = m_scene->FindObjectByName("InteractPrompt"))
        {
            m_promptText = prompt->GetComponent<eng::TextComponent>();
        }
    }
    if (m_promptText)
    {
        m_promptText->SetText(interaction ? "[E] " + interaction->GetText() : "");
    }

    bool interactPressed = input.IsKeyPressed(GLFW_KEY_E);
    if (interaction && interaction->IsActive())
    {
        if (interactPressed && !m_interactHeld)
        {
            interaction->Interact(this);
        }
    }
    m_interactHeld = interactPressed;
}

eng::InteractionComponent* Player::FindInteraction()
{
    const float maxDistance = 5.0f;
    const float minDot = 0.8f; // within about 37 degrees of the center

    auto& physics = eng::Engine::GetInstance().GetPhysicsManager();
    glm::vec3 eye = GetWorldPosition();
    glm::vec3 lookDir = m_rotation * glm::vec3(0.0f, 0.0f, -1.0f);

    // Check if looking right at something
    if (auto target = physics.Raycast(eye, eye + lookDir * maxDistance))
    {
        auto interaction = target->GetComponent<eng::InteractionComponent>();
        if (interaction && interaction->IsActive())
        {
            return interaction;
        }
    }

    // Check for whichever is closest to the center of the screen
    eng::InteractionComponent* closest = nullptr;
    float closestDot = minDot;
    for (auto interaction : eng::InteractionComponent::GetAll())
    {
        auto object = interaction->GetOwner();
        if (!interaction->IsActive() || !object->IsAlive())
        {
            continue;
        }

        glm::vec3 position = object->GetWorldPosition();
        float distance = glm::length(position - eye);
        if (distance > maxDistance || distance < 0.01f)
        {
            continue;
        }

        float dot = glm::dot(lookDir, (position - eye) / distance);
        if (dot > closestDot && physics.Raycast(eye, position) == object)
        {
            closest = interaction;
            closestDot = dot;
        }
    }
    return closest;
}