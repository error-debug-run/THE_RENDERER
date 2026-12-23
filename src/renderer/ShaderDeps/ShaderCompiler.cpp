#include "../../../include/renderer/ShaderDeps/ShaderCompiler.hpp"

#include <shaderc/shaderc.hpp>
#include <iostream>


 

bool ShaderCompiler::CompileShader(
	const std::string& source,
	ShaderStage stage,
	std::vector<uint32_t>& spirvOutput
)
{
	spirvOutput.clear(); // Clear the output vector before compilation

	shaderc::Compiler compiler;
	shaderc::CompileOptions options;


	options.SetTargetEnvironment(
		shaderc_target_env_vulkan,
		shaderc_env_version_vulkan_1_3
	);

	options.SetTargetSpirv(
		shaderc_spirv_version_1_6
	);

	shaderc_shader_kind shaderKind;
	switch (stage)
	{
	case ShaderStage::Vertex:
		shaderKind = shaderc_vertex_shader;
		break;
	case ShaderStage::Fragment:
		shaderKind = shaderc_fragment_shader;
		break;
	default:
		return false;
	}
	
	shaderc::SpvCompilationResult result = 
		compiler.CompileGlslToSpv(
			source,
			shaderKind,
			"shader.glsl",
			"main",
			options
		);

	if (result.GetCompilationStatus() != shaderc_compilation_status_success)
	{
		std::cerr << "Shader compilation failed: " << result.GetErrorMessage() << std::endl;
		return false;
	}

	spirvOutput.assign(result.cbegin(), result.cend());
	return true;
}