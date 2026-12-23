#pragma once

#include <string>
#include <filesystem>

class ShaderSource
{
public:
	static bool Load(
		const std::filesystem::path& filePath,
		std::string& sourceOutput
	);
};