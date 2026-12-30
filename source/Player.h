#pragma once
#include <eng.h>
#include <map>
#include <string>

class Gun;
class ScopeOverlay;

class Player : public eng::GameObject
{
	GAMEOBJECT(Player)
public:
	void Init() override;
	void Update(float deltaTime) override;

	Gun* PickUpGun(const std::string& prefabPath);
	void DropGun();
	void AddGrenade(std::string name);

private:
	void UpdateStance(eng::InputManager& input);
	void UpdateSprint(eng::InputManager& input, float deltaTime);
	void UpdateGunPose();
	void UpdateScope();
	bool IsScoped() const;

	void UpdateAim(eng::InputManager& input, float deltaTime);
	void UpdateRecoil(float deltaTime);
	void UpdateMoveSpeed();
	void UpdateAmmoText();

	void FireGun(eng::InputManager& input);
	void ThrowGrenade();
	void Jump();
	void PlayWalkAudio(eng::InputManager& input);

	void CheckForInteraction(eng::InputManager& input);
	eng::InteractionComponent* FindInteraction();

private:
	eng::AudioComponent* m_audioComponent = nullptr;
	eng::CameraComponent* m_cameraComponent = nullptr;
	eng::PlayerControllerComponent* m_playerControllerComponent = nullptr;

	glm::vec3 m_gunSprintOffset = glm::vec3(0.0f, -0.25f, 0.01f);
	glm::quat m_gunSprintRotation = glm::quat(glm::radians(glm::vec3(-15.0f, 45.0f, 0.0f)));

	float m_crouchMoveScale = 0.6f;
	float m_proneMoveScale = 0.2f;
	bool m_crouchHeld = false;
	bool m_proneHeld = false;

	float m_sprintMoveScale = 1.5f;
	float m_sprintAmount = 0.0f; // 0 = gun ready, 1 = gun lowered for sprinting
	float m_sprintTime = 0.2f;   // seconds to lower or raise the gun
	float m_sprintDelay = 0.0f;  // time left before sprinting is allowed again
	bool m_isSprinting = false;
	bool m_sprintHeld = false;

	Gun* m_gun = nullptr;
	ScopeOverlay* m_scopeOverlay = nullptr;
	eng::TextComponent* m_ammoText = nullptr;

	float m_aimAmount = 0.0f;    // 0 = at the hip, 1 = fully aimed
	float m_aimTime = 0.2f;      // seconds to aim
	float m_aimMoveScale = 0.5f; // walking speed while aiming
	float m_normalFov = 60.0f;
	float m_aimFov = 60.0f;

	glm::vec2 m_recoil = glm::vec2(0.0f);       // how far the view is kicked now (x = side, y = up)
	glm::vec2 m_recoilTarget = glm::vec2(0.0f); // where the kick is heading
	float m_recoilSpeed = 25.0f;                // how sharply the view kicks
	float m_recoilRecovery = 4.0f;              // how quickly it settles back

	bool m_grenadeHeld = false;
	std::map<std::string, int> m_grenades;

	bool m_interactHeld = false;
	eng::TextComponent* m_promptText = nullptr;
};