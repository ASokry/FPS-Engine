#include "Player.h"
#include "Bullet.h"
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

    m_bulletMesh = eng::Mesh::CreateSphere(0.2f, 32, 32);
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

        // Create bullet
        auto bullet = m_scene->CreateObject<Bullet>("Bullet", m_parent);
        bullet->AddComponent(new eng::MeshComponent(m_bulletMaterial, m_bulletMesh));

        // Set bullet position
        glm::vec3 pos = glm::vec3(0.0f);
        if (auto child = FindChildByName("BOOM_35"))
        {
            pos = child->GetWorldPosition();
        }
        bullet->SetPosition(pos + m_rotation * glm::vec3(-0.2f, 0.2f, -1.75f));

        // Apply collider and rigidbody for physics
        auto collider = std::make_shared<eng::SphereCollider>(0.2f);
        auto rigidBody = std::make_shared<eng::RigidBody>(
            eng::BodyType::Dynamic, collider, 10.0f, 0.1f);
        bullet->AddComponent(new eng::PhysicsComponent(rigidBody));

        // Apply force to throw the bullet forward
        glm::vec3 front = m_rotation * glm::vec3(0.0f, 0.0f, -1.0f);
        rigidBody->ApplyImpulse(front * 500.0f);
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
    glm::vec3 eye = GetWorldPosition();
    glm::vec3 lookDir = m_rotation * glm::vec3(0.0f, 0.0f, -1.0f);

    auto target = eng::Engine::GetInstance().GetPhysicsManager().Raycast(eye, eye + lookDir * 10.0f);
    auto interaction = target ? target->GetComponent<eng::InteractionComponent>() : nullptr;

    bool interactPressed = input.IsKeyPressed(GLFW_KEY_E);
    if (interaction && interaction->IsActive())
    {
        std::cerr << interaction->GetText() << std::endl;
        if (interactPressed && !m_interactHeld)
        {
            interaction->Interact(this);
        }
    }
    m_interactHeld = interactPressed;
}