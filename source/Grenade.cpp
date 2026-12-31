#include "Grenade.h"
#include "Gun.h"
#include "Player.h"
#include <algorithm>
#include <iostream>

void Grenade::Init()
{
	if (auto interaction = GetComponent<eng::InteractionComponent>())
	{
		interaction->onInteract = [this](eng::GameObject* user)
			{
				if (m_isLaunched)
				{
					return;
				}

				if (auto player = dynamic_cast<Player*>(user))
				{
					PlayerInteraction(player);
				}
			};
	}
}

void Grenade::LoadProperties(const nlohmann::json& json)
{
	if (json.contains("grenadeName"))
	{
		m_grenadeName = json["grenadeName"];
	}

	m_damage = json.value("damage", m_damage);
	m_minDamage = json.value("minDamage", m_minDamage);
	m_fullDamageRadius = json.value("fullDamageRadius", m_fullDamageRadius);
	m_damageRadius = json.value("damageRadius", m_damageRadius);
}

void Grenade::Update(float deltaTime)
{
	eng::GameObject::Update(deltaTime);
	if (m_isLaunched)
	{
		m_lifetime -= deltaTime;
		if (m_lifetime <= 0.0f)
		{
			DealDamage();
			MarkForDestroy();
		}
	}
}

void Grenade::LaunchGrenade(glm::vec3& direction)
{
	if (auto physics = GetComponent<eng::PhysicsComponent>())
	{
		if (auto rigidBody = physics->GetRigidBody())
		{
			rigidBody->ApplyImpulse(direction * m_force);
		}
	}
	m_isLaunched = true;
}

void Grenade::PlayerInteraction(Player* player)
{
	if (auto interaction = GetComponent<eng::InteractionComponent>())
	{
		interaction->SetActive(false);
	}
	player->AddGrenade(m_grenadeName);
	MarkForDestroy();
}

void Grenade::DealDamage()
{
	// Guns and grenades are too small to hide behind
	auto ignoreObjects = [](eng::GameObject* object)
		{
			return dynamic_cast<Grenade*>(object) || dynamic_cast<Gun*>(object);
		};

	auto& physics = eng::Engine::GetInstance().GetPhysicsManager();
	glm::vec3 center = GetWorldPosition();
	for (auto health : eng::HealthComponent::GetAll())
	{
		auto target = health->GetOwner();
		if (health->IsDead() || !target->IsAlive())
		{
			continue;
		}

		glm::vec3 position = target->GetWorldPosition();
		float distance = glm::length(position - center);
		if (distance > m_damageRadius)
		{
			continue;
		}

		// Walls and other objects in between protect the target
		eng::RaycastHit hit;
		if (physics.Raycast(center, position, hit, ignoreObjects) && hit.object != target)
		{
			continue;
		}

		// 0 close to the grenade, 1 at the edge
		float amount = std::max(distance - m_fullDamageRadius, 0.0f) / (m_damageRadius - m_fullDamageRadius);
		health->TakeDamage(glm::mix(m_damage, m_minDamage, amount), this);
		std::cerr << target->GetName() << ": " << health->GetHealth()
			<< " / " << health->GetMaxHealth() << std::endl;
	}
}