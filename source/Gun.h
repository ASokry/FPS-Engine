#pragma once
#include <eng.h>

class Gun : public eng::GameObject
{
	GAMEOBJECT(Gun)
public:
	void Init() override;
	void LoadProperties(const nlohmann::json& json) override;
	void Update(float deltaTime) override;

	void SetHeld(bool held);
	void Shoot(const glm::vec3& eye, const glm::vec3& direction);
	const std::string& GetPrefabPath() const;
	const glm::vec3& GetAimPosition() const;
	float GetAimFov() const;

private:
	void FindModelParts();
	void HitTarget(const eng::RaycastHit& hit, const glm::vec3& direction);

private:
	std::string m_prefabPath;
	float m_damage = 25.0f;
	float m_range = 100.0f;
	float m_force = 50.0f;
	bool m_partsFound = false;
	glm::vec3 m_aimPosition = glm::vec3(0.0f, -0.25f, -1.0f);
	float m_aimFov = 45.0f;

	eng::AnimationComponent* m_animationComponent = nullptr;
	eng::AudioComponent* m_audioComponent = nullptr;
	std::shared_ptr<eng::Mesh> m_bulletMesh;
	std::shared_ptr<eng::Material> m_bulletMaterial;
};