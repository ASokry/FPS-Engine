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
	void DealDamage();

private:
	std::string m_grenadeName;
	float m_lifetime = 2.0f;
	float m_force = 150.0f;
	float m_damage = 120.0f;         // close to the grenade
	float m_minDamage = 20.0f;       // at the edge of the damage radius
	float m_fullDamageRadius = 2.5f; // damage starts to drop after this
	float m_damageRadius = 7.0f;     // no damage beyond this
	bool m_isLaunched = false;
};