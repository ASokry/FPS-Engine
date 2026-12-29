#pragma once
#include "scene/Component.h"
#include "physics/KinematicCharacterController.h"
#include <memory>

namespace eng
{
	class PlayerControllerComponent : public Component
	{
		COMPONENT(PlayerControllerComponent)
	public:
		void Init() override;
		void Update(float deltaTime) override;
		bool OnGround() const;

		void SetSensitivityScale(float scale);
		void SetSpeedScale(float scale);
		
	private:
		float m_sensitivity = 0.05f; // degrees per pixel
		float m_moveSpeed = 8.0f;    // units per second
		float m_xRot = 0.0f;
		float m_yRot = 0.0f;
		float m_sensitivityScale = 1.0f;
		float m_speedScale = 1.0f;
		std::unique_ptr<KinematicCharacterController> m_kinematicController;

	};
}