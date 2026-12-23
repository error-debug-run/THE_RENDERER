#pragma once

#include <vulkan/vulkan.h>
#include <cstdint>

class PhysicalDevice;

class LogicalDevice
{
public:
	LogicalDevice();
	~LogicalDevice();
	
	bool Create(
		VkPhysicalDevice PhysicalDevice,
		uint32_t graphicsQueueFamily,
		uint32_t presentQueueFamily
	);

	void Destroy();

	VkDevice GetHandle() const;

	VkQueue getGraphicsQueue() const;
	VkQueue getPresentQueue() const;

private:
	VkDevice m_device = VK_NULL_HANDLE;
	VkQueue m_graphicsQueue = VK_NULL_HANDLE;
	VkQueue m_presentQueue = VK_NULL_HANDLE;
};
