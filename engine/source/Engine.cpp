#include "Engine.h"
#include "Application.h"
#include "scene/GameObject.h"
#include "scene/Component.h"
#include "scene/components/CameraComponent.h"
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>

namespace eng
{
	void keyCallback(GLFWwindow* window, int key, int, int action, int)
	{
		auto& inputManager = eng::Engine::GetInstance().GetInputManager();
		if (action == GLFW_PRESS)
		{
			inputManager.SetKeyPressed(key, true);
		}
		else if (action == GLFW_RELEASE)
		{
			inputManager.SetKeyPressed(key, false);
		}
	}

	void mouseButtonCallback(GLFWwindow* window, int button, int action, int)
	{
		auto& inputManager = eng::Engine::GetInstance().GetInputManager();
		if (action == GLFW_PRESS)
		{
			inputManager.SetMouseButtonPressed(button, true);
			inputManager.SetMouseButtonWasPressed(button, true);
		}
		else if (action == GLFW_RELEASE)
		{
			inputManager.SetMouseButtonPressed(button, false);
			inputManager.SetMouseButtonWasReleased(button, true);
		}
	}

	void cursorPositionCallback(GLFWwindow* window, double xpos, double ypos)
	{
		auto& inputManager = eng::Engine::GetInstance().GetInputManager();

		glm::vec2 currentPos(static_cast<float>(xpos), static_cast<float>(ypos));
		inputManager.SetMousePositionCurrent(currentPos);

		inputManager.SetMousePositionChanged(true);
	}

	void windowSizeCallback(GLFWwindow* window, int width, int height)
	{
		eng::Engine::GetInstance().GetGraphicsAPI().SetViewport(0, 0, width, height);
	}

	Engine& Engine::GetInstance()
	{
		static Engine instance;
		return instance;
	}

	bool Engine::Init(int width, int height)
	{
		if (!m_application)
		{
			return false;
		}

		Scene::RegisterTypes();
		m_application->RegisterTypes();

		if (!glfwInit())
		{
			return false;
		}

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

		m_window = glfwCreateWindow(width, height, "FPS Engine Project", nullptr, nullptr);

		if (m_window == nullptr)
		{
			std::cout << "Error creating window" << std::endl;
			glfwTerminate();
			return false;
		}

		glfwSetKeyCallback(m_window, keyCallback);
		glfwSetMouseButtonCallback(m_window, mouseButtonCallback);
		glfwSetCursorPosCallback(m_window, cursorPositionCallback);
		glfwSetWindowSizeCallback(m_window, windowSizeCallback);

		glfwMakeContextCurrent(m_window);

		if (glewInit() != GLEW_OK)
		{
			glfwTerminate();
			return false;
		}

		m_graphicsAPI.Init();
		m_graphicsAPI.SetViewport(0, 0, width, height);
		m_physicsManager.Init();
		m_audioManager.Init();
		m_renderQueue.Init();
		m_fontManager.Init();

		// Run init() and return result, success vs failure
		return m_application->Init();
	}

	void Engine::Run()
	{
		if (!m_application)
		{
			return;
		}

		m_lastTimePoint = std::chrono::steady_clock::now();
		while (!glfwWindowShouldClose(m_window) && !m_application->NeedsToBeClosed())
		{
			glfwPollEvents(); // process inputs and events

			int width = 0;
			int height = 0;
			glfwGetWindowSize(m_window, &width, &height);

			if (width == 0 || height == 0)
			{
				glfwWaitEvents(); // sleep until something happens, e.g. window restored
				m_lastTimePoint = std::chrono::steady_clock::now();
				continue;
			}

			// Update app logic
			auto now = std::chrono::steady_clock::now();
			float deltaTime = std::chrono::duration<float>(now - m_lastTimePoint).count();
			m_lastTimePoint = now;

			if (!m_isPaused)
			{
				m_physicsManager.Update(deltaTime);
			}

			if (m_uiInputSystem.IsActive())
			{
				m_uiInputSystem.Update(deltaTime);
			}

			m_application->Update(deltaTime);

			m_graphicsAPI.ClearBuffers();

			CameraData cameraData;
			std::vector<LightData> lights;

			float aspect = static_cast<float>(width) / static_cast<float>(height); // calculate aspect

			if (m_currentScene)
			{
				if (auto cameraObject = m_currentScene->GetMainCamera())
				{
					// logic for matrices
					auto cameraComponent = cameraObject->GetComponent<CameraComponent>();
					if (cameraComponent)
					{
						cameraData.viewMatrix = cameraComponent->GetViewMatrix();
						cameraData.projectionMatrix = cameraComponent->GetProjectionMatrix(aspect);
						cameraData.orthoMatrix = glm::ortho(
							0.0f, static_cast<float>(width),
							0.0f, static_cast<float>(height)
						);
						cameraData.position = cameraObject->GetWorldPosition();
					}
				}

				lights = m_currentScene->CollectLights();
			}

			// Process render queue
			m_renderQueue.Draw(m_graphicsAPI, cameraData, lights);

			// swap frames
			glfwSwapBuffers(m_window);

			m_inputManager.ClearStates();
		}

		//m_application.reset(nullptr);
	}

	void Engine::Destroy()
	{
		if (!m_application)
		{
			return;
		}

		// Game code first, while everything still exists
		m_application->Destroy();
		m_application.reset();

		// Scene next, while physics, audio and OpenGL are alive
		m_uiInputSystem.SetCanvas(nullptr);
		m_currentScene.reset();

		// Then remaining GPU resources
		m_renderQueue.Shutdown();
		m_fontManager.Shutdown();
		m_textureManager.Shutdown();
		m_graphicsAPI.Shutdown();

		// Finally, the window and OpenGL context last
		glfwTerminate();
		m_window = nullptr;
	}

	void Engine::SetCursorEnabled(bool enabled)
	{
		glfwSetInputMode(m_window, GLFW_CURSOR, enabled ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED);
	}

	void Engine::SetApplication(Application* app)
	{
		m_application.reset(app);
	}

	Application* Engine::GetApplication()
	{
		return m_application.get();
	}

	InputManager& Engine::GetInputManager()
	{
		return m_inputManager;
	}

	GraphicsAPI& Engine::GetGraphicsAPI()
	{
		return m_graphicsAPI;
	}

	RenderQueue& Engine::GetRenderQueue()
	{
		return m_renderQueue;
	}

	FileSystem& Engine::GetFileSystem()
	{
		return m_fileSystem;
	}

	TextureManager& Engine::GetTextureManager()
	{
		return m_textureManager;
	}

	PhysicsManager& Engine::GetPhysicsManager()
	{
		return m_physicsManager;
	}

	AudioManager& Engine::GetAudioManager()
	{
		return m_audioManager;
	}

	FontManager& Engine::GetFontManager()
	{
		return m_fontManager;
	}

	UIInputSystem& Engine::GetUIInputSystem()
	{
		return m_uiInputSystem;
	}

	void Engine::SetScene(const std::shared_ptr<Scene>& scene)
	{
		m_currentScene = scene;
	}

	const std::shared_ptr<Scene>& Engine::GetScene()
	{
		return m_currentScene;
	}

	void Engine::SetPaused(bool paused)
	{
		m_isPaused = paused;
		m_audioManager.SetPaused(paused);
	}
}