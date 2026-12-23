#pragma once


#include "vk_mem_alloc.h"
#include <vulkan/vulkan.h>
#include <vector>


class IndexBuffer
{
public:
	IndexBuffer() = default;
	~IndexBuffer();

	IndexBuffer(const IndexBuffer&) = delete;
	IndexBuffer& operator=(const IndexBuffer&) = delete;

	IndexBuffer(IndexBuffer&& other) noexcept;
	IndexBuffer& operator=(IndexBuffer&& other) noexcept;

	bool Create(VmaAllocator allocator, const void* data, VkDeviceSize size);
	void Destroy();
	VkBuffer GetHandle() const;

private:
	VkBuffer m_buffer = VK_NULL_HANDLE;
	VmaAllocation m_allocation = VK_NULL_HANDLE;
	VmaAllocator m_allocator = VK_NULL_HANDLE;
	VkPhysicalDevice m_physicalDevice = VK_NULL_HANDLE;
	VkDevice m_device = VK_NULL_HANDLE;
};