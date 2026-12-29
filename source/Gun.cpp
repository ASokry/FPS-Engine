#include "Gun.h"
#include "Grenade.h"
#include "ImpactMarker.h"
#include "Player.h"
#include <iostream>

void Gun::Init()
{
    m_audioComponent = GetComponent<eng::AudioComponent>();

    if (auto interaction = GetComponent<eng::InteractionComponent>())
    {
        interaction->onInteract = [this](eng::GameObject* user)
            {
                if (auto player = dynamic_cast<Player*>(user))
                {
                    player->PickUpGun(m_prefabPath);
                    MarkForDestroy();
                }
            };
    }
}

void Gun::LoadProperties(const nlohmann::json& json)
{
    m_prefabPath = json.value("prefabPath", "");
    m_damage = json.value("damage", m_damage);
    m_range = json.value("range", m_range);
    m_force = json.value("force", m_force);

    if (json.contains("bulletMesh"))
    {
        auto meshObj = json["bulletMesh"];
        auto type = meshObj.value("type", "");
        if (type == "sphere")
        {
            float radius = meshObj.value("r", 0.0f);
            int sectors = meshObj.value("sectors", 0);
            int stacks = meshObj.value("stacks", 0);
            m_bulletMesh = eng::Mesh::CreateSphere(radius, sectors, stacks);
        }
    }

    if (json.contains("bulletMaterial"))
    {
        m_bulletMaterial = eng::Material::Load(json["bulletMaterial"]);
    }

    m_aimFov = json.value("aimFov", m_aimFov);

    if (json.contains("aimPosition"))
    {
        const auto& aimObj = json["aimPosition"];
        m_aimPosition.x = aimObj.value("x", m_aimPosition.x);
        m_aimPosition.y = aimObj.value("y", m_aimPosition.y);
        m_aimPosition.z = aimObj.value("z", m_aimPosition.z);
    }
}

void Gun::Update(float deltaTime)
{
    if (!m_partsFound)
    {
        FindModelParts();
    }
    eng::GameObject::Update(deltaTime);
}

void Gun::SetHeld(bool held)
{
    if (auto physics = GetComponent<eng::PhysicsComponent>())
    {
        physics->SetEnabled(!held);
    }
    if (auto interaction = GetComponent<eng::InteractionComponent>())
    {
        interaction->SetActive(!held);
    }
}

void Gun::Shoot(const glm::vec3& eye, const glm::vec3& direction)
{
    if (m_animationComponent && !m_animationComponent->IsPlaying())
    {
        // Start shoot animation
        m_animationComponent->Play("shoot", false);

        // Play sound when shooting
        if (m_audioComponent)
        {
            if (m_audioComponent->IsPlaying("shoot"))
            {
                m_audioComponent->Stop("shoot");
            }
            m_audioComponent->Play("shoot");
        }

        eng::RaycastHit hit;
        auto& physics = eng::Engine::GetInstance().GetPhysicsManager();
        // Objects to ignore when shooting
        auto ignoreObjects = [](eng::GameObject* object)
            {
                return dynamic_cast<Grenade*>(object) || dynamic_cast<Gun*>(object);
            };

        // Raycast
        if (physics.Raycast(eye, eye + direction * m_range, hit, ignoreObjects))
        {
            HitTarget(hit, direction);
        }
    }
}

const std::string& Gun::GetPrefabPath() const
{
    return m_prefabPath;
}

const glm::vec3& Gun::GetAimPosition() const
{
    return m_aimPosition;
}

float Gun::GetAimFov() const
{
    return m_aimFov;
}

// The model isn't attached yet when Init() runs, so this waits for the first Update()
void Gun::FindModelParts()
{
    m_partsFound = true;

    if (auto bullet = FindChildByName("bullet_33"))
    {
        bullet->SetActive(false);
    }
    if (auto fire = FindChildByName("BOOM_35"))
    {
        fire->SetActive(false);
    }
    if (auto model = FindChildByName("Model"))
    {
        m_animationComponent = model->GetComponent<eng::AnimationComponent>();
    }
}

void Gun::HitTarget(const eng::RaycastHit& hit, const glm::vec3& direction)
{
    // Small marker to see where the shot landed
    auto world = m_parent ? m_parent->GetParent() : nullptr;
    auto impact = m_scene->CreateObject<ImpactMarker>("Impact", world);
    impact->SetPosition(hit.position);
    impact->AddComponent(new eng::MeshComponent(m_bulletMaterial, m_bulletMesh));

    if (!hit.object)
    {
        return;
    }

    if (auto health = hit.object->GetComponent<eng::HealthComponent>())
    {
        health->TakeDamage(m_damage, m_parent);
        std::cerr << hit.object->GetName() << ": " << health->GetHealth()
            << " / " << health->GetMaxHealth() << std::endl;
    }

    if (auto physics = hit.object->GetComponent<eng::PhysicsComponent>())
    {
        if (auto rigidBody = physics->GetRigidBody())
        {
            rigidBody->ApplyImpulse(direction * m_force);
        }
    }
}