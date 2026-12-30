#pragma once
#include "scene/Component.h"
#include <glm/gtc/quaternion.hpp>
#include <glm/vec3.hpp>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace eng
{
	struct KeyFrameVec3
	{
		float time = 0.0f;
		glm::vec3 value = glm::vec3(0.0f);
	};

	struct KeyFrameQuat
	{
		float time = 0.0f;
		glm::quat value = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
	};

	struct TransformTrack
	{
		std::string targetName;
		std::vector<KeyFrameVec3> positions;
		std::vector<KeyFrameQuat> rotations;
		std::vector<KeyFrameVec3> scales;
	};

	struct AnimationClip
	{
		std::string name;
		float duration = 0.0f;
		bool looping = true;
		std::vector<TransformTrack> tracks;
	};

	struct ObjectBinding
	{
		GameObject* object = nullptr;
		std::vector<size_t> trackIndices;
	};

	struct RestPose
	{
		glm::vec3 position = glm::vec3(0.0f);
		glm::quat rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
		glm::vec3 scale = glm::vec3(1.0f);
	};

	class AnimationComponent : public Component
	{
		COMPONENT(AnimationComponent)

	public:
		void Update(float deltaTime) override;

		void RegisterClip(const std::string& name, const std::shared_ptr<AnimationClip>& clip);
		void PlayOnStart(const std::string& name);
		void Play(const std::string& name, bool loop = true);

		void SetClip(AnimationClip* clip);
		void SetSpeed(float speed);

		bool IsPlaying() const;
		float GetDuration(const std::string& name) const;

	private:
		void BuildBindings();
		glm::vec3 Interpolate(const std::vector<KeyFrameVec3>& keys, float time);
		glm::quat Interpolate(const std::vector<KeyFrameQuat>& keys, float time);
		void ResetPose();

	private:
		AnimationClip* m_clip = nullptr;
		float m_time = 0.0f;
		float m_speed = 1.0f;
		bool m_looping = true;
		bool m_isPlaying = false;

		std::unordered_map<std::string, std::shared_ptr<AnimationClip>> m_clips;
		std::unordered_map<GameObject*, std::unique_ptr<ObjectBinding>> m_bindings;
		std::unordered_map<GameObject*, RestPose> m_restPoses; // how parts were before any animation
		std::string m_startClip;
	};
}