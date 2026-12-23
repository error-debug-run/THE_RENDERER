#include "../../../include/renderer/ShaderDeps/ShaderSource.hpp"

#include <fstream>

bool ShaderSource::Load(const std::filesystem::path& filePath, std::string& sourceOutput)
{
	std::ifstream in(filePath, std::ios::binary);
	if (!in.is_open())
	{

		return false;
	}

	std::string file_contents{ std::istreambuf_iterator<char>{in},
							 std::istreambuf_iterator<char>{} };
	if (in.bad() || file_contents.empty())
		return false;
	//std::cout << "File size: " << file_contents.size() << " bytes.\n";
	sourceOutput = file_contents;
	return true;
};