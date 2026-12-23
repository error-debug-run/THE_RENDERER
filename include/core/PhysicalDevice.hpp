#pragma once

#include <vulkan/vulkan.h>
#include "QueueFamilyIndices.hpp"

class PhysicalDevice
{
public:
    PhysicalDevice();
    ~PhysicalDevice();

    bool Pick(
        VkInstance instance,
        VkSurfaceKHR surface
    );

    VkPhysicalDevice GetHandle() const;

    QueueFamilyIndices GetQueueFamilyIndices(
        VkSurfaceKHR surface
    ) const;

    

private:
    QueueFamilyIndices FindQueueFamilies(
        VkPhysicalDevice device,
        VkSurfaceKHR surface
    ) const;

    bool IsSuitable(
        VkPhysicalDevice device,
        VkSurfaceKHR surface
    );
    
    bool SupportsDynamicRendering(
        VkPhysicalDevice device
    ) const;

    VkPhysicalDevice m_physicalDevice = VK_NULL_HANDLE;
};