#include "font/Font.h"

namespace eng
{
	int Font::GetSize() const
	{
		return m_size;
	}

	const GlyphDescription& Font::GetGlyphDescription(char asciiCode) const
	{
		const auto index = static_cast<unsigned char>(asciiCode);
		if (index >= 128)
		{
			return m_descriptions['?'];
		}
		return m_descriptions[index];
	}

	const std::shared_ptr<Texture>& Font::GetTexture() const
	{
		return m_texture;
	}
}