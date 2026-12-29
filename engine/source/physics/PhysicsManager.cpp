#include "physics/PhysicsManager.h"
#include "physics/CollisionObject.h"
#include "physics/RigidBody.h"

#include <btBulletCollisionCommon.h>
#include <btBulletDynamicsCommon.h>

namespace eng
{
	// Find closest hit, skipping any object that "ignore" returns true
	struct FilteredRayCallback : public btCollisionWorld::ClosestRayResultCallback
	{
		FilteredRayCallback(const btVector3& from, const btVector3& to)
			: btCollisionWorld::ClosestRayResultCallback(from, to)
		{

		}

		bool needsCollision(btBroadphaseProxy* proxy) const override
		{
			if (!btCollisionWorld::ClosestRayResultCallback::needsCollision(proxy))
			{
				return false;
			}
			if (!ignore)
			{
				return true;
			}

			auto body = static_cast<btCollisionObject*>(proxy->m_clientObject);
			auto object = static_cast<CollisionObject*>(body->getUserPointer());
			return !(object && object->GetOwner() && ignore(object->GetOwner()));
		}

		std::function<bool(GameObject*)> ignore;
	};

	PhysicsManager::PhysicsManager()
	{

	}

	PhysicsManager::~PhysicsManager()
	{

	}

	void PhysicsManager::Init()
	{
		m_broadphase = std::make_unique<btDbvtBroadphase>();
		m_collisionConfig = std::make_unique<btDefaultCollisionConfiguration>();
		m_dispatcher = std::make_unique<btCollisionDispatcher>(m_collisionConfig.get());
		m_solver = std::make_unique<btSequentialImpulseConstraintSolver>();
		m_world = std::make_unique<btDiscreteDynamicsWorld>(
			m_dispatcher.get(), m_broadphase.get(), m_solver.get(), m_collisionConfig.get()
		);

		m_world->setGravity(btVector3(0, -9.81f, 0));
	}

	void PhysicsManager::Update(float deltaTime)
	{
		const btScalar fixedTimeStep = FixedTimeStep;
		const int maxSubsteps = 4;
		m_world->stepSimulation(deltaTime, maxSubsteps, fixedTimeStep);

		// Process collisions
		auto dispatcher = m_world->getDispatcher();
		const auto numManifolds = dispatcher->getNumManifolds();
		for (int i = 0; i < numManifolds; ++i)
		{
			auto manifold = dispatcher->getManifoldByIndexInternal(i);
			if (!manifold)
			{
				continue;
			}

			auto bodyA = reinterpret_cast<CollisionObject*>(manifold->getBody0()->getUserPointer());
			auto bodyB = reinterpret_cast<CollisionObject*>(manifold->getBody1()->getUserPointer());

			if (!bodyA || !bodyB)
			{
				continue;
			}

			const auto numContacts = manifold->getNumContacts();
			for (int j = 0; j < numContacts; ++j)
			{
				const auto& point = manifold->getContactPoint(j);
				const glm::vec3 pos(point.m_positionWorldOnB.x(), point.m_positionWorldOnB.y(), point.m_positionWorldOnB.z());
				const glm::vec3 norm(point.m_normalWorldOnB.x(), point.m_normalWorldOnB.y(), point.m_normalWorldOnB.z());

				bodyA->DispatchContactEvent(bodyB, pos, norm);
				bodyB->DispatchContactEvent(bodyA, pos, norm);
			}
		}
	}

	void PhysicsManager::AddRigidBody(RigidBody* body)
	{
		if (!body || !m_world)
		{
			return;
		}

		if (auto rigidBody = body->GetBody())
		{
			m_world->addRigidBody(rigidBody, btBroadphaseProxy::StaticFilter, btBroadphaseProxy::AllFilter);
			body->SetAddedToWorld(true);
		}
	}

	void PhysicsManager::RemoveRigidBody(RigidBody* body)
	{
		if (!body || !m_world)
		{
			return;
		}

		if (auto rigidBody = body->GetBody())
		{
			m_world->removeRigidBody(rigidBody);
			body->SetAddedToWorld(false);
		}
	}

	GameObject* PhysicsManager::Raycast(const glm::vec3& from, const glm::vec3& to)
	{
		RaycastHit hit;
		Raycast(from, to, hit);
		return hit.object;
	}

	bool PhysicsManager::Raycast(const glm::vec3& from, const glm::vec3& to, RaycastHit& outHit,
		const std::function<bool(GameObject*)>& ignore)
	{
		if (!m_world)
		{
			return false;
		}

		const btVector3 start(from.x, from.y, from.z);
		const btVector3 end(to.x, to.y, to.z);

		FilteredRayCallback hit(start, end);
		hit.ignore = ignore;
		// ignore the player's own body
		hit.m_collisionFilterMask = btBroadphaseProxy::AllFilter & ~btBroadphaseProxy::CharacterFilter;
		m_world->rayTest(start, end, hit);

		if (!hit.hasHit())
		{
			return false;
		}

		const auto& point = hit.m_hitPointWorld;
		const auto& normal = hit.m_hitNormalWorld;
		outHit.position = glm::vec3(point.x(), point.y(), point.z());
		outHit.normal = glm::vec3(normal.x(), normal.y(), normal.z());

		auto object = static_cast<CollisionObject*>(hit.m_collisionObject->getUserPointer());
		outHit.object = object ? object->GetOwner() : nullptr;
		return true;
	}

	btDiscreteDynamicsWorld* PhysicsManager::GetWorld()
	{
		return m_world.get();
	}
}