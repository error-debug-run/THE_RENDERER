#include "../../include/core/DebugMessenger.hpp"

#include <iostream>

// ------------------------------------------------------------
// Extension function helper
// ------------------------------------------------------------

VkResult CreateDebugUtilsMessengerEXT(
    VkInstance instance,
    const VkDebugUtilsMessengerCreateInfoEXT* createInfo,
    const VkAllocationCallbacks* allocator,
    VkDebugUtilsMessengerEXT* debugMessenger)
{
    auto func =
        reinterpret_cast<PFN_vkCreateDebugUtilsMessengerEXT>(
            vkGetInstanceProcAddr(
                instance,
                "vkCreateDebugUtilsMessengerEXT"
            )
            );

    if (func != nullptr)
    {
        return func(
            instance,
            createInfo,
            allocator,
            debugMessenger
        );
    }

    return VK_ERROR_EXTENSION_NOT_PRESENT;
}


// ------------------------------------------------------------
// Extension function helper - destruction
// ------------------------------------------------------------

void DestroyDebugUtilsMessengerEXT(
    VkInstance instance,
    VkDebugUtilsMessengerEXT debugMessenger,
    const VkAllocationCallbacks* allocator)
{
    auto func =
        reinterpret_cast<PFN_vkDestroyDebugUtilsMessengerEXT>(
            vkGetInstanceProcAddr(
                instance,
                "vkDestroyDebugUtilsMessengerEXT"
            )
            );

    if (func != nullptr)
    {
        func(
            instance,
            debugMessenger,
            allocator
        );
    }
}


// ------------------------------------------------------------
// Vulkan validation callback
// ------------------------------------------------------------

static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(
    VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
    VkDebugUtilsMessageTypeFlagsEXT messageType,
    const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
    void* pUserData)
{
    std::cerr
        << "Validation layer: "
        << pCallbackData->pMessage
        << '\n';

    return VK_FALSE;
}


// ------------------------------------------------------------
// Constructor / Destructor
// ------------------------------------------------------------

DebugMessenger::DebugMessenger() = default;


DebugMessenger::~DebugMessenger()
{
    // We cannot destroy the messenger here because
    // destruction requires the VkInstance.
    //
    // Instance lifetime is controlled externally.
}


// ------------------------------------------------------------
// Create
// ------------------------------------------------------------

bool DebugMessenger::Create(VkInstance instance)
{
    VkDebugUtilsMessengerCreateInfoEXT createInfo{};

    createInfo.sType =
        VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;

    createInfo.pNext = nullptr;

    createInfo.messageSeverity =
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;

    createInfo.messageType =
        VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;

    createInfo.pfnUserCallback = DebugCallback;

    VkResult result = CreateDebugUtilsMessengerEXT(
        instance,
        &createInfo,
        nullptr,
        &m_messenger
    );

    if (result != VK_SUCCESS)
    {
        std::cerr << "Failed to create debug messenger. VkResult = "
            << result << '\n';

        return false;
    }

    return true;
}


// ------------------------------------------------------------
// Destroy
// ------------------------------------------------------------

void DebugMessenger::Destroy(VkInstance instance)
{
    if (m_messenger != VK_NULL_HANDLE)
    {
        DestroyDebugUtilsMessengerEXT(
            instance,
            m_messenger,
            nullptr
        );

        m_messenger = VK_NULL_HANDLE;
    }
}


// ------------------------------------------------------------
// Get handle
// ------------------------------------------------------------

VkDebugUtilsMessengerEXT DebugMessenger::GetHandle() const
{
    return m_messenger;
}