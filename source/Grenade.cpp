#include "Grenade.h"
#include "Player.h"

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
}

void Grenade::Update(float deltaTime)
{
	eng::GameObject::Update(deltaTime);
	if (m_isLaunched)
	{
		m_lifetime -= deltaTime;
		if (m_lifetime <= 0.0f)
		{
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