#pragma once
#include "scene/Component.h"
#include <memory>

namespace eng
{
	class Material;
	class Mesh;
	class SkeletonComponent;

	class MeshComponent : public Component
	{
		COMPONENT(MeshComponent)
	public:
		MeshComponent() = default;
		MeshComponent(const std::shared_ptr<Material>& material, const std::shared_ptr<Mesh>& mesh);

		void LoadProperties(const nlohmann::json& json) override;
		void Update(float deltaTime) override;

		void SetMaterial(const std::shared_ptr<Material>& material);
		void SetMesh(const std::shared_ptr<Mesh>& mesh);

		void SetSkeleton(SkeletonComponent* skeleton, size_t skinIndex);

	private:
		std::shared_ptr<Material> m_material;
		std::shared_ptr<Mesh> m_mesh;
		SkeletonComponent* m_skeleton = nullptr;
		size_t m_skinIndex = 0;
	};
}