#pragma once
#include "Common.h"
#include "scene/GameObject.h"
#include <memory>
#include <string>
#include <vector>

namespace eng
{
	class Scene
	{
	public:
		static void RegisterTypes();

		void Update(float deltaTime);
		void Clear();

		GameObject* CreateObject(const std::string& name, GameObject* parent = nullptr);
		GameObject* CreateObject(const std::string& type, const std::string& name, GameObject* parent = nullptr);

		template<typename T, typename = typename std::enable_if_t<std::is_base_of_v<GameObject, T>>>
		T* CreateObject(const std::string& name, GameObject* parent = nullptr)
		{
			auto obj = new T();
			obj->SetName(name);
			obj->m_scene = this;
			if (m_isUpdating)
			{
				m_objectsToAdd.push_back({ obj, parent });
			}
			else
			{
				SetParent(obj, parent);
			}
			return obj;
		}

		GameObject* SpawnPrefab(const std::string& path, const glm::vec3& position,
			const glm::quat& rotation, GameObject* parent = nullptr);

		template<typename T>
		T* SpawnPrefab(const std::string& path, const glm::vec3& position,
			const glm::quat& rotation, GameObject* parent = nullptr)
		{
			return dynamic_cast<T*>(SpawnPrefab(path, position, rotation, parent));
		}

		GameObject* FindObjectByName(const std::string& name);
		std::vector<LightData> CollectLights();

		bool SetParent(GameObject* obj, GameObject* parent);

		void SetMainCamera(GameObject* camera);
		GameObject* GetMainCamera();

		static std::shared_ptr<Scene> Load(const std::string& path);

	private:
		GameObject* LoadObject(const nlohmann::json& jsonObject, GameObject* parent);
		void CollectLightsRecursive(GameObject* obj, std::vector<LightData>& out);

	private:
		std::vector<std::unique_ptr<GameObject>> m_objects;
		std::vector<std::pair<GameObject*, GameObject*>> m_objectsToAdd;

		std::unordered_map<std::string, nlohmann::json> m_prefabs;

		GameObject* m_mainCamera = nullptr;
		bool m_isUpdating = false;
	};
}