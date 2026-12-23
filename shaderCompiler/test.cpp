#include "ShaderCompiler.hpp"
#include <iostream>
#include <fstream>
#include <sstream>


std::string ReadFileToString(const std::string& filePath)
{
	std::ifstream file(filePath);
	if (!file.is_open())
	{
		std::cerr << "Failed to open file: " << filePath << std::endl;
		return "";
	}
	std::stringstream buffer;
	buffer << file.rdbuf();
	return buffer.str();
}


void TestShaderCompiler()
{
    ShaderCompiler shaderCompiler;

    std::vector<uint32_t> vertexSPIRV;
    std::vector<uint32_t> fragmentSPIRV;

    std::string vertexSource =
        ReadShaderFile("D:/SHADERS/basic/triangle.vert");

    std::string fragmentSource =
        ReadShaderFile("D:/SHADERS/basic/triangle.frag");

    bool vertexSuccess = shaderCompiler.CompileShader(
        vertexSource,
        ShaderStage::Vertex,
        vertexSPIRV
    );

    bool fragmentSuccess = shaderCompiler.CompileShader(
        fragmentSource,
        ShaderStage::Fragment,
        fragmentSPIRV
    );

    std::cout << "Vertex compilation: "
        << (vertexSuccess ? "SUCCESS" : "FAILED")
        << '\n';

    std::cout << "Fragment compilation: "
        << (fragmentSuccess ? "SUCCESS" : "FAILED")
        << '\n';

    if (vertexSuccess)
        std::cout << "Vertex SPIR-V size: "
        << vertexSPIRV.size() * sizeof(uint32_t)
        << " bytes\n";

    if (fragmentSuccess)
        std::cout << "Fragment SPIR-V size: "
        << fragmentSPIRV.size() * sizeof(uint32_t)
        << " bytes\n";
}