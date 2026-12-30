#include "scene/Scene.h"
#include "Engine.h"
#include "scene/components/AnimationComponent.h"
#include "scene/components/AudioComponent.h"
#include "scene/components/AudioListenerComponent.h"
#include "scene/components/CameraComponent.h"
#include "scene/components/HealthComponent.h"
#include "scene/components/InteractionComponent.h"
#include "scene/components/LightComponent.h"
#include "scene/components/MeshComponent.h"
#include "scene/components/PhysicsComponent.h"
#include "scene/components/PlayerControllerComponent.h"
#include "scene/components/SkeletonComponent.h"
#include "scene/components/SpriteComponent.h"
#include "scene/components/ui/ButtonComponent.h"
#include "scene/components/ui/CanvasComponent.h"
#include "scene/components/ui/RectTransformComponent.h"
#include "scene/components/ui/TextComponent.h"
#include "scene/components/ui/UIElementComponent.h"
#include <iostream>

namespace eng
{
	void Scene::RegisterTypes()
	{
		AnimationComponent::Register();
		CameraComponent::Register();
		LightComponent::Register();
		MeshComponent::Register();
		PhysicsComponent::Register();
		PlayerControllerComponent::Register();
		AudioComponent::Register();
		AudioListenerComponent::Register();
		SpriteComponent::Register();
		UIElementComponent::Register();
		CanvasComponent::Register();
		TextComponent::Register();
		ButtonComponent::Register();
		RectTransformComponent::Register();
		InteractionComponent::Register();
		HealthComponent::Register();
		SkeletonComponent::Register();
	}

	void Scene::Update(float deltaTime)
	{
		m_objects.erase(
			std::remove_if(m_objects.begin(), m_objects.end(), 
				[](const std::unique_ptr<GameObject>& obj) { return !obj->IsAlive(); }),
			m_objects.end()
		);

		for (auto& obj : m_objectsToAdd)
		{
			SetParent(obj.first, obj.second);
		}
		m_objectsToAdd.clear();

		m_isUpdating = true;
		for (auto it = m_objects.begin(); it != m_objects.end();)
		{
			if ((*it)->IsAlive())
			{
				(*it)->Update(deltaTime);
				++it;
			}
			else
			{
				it = m_objects.erase(it);
			}
		}
		m_isUpdating = false;
	}

	void Scene::Clear()
	{
		m_objects.clear();
	}

	GameObject* Scene::CreateObject(const std::string& name, GameObject* parent)
	{
		auto obj = new GameObject();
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

	GameObject* Scene::CreateObject(const std::string& type, const std::string& name, GameObject* parent)
	{
		auto obj = GameObjectFactory::GetInstance().CreateGameObject(type);
		if (obj)
		{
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
		}
		return obj;
	}

	bool Scene::SetParent(GameObject* obj, GameObject* parent)
	{
		bool result = false;
		auto currentParent = obj->GetParent();
		
		if (parent == nullptr) // move to root
		{
			if (currentParent != nullptr) // currently has parent
			{
				auto it = std::find_if(
					currentParent->m_children.begin(),
					currentParent->m_children.end(),
					[obj](const std::unique_ptr<GameObject>& el) {
						return el.get() == obj;
					}
				);

				if (it != currentParent->m_children.end())
				{
					m_objects.push_back(std::move(*it));
					obj->m_parent = nullptr;
					currentParent->m_children.erase(it);
					result = true;
				}
			}
			else // has no parent
			{
				auto it = std::find_if(
					m_objects.begin(),
					m_objects.end(),
					[obj](const std::unique_ptr<GameObject>& el) {
						return el.get() == obj;
					}
				);

				if (it == m_objects.end()) // if it's not in root list, add it
				{
					std::unique_ptr<GameObject> objHolder(obj);
					m_objects.push_back(std::move(objHolder));
					result = true;
				}
			}
		}
		else // set new parent
		{
			if (currentParent != nullptr) // currently has parent
			{
				auto it = std::find_if(
					currentParent->m_children.begin(),
					currentParent->m_children.end(),
					[obj](const std::unique_ptr<GameObject>& el) {
						return el.get() == obj;
					}
				);

				if (it != currentParent->m_children.end()) 
				{
					bool found = false;
					auto currentElement = parent;
					while (currentElement)
					{
						if (currentElement == obj)
						{
							found = true;
							break;
						}
						currentElement = currentElement->GetParent();
					}

					if (!found)
					{
						parent->m_children.push_back(std::move(*it));
						obj->m_parent = parent;
						currentParent->m_children.erase(it);
						result = true;
					}
				}
			}
			else // has no parent
			{
				auto it = std::find_if(
					m_objects.begin(),
					m_objects.end(),
					[obj](const std::unique_ptr<GameObject>& el) {
						return el.get() == obj;
					}
				);

				if (it == m_objects.end()) // object was just created
				{
					std::unique_ptr<GameObject> objHolder(obj);
					parent->m_children.push_back(std::move(objHolder));
					obj->m_parent = parent;
					result = true;
				}
				else // object exsists in scene
				{
					bool found = false;
					auto currentElement = parent;
					while (currentElement)
					{
						if (currentElement == obj)
						{
							found = true;
							break;
						}
						currentElement = currentElement->GetParent();
					}

					if (!found)
					{
						parent->m_children.push_back(std::move(*it));
						obj->m_parent = parent;
						m_objects.erase(it);
						result = true;
					}
				}
			}
		}

		return result;
	}

	GameObject* Scene::SpawnPrefab(const std::string& path, const glm::vec3& position,
		const glm::quat& rotation, GameObject* parent)
	{
		auto it = m_prefabs.find(path);
		if (it == m_prefabs.end()) // first time: read the file
		{
			const std::string contents = Engine::GetInstance().GetFileSystem().LoadAssetFileText(path);
			auto json = nlohmann::json::parse(contents, nullptr, false);
			if (!json.is_object())
			{
				std::cerr << "Failed to load prefab: " << path << std::endl;
				return nullptr;
			}
			it = m_prefabs.emplace(path, json).first;
		}

		auto data = it->second;
		data["position"] = { { "x", position.x },{ "y", position.y },{ "z", position.z } };
		data["rotation"] = { { "x", rotation.x },{ "y", rotation.y },{ "z", rotation.z },{ "w", rotation.w } };
		return LoadObject(data, parent);
	}

	GameObject* Scene::FindObjectByName(const std::string& name)
	{
		for (auto& obj : m_objects)
		{
			if (auto child = obj->FindChildByName(name))
			{
				return child;
			}
		}
		return nullptr;
	}

	std::vector<LightData> Scene::CollectLights()
	{
		std::vector<LightData> lights;
		for (auto& obj : m_objects)
		{
			CollectLightsRecursive(obj.get(), lights);
		}
		return lights;
	}

	void Scene::SetMainCamera(GameObject* camera)
	{
		// usually renders from one camera at a time
		m_mainCamera = camera;
	}

	GameObject* Scene::GetMainCamera()
	{
		return m_mainCamera;
	}

	std::shared_ptr<Scene> Scene::Load(const std::string& path)
	{
		const std::string contents = Engine::GetInstance().GetFileSystem().LoadAssetFileText(path);
		if (contents.empty())
		{
			return nullptr;
		}

		auto json = nlohmann::json::parse(contents, nullptr, false);
		if (json.is_discarded() || json.empty())
		{
			return nullptr;
		}

		auto result = std::make_shared<Scene>();

		const std::string sceneName = json.value("name", "noname");

		if (json.contains("objects") && json["objects"].is_array())
		{
			const auto& objects = json["objects"];

			for (const auto& obj : objects)
			{
				result->LoadObject(obj, nullptr);
			}
		}

		if (json.contains("camera"))
		{
			std::string cameraObjName = json.value("camera", "");
			for (const auto& child : result->m_objects)
			{
				if (auto object = child->FindChildByName(cameraObjName))
				{
					result->SetMainCamera(object);
					break;
				}
			}
		}

		std::string activeCanvasName = json.value("activeCanvas", "");
		for (auto& child : result->m_objects)
		{
			if (auto canvasObject = child->FindChildByName(activeCanvasName))
			{
				if (auto component = canvasObject->GetComponent<CanvasComponent>())
				{
					Engine::GetInstance().GetUIInputSystem().SetCanvas(component);
					break;
				}
			}
		}

		return result;
	}

	GameObject* Scene::LoadObject(const nlohmann::json& jsonObject, GameObject* parent)
	{
		const std::string name = jsonObject.value("name", "Object");

		GameObject* gameObject = nullptr;

		if (jsonObject.contains("type"))
		{
			const std::string type = jsonObject.value("type", "");
			if (type == "gltf")
			{
				std::string path = jsonObject.value("path", "");
				gameObject = GameObject::LoadGLTF(path, this);
				if (gameObject)
				{
					if (m_isUpdating)
					{
						// still waiting to be added, so change where it will go
						for (auto& pending : m_objectsToAdd)
						{
							if (pending.first == gameObject)
							{
								pending.second = parent;
							}
						}
					}
					else
					{
						gameObject->SetParent(parent);
					}
					gameObject->SetName(name);

					auto animation = gameObject->GetComponent<AnimationComponent>();
					if (animation && jsonObject.contains("animation"))
					{
						animation->PlayOnStart(jsonObject.value("animation", ""));
					}
				}
			}
			else
			{
				gameObject = CreateObject(type, name, parent);
			}
		}
		else
		{
			gameObject = CreateObject(name, parent);
		}

		if (!gameObject)
		{
			return nullptr;
		}

		// Read transform
		if (jsonObject.contains("position"))
		{
			auto posObj = jsonObject["position"];
			glm::vec3 pos;
			pos.x = posObj.value("x", 0.0f);
			pos.y = posObj.value("y", 0.0f);
			pos.z = posObj.value("z", 0.0f);
			gameObject->SetPosition(pos);
		}

		if (jsonObject.contains("rotation"))
		{
			auto rotObj = jsonObject["rotation"];
			glm::quat rot;
			rot.x = rotObj.value("x", 0.0f);
			rot.y = rotObj.value("y", 0.0f);
			rot.z = rotObj.value("z", 0.0f);
			rot.w = rotObj.value("w", 1.0f);
			gameObject->SetRotation(rot);
		}

		if (jsonObject.contains("scale"))
		{
			auto scaleObj = jsonObject["scale"];
			glm::vec3 scale;
			scale.x = scaleObj.value("x", 1.0f);
			scale.y = scaleObj.value("y", 1.0f);
			scale.z = scaleObj.value("z", 1.0f);
			gameObject->SetScale(scale);
		}

		gameObject->LoadProperties(jsonObject);

		if (jsonObject.contains("components") && jsonObject["components"].is_array())
		{
			const auto& components = jsonObject["components"];
			for (const auto& comp : components)
			{
				const std::string type = comp.value("type", "");
				Component* component = ComponentFactory::GetInstance().CreateComponent(type);
				if (component)
				{
					component->LoadProperties(comp);
					gameObject->AddComponent(component);
				}
			}
		}

		if (jsonObject.contains("children") && jsonObject["children"].is_array())
		{
			const auto& children = jsonObject["children"];
			for (const auto& child : children)
			{
				LoadObject(child, gameObject);
			}
		}

		gameObject->Init();
		return gameObject;
	}

	void Scene::CollectLightsRecursive(GameObject* obj, std::vector<LightData>& out)
	{
		if (auto light = obj->GetComponent<LightComponent>())
		{
			LightData data;
			data.color = light->GetColor();
			data.position = obj->GetWorldPosition();
			out.push_back(data);
		}

		for (auto& child : obj->m_children)
		{
			CollectLightsRecursive(child.get(), out);
		}
	}
}