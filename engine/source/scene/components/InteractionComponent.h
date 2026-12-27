#pragma once
#include "scene/Component.h"
#include <functional>
#include <string>

namespace eng
{
	class InteractionComponent : public Component
	{
		COMPONENT(InteractionComponent)
	public:
		void LoadProperties(const nlohmann::json& json) override;

		const std::string& GetText() const;
		void Interact(GameObject* user);
		void SetActive(bool active);
		bool IsActive() const;

		std::function<void(GameObject*)> onInteract;

	private:
		std::string m_text = "Interact";
		bool m_active = true;
	};
}