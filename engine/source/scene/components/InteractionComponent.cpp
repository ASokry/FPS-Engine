#include "scene/components/InteractionComponent.h"

namespace eng
{
	void InteractionComponent::LoadProperties(const nlohmann::json& json)
	{
		if (json.contains("text"))
		{
			m_text = json.value("text", "Interact");
		}

		if (json.contains("active"))
		{
			m_active = json.value("active", true);
		}
		
	}

	const std::string& InteractionComponent::GetText() const
	{
		return m_text;
	}

	void InteractionComponent::Interact(GameObject* user)
	{
		if (onInteract && m_active)
		{
			onInteract(user);
		}
	}

	void InteractionComponent::SetActive(bool active)
	{
		m_active = active;
	}

	bool InteractionComponent::IsActive() const
	{
		return m_active;
	}
}