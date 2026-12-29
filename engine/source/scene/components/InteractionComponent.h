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

		void Interact(GameObject* user);

		void SetActive(bool active);
		bool IsActive() const;

		const std::string& GetText() const;

		static std::vector<InteractionComponent*>& GetAll();

		std::function<void(GameObject*)> onInteract;

	private:
		std::string m_text = "Interact";
		bool m_active = true;
	};
}