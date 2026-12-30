#pragma once
#include <eng.h>

// Black screen with a round hole and a crosshair, for looking through a scope
class ScopeOverlay : public eng::UIElementComponent
{
	COMPONENT_2(ScopeOverlay, eng::UIElementComponent)
public:
	void Render(eng::CanvasComponent* canvas) override;

	void SetVisible(bool visible);

private:
	bool m_visible = false;
	float m_radius = 0.46f; // compared to the screen height
};