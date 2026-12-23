#pragma once

#include <vulkan/vulkan.h>
#include <vector>
#include <cstdint>


class ShaderModule 
{
private:
	VkDevice m_device;
	VkShaderModule m_shaderModule = VK_NULL_HANDLE;

public:
	bool Create (VkDevice device, const std::vector<uint32_t>& spirv);

	void Destroy();

	VkShaderModule GetHandle() const;
};