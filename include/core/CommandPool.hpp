#pragma once

#include <vulkan/vulkan.h>
#include <vector>
#include <optional>

class CommandPool
{
public:
	CommandPool();
	~CommandPool();
	
    bool Create(
        VkDevice device,
        std::optional<uint32_t> graphicsQueueFamily
    );

    void Destroy(VkDevice device);

    VkCommandPool GetHandle() const;

private:
    VkCommandPool m_commandPool = VK_NULL_HANDLE;
};