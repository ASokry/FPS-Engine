#pragma once
#include "eng.h"

class ImpactMarker : public eng::GameObject
{
	GAMEOBJECT(ImpactMarker)
public:
	void Update(float deltaTime) override;

private:
	float m_lifetime = 0.5f;
};