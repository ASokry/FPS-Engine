#pragma once
#include "audio/AudioManager.h"
#include "font/FontManager.h"
#include "graphics/GraphicsAPI.h"
#include "graphics/Texture.h"
#include "input/InputManager.h"
#include "io/FileSystem.h"
#include "physics/PhysicsManager.h"
#include "render/RenderQueue.h"
#include "scene/Scene.h"
#include "scene/components/ui/UIInputSystem.h"
#include <chrono>
#include <memory>

struct GLFWwindow;
namespace eng
{
	class Application;
	class Engine
	{
	public:
		static Engine& GetInstance(); // singleton engine class for global access

	private:
		Engine() = default;
		Engine(const Engine&) = delete; // constructor
		Engine(Engine&&) = delete; // move constructor
		Engine& operator=(const Engine&) = delete; // assignment opertor
		Engine& operator=(Engine&&) = delete; // move operator

	public:
		bool Init(int width, int height);
		void Run();
		void Destroy();

		void SetApplication(Application* app);
		Application* GetApplication();

		void SetScene(const std::shared_ptr<Scene>& scene);
		const std::shared_ptr<Scene>& GetScene();

		void SetPaused(bool paused);
		void SetCursorEnabled(bool enabled);

		InputManager& GetInputManager();
		GraphicsAPI& GetGraphicsAPI();
		RenderQueue& GetRenderQueue();
		FileSystem& GetFileSystem();
		TextureManager& GetTextureManager();
		PhysicsManager& GetPhysicsManager();
		AudioManager& GetAudioManager();
		FontManager& GetFontManager();
		UIInputSystem& GetUIInputSystem();

	private:
		std::unique_ptr<Application> m_application;
		std::chrono::steady_clock::time_point m_lastTimePoint;
		GLFWwindow* m_window = nullptr;
		InputManager m_inputManager;
		GraphicsAPI m_graphicsAPI;
		RenderQueue m_renderQueue;
		FileSystem m_fileSystem;
		TextureManager m_textureManager;
		PhysicsManager m_physicsManager;
		AudioManager m_audioManager;
		FontManager m_fontManager;
		UIInputSystem m_uiInputSystem;
		std::shared_ptr<Scene> m_currentScene;
		bool m_isPaused = false;
	};
}