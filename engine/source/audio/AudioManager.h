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
		ma_engine* GetEngine();

		void SetListenerPosition(const glm::vec3& pos);

		void SetPaused(bool paused);

	private:
		std::unique_ptr<ma_engine> m_engine;
	};
}