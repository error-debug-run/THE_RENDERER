#include "../../../include/renderer/Allocations/VertexBuffer.hpp"
#include "../../../include/renderer/Allocations/memAllocator.hpp"
#include "../../../include/log/Logger.hpp"

#include <cstring>
#include <iostream>

//-------------------------------------------------------------------------------------------------------------
VertexBuffer::VertexBuffer(VertexBuffer&& other) noexcept
{
	m_buffer = other.m_buffer;
	m_allocation = other.m_allocation;
	m_allocator = other.m_allocator;

	other.m_buffer = VK_NULL_HANDLE;
	other.m_allocation = VK_NULL_HANDLE;
	other.m_allocator = VK_NULL_HANDLE;
}

						//GET THIS PART

VertexBuffer& VertexBuffer::operator=(VertexBuffer&& other) noexcept
{
	if (this != &other)
	{
		Destroy();

		m_buffer = other.m_buffer;
		m_allocation = other.m_allocation;
		m_allocator = other.m_allocator;

		other.m_buffer = VK_NULL_HANDLE;
		other.m_allocation = VK_NULL_HANDLE;
		other.m_allocator = VK_NULL_HANDLE;
	}

	return *this;
}

//-------------------------------------------------------------------------------------------------------------

VertexBuffer::~VertexBuffer() 
{
	Destroy();
};


bool VertexBuffer::Create(VmaAllocator allocator, const void* data, VkDeviceSize size)
{

	Logger::Section("VERTEX BUFFER");
	Logger::Info("Creating vertex buffer of size: " + std::to_string(size) + " bytes.");


	if (data == nullptr || size == 0) {
		Logger::Error("Invalid vertex buffer input.");
		return false;
	}

	VkBufferCreateInfo bufferInfo{};
	bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	bufferInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
	bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
	bufferInfo.size = size;

	VmaAllocationCreateInfo allocInfo{};
	allocInfo.usage = VMA_MEMORY_USAGE_AUTO;
	allocInfo.flags =
    VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT ;

	VkBuffer buffer;
	VmaAllocation allocation;

	VkResult result = vmaCreateBuffer(allocator, &bufferInfo, &allocInfo, &buffer, &allocation, nullptr);
	if (result != VK_SUCCESS)
	{
		return false;
	}

	void* mappedData = nullptr;

	VkResult result1 = vmaMapMemory(
		allocator,
		allocation,
		&mappedData
	);

	if (result1 != VK_SUCCESS) 
	{
		vmaDestroyBuffer(allocator, buffer, allocation);
		return false;
	}

	if (mappedData == nullptr)
	{
		Logger::Error("Failed to map vertex buffer memory.");
		vmaDestroyBuffer(allocator, buffer, allocation);
		return false;
	}

	memcpy(
		mappedData,
		data,
		static_cast<size_t>(size)
	);

	VkResult flushResult =
		vmaFlushAllocation(allocator, allocation, 0, size);

	vmaUnmapMemory(
		allocator,
		allocation
	);

	m_allocator = allocator;
	m_allocation = allocation;
	m_buffer = buffer;
	return true;
};

VkBuffer VertexBuffer::GetHandle() const {
	return m_buffer;
};

void VertexBuffer::Destroy()
{
	if (m_buffer != VK_NULL_HANDLE)
	{
		vmaDestroyBuffer(m_allocator, m_buffer, m_allocation);
		m_buffer = VK_NULL_HANDLE;
		m_allocation = VK_NULL_HANDLE;
	}
};