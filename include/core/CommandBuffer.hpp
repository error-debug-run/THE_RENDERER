#pragma once 

#include <vulkan/vulkan.h>
#include <vector>
#include <cstdint>


class CommandBuffer
{
public:
	CommandBuffer();
	~CommandBuffer();
	bool Create(
		VkDevice device,
		VkCommandPool commandPool,
		uint32_t count
	);


	bool Begin(size_t index);
	bool End(size_t index);


	void Destroy(VkDevice device, VkCommandPool commandPool);
	const std::vector<VkCommandBuffer>& GetBuffer();

private:
	std::vector<VkCommandBuffer> m_commandBuffers;
};