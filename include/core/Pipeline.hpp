#pragma once

#include <vulkan/vulkan.h>

class Pipeline
{
public:
	Pipeline();
	~Pipeline();

	bool Create(
		VkDevice device,
		VkFormat format,
		VkShaderModule vertexShaderModule,
		VkShaderModule fragmentShaderModule
	);

	void Destroy();

	VkPipeline GetHandle() const;

private:
	VkDevice m_device = VK_NULL_HANDLE;
	VkPipeline m_pipeline = VK_NULL_HANDLE;
	VkPipelineLayout m_pipelineLayout = VK_NULL_HANDLE;
};