#include "../../include/core/Swapchain.hpp"
#include "../../include/log/Logger.hpp"
#include <vulkan/vulkan.h>
#include <iostream>
#include <vector>
#include <GLFW/glfw3.h>
#include <algorithm>



Swapchain::Swapchain() = default;
Swapchain::~Swapchain() = default;

SwapchainSupportDetails Swapchain::QuerySupport(VkPhysicalDevice physicalDevice,VkSurfaceKHR surface)
{
	SwapchainSupportDetails details; //The struct that will hold the swapchain support details with the capabilities, formats, and present modes.
	
	vkGetPhysicalDeviceSurfaceCapabilitiesKHR(
		physicalDevice,
		surface,
		&details.capabilities //stores the capabilities of the surface in the details struct
	);

	uint32_t formatCount;
	
	vkGetPhysicalDeviceSurfaceFormatsKHR(
		physicalDevice,
		surface,
		&formatCount, // stores the number of formats available for the surface in formatCount
		nullptr
	);
	
	if (formatCount != 0) // if format is nonzero then saves the format details in the details struct
	{
		details.formats.resize(formatCount);
		vkGetPhysicalDeviceSurfaceFormatsKHR(
			physicalDevice,
			surface,
			&formatCount,
			details.formats.data() // stores the available formats in the details struct
		);
	}
	
	uint32_t presentModeCount;
	
	vkGetPhysicalDeviceSurfacePresentModesKHR(
		physicalDevice,
		surface,
		&presentModeCount, //check and store if present modes are available for the surface in presentModeCount
		nullptr
	);
	
	if (presentModeCount != 0)
	{
		details.presentModes.resize(presentModeCount);
		vkGetPhysicalDeviceSurfacePresentModesKHR(
			physicalDevice,
			surface,
			&presentModeCount,
			details.presentModes.data() // stores the available present modes in the details struct if not zero
		);
	}
	
	return details;
}

VkSurfaceFormatKHR Swapchain::ChooseSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats)
{
	if (availableFormats.empty())
	{
		std::cerr << "No available surface formats!" << std::endl;
		return VkSurfaceFormatKHR{};
	}

	for (const auto& availableFormat : availableFormats)
	{
		if (availableFormat.format == VK_FORMAT_B8G8R8A8_SRGB &&
			availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
		{

			return availableFormat; // Return the preferred format if found

		}
	}

	return availableFormats[0]; // Return the first available format if preferred format is not found
}

VkPresentModeKHR Swapchain::ChoosePresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes)
{
	if (availablePresentModes.empty())
	{
		Logger::Info("Present Mode: VK_PRESENT_MODE_FIFO_KHR");
		return VK_PRESENT_MODE_FIFO_KHR; // Default to FIFO if no present modes are available
	}
	for (const auto& availablePresentMode : availablePresentModes)
	{
		if (availablePresentMode == VK_PRESENT_MODE_MAILBOX_KHR)
		{
			Logger::Info("Present Mode: VK_PRESENT_MODE_MAILBOX_KHR");

			return availablePresentMode; // Return the preferred present mode if found
		}
	}
	Logger::Info("Present Mode: VK_PRESENT_MODE_FIFO_KHR");

	return VK_PRESENT_MODE_FIFO_KHR; // Return FIFO as a fallback if preferred present mode is not found
}

VkExtent2D Swapchain::ChooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities, GLFWwindow* window)

{
	if (capabilities.currentExtent.width != UINT32_MAX)
	{
		m_extent = capabilities.currentExtent; // Return the current extent if it's not the special value
	}
	else
	{
		int width, height;
		glfwGetFramebufferSize(window, &width, &height); // Get the framebuffer size from GLFW
		
		m_extent.width = std::clamp(
			m_extent.width,
			capabilities.minImageExtent.width,
			capabilities.maxImageExtent.width
		);
		m_extent.height = std::clamp(
			m_extent.height,
			capabilities.minImageExtent.height,
			capabilities.maxImageExtent.height
		);
		
	}
	return m_extent; // Return the clamped extent
}

VkExtent2D Swapchain::GetExtent() {
	return m_extent;
}

bool Swapchain::Create(VkDevice device, VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, GLFWwindow* window, uint32_t graphicsQueueFamily, uint32_t presentQueueFamily)

{
	Logger::Section("Swapchain");

	m_device = device;
	m_physicalDevice = physicalDevice;
	m_surface = surface;
	m_window = window;
	m_graphicsQueueFamily = graphicsQueueFamily;
	m_presentQueueFamily = presentQueueFamily;

	// Query the swapchain support details for the physical device and surface
	SwapchainSupportDetails swapchainSupport = QuerySupport(physicalDevice, surface);
	VkSurfaceFormatKHR surfaceFormat = ChooseSurfaceFormat(swapchainSupport.formats);
	VkPresentModeKHR presentMode = ChoosePresentMode(swapchainSupport.presentModes);
	VkExtent2D extent = ChooseSwapExtent(swapchainSupport.capabilities, window);
	uint32_t imageCount = swapchainSupport.capabilities.minImageCount + 1;

	
	if (swapchainSupport.capabilities.maxImageCount > 0 && imageCount > swapchainSupport.capabilities.maxImageCount)
	{
		imageCount = swapchainSupport.capabilities.maxImageCount;
	}

	// Create the swapchain create info structure
	VkSwapchainCreateInfoKHR createInfo{};
	createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
	createInfo.surface = surface;
	createInfo.minImageCount = imageCount;
	createInfo.imageFormat = surfaceFormat.format;
	m_imageFormat = surfaceFormat.format;
	createInfo.imageColorSpace = surfaceFormat.colorSpace;
	createInfo.imageExtent = extent;
	createInfo.imageArrayLayers = 1; // Always 1 unless doing stereoscopic 3D
	createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;


	uint32_t queueFamilyIndices[] = { graphicsQueueFamily, presentQueueFamily };
	if (graphicsQueueFamily != presentQueueFamily)
	{
		createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT; // Images can be used across multiple queue families without explicit ownership transfers
		createInfo.queueFamilyIndexCount = 2;
		createInfo.pQueueFamilyIndices = queueFamilyIndices;
	}
	else
	{
		createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE; // Best performance if only used by one queue family
	}
	createInfo.preTransform = swapchainSupport.capabilities.currentTransform; // No transformation
	createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR; // Ignore alpha channel
	createInfo.presentMode = presentMode;
	createInfo.clipped = VK_TRUE; // Don't care about pixels obscured by other windows
	

	// Create the swapchain
	VkResult result = vkCreateSwapchainKHR(
		device,
		&createInfo,
		nullptr, 
		&m_swapchain
	);
	if (result != VK_SUCCESS)
	{
		std::cerr << "Failed to create swap chain!" << std::endl;
		return false;
	}


	// Get the swapchain images
	uint32_t actualImageCount = 0;
	vkGetSwapchainImagesKHR(
		device, 
		m_swapchain, 
		&actualImageCount,
		nullptr
	);
	m_images.resize(actualImageCount);
	vkGetSwapchainImagesKHR(
		device, 
		m_swapchain, 
		&actualImageCount,
		m_images.data()
	);

	

	// Create one image view for every swapchain image.

	if (!CreateImageViews(device))
	{
		return false;
	}
	
	return true;
}

const std::vector<VkImage>& Swapchain::GetImages()
{
	return m_images;
};

const std::vector<VkImageView>& Swapchain::GetImageViews()
{
	return m_imageViews;
}

VkFormat Swapchain::GetImageFormat() const
{
	return m_imageFormat;
}

bool Swapchain::CreateImageViews(VkDevice device)
{
	m_imageViews.resize(m_images.size());

	for (size_t i = 0; i < m_images.size(); ++i)
	{
		VkImageViewCreateInfo viewInfo{};

		viewInfo.sType =
			VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;

		viewInfo.image =
			m_images[i];

		viewInfo.viewType =
			VK_IMAGE_VIEW_TYPE_2D;

		viewInfo.format =
			m_imageFormat;

		viewInfo.components.r =
			VK_COMPONENT_SWIZZLE_IDENTITY;

		viewInfo.components.g =
			VK_COMPONENT_SWIZZLE_IDENTITY;

		viewInfo.components.b =
			VK_COMPONENT_SWIZZLE_IDENTITY;

		viewInfo.components.a =
			VK_COMPONENT_SWIZZLE_IDENTITY;

		viewInfo.subresourceRange.aspectMask =
			VK_IMAGE_ASPECT_COLOR_BIT;

		viewInfo.subresourceRange.baseMipLevel = 0;
		viewInfo.subresourceRange.levelCount = 1;

		viewInfo.subresourceRange.baseArrayLayer = 0;
		viewInfo.subresourceRange.layerCount = 1;

		VkResult result = vkCreateImageView(
			device,
			&viewInfo,
			nullptr,
			&m_imageViews[i]
		);

		if (result != VK_SUCCESS)
		{
			std::cerr << "Failed to create image view "
				<< i << ". "
				<< "VkResult = " << result << '\n';

			return false;
		}
	}

	return true;
}

VkSwapchainKHR Swapchain::GetHandle() const
{
	return m_swapchain;
}

void Swapchain::Destroy()
{
	for (VkImageView imageView : m_imageViews)
	{
		if (imageView != VK_NULL_HANDLE)
		{
			vkDestroyImageView(
				m_device,
				imageView,
				nullptr
			);
		}
	}

	m_imageViews.clear();

	if (m_swapchain != VK_NULL_HANDLE)
	{
		vkDestroySwapchainKHR(
			m_device,
			m_swapchain,
			nullptr
		);

		m_swapchain = VK_NULL_HANDLE;
	}

	m_images.clear();
}

void Swapchain::RecreateSwapchain() {
	// 1. Get new dimensions (the while loop from Step 1 should ideally guard this)
	int width = 0, height = 0;
	glfwGetFramebufferSize(m_window, &width, &height);
	if (width == 0 || height == 0) return; // Safety check

	// 2. Wait until all previous rendering is finished! 
	// If you don't do this, Vulkan might still be using the old swapchain images.
	vkDeviceWaitIdle(m_device);

	// 3. Clean up old swapchain-dependent resources
	Swapchain::Destroy(); // You must implement this (see below)

	// 4. Recreate the swapchain (this will call ChooseSwapExtent again!)
	Swapchain::Create(
		m_device,
		m_physicalDevice,
		m_surface,
		m_window,
		m_graphicsQueueFamily,
		m_presentQueueFamily); // Your existing swapchain creation logic

}