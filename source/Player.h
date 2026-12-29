#pragma once
#include <eng.h>
#include <map>
#include <string>

class Gun;
class Player : public eng::GameObject
{
	GAMEOBJECT(Player)
public:
	void Init() override;
	void Update(float deltaTime) override;

	void PickUpGun(const std::string& prefabPath);
	void DropGun();
	void AddGrenade(std::string name);

private:
	void ThrowGrenade();
	void UpdateAim(eng::InputManager& input, float deltaTime);
	void FireGun();
	void Jump();
	void PlayWalkAudio(eng::InputManager& input);
	void CheckForInteraction(eng::InputManager& input);
	eng::InteractionComponent* FindInteraction();

private:
	float m_aimAmount = 0.0f;    // 0 = at the hip, 1 = fully aimed
	float m_aimTime = 0.2f;      // seconds to aim
	float m_aimMoveScale = 0.5f; // walking speed while aiming
	float m_normalFov = 60.0f;
	float m_aimFov = 60.0f;
	
	Gun* m_gun = nullptr;
	glm::vec3 m_gunHoldPosition = glm::vec3(0.34f, -0.25f, -1.31f);

	bool m_grenadeHeld = false;
	std::map<std::string, int> m_grenades;

	bool m_interactHeld = false;
	eng::TextComponent* m_promptText = nullptr;

	eng::CameraComponent* m_cameraComponent = nullptr;
	eng::AudioComponent* m_audioComponent = nullptr;
	eng::PlayerControllerComponent* m_playerControllerComponent = nullptr;
};