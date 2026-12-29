#include "scene/components/InteractionComponent.h"
#include <algorithm>

namespace eng
{
	InteractionComponent::~InteractionComponent()
	{
		auto& all = GetAll();
		all.erase(std::remove(all.begin(), all.end(), this), all.end());
	}

	void InteractionComponent::Init()
	{
		GetAll().push_back(this);
	}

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

	const std::string& InteractionComponent::GetText() const
	{
		return m_text;
	}

	std::vector<InteractionComponent*>& InteractionComponent::GetAll()
	{
		static std::vector<InteractionComponent*> all;
		return all;
	}
}