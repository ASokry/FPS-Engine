#include "scene/components/HealthComponent.h"
#include "scene/GameObject.h"
#include <algorithm>

namespace eng
{
	HealthComponent::~HealthComponent()
	{
		auto& all = GetAll();
		all.erase(std::remove(all.begin(), all.end(), this), all.end());
	}

	void HealthComponent::Init()
	{
		GetAll().push_back(this);
	}

	void HealthComponent::LoadProperties(const nlohmann::json& json)
	{
		m_maxHealth = json.value("maxHealth", m_maxHealth);
		m_health = json.value("health", m_maxHealth);
		m_destroyOnDeath = json.value("destroyOnDeath", m_destroyOnDeath);
	}

	void HealthComponent::TakeDamage(float amount, GameObject* source)
	{
		if (amount <= 0.0f || IsDead())
		{
			return;
		}

		m_health = std::max(0.0f, m_health - amount);

		if (onDamaged)
		{
			onDamaged(amount, source);
		}

		if (IsDead())
		{
			if (onDeath)
			{
				onDeath(source);
			}
			if (m_destroyOnDeath)
			{
				m_owner->MarkForDestroy();
			}
		}
	}

	void HealthComponent::Heal(float amount)
	{
		if (amount <= 0.0f || IsDead())
		{
			return;
		}
		m_health = std::min(m_maxHealth, m_health + amount);
	}

	float HealthComponent::GetHealth() const
	{
		return m_health;
	}

	float HealthComponent::GetMaxHealth() const
	{
		return m_maxHealth;
	}

	bool HealthComponent::IsDead() const
	{
		return m_health <= 0.0f;
	}

	std::vector<HealthComponent*>& HealthComponent::GetAll()
	{
		static std::vector<HealthComponent*> all;
		return all;
	}
}