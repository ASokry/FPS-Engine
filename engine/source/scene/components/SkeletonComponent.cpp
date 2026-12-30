#include "scene/components/SkeletonComponent.h"
#include "scene/GameObject.h"

namespace eng
{
	void SkeletonComponent::Update(float deltaTime)
	{
		for (auto& skin : m_skins)
		{
			if (skin.parents.empty())
			{
				FindParents(skin);
			}

			for (size_t i = 0; i < skin.joints.size(); ++i)
			{
				// Reuse the parent's result instead of walking up the whole hierarchy again
				int parent = skin.parents[i];
				skin.worldTransforms[i] = parent >= 0
					? skin.worldTransforms[parent] * skin.joints[i]->GetLocalTransform()
					: skin.joints[i]->GetWorldTransform();
				skin.jointMatrices[i] = skin.worldTransforms[i] * skin.inverseBindMatrices[i];
			}
		}
	}

	size_t SkeletonComponent::AddSkin(const std::vector<GameObject*>& joints, const std::vector<glm::mat4>& inverseBindMatrices)
	{
		for (size_t i = 0; i < m_skins.size(); ++i)
		{
			if (m_skins[i].joints == joints && m_skins[i].inverseBindMatrices == inverseBindMatrices)
			{
				return i;
			}
		}

		Skin skin;
		skin.joints = joints;
		skin.inverseBindMatrices = inverseBindMatrices;
		skin.worldTransforms.resize(joints.size(), glm::mat4(1.0f));
		skin.jointMatrices.resize(joints.size(), glm::mat4(1.0f));
		m_skins.push_back(skin);
		return m_skins.size() - 1;
	}

	const std::vector<glm::mat4>& SkeletonComponent::GetJointMatrices(size_t skinIndex) const
	{
		return m_skins[skinIndex].jointMatrices;
	}

	// Done on the first Update(), because the joints aren't always attached to each other before that
	void SkeletonComponent::FindParents(Skin& skin)
	{
		skin.parents.assign(skin.joints.size(), -1);
		for (size_t i = 0; i < skin.joints.size(); ++i)
		{
			// Only earlier joints count, since those are already up to date
			for (size_t j = 0; j < i; ++j)
			{
				if (skin.joints[j] == skin.joints[i]->GetParent())
				{
					skin.parents[i] = static_cast<int>(j);
					break;
				}
			}
		}
	}
}