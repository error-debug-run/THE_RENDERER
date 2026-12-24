#include "../../../include/geometry/shaderGenerator/glslvertGenerator.hpp"
#include "../../../include/log/Logger.hpp"



#include <filesystem>
#include <iostream>
#include <fstream>
#include <cerrno>
#include <cstring>

namespace fs = std::filesystem;

bool glslvertGenerator::generate3DVertShader(std::string name)
{
	fs::path dir = R"(D:\SHADERS\vertexShaders)";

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


	std::ofstream vertFile(dir / (name + ".vert"));

	if (!vertFile.is_open())
	{
		std::cerr << "Failed to open file: " << std::strerror(errno) << '\n';
		std::cerr << "Failed to create vertex shader file.\n";
		return false;
	}

	vertFile << "#version 450\n"

		// Per-vertex data from the sphere mesh
		<< "layout(location = 0) in vec3 inPos;\n"
		<< "layout(location = 1) in vec3 inNormal;\n"
		<< "layout(location = 2) in vec4 inColor;\n"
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
		<< "	mat4 viewProj;\n"
		<< "} pc;\n"
		<< "\n"
		// To the fragment shader"
		<< "layout(location = 0) out vec3 vWorldPos;\n"
		<< "layout(location = 1) out vec3 vNormal;\n"
		<< "layout(location = 2) out vec4 vColor;\n"
		<< "\n"
		<< "void main() {\n"
		<< "	vec4 world = pc.model * vec4(inPos, 1.0);   // local -> world\n"
		<< "	vWorldPos = world.xyz;\n"
		<< "	vNormal = mat3(pc.model) * inNormal;     // direction: rotation/scale only\n"
		<< "	vColor = inColor;\n"
		<< "	gl_Position = pc.viewProj * world;   // world -> clip space\n"
		<< "}\n";

	vertFile.close();

	return true;
};