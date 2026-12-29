#include "BulletTracer.h"
#include <algorithm>

void BulletTracer::Update(float deltaTime)
{
	if (m_travelled >= m_distance)
	{
		MarkForDestroy();
		return;
	}

	// Stretch the box from the back of the streak to the front, stopping at the hit point
	float front = std::min(m_travelled + m_length, m_distance);
	SetPosition(m_start + m_direction * (m_travelled + front) * 0.5f);
	SetScale(glm::vec3(1.0f, 1.0f, front - m_travelled));

	eng::GameObject::Update(deltaTime);
	m_travelled += m_speed * deltaTime;
}

void BulletTracer::Launch(const glm::vec3& start, const glm::vec3& end)
{
	m_start = start;
	m_distance = glm::length(end - start);
	if (m_distance > 0.0f)
	{
		m_direction = (end - start) / m_distance;
	}
	SetRotation(glm::quat(glm::vec3(0.0f, 0.0f, -1.0f), m_direction)); // turn from forward to the shot direction
}