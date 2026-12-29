#pragma once
#include "Common.h"
#include <memory>

struct ma_engine;

namespace eng
{
	class AudioManager
	{
	public:
		AudioManager();
		~AudioManager();

		bool Init();

		void SetListenerPosition(const glm::vec3& pos);
		void SetPaused(bool paused);

		ma_engine* GetEngine();

	private:
		std::unique_ptr<ma_engine> m_engine;
	};
}