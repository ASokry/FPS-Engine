#pragma once
#include "scene/Component.h"
#include <functional>
#include <string>
#include <vector>

namespace eng
{
	class InteractionComponent : public Component
	{
		COMPONENT(InteractionComponent)
	public:
		~InteractionComponent();
		void Init() override;
		void LoadProperties(const nlohmann::json& json) override;

		static std::vector<InteractionComponent*>& GetAll();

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