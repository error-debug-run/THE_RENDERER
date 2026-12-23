#include "../../include/core/LogicalDevice.hpp"
#include <vulkan/vulkan.h>
#include <vector>
#include <set>
#include <iostream>

LogicalDevice::LogicalDevice() = default;

LogicalDevice::~LogicalDevice() { Destroy(); };

bool LogicalDevice::Create(VkPhysicalDevice PhysicalDevice,
	uint32_t graphicsQueueFamily,
	uint32_t presentQueueFamily)
{
	float queuePriority = 1.0f;

	std::set<uint32_t> uniqueQueueFamilies = { graphicsQueueFamily, presentQueueFamily };

	std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;

	for (uint32_t queueFamily : uniqueQueueFamilies)
	{
		VkDeviceQueueCreateInfo queueCreateInfo{};

		queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;

		queueCreateInfo.pNext = nullptr;

		queueCreateInfo.queueFamilyIndex = queueFamily;
			
		queueCreateInfo.queueCount = 1;

		queueCreateInfo.pQueuePriorities = &queuePriority;

		queueCreateInfos.push_back(queueCreateInfo);
	}

	VkPhysicalDeviceFeatures deviceFeatures{};


	// Vulkan 1.3 features initialization for enabling dynamic rendering 
	VkPhysicalDeviceVulkan13Features vulkan13Features{};

	vulkan13Features.sType =
		VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;

	vulkan13Features.pNext = nullptr;

	vulkan13Features.dynamicRendering = VK_TRUE;
	vulkan13Features.synchronization2 = VK_TRUE;

	VkDeviceCreateInfo createInfo{};

	createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;

	createInfo.pNext = &vulkan13Features;

	createInfo.queueCreateInfoCount =
		static_cast<uint32_t>(queueCreateInfos.size());

	createInfo.pQueueCreateInfos =
		queueCreateInfos.data();

	createInfo.pEnabledFeatures =
		&deviceFeatures;

	const std::vector<const char*> deviceExtensions = {
		VK_KHR_SWAPCHAIN_EXTENSION_NAME
	};

	createInfo.enabledExtensionCount =
		static_cast<uint32_t>(deviceExtensions.size());

	createInfo.ppEnabledExtensionNames =
		deviceExtensions.data();

	VkResult result = vkCreateDevice(
		PhysicalDevice,
		&createInfo,
		nullptr,
		&m_device
	);

	if (result != VK_SUCCESS)
	{
		std::cerr
			<< "Failed to create logical device. VkResult = "
			<< result
			<< '\n';

		return false;
	}

	vkGetDeviceQueue(
		m_device,
		graphicsQueueFamily,
		0,
		&m_graphicsQueue
	);

	vkGetDeviceQueue(
		m_device,
		presentQueueFamily,
		0,
		&m_presentQueue
	);

	return true;
};

VkQueue LogicalDevice::getGraphicsQueue() const
{
	return m_graphicsQueue;
}

VkQueue LogicalDevice::getPresentQueue() const
{
	return m_presentQueue;
}

VkDevice LogicalDevice::GetHandle() const
{
	return m_device;
}

void LogicalDevice::Destroy()
{
	if (m_device != VK_NULL_HANDLE)
	{
		vkDestroyDevice(m_device, nullptr);
		m_device = VK_NULL_HANDLE;
	}
}
