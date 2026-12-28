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
	void FireGun();
	void Jump();
	void PlayWalkAudio(eng::InputManager& input);
	void CheckForInteraction(eng::InputManager& input);
	eng::InteractionComponent* FindInteraction();

private:
	Gun* m_gun = nullptr;
	glm::vec3 m_gunHoldPosition = glm::vec3(0.34f, -0.25f, -1.31f);

	std::map<std::string, int> m_grenades;
	bool m_interactHeld = false;
	eng::TextComponent* m_promptText = nullptr;

	eng::AudioComponent* m_audioComponent = nullptr;
	eng::PlayerControllerComponent* m_playerControllerComponent = nullptr;
};