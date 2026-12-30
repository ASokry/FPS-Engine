#include "Gun.h"
#include "BulletTracer.h"
#include "Grenade.h"
#include "ImpactMarker.h"
#include "Player.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <random>

namespace
{
    float RandomRange(float min, float max)
    {
        static std::mt19937 generator(std::random_device{}());
        return std::uniform_real_distribution<float>(min, max)(generator);
    }

    // Picks a random direction inside a cone around where the player is looking
    glm::vec3 GetShotDirection(const glm::quat& rotation, float spread)
    {
        float angle = RandomRange(0.0f, glm::two_pi<float>());
        float radius = std::tan(glm::radians(spread)) * std::sqrt(RandomRange(0.0f, 1.0f));
        glm::vec3 direction(std::cos(angle) * radius, std::sin(angle) * radius, -1.0f);
        return rotation * glm::normalize(direction);
    }

    FireMode ParseFireMode(const std::string& name)
    {
        if (name == "semi")
        {
            return FireMode::SemiAuto;
        }
        if (name == "burst")
        {
            return FireMode::Burst;
        }
        if (name == "manual")
        {
            return FireMode::Manual;
        }
        if (name != "auto")
        {
            std::cerr << "Unknown fire mode: " << name << std::endl;
        }
        return FireMode::FullAuto;
    }
}

void Gun::Init()
{
    m_audioComponent = GetComponent<eng::AudioComponent>();

    if (auto interaction = GetComponent<eng::InteractionComponent>())
    {
        interaction->onInteract = [this](eng::GameObject* user)
            {
                if (auto player = dynamic_cast<Player*>(user))
                {
                    if (auto gun = player->PickUpGun(m_prefabPath))
                    {
                        gun->SetAmmo(m_ammo, m_reserveAmmo);
                        gun->SetNeedsCycle(m_needsCycle);
                    }
                    MarkForDestroy();
                }
            };
    }
}

void Gun::LoadProperties(const nlohmann::json& json)
{
    m_prefabPath = json.value("prefabPath", "");
    m_shootAnimation = json.value("shootAnimation", m_shootAnimation);
    m_reloadAnimation = json.value("reloadAnimation", m_reloadAnimation);
    m_reloadStartAnimation = json.value("reloadStartAnimation", m_reloadStartAnimation);
    m_reloadEndAnimation = json.value("reloadEndAnimation", m_reloadEndAnimation);
    m_cycleAnimation = json.value("cycleAnimation", m_cycleAnimation);
    m_stats.pellets = json.value("pellets", m_stats.pellets);
    m_stats.damage = json.value("damage", m_stats.damage);
    m_stats.minDamage = json.value("minDamage", m_stats.minDamage);
    m_stats.falloffStart = json.value("falloffStart", m_stats.falloffStart);
    m_stats.falloffEnd = json.value("falloffEnd", m_stats.falloffEnd);
    m_stats.range = json.value("range", m_stats.range);
    m_stats.force = json.value("force", m_stats.force);
    m_stats.fireRate = json.value("fireRate", m_stats.fireRate);
    m_stats.fireMode = ParseFireMode(json.value("fireMode", "auto"));
    m_stats.burstCount = json.value("burstCount", m_stats.burstCount);
    m_stats.burstDelay = json.value("burstDelay", m_stats.burstDelay);
    m_stats.cycleTime = json.value("cycleTime", m_stats.cycleTime);
    m_stats.hipSpread = json.value("hipSpread", m_stats.hipSpread);
    m_stats.aimSpread = json.value("aimSpread", m_stats.aimSpread);
    m_stats.recoilUp = json.value("recoilUp", m_stats.recoilUp);
    m_stats.recoilSide = json.value("recoilSide", m_stats.recoilSide);
    m_stats.reloadTime = json.value("reloadTime", m_stats.reloadTime);
    m_stats.loadsShells = json.value("loadsShells", m_stats.loadsShells);
    m_stats.reloadStartTime = json.value("reloadStartTime", m_stats.reloadStartTime);
    m_stats.reloadEndTime = json.value("reloadEndTime", m_stats.reloadEndTime);
    m_stats.aimTime = json.value("aimTime", m_stats.aimTime);
    m_stats.aimWhileCycling = json.value("aimWhileCycling", m_stats.aimWhileCycling);
    m_stats.mobility = json.value("mobility", m_stats.mobility);
    m_stats.magazineSize = json.value("magazineSize", m_stats.magazineSize);
    m_stats.maxReserveAmmo = json.value("maxReserveAmmo", m_stats.maxReserveAmmo);
    m_stats.hasScope = json.value("hasScope", m_stats.hasScope);
    m_stats.aimFov = json.value("aimFov", m_stats.aimFov);

    if (json.contains("holdPosition"))
    {
        const auto& holdObj = json["holdPosition"];
        m_stats.holdPosition.x = holdObj.value("x", m_stats.holdPosition.x);
        m_stats.holdPosition.y = holdObj.value("y", m_stats.holdPosition.y);
        m_stats.holdPosition.z = holdObj.value("z", m_stats.holdPosition.z);
    }

    if (json.contains("aimPosition"))
    {
        const auto& aimObj = json["aimPosition"];
        m_stats.aimPosition.x = aimObj.value("x", m_stats.aimPosition.x);
        m_stats.aimPosition.y = aimObj.value("y", m_stats.aimPosition.y);
        m_stats.aimPosition.z = aimObj.value("z", m_stats.aimPosition.z);
    }

    SetAmmo(m_stats.magazineSize, m_stats.maxReserveAmmo);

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

    if (json.contains("muzzlePosition"))
    {
        const auto& muzzleObj = json["muzzlePosition"];
        m_stats.muzzlePosition.x = muzzleObj.value("x", m_stats.muzzlePosition.x);
        m_stats.muzzlePosition.y = muzzleObj.value("y", m_stats.muzzlePosition.y);
        m_stats.muzzlePosition.z = muzzleObj.value("z", m_stats.muzzlePosition.z);
    }

    if (json.contains("tracerMaterial"))
    {
        m_tracerMaterial = eng::Material::Load(json["tracerMaterial"]);
        m_tracerMesh = eng::Mesh::CreateBox(glm::vec3(0.04f, 0.04f, 1.0f));
    }
}

void Gun::Update(float deltaTime)
{
    if (!m_partsFound)
    {
        FindModelParts();
    }

    // Going slightly below 0 carries leftover time into the next shot,
    // so the fire rate is the same at any frame rate
    m_fireCooldown = std::max(m_fireCooldown - deltaTime, -deltaTime);

    m_triggerBuffer = std::max(m_triggerBuffer - deltaTime, 0.0f);

    if (m_isReloading)
    {
        m_reloadTimer -= deltaTime;
        if (m_reloadTimer <= 0.0f)
        {
            if (m_stats.loadsShells)
            {
                FinishReloadStep();
            }
            else
            {
                FinishReload();
            }
        }
    }
    else if (m_isHeld && m_needsCycle && m_fireCooldown <= 0.0f)
    {
        UpdateCycle(deltaTime);
    }
    eng::GameObject::Update(deltaTime);
}

// Call every frame, before Shoot()
void Gun::SetTrigger(bool pressed, bool held)
{
    m_triggerHeld = held;
    if (pressed)
    {
        m_triggerBuffer = 0.1f;
        m_stopReload = true;
    }
}

bool Gun::Shoot(const glm::vec3& eye, const glm::quat& rotation, float aimAmount)
{
    if (!WantsToShoot() || m_isReloading || m_needsCycle || m_fireCooldown > 0.0f)
    {
        return false;
    }

    if (m_ammo <= 0)
    {
        m_burstShotsLeft = 0;
        Reload();
        return false;
    }

    float shotTime = 60.0f / m_stats.fireRate;
    m_fireCooldown += shotTime;
    m_ammo--;
    m_triggerBuffer = 0.0f;

    if (m_stats.fireMode == FireMode::Burst)
    {
        // The first shot starts a new burst
        if (m_burstShotsLeft <= 0)
        {
            m_burstShotsLeft = m_stats.burstCount;
        }
        m_burstShotsLeft--;
        if (m_burstShotsLeft <= 0)
        {
            m_fireCooldown += m_stats.burstDelay;
        }
    }

    // After the last round the reload does it instead
    m_needsCycle = m_stats.fireMode == FireMode::Manual && m_ammo > 0;

    PlayAnimation(m_shootAnimation, shotTime);

    // Play sound when shooting
    if (m_audioComponent)
    {
        if (m_audioComponent->IsPlaying("shoot"))
        {
            m_audioComponent->Stop("shoot");
        }
        m_audioComponent->Play("shoot");
    }

    float spread = glm::mix(m_stats.hipSpread, m_stats.aimSpread, aimAmount);
    for (int i = 0; i < m_stats.pellets; ++i)
    {
        FirePellet(eye, GetShotDirection(rotation, spread));
    }
    return true;
}

void Gun::Reload()
{
    if (m_isReloading || m_ammo >= m_stats.magazineSize || m_reserveAmmo <= 0)
    {
        return;
    }

    m_isReloading = true;
    m_burstShotsLeft = 0;
    m_cycleTimer = 0.0f;

    if (m_stats.loadsShells)
    {
        // An empty gun has to be pumped once it's loaded
        if (m_stats.fireMode == FireMode::Manual && m_ammo <= 0)
        {
            m_needsCycle = true;
        }
        m_stopReload = false;
        StartReloadStep(ReloadStep::Raise);
        return;
    }

    m_reloadTimer = m_stats.reloadTime;
    PlayAnimation(m_reloadAnimation, m_stats.reloadTime);
}

void Gun::SetHeld(bool held)
{
    m_isHeld = held;
    if (auto physics = GetComponent<eng::PhysicsComponent>())
    {
        physics->SetEnabled(!held);
    }
    if (auto interaction = GetComponent<eng::InteractionComponent>())
    {
        interaction->SetActive(!held);
    }
}

void Gun::SetAmmo(int ammo, int reserveAmmo)
{
    m_ammo = ammo;
    m_reserveAmmo = reserveAmmo;
}

int Gun::GetAmmo() const
{
    return m_ammo;
}

int Gun::GetReserveAmmo() const
{
    return m_reserveAmmo;
}

void Gun::SetNeedsCycle(bool needsCycle)
{
    m_needsCycle = needsCycle;
}

bool Gun::NeedsCycle() const
{
    return m_needsCycle;
}

// True while the bolt or pump is moving
bool Gun::IsCycling() const
{
    return m_cycleTimer > 0.0f;
}

bool Gun::IsReloading() const
{
    return m_isReloading;
}

bool Gun::CanAim() const
{
    return !m_isReloading && (!IsCycling() || m_stats.aimWhileCycling);
}

// x = side (random, left or right), y = up
glm::vec2 Gun::GetRecoil() const
{
    return glm::vec2(RandomRange(-m_stats.recoilSide, m_stats.recoilSide), m_stats.recoilUp);
}

const GunStats& Gun::GetStats() const
{
    return m_stats;
}

const std::string& Gun::GetPrefabPath() const
{
    return m_prefabPath;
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

// Speeds the animation up or down so it lasts the given time
void Gun::PlayAnimation(const std::string& name, float time)
{
    if (!m_animationComponent)
    {
        return;
    }

    // Not every model has every animation
    float duration = m_animationComponent->GetDuration(name);
    if (duration > 0.0f)
    {
        m_animationComponent->SetSpeed(duration / time);
        m_animationComponent->Play(name, false);
    }
}

void Gun::FinishReload()
{
    m_isReloading = false;
    m_needsCycle = false;
    int needed = std::min(m_stats.magazineSize - m_ammo, m_reserveAmmo);
    m_ammo += needed;
    m_reserveAmmo -= needed;
}

void Gun::StartReloadStep(ReloadStep step)
{
    m_reloadStep = step;
    switch (step)
    {
    case ReloadStep::Raise:
        m_reloadTimer = m_stats.reloadStartTime;
        PlayAnimation(m_reloadStartAnimation, m_reloadTimer);
        break;
    case ReloadStep::Load:
        m_reloadTimer = m_stats.reloadTime;
        PlayAnimation(m_reloadAnimation, m_reloadTimer);
        if (m_audioComponent)
        {
            m_audioComponent->Play("reload");
        }
        break;
    case ReloadStep::Lower:
        m_reloadTimer = m_stats.reloadEndTime;
        PlayAnimation(m_reloadEndAnimation, m_reloadTimer);
        break;
    }
}

void Gun::FinishReloadStep()
{
    if (m_reloadStep == ReloadStep::Lower)
    {
        m_isReloading = false;
        return;
    }

    if (m_reloadStep == ReloadStep::Load)
    {
        m_ammo++;
        m_reserveAmmo--;
    }

    // Always load at least one shell into an empty gun
    bool stop = m_stopReload && m_ammo > 0;
    bool done = stop || m_ammo >= m_stats.magazineSize || m_reserveAmmo <= 0;
    StartReloadStep(done ? ReloadStep::Lower : ReloadStep::Load);
}

void Gun::UpdateCycle(float deltaTime)
{
    if (m_cycleTimer <= 0.0f)
    {
        m_cycleTimer = m_stats.cycleTime;
        PlayAnimation(m_cycleAnimation, m_stats.cycleTime);
        if (m_audioComponent)
        {
            m_audioComponent->Play("cycle");
        }
    }

    m_cycleTimer -= deltaTime;
    if (m_cycleTimer <= 0.0f)
    {
        m_cycleTimer = 0.0f;
        m_needsCycle = false;
    }
}

bool Gun::WantsToShoot() const
{
    switch (m_stats.fireMode)
    {
    case FireMode::SemiAuto:
    case FireMode::Manual:
        return m_triggerBuffer > 0.0f;
    case FireMode::Burst:
        return m_triggerBuffer > 0.0f || m_burstShotsLeft > 0;
    default:
        return m_triggerBuffer > 0.0f || m_triggerHeld;
    }
}

void Gun::FirePellet(const glm::vec3& eye, const glm::vec3& direction)
{
    // Objects to ignore when shooting
    auto ignoreObjects = [](eng::GameObject* object)
        {
            return dynamic_cast<Grenade*>(object) || dynamic_cast<Gun*>(object);
        };

    // Raycast
    glm::vec3 end = eye + direction * m_stats.range;
    eng::RaycastHit hit;
    auto& physics = eng::Engine::GetInstance().GetPhysicsManager();
    if (physics.Raycast(eye, end, hit, ignoreObjects))
    {
        end = hit.position;
        float distance = glm::length(hit.position - eye);
        HitTarget(hit, direction, GetDamageAt(distance));
    }
    SpawnTracer(end, direction);
}

void Gun::HitTarget(const eng::RaycastHit& hit, const glm::vec3& direction, float damage)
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
        health->TakeDamage(damage, m_parent);
        std::cerr << hit.object->GetName() << ": " << health->GetHealth()
            << " / " << health->GetMaxHealth() << std::endl;
    }

    if (auto physics = hit.object->GetComponent<eng::PhysicsComponent>())
    {
        if (auto rigidBody = physics->GetRigidBody())
        {
            rigidBody->ApplyImpulse(direction * m_stats.force);
        }
    }
}

float Gun::GetDamageAt(float distance) const
{
    if (distance <= m_stats.falloffStart)
    {
        return m_stats.damage;
    }
    if (distance >= m_stats.falloffEnd)
    {
        return m_stats.minDamage;
    }
    float amount = (distance - m_stats.falloffStart) / (m_stats.falloffEnd - m_stats.falloffStart);
    return glm::mix(m_stats.damage, m_stats.minDamage, amount);
}

void Gun::SpawnTracer(const glm::vec3& end, const glm::vec3& direction)
{
    glm::vec3 muzzle = glm::vec3(GetWorldTransform() * glm::vec4(m_stats.muzzlePosition, 1.0f));

    // Skip it when the target is so close that the muzzle is already past it
    if (!m_tracerMaterial || glm::dot(end - muzzle, direction) <= 0.0f)
    {
        return;
    }

    auto world = m_parent ? m_parent->GetParent() : nullptr;
    auto tracer = m_scene->CreateObject<BulletTracer>("Tracer", world);
    tracer->Launch(muzzle, end);
    tracer->AddComponent(new eng::MeshComponent(m_tracerMaterial, m_tracerMesh));
}