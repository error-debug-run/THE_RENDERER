#pragma once

#include <vulkan/vulkan.h>

class Instance
{
public:
    Instance();
    ~Instance();

    bool Create();
    void Destroy();

    VkInstance GetHandle() const;

private:
    VkInstance m_instance = VK_NULL_HANDLE;
};