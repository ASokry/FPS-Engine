#pragma once
#include "scene/Component.h"
#include <glm/mat4x4.hpp>
#include <vector>

namespace eng
{
	class SkeletonComponent : public Component
	{
		COMPONENT(SkeletonComponent)
	public:
		void Update(float deltaTime) override;

		// Returns which skin to use. Skins that are the same are only stored once
		size_t AddSkin(const std::vector<GameObject*>& joints, const std::vector<glm::mat4>& inverseBindMatrices);
		const std::vector<glm::mat4>& GetJointMatrices(size_t skinIndex) const;

		static constexpr size_t MaxJoints = 100; // same as uJoints in the default shader

	private:
		struct Skin
		{
			std::vector<GameObject*> joints;
			std::vector<int> parents;                   // index of each joint's parent, or -1
			std::vector<glm::mat4> inverseBindMatrices; // undoes the pose the mesh was made in
			std::vector<glm::mat4> worldTransforms;
			std::vector<glm::mat4> jointMatrices;       // what the shader uses
		};

		void FindParents(Skin& skin);

	private:
		std::vector<Skin> m_skins;
	};
}