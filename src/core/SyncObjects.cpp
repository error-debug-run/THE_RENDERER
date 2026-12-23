#include "../../include/core/SyncObjects.hpp"
#include "../../include/log/Logger.hpp"


/*

    NOT AT ALL CLEAR TO ME WHAT IS GOING ON HERE RE-READ THIS

    I just know I have to give bucket for every apple I am sending #VIPService

*/


SyncObjects::SyncObjects() = default;
SyncObjects::~SyncObjects() = default;


bool SyncObjects::Create(VkDevice device, uint32_t imageCount)
{
	Logger::Section("SYNC OBJECTS");
	Logger::Info("Creating synchronization objects.");
	m_device = device;
	m_imageCount = imageCount;
	
	
	VkSemaphoreCreateInfo semaphoreInfo{};
	semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
	
	VkFenceCreateInfo fenceInfo{};
	fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
	fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;



    // One image-available semaphore
    if (vkCreateSemaphore(
        device,
        &semaphoreInfo,
        nullptr,
        &m_imageAvailableSemaphore
    ) != VK_SUCCESS)
    {
        Logger::Error("Failed to create image available semaphore.");
        return false;
    }


    // One render-finished semaphore per swapchain image
    m_renderFinishedSemaphores.resize(imageCount);

    for (uint32_t i = 0; i < imageCount; ++i)
    {
        if (vkCreateSemaphore(
            device,
            &semaphoreInfo,
            nullptr,
            &m_renderFinishedSemaphores[i]
        ) != VK_SUCCESS)
        {
            Logger::Error(
                "Failed to create render finished semaphore."
            );

            return false;
        }
    }


    // One fence
    if (vkCreateFence(
        device,
        &fenceInfo,
        nullptr,
        &m_inFlightFence
    ) != VK_SUCCESS)
    {
        Logger::Error("Failed to create in-flight fence.");
        return false;
    }


    Logger::Success(
        "Synchronization objects created successfully."
    );
	Logger::Stage("SYNC OBJECTS DONE");
    return true;
}

VkSemaphore SyncObjects::GetImageAvailable() const
{
	return m_imageAvailableSemaphore;
}

VkSemaphore SyncObjects::GetRenderFinished(
    uint32_t imageIndex
) const
{
    return m_renderFinishedSemaphores[imageIndex];
}

VkFence SyncObjects::GetInFlight() const
{
	return m_inFlightFence;
}

void SyncObjects::Destroy()
{
	if (m_imageAvailableSemaphore != VK_NULL_HANDLE)
	{
		vkDestroySemaphore(m_device, m_imageAvailableSemaphore, nullptr);
		m_imageAvailableSemaphore = VK_NULL_HANDLE;
	}


    for (VkSemaphore semaphore : m_renderFinishedSemaphores)
    {
        if (semaphore != VK_NULL_HANDLE)
        {
            vkDestroySemaphore(
                m_device,
                semaphore,
                nullptr
            );
        }
    }

    m_renderFinishedSemaphores.clear();
	
    
    if (m_inFlightFence != VK_NULL_HANDLE)
	{
		vkDestroyFence(m_device, m_inFlightFence, nullptr);
		m_inFlightFence = VK_NULL_HANDLE;
	}
}

