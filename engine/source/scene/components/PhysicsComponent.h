#pragma once
#include "physics/RigidBody.h"
#include "scene/Component.h"

namespace eng
{
	class PhysicsComponent : public Component
	{
		COMPONENT(PhysicsComponent)
	public:
		PhysicsComponent() = default;
		PhysicsComponent(const std::shared_ptr<RigidBody>& body);

		void Init() override;
		void LoadProperties(const nlohmann::json& json) override;
		void Update(float deltaTime) override;

		void SetRigidBody(const std::shared_ptr<RigidBody>& body);
		const std::shared_ptr<RigidBody>& GetRigidBody();

		void SetEnabled(bool enabled);

	private:
		std::shared_ptr<RigidBody> m_rigidBody;
		bool m_enabled = true;
	};
}