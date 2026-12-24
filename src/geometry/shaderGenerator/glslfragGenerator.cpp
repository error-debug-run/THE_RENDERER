#include "../../../include/geometry/shaderGenerator/glslfragGenerator.hpp"
#include "../../../include/log/Logger.hpp"

#include <filesystem>
#include <iostream>
#include <fstream>
#include <cerrno>
#include <cstring>

namespace fs = std::filesystem;

bool glslfragGenerator::generate3DFragShader(std::string name)
{
	fs::path dir = R"(D:\SHADERS\fragmentShaders)";

	if (fs::exists(dir))
	{
		std::cout << "Directory already exists. Skipping creation.\n";
	}
	else
	{
		if (!fs::create_directory(dir))
		{
			std::cerr << "Failed to create directory.\n";
			return false;
		}
	}


	std::ofstream fragFile(dir / (name + ".frag"));

	if (!fragFile.is_open())
	{
		std::cerr << "Failed to open file: " << std::strerror(errno) << '\n';
		std::cerr << "Failed to create fragment shader file.\n";
		return false;
	}

	fragFile << "#version 450\n"

		// Per-vertex data from the sphere mesh
		<< "layout(location = 0) in vec3 vWorldPos;\n"
		<< "layout(location = 1) in vec3 vNormal;\n"
		<< "layout(location = 2) in vec4 vColor;\n"
		<< "\n"
		// Per-frame data (set 0)
		//<< "layout(set = 0, binding = 0) uniform Camera {\n"
		//<< "	mat4 view;\n"
		//<< "	mat4 proj;\n"
		//<< "} cam;\n"
		//<< "\n"
		// Per-object data (push constant), built by your transform function"
		<< "layout(push_constant) uniform Push {\n"
		<< "	mat4 model;\n"
		<< "} pc;\n"
		<< "\n"
		// To the fragment shader"
		<< "layout(location = 0) out vec4 outColor;\n"
		<< "\n"
		<< "void main() {\n"
		<< "	vec3 N = normalize(vNormal);\n"
		<< "	vec3 L = normalize(vec3(0.5, 1.0, 0.3));\n"
		<< "	float diff = max(dot(N, L), 0.0);\n"
		<< "	outColor = vec4(vColor.rgb * (0.15 + diff), vColor.a);\n"
		<< "}";

	fragFile.close();

	return true; 
};