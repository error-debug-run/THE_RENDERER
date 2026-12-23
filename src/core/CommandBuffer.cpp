#include "../../include/core/CommandBuffer.hpp"
#include "../../include/log/Logger.hpp"


CommandBuffer::CommandBuffer() = default;
CommandBuffer::~CommandBuffer() = default;

bool CommandBuffer::Create(
	VkDevice device,
	VkCommandPool commandPool,
	uint32_t count
)
{
	Logger::Section("Command Buffer");
	Logger::Info("Allocating " + std::to_string(count) + " command buffers.");

	m_commandBuffers.resize(count);

	// Allocate command buffers from the command pool
	VkCommandBufferAllocateInfo allocInfo{};
	
	allocInfo.sType = 
		VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	allocInfo.pNext = nullptr;
	allocInfo.commandPool = commandPool;
	allocInfo.level = 
		VK_COMMAND_BUFFER_LEVEL_PRIMARY;
	allocInfo.commandBufferCount = count;
	
	VkResult result = vkAllocateCommandBuffers(
		device,
		&allocInfo,
		m_commandBuffers.data()
	);

	Logger::VulkanResult("vkAllocateCommandBuffers", result);

	return result == VK_SUCCESS;
}

const std::vector<VkCommandBuffer>& CommandBuffer::GetBuffer()
{
	return m_commandBuffers;
}


void CommandBuffer::Destroy(VkDevice device, VkCommandPool commandPool)
{
	if (!m_commandBuffers.empty())
	{
		vkFreeCommandBuffers(
			device,
			commandPool,
			static_cast<uint32_t>(m_commandBuffers.size()),
			m_commandBuffers.data()
		);
		m_commandBuffers.clear();
		Logger::Info("Command buffers destroyed.");
	}
}


bool CommandBuffer::Begin(size_t index) 
{
	if (index >= m_commandBuffers.size())
	{
		Logger::Error("Begin: Index out of bounds.");
		return false;
	}

	VkCommandBufferBeginInfo beginInfo{};

	beginInfo.sType =
		VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	beginInfo.pNext = nullptr;
	beginInfo.flags = 0; // Optional
	beginInfo.pInheritanceInfo = nullptr; // Optional

	VkResult result = vkBeginCommandBuffer(
		m_commandBuffers[index],
		&beginInfo
	);

	Logger::VulkanResult(
		"vkBeginCommandBuffer", 
		result);

	return result == VK_SUCCESS;
};

bool CommandBuffer::End(size_t index)
{
	if (index >= m_commandBuffers.size())
	{
		Logger::Error("End: Index out of bounds.");
		return false;
	}
	VkResult result = vkEndCommandBuffer(
		m_commandBuffers[index]
	);
	Logger::VulkanResult(
		"vkEndCommandBuffer",
		result);
	return result == VK_SUCCESS;
};