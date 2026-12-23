#pragma once

#include <vulkan/vulkan.h>

class DebugMessenger
{
public:
    DebugMessenger();
    ~DebugMessenger();

    bool Create(VkInstance instance);
    void Destroy(VkInstance instance);

    VkDebugUtilsMessengerEXT GetHandle() const;

private:
    VkDebugUtilsMessengerEXT m_messenger = VK_NULL_HANDLE;
};