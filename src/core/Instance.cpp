#include "../../include/core/Instance.hpp"
#include "../../include/core/ValidationLayers.hpp"

#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <iostream>
#include "../../include/log/Logger.hpp"

Instance::Instance() = default;

Instance::~Instance()
{
    Destroy();
}

bool Instance::Create()
{

    Logger::Section("INSTANCE");


    VkApplicationInfo appInfo{};

    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pNext = nullptr;

    appInfo.pApplicationName = "THE_NEW_RENDERER";
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);

    appInfo.pEngineName = "THE_NEW_RENDERER";
    appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);

    appInfo.apiVersion = VK_API_VERSION_1_3;


    Logger::Info(
        "Application: " +
        std::string(appInfo.pApplicationName)
    );

    Logger::Info(
        "Engine: " +
        std::string(appInfo.pEngineName)
    );

    Logger::Info(
        "Application Version: " +
        std::to_string(
            VK_VERSION_MAJOR(
                appInfo.applicationVersion
            )
        ) + "." +
        std::to_string(
            VK_VERSION_MINOR(
                appInfo.applicationVersion
            )
        ) + "." +
        std::to_string(
            VK_VERSION_PATCH(
                appInfo.applicationVersion
            )
        )
    );


    Logger::Info(
        "Engine Version: " +
        std::to_string(
            VK_VERSION_MAJOR(
                appInfo.engineVersion
            )
        ) + "." +
        std::to_string(
            VK_VERSION_MINOR(
                appInfo.engineVersion
            )
        ) + "." +
        std::to_string(
            VK_VERSION_PATCH(
                appInfo.engineVersion
            )
        )
    );

    Logger::Info(
        "Vulkan API Version: " +
        std::to_string(
            VK_VERSION_MAJOR(
                appInfo.apiVersion
            )
        ) + "." +
        std::to_string(
            VK_VERSION_MINOR(
                appInfo.apiVersion
            )
        ) + "." +
        std::to_string(
            VK_VERSION_PATCH(
                appInfo.apiVersion
            )
        )
    );


    VkInstanceCreateInfo createInfo{};

    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pNext = nullptr;

    createInfo.pApplicationInfo = &appInfo;

    // -----------------------------
    // Instance extensions
    // -----------------------------

    uint32_t glfwExtensionCount = 0;

    const char** glfwExtensions =
        glfwGetRequiredInstanceExtensions(
            &glfwExtensionCount
        );

    std::vector<const char*> extensions(
        glfwExtensions,
        glfwExtensions + glfwExtensionCount
    );

    extensions.push_back(
        VK_EXT_DEBUG_UTILS_EXTENSION_NAME
    );

    createInfo.enabledExtensionCount =
        static_cast<uint32_t>(extensions.size());

    createInfo.ppEnabledExtensionNames =
        extensions.data();


    // -----------------------------
    // Validation layers
    // -----------------------------

    if (!ValidationLayers::CheckSupport())
    {
        Logger::Error("Validation layers are not available.");
        return false;
    }

    createInfo.enabledLayerCount =
        static_cast<uint32_t>(
            ValidationLayers::GetRequiredLayers().size()
            );

    auto layers = ValidationLayers::GetRequiredLayers();

    createInfo.ppEnabledLayerNames =
        ValidationLayers::GetRequiredLayers().data();


    Logger::Info(
        "Validation layers: " +
        std::to_string(ValidationLayers::GetRequiredLayers().size())
    );

    for (const char* layer : layers)
    {
        Logger::Info(
            std::string("  ") +
            layer
        );
    }


    // -----------------------------
    // Create instance
    // -----------------------------

    VkResult result = vkCreateInstance(
        &createInfo,
        nullptr,
        &m_instance
    );

    Logger::VulkanResult(
        "vkCreateInstance",
        result
    );

    return result == VK_SUCCESS;
}

void Instance::Destroy()
{
    if (m_instance != VK_NULL_HANDLE)
    {
        vkDestroyInstance(
            m_instance,
            nullptr
        );

        m_instance = VK_NULL_HANDLE;
    }
}

VkInstance Instance::GetHandle() const
{
    return m_instance;
}