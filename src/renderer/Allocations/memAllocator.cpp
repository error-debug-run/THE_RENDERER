#include "../../../include/renderer/Allocations/memAllocator.hpp"

bool memAllocator::Create(VkDevice device, VkPhysicalDevice physicalDevice, VkInstance instance)
{
	VmaAllocatorCreateInfo allocatorInfo = {};
	allocatorInfo.physicalDevice = physicalDevice;
	allocatorInfo.device = device;
	allocatorInfo.instance = instance; 

	VmaAllocator allocator;
	VkResult result = vmaCreateAllocator(&allocatorInfo, &allocator);
	if (result != VK_SUCCESS)
	{
		return false;
	}
	m_device = device;
	m_physicalDevice = physicalDevice;
	m_allocator = allocator;
	return true;
}

VmaAllocator memAllocator::GetHandle() const
{
	return m_allocator;
}

void memAllocator::Destroy()
{
	if (m_allocator != VK_NULL_HANDLE)
	{
		vmaDestroyAllocator(m_allocator);
		m_allocator = VK_NULL_HANDLE;
	}
}