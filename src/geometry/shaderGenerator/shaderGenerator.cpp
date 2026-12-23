#include "../../../include/geometry/shaderGenerator/shaderGenerator.hpp"
#include "../../../include/geometry/shaderGenerator/glslfragGenerator.hpp"
#include "../../../include/geometry/shaderGenerator/glslvertGenerator.hpp"
#include "../../../include/log/Logger.hpp"

#include <iostream>

bool shaderGenerator::generate3DShader(std::string name)
{
	Logger::Section("SHADER GENERATOR");
	Logger::Info("Generating 3D shader: " + name);
	
	glslvertGenerator vertGen;
	glslfragGenerator fragGen;
	
	if (!vertGen.generate3DVertShader(name)) {
		Logger::Error("Failed to generate 3D vertex shader: " + name);
		return false;
	}

	if (!fragGen.generate3DFragShader(name)) {
		Logger::Error("Failed to generate 3D fragment shader: " + name);
		return false;
	}
	return true;
}