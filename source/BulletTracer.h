#pragma once
#include "eng.h"

class BulletTracer : public eng::GameObject
{
	GAMEOBJECT(BulletTracer)
public:
	void Update(float deltaTime) override;

	void Launch(const glm::vec3& start, const glm::vec3& end);

private:
	glm::vec3 m_start = glm::vec3(0.0f);
	glm::vec3 m_direction = glm::vec3(0.0f, 0.0f, -1.0f);
	float m_distance = 0.0f;  // from the muzzle to where the shot landed
	float m_travelled = 0.0f; // how far the back of the streak has moved

	float m_speed = 200.0f;   // units per second
	float m_length = 4.0f;
};