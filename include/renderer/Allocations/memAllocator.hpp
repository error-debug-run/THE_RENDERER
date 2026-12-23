#pragma once


#include "vk_mem_alloc.h"
#include <vulkan/vulkan.h>

class memAllocator
{
public:

	bool Create(VkDevice device, VkPhysicalDevice physicalDevice, VkInstance instance);
	void Destroy();
	VmaAllocator GetHandle() const;

private:
	VmaAllocator m_allocator = VK_NULL_HANDLE;
	VkPhysicalDevice m_physicalDevice = VK_NULL_HANDLE;
	VkDevice m_device = VK_NULL_HANDLE;
	VkInstance m_instance = VK_NULL_HANDLE;
};