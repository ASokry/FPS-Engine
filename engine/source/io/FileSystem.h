#pragma once
#include <filesystem>
#include <vector>

namespace eng
{
	class FileSystem
	{
	public:
		std::vector<char> LoadFile(const std::filesystem::path& path);
		std::vector<char> LoadAssetFile(const std::string& relativePath);
		std::string LoadAssetFileText(const std::string& relativePath);

		std::filesystem::path GetExecutableFolder() const;
		std::filesystem::path GetAssetsFolder() const;
	};
}