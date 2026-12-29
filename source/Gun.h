#pragma once
#include <eng.h>

enum class FireMode
{
	FullAuto, // keeps firing while the trigger is held
	SemiAuto, // one shot per click
	Burst     // a few shots per click
};

struct GunStats
{
	// Damage and range
	float damage = 25.0f;       // up close
	float minDamage = 15.0f;    // far away
	float falloffStart = 15.0f; // damage starts dropping here
	float falloffEnd = 40.0f;   // damage reaches minDamage here
	float range = 100.0f;       // bullets stop here
	float force = 50.0f;

	// Rate of fire
	float fireRate = 600.0f;    // rounds per minute
	FireMode fireMode = FireMode::FullAuto;
	int burstCount = 3;         // shots per burst
	float burstDelay = 0.2f;    // extra seconds between bursts

	// Accuracy, in degrees away from the center of the screen
	float hipSpread = 4.0f;
	float aimSpread = 0.0f;

	// Recoil, in degrees per shot
	float recoilUp = 1.0f;
	float recoilSide = 0.4f;    // random, left or right

	// Handling, in seconds
	float reloadTime = 2.5f;
	float aimTime = 0.2f;

	// Mobility, 1 = full walking speed
	float mobility = 1.0f;

	// Ammo
	int magazineSize = 30;
	int maxReserveAmmo = 120;

	// Aiming down sights
	float aimFov = 45.0f;
	glm::vec3 aimPosition = glm::vec3(0.0f, -0.25f, -1.0f);

	// Where bullet tracers start, from the middle of the gun
	glm::vec3 muzzlePosition = glm::vec3(0.0f, 0.0f, -1.0f);
};

class Gun : public eng::GameObject
{
	GAMEOBJECT(Gun)
public:
	void Init() override;
	void LoadProperties(const nlohmann::json& json) override;
	void Update(float deltaTime) override;

	void SetTrigger(bool pressed, bool held);
	bool Shoot(const glm::vec3& eye, const glm::quat& rotation, float aimAmount);
	void Reload();
	void SetHeld(bool held);

	void SetAmmo(int ammo, int reserveAmmo);
	int GetAmmo() const;
	int GetReserveAmmo() const;

	bool IsReloading() const;
	glm::vec2 GetRecoil() const;
	const GunStats& GetStats() const;
	const std::string& GetPrefabPath() const;

private:
	void FindModelParts();
	void PlayAnimation(const std::string& name, float time);
	void FinishReload();

	bool WantsToShoot() const;
	void HitTarget(const eng::RaycastHit& hit, const glm::vec3& direction, float damage);
	float GetDamageAt(float distance) const;

	void SpawnTracer(const glm::vec3& end, const glm::vec3& direction);

private:
	std::string m_prefabPath;
	GunStats m_stats;

	int m_ammo = 0;
	int m_reserveAmmo = 0;

	bool m_triggerHeld = false;
	float m_triggerBuffer = 0.0f; // remembers a click for a moment
	int m_burstShotsLeft = 0;

	float m_fireCooldown = 0.0f;
	float m_reloadTimer = 0.0f;
	bool m_isReloading = false;

	bool m_partsFound = false;
	eng::AnimationComponent* m_animationComponent = nullptr;
	eng::AudioComponent* m_audioComponent = nullptr;

	std::shared_ptr<eng::Mesh> m_bulletMesh;
	std::shared_ptr<eng::Material> m_bulletMaterial;

	std::shared_ptr<eng::Mesh> m_tracerMesh;
	std::shared_ptr<eng::Material> m_tracerMaterial;
};