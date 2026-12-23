#include "../../include/core/Surface.hpp"
#include "../../include/log/Logger.hpp"

#include <GLFW/glfw3.h>
#include <iostream>


Surface::Surface() = default;

Surface::~Surface() = default;

bool Surface::Create(VkInstance instance, GLFWwindow* window)
{

	Logger::Section("SURFACE");

	Logger::Info(
		"Creating Vulkan surface"
	);

	if (glfwCreateWindowSurface(
		instance,
		window,
		nullptr,
		&m_surface) != VK_SUCCESS)
	{
		Logger::Error("Failed to create window surface!");
		return false;
	}
	return true;
}

void Surface::Destroy(VkInstance instance)
{
	if (m_surface != VK_NULL_HANDLE)
	{
		Logger::Info(
			"Destroying Vulkan surface"
		);

		vkDestroySurfaceKHR(instance, m_surface, nullptr);
		m_surface = VK_NULL_HANDLE;

		Logger::Success(
			"Vulkan surface destroyed"
		);
	}
}

VkSurfaceKHR Surface::GetHandle() const
{
	return m_surface;
}