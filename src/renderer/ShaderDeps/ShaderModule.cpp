#include "../../../include/renderer/ShaderDeps/ShaderModule.hpp"
#include "../../../include/log/Logger.hpp"
#include <vulkan/vulkan.h>
#include <iostream>

bool ShaderModule::Create(VkDevice device, const std::vector<uint32_t>& spirv)
{
	
	if (device == VK_NULL_HANDLE)
	{
		std::cerr << "ShaderModule: Invalid VkDevice\n";
		return false;
	}

	if (spirv.empty())
	{
		std::cerr << "ShaderModule: SPIR-V vector is empty\n";
		return false;
	}

	if (m_shaderModule != VK_NULL_HANDLE)
	{
		std::cerr << "ShaderModule: A module already exists\n";
		return false;
	}
	

	VkShaderModuleCreateInfo createInfo{};
	createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	createInfo.codeSize = spirv.size() * sizeof(uint32_t);
	createInfo.pCode = spirv.data();
	
	VkShaderModule newModule = VK_NULL_HANDLE;

	VkResult result = vkCreateShaderModule(device, &createInfo, nullptr, &newModule);
	
	if (result != VK_SUCCESS)
	{
		std::cerr << "vkCreateShaderModule FAILED: " << Logger::VkResultToString(result) << "\n";

		return false;
	}

	m_device = device;
	m_shaderModule = newModule;
	return true;
}

void ShaderModule::Destroy()
{
	if (m_shaderModule != VK_NULL_HANDLE)
	{
		vkDestroyShaderModule(m_device, m_shaderModule, nullptr);
		m_shaderModule = VK_NULL_HANDLE;
	}
}

VkShaderModule ShaderModule::GetHandle() const
{
	return m_shaderModule;
}