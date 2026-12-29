#include "physics/KinematicCharacterController.h"
#include "Engine.h"

#include <btBulletDynamicsCommon.h>
#include <BulletDynamics/Character/btKinematicCharacterController.h>
#include <BulletCollision/CollisionDispatch/btGhostObject.h>

namespace eng 
{
	// Only counts hits on things above the character, not the floor or walls
	struct CeilingCallback : public btCollisionWorld::ClosestConvexResultCallback
	{
		CeilingCallback(const btCollisionObject* self)
			: btCollisionWorld::ClosestConvexResultCallback(btVector3(0, 0, 0), btVector3(0, 0, 0)), self(self)
		{

		}

		btScalar addSingleResult(btCollisionWorld::LocalConvexResult& result, bool normalInWorldSpace) override
		{
			btVector3 normal = result.m_hitNormalLocal;
			if (!normalInWorldSpace)
			{
				normal = result.m_hitCollisionObject->getWorldTransform().getBasis() * normal;
			}

			if (result.m_hitCollisionObject == self || normal.y() > btScalar(-0.1))
			{
				return btScalar(1.0);
			}
			return ClosestConvexResultCallback::addSingleResult(result, normalInWorldSpace);
		}

		const btCollisionObject* self = nullptr;
	};

	KinematicCharacterController::KinematicCharacterController(float radius, float height, const glm::vec3& position)
		: m_radius(radius), m_height(height), m_fullHeight(height)
	{
		m_collisionObjectType = CollisionObjectType::KinematicCharacterController;
		auto world = Engine::GetInstance().GetPhysicsManager().GetWorld();

		auto capsule = new btCapsuleShape(m_radius, m_height);

		m_ghost = std::make_unique<btPairCachingGhostObject>();
		btTransform start;
		start.setIdentity();
		start.setOrigin(btVector3(position.x, position.y, position.z));
		m_ghost->setWorldTransform(start);
		m_ghost->setCollisionShape(capsule);
		m_ghost->setCollisionFlags(m_ghost->getCollisionFlags() | btCollisionObject::CF_CHARACTER_OBJECT);
		m_ghost->setUserPointer(this);

		world->getBroadphase()->getOverlappingPairCache()->setInternalGhostPairCallback(new btGhostPairCallback());

		const btScalar stepHeight = 0.35f; // how high to step up
		m_controller = std::make_unique<btKinematicCharacterController>(m_ghost.get(), capsule, stepHeight);

		m_controller->setMaxSlope(btRadians(50.0f));
		m_controller->setGravity(world->getGravity()); // negative value is fine

		// The lines above turn the capsule on its side; stand it back up
		m_ghost->setWorldTransform(start);

		world->addCollisionObject(
			m_ghost.get(),
			btBroadphaseProxy::CharacterFilter,
			btBroadphaseProxy::AllFilter & ~btBroadphaseProxy::SensorTrigger); // collide with most things
		world->addAction(m_controller.get());
	}

	KinematicCharacterController::~KinematicCharacterController()
	{
		auto world = Engine::GetInstance().GetPhysicsManager().GetWorld();
		if (m_controller)
		{
			world->removeAction(m_controller.get());
		}
		if (m_ghost)
		{
			world->removeCollisionObject(m_ghost.get());
		}
	}

	void KinematicCharacterController::Walk(const glm::vec3& direction)
	{
		m_controller->setWalkDirection(btVector3(btScalar(direction.x), btScalar(direction.y), btScalar(direction.z)));
	}

	void KinematicCharacterController::Jump(const glm::vec3& direction)
	{
		if (m_controller->onGround())
		{
			m_controller->jump(btVector3(btScalar(direction.x), btScalar(direction.y), btScalar(direction.z)));
		}
	}

	bool KinematicCharacterController::OnGround() const
	{
		return m_controller->onGround();
	}

	bool KinematicCharacterController::SetHeight(float height)
	{
		float change = height - m_height;
		if (change > 0.0f && !HasRoomAbove(change))
		{
			return false;
		}

		// Stretch the capsule without changing how wide it is
		m_ghost->getCollisionShape()->setLocalScaling(btVector3(1.0f, height / m_fullHeight, 1.0f));

		// The position is the middle of the capsule, so move it to keep the feet in place
		btTransform transform = m_ghost->getWorldTransform();
		transform.setOrigin(transform.getOrigin() + btVector3(0.0f, change * 0.5f, 0.0f));
		m_ghost->setWorldTransform(transform);

		m_height = height;
		return true;
	}

	glm::vec3 KinematicCharacterController::GetFeetPosition() const
	{
		const auto& pos = m_ghost->getWorldTransform().getOrigin();
		return glm::vec3(pos.x(), pos.y() - m_height * 0.5f - m_radius, pos.z());
	}

	bool KinematicCharacterController::HasRoomAbove(float distance) const
	{
		auto world = Engine::GetInstance().GetPhysicsManager().GetWorld();
		auto shape = static_cast<btConvexShape*>(m_ghost->getCollisionShape());

		btTransform from = m_ghost->getWorldTransform();
		btTransform to = from;
		to.setOrigin(from.getOrigin() + btVector3(0.0f, distance, 0.0f));

		CeilingCallback callback(m_ghost.get());
		callback.m_collisionFilterGroup = btBroadphaseProxy::CharacterFilter;
		callback.m_collisionFilterMask = btBroadphaseProxy::AllFilter & ~btBroadphaseProxy::SensorTrigger;
		world->convexSweepTest(shape, from, to, callback);
		return !callback.hasHit();
	}

	glm::quat KinematicCharacterController::GetRotation() const
	{
		const auto& rot = m_ghost->getWorldTransform().getRotation();
		return glm::quat(rot.w(), rot.x(), rot.y(), rot.z());
	}
}