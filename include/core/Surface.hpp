#pragma once

#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

class Surface 
{
public:
	Surface();
	~Surface();

	bool Create(VkInstance instance, GLFWwindow* window
	);

	void Destroy(VkInstance instance);

	VkSurfaceKHR GetHandle() const;


private:
	VkSurfaceKHR m_surface = VK_NULL_HANDLE;
};