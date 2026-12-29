#include "Player.h"
#include "Gun.h"
#include "Grenade.h"
#include <iostream>
#include <algorithm>
#include <GLFW/glfw3.h>

void Player::Init()
{
    m_audioComponent = GetComponent<eng::AudioComponent>();
    m_playerControllerComponent = GetComponent<eng::PlayerControllerComponent>();

    m_grenades.emplace("FragGrenade", 0);

    m_cameraComponent = GetComponent<eng::CameraComponent>();
    if (m_cameraComponent)
    {
        m_normalFov = m_cameraComponent->GetFov();
    }

    PickUpGun("scenes/prefabs/guns/sten_gun.prefab");
}

void Player::Update(float deltaTime) 
{
    auto& input = eng::Engine::GetInstance().GetInputManager();
    UpdateAim(input, deltaTime);

    eng::GameObject::Update(deltaTime);

    if (input.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT))
    {
        FireGun();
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

    if (input.IsKeyPressed(GLFW_KEY_SPACE))
    {
        Jump();
    }

    CheckForInteraction(input);

    PlayWalkAudio(input);
}

void Player::PickUpGun(const std::string& prefabPath)
{
    DropGun();

    const glm::quat noRotation(1.0f, 0.0f, 0.0f, 0.0f);
    m_gun = m_scene->SpawnPrefab<Gun>(prefabPath, m_gunHoldPosition, noRotation, this);
    if (m_gun)
    {
        m_gun->SetHeld(true);
    }
}

void Player::DropGun()
{
    if (!m_gun)
    {
        return;
    }

    glm::vec3 eye = GetWorldPosition();
    glm::vec3 lookDir = m_rotation * glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 pos = eye + m_rotation * m_gunHoldPosition;

    // Don't drop it through a wall
    if (eng::Engine::GetInstance().GetPhysicsManager().Raycast(eye, pos))
    {
        pos = eye;
    }

    if (auto dropped = m_scene->SpawnPrefab<Gun>(m_gun->GetPrefabPath(), pos, m_rotation, m_parent))
    {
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

void Player::UpdateAim(eng::InputManager& input, float deltaTime)
{
    bool aiming = m_gun && input.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT);
    if (!aiming && m_aimAmount <= 0.0f)
    {
        return;
    }

    float step = deltaTime / m_aimTime;
    m_aimAmount = std::clamp(m_aimAmount + (aiming ? step : -step), 0.0f, 1.0f);

    // Start and stop gently
    float blend = m_aimAmount * m_aimAmount * (3.0f - 2.0f * m_aimAmount);

    if (m_gun)
    {
        m_aimFov = m_gun->GetAimFov();
        m_gun->SetPosition(glm::mix(m_gunHoldPosition, m_gun->GetAimPosition(), blend));
    }

    float fov = glm::mix(m_normalFov, m_aimFov, blend);
    if (m_cameraComponent)
    {
        m_cameraComponent->SetFov(fov);
    }
    if (m_playerControllerComponent)
    {
        m_playerControllerComponent->SetSensitivityScale(fov / m_normalFov);
        m_playerControllerComponent->SetSpeedScale(glm::mix(1.0f, m_aimMoveScale, blend));
    }
}

void Player::FireGun()
{
    if (m_gun)
    {
        m_gun->Shoot(GetWorldPosition(), m_rotation * glm::vec3(0.0f, 0.0f, -1.0f));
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

    if (walking && m_playerControllerComponent && m_playerControllerComponent->OnGround())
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