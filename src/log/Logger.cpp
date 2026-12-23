#include "../../include/log/Logger.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>


std::string Logger::m_currentStage = "STARTUP";


// ============================================================
// Internal helpers
// ============================================================

std::string Logger::CurrentTime()
{
    const auto now =
        std::chrono::system_clock::now();

    const std::time_t time =
        std::chrono::system_clock::to_time_t(now);

    std::tm localTime{};

#ifdef _WIN32
    localtime_s(&localTime, &time);
#else
    localtime_r(&time, &localTime);
#endif

    std::ostringstream stream;

    stream
        << std::put_time(
            &localTime,
            "%H:%M:%S"
        );

    return stream.str();
}


// ============================================================
// General logging
// ============================================================

void Logger::Info(
    std::string_view message
)
{
    std::cout
        << '['
        << CurrentTime()
        << "] "
        << "[INFO] "
        << '['
        << m_currentStage
        << "] "
        << message
        << '\n';
}


void Logger::Success(
    std::string_view message
)
{
    std::cout
        << '['
        << CurrentTime()
        << "] "
        << "[ OK ] "
        << '['
        << m_currentStage
        << "] "
        << message
        << '\n';
}


void Logger::Warning(
    std::string_view message
)
{
    std::cout
        << '['
        << CurrentTime()
        << "] "
        << "[WARN] "
        << '['
        << m_currentStage
        << "] "
        << message
        << '\n';
}


void Logger::Error(
    std::string_view message
)
{
    std::cerr
        << '['
        << CurrentTime()
        << "] "
        << "[FAIL] "
        << '['
        << m_currentStage
        << "] "
        << message
        << '\n';
}


// ============================================================
// Sections
// ============================================================

void Logger::Section(
    std::string_view name
)
{
    m_currentStage = name;

    std::cout
        << '\n'
        << "========== "
        << name
        << " =========="
        << '\n';
}


void Logger::Stage(
    std::string_view name
)
{
    m_currentStage = name;

    std::cout
        << '\n'
        << "----- "
        << name
        << " -----"
        << '\n';
}


// ============================================================
// Vulkan
// ============================================================

void Logger::VulkanResult(
    std::string_view operation,
    VkResult result
)
{
    if (result == VK_SUCCESS)
    {
        Success(
            std::string(operation)
            + " -> VK_SUCCESS"
        );

        return;
    }

    Error(
        std::string(operation)
        + " -> "
        + VkResultToString(result)
    );
}


std::string Logger::VkResultToString(
    VkResult result
)
{
    switch (result)
    {
    case VK_SUCCESS:
        return "VK_SUCCESS";

    case VK_NOT_READY:
        return "VK_NOT_READY";

    case VK_TIMEOUT:
        return "VK_TIMEOUT";

    case VK_EVENT_SET:
        return "VK_EVENT_SET";

    case VK_EVENT_RESET:
        return "VK_EVENT_RESET";

    case VK_INCOMPLETE:
        return "VK_INCOMPLETE";

    case VK_ERROR_OUT_OF_HOST_MEMORY:
        return "VK_ERROR_OUT_OF_HOST_MEMORY";

    case VK_ERROR_OUT_OF_DEVICE_MEMORY:
        return "VK_ERROR_OUT_OF_DEVICE_MEMORY";

    case VK_ERROR_INITIALIZATION_FAILED:
        return "VK_ERROR_INITIALIZATION_FAILED";

    case VK_ERROR_DEVICE_LOST:
        return "VK_ERROR_DEVICE_LOST";

    case VK_ERROR_MEMORY_MAP_FAILED:
        return "VK_ERROR_MEMORY_MAP_FAILED";

    case VK_ERROR_LAYER_NOT_PRESENT:
        return "VK_ERROR_LAYER_NOT_PRESENT";

    case VK_ERROR_EXTENSION_NOT_PRESENT:
        return "VK_ERROR_EXTENSION_NOT_PRESENT";

    case VK_ERROR_FEATURE_NOT_PRESENT:
        return "VK_ERROR_FEATURE_NOT_PRESENT";

    case VK_ERROR_INCOMPATIBLE_DRIVER:
        return "VK_ERROR_INCOMPATIBLE_DRIVER";

    case VK_ERROR_TOO_MANY_OBJECTS:
        return "VK_ERROR_TOO_MANY_OBJECTS";

    case VK_ERROR_FORMAT_NOT_SUPPORTED:
        return "VK_ERROR_FORMAT_NOT_SUPPORTED";

    case VK_ERROR_SURFACE_LOST_KHR:
        return "VK_ERROR_SURFACE_LOST_KHR";

    case VK_ERROR_NATIVE_WINDOW_IN_USE_KHR:
        return "VK_ERROR_NATIVE_WINDOW_IN_USE_KHR";

    case VK_SUBOPTIMAL_KHR:
        return "VK_SUBOPTIMAL_KHR";

    case VK_ERROR_OUT_OF_DATE_KHR:
        return "VK_ERROR_OUT_OF_DATE_KHR";

    case VK_ERROR_INCOMPATIBLE_DISPLAY_KHR:
        return "VK_ERROR_INCOMPATIBLE_DISPLAY_KHR";

    case VK_ERROR_VALIDATION_FAILED_EXT:
        return "VK_ERROR_VALIDATION_FAILED_EXT";

    default:
        return "UNKNOWN_VK_RESULT ("
            + std::to_string(
                static_cast<int>(result)
            )
            + ")";
    }
}