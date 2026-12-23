#pragma once

#include <vulkan/vulkan.h>

#include <string>
#include <string_view>

class Logger
{
public:

    enum class Level
    {
        Info,
        Success,
        Warning,
        Error
    };


    // -------------------------
    // General logging
    // -------------------------

    static void Info(std::string_view message);

    static void Success(std::string_view message);

    static void Warning(std::string_view message);

    static void Error(std::string_view message);


    // -------------------------
    // Renderer sections
    // -------------------------

    static void Section(std::string_view name);

    static void Stage(std::string_view name);


    // -------------------------
    // Vulkan
    // -------------------------

    static void VulkanResult(
        std::string_view operation,
        VkResult result
    );


    static std::string VkResultToString(
        VkResult result
    );


private:

    static std::string CurrentTime();

    static std::string m_currentStage;
};