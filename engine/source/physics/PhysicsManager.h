#pragma once
#include <glm/vec3.hpp>
#include <functional>
#include <memory>

class btBroadphaseInterface;
class btDefaultCollisionConfiguration;
class btCollisionDispatcher;
class btSequentialImpulseConstraintSolver;
class btDiscreteDynamicsWorld;

namespace eng
{
	class RigidBody;
	class GameObject;

	struct RaycastHit
	{
		GameObject* object = nullptr;
		glm::vec3 position = glm::vec3(0.0f);
		glm::vec3 normal = glm::vec3(0.0f); // direction the surface faces
	};

	class PhysicsManager
	{
	public:
		PhysicsManager();
		~PhysicsManager();

		void Init();
		void Update(float deltaTime);

		void AddRigidBody(RigidBody* body);
		void RemoveRigidBody(RigidBody* body);

		GameObject* Raycast(const glm::vec3& from, const glm::vec3& to);
		bool Raycast(const glm::vec3& from, const glm::vec3& to, RaycastHit& outHit,
			const std::function<bool(GameObject*)>& ignore = nullptr);

		btDiscreteDynamicsWorld* GetWorld();

	public:
		static constexpr float FixedTimeStep = 1.0f / 60.0f;

	private:
		std::unique_ptr<btBroadphaseInterface> m_broadphase;
		std::unique_ptr<btDefaultCollisionConfiguration> m_collisionConfig;
		std::unique_ptr<btCollisionDispatcher> m_dispatcher;
		std::unique_ptr<btSequentialImpulseConstraintSolver> m_solver;
		std::unique_ptr<btDiscreteDynamicsWorld> m_world;
	};
}