#pragma once


#include "vk_mem_alloc.h"
#include <vulkan/vulkan.h>
#include <vector>


class VertexBuffer
{
public:
	VertexBuffer() = default;
	~VertexBuffer();

	VertexBuffer(const VertexBuffer&) = delete;
	VertexBuffer& operator=(const VertexBuffer&) = delete;

	VertexBuffer(VertexBuffer&& other) noexcept;
	VertexBuffer& operator=(VertexBuffer&& other) noexcept;
		
	bool Create(VmaAllocator allocator, const void* data, VkDeviceSize size);
	void Destroy();
	VkBuffer GetHandle() const;

private:
	VkBuffer m_buffer = VK_NULL_HANDLE;
	VmaAllocation m_allocation = VK_NULL_HANDLE;
	VmaAllocator m_allocator = VK_NULL_HANDLE;
};