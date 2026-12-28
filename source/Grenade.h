#pragma once
#include "eng.h"
#include <string>

class Player;
class Grenade : public eng::GameObject
{
	GAMEOBJECT(Grenade)
public:
	void Init() override;
	void LoadProperties(const nlohmann::json& json) override;
	void Update(float deltaTime) override;

	void LaunchGrenade(glm::vec3& direction);
	
private:
	void PlayerInteraction(Player* player);

private:
	std::string m_grenadeName;
	float m_lifetime = 2.0f;
	float m_force = 300.0f;
	bool m_isLaunched = false;
};