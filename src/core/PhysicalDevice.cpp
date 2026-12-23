#include "../../include/core/PhysicalDevice.hpp"
#include "../../include/log/Logger.hpp"

#include <iostream>
#include <vector>


PhysicalDevice::PhysicalDevice() = default;

PhysicalDevice::~PhysicalDevice() = default;


bool PhysicalDevice::Pick(
    VkInstance instance,
    VkSurfaceKHR surface
)
{
    Logger::Section("PHYSICAL DEVICE");

    uint32_t deviceCount = 0;

    VkResult result = vkEnumeratePhysicalDevices(
        instance,
        &deviceCount,
        nullptr
    );

    if (result != VK_SUCCESS)
    {
		Logger::Error("Failed to enumerate physical devices. VkResult = "
			+ std::to_string(result));
        return false;
    }

    if (deviceCount == 0)
    {
        Logger::Error("No Vulkan-compatible GPU found.");
        return false;
    }

    Logger::Info(
        "Found " +
        std::to_string(deviceCount) +
        " physical device(s)"
    );


    std::vector<VkPhysicalDevice> devices(deviceCount);

    result = vkEnumeratePhysicalDevices(
        instance,
        &deviceCount,
        devices.data()
    );

    if (result != VK_SUCCESS)
    {
        Logger::VulkanResult(
            "vkEnumeratePhysicalDevices",
            result
        );
        return false;
    }

    for (const auto& device : devices)
    {
        VkPhysicalDeviceProperties properties{};

        vkGetPhysicalDeviceProperties(
            device,
            &properties
        );

        Logger::Info(
            "Checking GPU: " +
            std::string(properties.deviceName)
        );

        if (IsSuitable(device, surface))
        {
            m_physicalDevice = device;

            Logger::Success(
                "Selected GPU: " +
                std::string(properties.deviceName)
            );

            return true;
        }
        Logger::Warning(
            "GPU rejected: " +
            std::string(properties.deviceName)
        );
    }

    Logger::Error(
        "Failed to find a suitable GPU."
    );

    return false;
}

QueueFamilyIndices PhysicalDevice::GetQueueFamilyIndices(
    VkSurfaceKHR surface
) const
{
    return FindQueueFamilies(
        m_physicalDevice,
        surface
    );
}

bool PhysicalDevice::SupportsDynamicRendering(
    VkPhysicalDevice device
) const
{
    VkPhysicalDeviceFeatures2 features2{};

    features2.sType =
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;

    VkPhysicalDeviceVulkan13Features vulkan13Features{};

    vulkan13Features.sType =
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;

    features2.pNext = &vulkan13Features;

    vkGetPhysicalDeviceFeatures2(
        device,
        &features2
    );

    Logger::Info(
        "Dynamic Rendering: " +
        std::string(
            vulkan13Features.dynamicRendering
            ? "SUPPORTED"
            : "NOT SUPPORTED"
        )
    );

    return vulkan13Features.dynamicRendering == VK_TRUE;
}


bool PhysicalDevice::IsSuitable(
    VkPhysicalDevice device,
    VkSurfaceKHR surface
)
{
    uint32_t queueFamilyCount = 0;

    vkGetPhysicalDeviceQueueFamilyProperties(
        device,
        &queueFamilyCount,
        nullptr
    );

    std::vector<VkQueueFamilyProperties> queueFamilies(
        queueFamilyCount
    );

    vkGetPhysicalDeviceQueueFamilyProperties(
        device,
        &queueFamilyCount,
        queueFamilies.data()
    );

    QueueFamilyIndices indices = FindQueueFamilies(device, surface);

    Logger::Info(
        "Graphics queue: " +
        (
            indices.graphicsFound
            ? std::to_string(
                indices.graphicsFamily.value()
            )
            : "NOT FOUND"
            )
    );
    Logger::Info(
        "Present queue: " +
        (
            indices.presentFound
            ? std::to_string(
                indices.presentFamily.value()
            )
            : "NOT FOUND"
            )
    );

	bool dynamicRenderingSupported = SupportsDynamicRendering(device);

    return indices.IsComplete() && dynamicRenderingSupported;
}

QueueFamilyIndices PhysicalDevice::FindQueueFamilies(
    VkPhysicalDevice device,
    VkSurfaceKHR surface) const
{
    QueueFamilyIndices indices;

    uint32_t queueFamilyCount = 0;

    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);

    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);

    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());

    for (uint32_t i = 0; i < queueFamilyCount; ++i) 
    {
        const auto& queueFamily = queueFamilies[i];

        if ((queueFamily.queueCount > 0) && (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT))
        {
            indices.graphicsFamily = i;
            indices.graphicsFound = true;
        };

        VkBool32 presentSupport = VK_FALSE;

        VkResult result = vkGetPhysicalDeviceSurfaceSupportKHR(
            device,
            i,
            surface,
            &presentSupport
        );
        
        if (result != VK_SUCCESS)
        {
            Logger::VulkanResult(
                "vkGetPhysicalDeviceSurfaceSupportKHR",
                result
            );

            continue;
        }


        if (queueFamily.queueCount > 0 && presentSupport == VK_TRUE)
        {
            indices.presentFamily = i;
            indices.presentFound = true;
        };

        if (indices.IsComplete()) 
        {
            break;
        };
    };

    return indices;
};


VkPhysicalDevice PhysicalDevice::GetHandle() const
{
    return m_physicalDevice;
}