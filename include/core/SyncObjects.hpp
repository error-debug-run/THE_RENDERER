#pragma once

#include <vulkan/vulkan.h>
#include <vector>

class SyncObjects
{
public:
	SyncObjects();
	~SyncObjects();

	bool Create(VkDevice device, uint32_t imageCount);
	void Destroy();
	VkSemaphore GetImageAvailable() const;
	VkSemaphore GetRenderFinished(uint32_t imageIndex) const;
	VkFence GetInFlight() const;


private:
	VkDevice m_device = VK_NULL_HANDLE;
	uint32_t m_imageCount = 0;
	VkSemaphore m_imageAvailableSemaphore = VK_NULL_HANDLE;
	std::vector<VkSemaphore> m_renderFinishedSemaphores;
	VkFence m_inFlightFence = VK_NULL_HANDLE;
};