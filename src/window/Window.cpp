#include "../../include/window/Window.hpp"

#include <GLFW/glfw3.h>
#include <iostream>
#include "../../include/log/Logger.hpp"

Window::Window() = default;

Window::~Window()
{
    Destroy();
}

bool Window::Create(
    int width,
    int height,
    const char* title
)
{


    Logger::Section("WINDOW");

    Logger::Info(
        "Creating window"
    );

    Logger::Info(
        "Title: " +
        std::string(title)
    );

    Logger::Info(
        "Size: " +
        std::to_string(width) +
        "x" +
        std::to_string(height)
    );


    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW.\n";
        return false;
    }

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    m_window = glfwCreateWindow(
        width,
        height,
        title,
        nullptr,
        nullptr
    );

    if (m_window == nullptr)
    {
        const char* description = nullptr;
        int code = glfwGetError(&description);

        std::cerr << "glfwCreateWindow() returned nullptr\n";
        std::cerr << "GLFW Error " << code << ": "
            << (description ? description : "Unknown")
            << '\n';

        glfwTerminate();
        return false;
    }

    Logger::Success(
        "GLFW window created"
    );

    Logger::Info(
        "Handle: " +
        std::to_string(
            reinterpret_cast<uintptr_t>(m_window)
        )
    );

    return true;
}

void Window::Destroy()
{
    if (m_window)
    {
        Logger::Info(
            "Destroying window"
        );

        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }
    
    Logger::Success(
        "GLFW terminated"
    );

    glfwTerminate();
}

bool Window::ShouldClose() const
{
    return glfwWindowShouldClose(m_window);
}

void Window::PollEvents() const
{
    glfwPollEvents();
}

GLFWwindow* Window::GetHandle() const
{
    return m_window;
}