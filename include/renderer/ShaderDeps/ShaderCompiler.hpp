#pragma once

#include <string>
#include <vector>
#include <cstdint>


enum class ShaderStage
{
	Vertex,
	Fragment
};

class ShaderCompiler
{
public:
	bool CompileShader(
		const std::string& source,
		ShaderStage stage,
		std::vector<uint32_t>& spirvOutput
	);

};