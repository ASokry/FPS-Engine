#include "Player.h"
#include "ImpactMarker.h"
#include "Grenade.h"
#include <iostream>
#include <GLFW/glfw3.h>

void Player::Init()
{
    // Turn off model's bulit in bullet animation/visual
    if (auto bullet = FindChildByName("bullet_33"))
    {
        bullet->SetActive(false);
    }

    // Turn off model's bulit in muzzle flash animation/visual
    if (auto fire = FindChildByName("BOOM_35"))
    {
        fire->SetActive(false);
    }

    if (auto gun = FindChildByName("Gun"))
    {
        m_animationComponent = gun->GetComponent<eng::AnimationComponent>();
    }

    m_audioComponent = GetComponent<eng::AudioComponent>();
    m_playerControllerComponent = GetComponent<eng::PlayerControllerComponent>();

    m_bulletMesh = eng::Mesh::CreateSphere(0.05f, 8, 8);
    m_bulletMaterial = eng::Material::Load("materials/bullet.mat");
    if (m_bulletMaterial)
    {
        m_bulletMaterial->SetParam("color", glm::vec3(1.0f));
    }

    m_grenades.emplace("FragGrenade", 0);
}

void Player::Update(float deltaTime) 
{
    eng::GameObject::Update(deltaTime);

    auto& input = eng::Engine::GetInstance().GetInputManager();
    if (input.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT))
    {
        FireGun();
    }

    if (input.WasMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT))
    {
        // play hold grenade animation
        std::cerr << "Play animation" << std::endl;
    }

    if (input.WasMouseButtonReleased(GLFW_MOUSE_BUTTON_RIGHT))
    {
        if (m_grenades["FragGrenade"] > 0)
        {
            glm::vec3 pos = glm::vec3(0.0f);
            if (auto child = FindChildByName("BOOM_35"))
            {
                pos = child->GetWorldPosition();
            }
            pos = pos + m_rotation * glm::vec3(-0.2f, 0.2f, -1.75f);
            auto front = m_rotation * glm::vec3(0.0f, 0.0f, -1.0f);
            if (auto grenade = m_scene->SpawnPrefab<Grenade>("scenes/prefabs/frag_grenade.prefab", pos, m_rotation, m_parent))
            {
                grenade->LaunchGrenade(front);
                m_grenades["FragGrenade"]--;
            }
        }
    }

    if (input.IsKeyPressed(GLFW_KEY_SPACE))
    {
        Jump();
    }

    CheckForInteraction(input);

    PlayWalkAudio(input);
}

void Player::AddGrenade(std::string name)
{
    m_grenades[name]++;
}

void Player::HitTarget(const eng::RaycastHit& hit, const glm::vec3& direction)
{
    // Small marker to see where the shot landed
    auto impact = m_scene->CreateObject<ImpactMarker>("Impact", m_parent);
    impact->SetPosition(hit.position);
    impact->AddComponent(new eng::MeshComponent(m_bulletMaterial, m_bulletMesh));

    if (!hit.object)
    {
        return;
    }

    if (auto physics = hit.object->GetComponent<eng::PhysicsComponent>())
    {
        if (auto rigidBody = physics->GetRigidBody())
        {
            rigidBody->ApplyImpulse(direction * m_gunForce);
        }
    }
}

void Player::FireGun()
{
    if (m_animationComponent && !m_animationComponent->IsPlaying())
    {
        m_animationComponent->Play("shoot", false);

        if (m_audioComponent)
        {
            if (m_audioComponent->IsPlaying("shoot"))
            {
                m_audioComponent->Stop("shoot");
            }
            m_audioComponent->Play("shoot");
        }

        glm::vec3 eye = GetWorldPosition();
        glm::vec3 lookDir = m_rotation * glm::vec3(0.0f, 0.0f, -1.0f);

        eng::RaycastHit hit;
        auto& physics = eng::Engine::GetInstance().GetPhysicsManager();
        auto ignoreGrenades = [](eng::GameObject* object)
            {
                return dynamic_cast<Grenade*>(object) != nullptr;
            };
        if (physics.Raycast(eye, eye + lookDir * m_gunRange, hit, ignoreGrenades))
        {
            HitTarget(hit, lookDir);
        }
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