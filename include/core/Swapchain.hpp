#pragma once


#include <vulkan/vulkan.h>
#include <vector>
#include <optional>
#include "SwapchainSupportDetails.hpp"
#include <GLFW/glfw3.h>

class Swapchain
{
public:
	Swapchain();
	~Swapchain();

	SwapchainSupportDetails QuerySupport(
		VkPhysicalDevice physicalDevice,
		VkSurfaceKHR surface
	);



	bool Create(
		VkDevice device,
		VkPhysicalDevice physicalDevice,
		VkSurfaceKHR surface,
		GLFWwindow* window,
		uint32_t graphicsQueueFamily,
		uint32_t presentQueueFamily
	);
	void RecreateSwapchain();
	void Destroy();

	VkExtent2D ChooseSwapExtent(
			const VkSurfaceCapabilitiesKHR& capabilities,
			GLFWwindow* window
		);

	VkSwapchainKHR GetHandle() const;
	VkExtent2D GetExtent() ;
	VkFormat GetImageFormat() const;
	const std::vector<VkImage>& GetImages();
	const std::vector<VkImageView>& GetImageViews();

private:	
	VkSurfaceFormatKHR ChooseSurfaceFormat(
		const std::vector<VkSurfaceFormatKHR>& availableFormats
	);

	VkPresentModeKHR ChoosePresentMode(
		const std::vector<VkPresentModeKHR>& availablePresentModes
	);

	VkExtent2D m_extent = {0, 0};
	
	// Core Vulkan & GLFW handles
	VkDevice m_device;
	VkPhysicalDevice m_physicalDevice;
	VkSurfaceKHR m_surface;
	GLFWwindow* m_window;

	// Queue family indices
	uint32_t m_graphicsQueueFamily;
	uint32_t m_presentQueueFamily;

	// Swapchain specific state
	VkSwapchainKHR m_swapchain;
	std::vector<VkImage> m_images;
	std::vector<VkImageView> m_imageViews;
	bool CreateImageViews(VkDevice device);
	VkFormat m_imageFormat = VK_FORMAT_UNDEFINED;
};