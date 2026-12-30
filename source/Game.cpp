#include "Game.h"
#include "BulletTracer.h"
#include "Grenade.h"
#include "Gun.h"
#include "ImpactMarker.h"
#include "JumpPlatform.h"
#include "Player.h"
#include "ScopeOverlay.h"
#include <GLFW/glfw3.h>
#include <iostream>

void Game::RegisterTypes()
{
    Player::Register();
    Gun::Register();
    ImpactMarker::Register();
    Grenade::Register();
    JumpPlatform::Register();
    BulletTracer::Register();
    ScopeOverlay::Register();
}

bool Game::Init()
{
    auto scene = eng::Scene::Load("scenes/shooting_range.sc");
    if (!scene)
    {
        std::cerr << "Failed to load scenes/scene.sc" << std::endl;
        return false;
    }
    m_scene = scene;
    auto& engine = eng::Engine::GetInstance();
    engine.SetScene(m_scene);

    m_3DRoot = m_scene->FindObjectByName("3DRoot");
    if (m_3DRoot)
    {
        m_3DRoot->SetActive(false);
    }

    auto canvasComponent = engine.GetUIInputSystem().GetCanvas();
    if (!canvasComponent)
    {
        return false;
    }
    canvasComponent->SetActive(true);
    engine.SetCursorEnabled(true);
    engine.SetPaused(true);
    engine.GetUIInputSystem().SetActive(true);

    if (auto button = canvasComponent->GetOwner()->FindChildByName("PlayButton"))
    {
        if (auto component = button->GetComponent<eng::ButtonComponent>())
        {
            component->onClick = [this]()
                {
                    auto& engine = eng::Engine::GetInstance();
                    engine.GetUIInputSystem().GetCanvas()->SetActive(false);
                    engine.SetCursorEnabled(false);
                    engine.SetPaused(false);

                    if (m_3DRoot)
                    {
                        m_3DRoot->SetActive(true);
                    }
                };
        }
    }

    if (auto button = canvasComponent->GetOwner()->FindChildByName("QuitButton"))
    {
        if (auto component = button->GetComponent<eng::ButtonComponent>())
        {
            component->onClick = [this]()
                {
                    SetNeedsToBeClosed(true);
                };
        }
    }

    eng::Engine::GetInstance().GetGraphicsAPI().SetClearColor(
        117.0f / 256.0f, 187.0f / 256.0f, 253.0f / 256.0f, 1.0f
    );
	return true;
}

void Game::Update(float deltaTime)
{
	m_scene->Update(deltaTime);

    auto& engine = eng::Engine::GetInstance();
    if (engine.GetInputManager().IsKeyPressed(GLFW_KEY_ESCAPE))
    {
        if (m_3DRoot && m_3DRoot->IsActive())
        {
            engine.GetUIInputSystem().GetCanvas()->SetActive(true);
            engine.SetCursorEnabled(true);
            engine.SetPaused(true);
            m_3DRoot->SetActive(false);
        }
    }
}

void Game::Destroy()
{

}