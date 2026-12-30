#pragma once
#include <eng.h>

enum class FireMode
{
	FullAuto, // keeps firing while the trigger is held
	SemiAuto, // one shot per click
	Burst,    // a few shots per click
	Manual    // one shot per click, then the bolt or pump has to be worked
};

// Loading one shell at a time
enum class ReloadStep
{
	Raise,
	Load, // repeats for every shell
	Lower
};

struct GunStats
{
	// Damage and range
	int pellets = 1;            // more than 1 for shotguns
	float damage = 25.0f;       // up close, per pellet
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
	float cycleTime = 1.0f;     // seconds to work the bolt or pump

	// Accuracy, in degrees away from the center of the screen
	float hipSpread = 4.0f;
	float aimSpread = 0.0f;

	// Recoil, in degrees per shot
	float recoilUp = 1.0f;
	float recoilSide = 0.4f;    // random, left or right

	// Handling, in seconds
	float reloadTime = 2.5f;      // per shell when loadsShells is on
	bool loadsShells = false;     // loads one shell at a time, shooting stops it
	float reloadStartTime = 0.3f; // raising the gun before the first shell
	float reloadEndTime = 0.3f;   // lowering it after the last one
	float aimTime = 0.2f;
	bool aimWhileCycling = false; // keep aiming while working the bolt or pump

	// Mobility, 1 = full walking speed
	float mobility = 1.0f;

	// Ammo
	int magazineSize = 30;
	int maxReserveAmmo = 120;

	// Where the gun is held when not aiming
	glm::vec3 holdPosition = glm::vec3(0.34f, -0.25f, -1.31f);

	// Aiming down sights
	bool hasScope = false;      // show the scope overlay when fully aimed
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

	void SetNeedsCycle(bool needsCycle);
	bool NeedsCycle() const;
	bool IsCycling() const;

	bool IsReloading() const;
	bool CanAim() const;
	glm::vec2 GetRecoil() const;
	const GunStats& GetStats() const;
	const std::string& GetPrefabPath() const;

private:
	void FindModelParts();
	void PlayAnimation(const std::string& name, float time);
	void FinishReload();
	void StartReloadStep(ReloadStep step);
	void FinishReloadStep();
	void UpdateCycle(float deltaTime);

	bool WantsToShoot() const;
	void FirePellet(const glm::vec3& eye, const glm::vec3& direction);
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
	ReloadStep m_reloadStep = ReloadStep::Raise;
	bool m_stopReload = false; // stop after the current shell

	bool m_isHeld = false;
	bool m_needsCycle = false; // the bolt or pump has to be worked before the next shot
	float m_cycleTimer = 0.0f;

	bool m_partsFound = false;
	eng::AnimationComponent* m_animationComponent = nullptr;
	std::string m_shootAnimation = "shoot"; // names of the animations in the model
	std::string m_reloadAnimation = "reload"; // for one shell when loadsShells is on
	std::string m_reloadStartAnimation = "reload_start";
	std::string m_reloadEndAnimation = "reload_end";
	std::string m_cycleAnimation = "cycle";
	eng::AudioComponent* m_audioComponent = nullptr;

	std::shared_ptr<eng::Mesh> m_bulletMesh;
	std::shared_ptr<eng::Material> m_bulletMaterial;

	std::shared_ptr<eng::Mesh> m_tracerMesh;
	std::shared_ptr<eng::Material> m_tracerMaterial;
};