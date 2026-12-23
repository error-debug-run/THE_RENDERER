#include "../../include/core/CommandPool.hpp"
#include "../../include/log/Logger.hpp"


CommandPool::CommandPool() = default;
CommandPool::~CommandPool() = default;

bool CommandPool::Create(VkDevice device, std::optional<uint32_t> graphicsQueueFamily)
{
	Logger::Section("Command Pool");

	Logger::Info("Graphics queue family: " + std::to_string(graphicsQueueFamily.value_or(UINT32_MAX)));

	VkCommandPoolCreateInfo poolInfo{};

	poolInfo.sType =
		VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
	poolInfo.pNext = nullptr;
	poolInfo.flags = 
		VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
	poolInfo.queueFamilyIndex = graphicsQueueFamily.value_or(UINT32_MAX);

	Logger::Info("Flags: VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT");

	VkResult result = vkCreateCommandPool(
		device,
		&poolInfo,
		nullptr,
		&m_commandPool
	);

	Logger::VulkanResult("vkCreateCommandPool", result);

	return result == VK_SUCCESS;
};


void CommandPool::Destroy(VkDevice device)
{
	if (m_commandPool != VK_NULL_HANDLE)
	{
		vkDestroyCommandPool(
			device,
			m_commandPool,
			nullptr
		);
		m_commandPool = VK_NULL_HANDLE;
	
		Logger::Info("Command pool destroyed.");
	}
}

VkCommandPool CommandPool::GetHandle() const
{
	return m_commandPool;
}