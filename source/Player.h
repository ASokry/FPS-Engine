#pragma once
#include <eng.h>
#include <map>
#include <string>

class Player : public eng::GameObject
{
	GAMEOBJECT(Player)
public:
	void Init() override;
	void Update(float deltaTime) override;

	void AddGrenade(std::string name);

private:
	void FireGun();
	void Jump();
	void PlayWalkAudio(eng::InputManager& input);
	void CheckForInteraction(eng::InputManager& input);

private:
	std::map<std::string, int> m_grenades;
	bool m_interactHeld = false;

	eng::AnimationComponent* m_animationComponent = nullptr;
	eng::AudioComponent* m_audioComponent = nullptr;
	eng::PlayerControllerComponent* m_playerControllerComponent = nullptr;
	std::shared_ptr<eng::Mesh> m_bulletMesh;
	std::shared_ptr<eng::Material> m_bulletMaterial;
};