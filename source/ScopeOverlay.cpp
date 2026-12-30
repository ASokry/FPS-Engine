#include "ScopeOverlay.h"
#include <algorithm>
#include <cmath>

void ScopeOverlay::Render(eng::CanvasComponent* canvas)
{
    if (!m_visible || !canvas)
    {
        return;
    }

    const auto& viewport = eng::Engine::GetInstance().GetGraphicsAPI().GetViewport();
    const float width = static_cast<float>(viewport.width);
    const float height = static_cast<float>(viewport.height);
    const glm::vec2 center(width * 0.5f, height * 0.5f);
    const float radius = height * m_radius;
    const glm::vec4 black(0.0f, 0.0f, 0.0f, 1.0f);

    // Above and below the circle
    canvas->DrawRect(glm::vec2(0.0f), glm::vec2(width, center.y - radius), black);
    canvas->DrawRect(glm::vec2(0.0f, center.y + radius), glm::vec2(width, height), black);

    // Left and right of the circle, one row of pixels at a time
    for (float y = center.y - radius; y < center.y + radius; y += 1.0f)
    {
        float top = std::min(y + 1.0f, center.y + radius);
        float fromCenter = (y + top) * 0.5f - center.y;
        float halfWidth = std::sqrt(std::max(radius * radius - fromCenter * fromCenter, 0.0f));
        canvas->DrawRect(glm::vec2(0.0f, y), glm::vec2(center.x - halfWidth, top), black);
        canvas->DrawRect(glm::vec2(center.x + halfWidth, y), glm::vec2(width, top), black);
    }

    // Crosshair
    const float thickness = std::max(std::round(height / 720.0f), 1.0f) * 0.5f;
    canvas->DrawRect(glm::vec2(center.x - radius, center.y - thickness), glm::vec2(center.x + radius, center.y + thickness), black);
    canvas->DrawRect(glm::vec2(center.x - thickness, center.y - radius), glm::vec2(center.x + thickness, center.y + radius), black);
}

void ScopeOverlay::SetVisible(bool visible)
{
    m_visible = visible;
}