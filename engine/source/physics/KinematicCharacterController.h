#pragma once
#include "physics/CollisionObject.h"
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <memory>

class btPairCachingGhostObject;
class btKinematicCharacterController;

namespace eng
{
	class KinematicCharacterController : public CollisionObject
	{
	public:
		KinematicCharacterController(float radius, float height, const glm::vec3& position);
		~KinematicCharacterController();

		void Walk(const glm::vec3& direction);
		void Jump(const glm::vec3& direction);

		bool OnGround() const;
		bool SetHeight(float height);
		glm::vec3 GetFeetPosition() const;
		glm::quat GetRotation() const;

	private:
		bool HasRoomAbove(float distance) const;

	private:
		float m_height = 1.2f;
		float m_radius = 0.4f;
		float m_fullHeight = 1.2f;

		std::unique_ptr<btPairCachingGhostObject> m_ghost;
		std::unique_ptr<btKinematicCharacterController> m_controller;
	};
}