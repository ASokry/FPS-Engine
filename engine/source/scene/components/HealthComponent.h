#pragma once
#include "scene/Component.h"
#include <functional>
#include <vector>

namespace eng
{
	class HealthComponent : public Component
	{
		COMPONENT(HealthComponent)
	public:
		~HealthComponent();

		void Init() override;
		void LoadProperties(const nlohmann::json& json) override;

		void TakeDamage(float amount, GameObject* source = nullptr);
		void Heal(float amount);

		float GetHealth() const;
		float GetMaxHealth() const;
		bool IsDead() const;

		static std::vector<HealthComponent*>& GetAll();

		std::function<void(float, GameObject*)> onDamaged;
		std::function<void(GameObject*)> onDeath;

	private:
		float m_maxHealth = 100.0f;
		float m_health = 100.0f;
		bool m_destroyOnDeath = true;
	};
}