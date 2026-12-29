#pragma once
#include "physics/KinematicCharacterController.h"
#include "scene/Component.h"
#include <memory>

namespace eng
{
	enum class Stance
	{
		Standing,
		Crouching,
		Prone
	};

	class PlayerControllerComponent : public Component
	{
		COMPONENT(PlayerControllerComponent)
	public:
		void Init() override;
		void Update(float deltaTime) override;

		void AddLook(float yaw, float pitch);

		void SetSensitivityScale(float scale);
		void SetSpeedScale(float scale);

		bool OnGround() const;

		bool SetStance(Stance stance); // false if there is no room to stand up
		Stance GetStance() const;
		bool HasJumped() const; // true on the frame a jump starts

	private:
		void UpdateJump();
		void UpdateEyeHeight(float deltaTime);

	private:
		float m_sensitivity = 0.05f; // degrees per pixel
		float m_sensitivityScale = 1.0f;
		float m_moveSpeed = 8.0f;    // units per second
		float m_speedScale = 1.0f;

		float m_xRot = 0.0f;
		float m_yRot = 0.0f;

		Stance m_stance = Stance::Standing;
		float m_eyeHeight = 2.5f;   // from the feet to the camera
		float m_stanceSpeed = 5.0f; // how fast the camera moves between stances

		bool m_hasJumped = false;
		bool m_jumpBlocked = false;

		std::unique_ptr<KinematicCharacterController> m_kinematicController;
	};
}