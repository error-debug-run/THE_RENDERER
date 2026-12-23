#pragma once

struct GLFWwindow;

class Window
{
public:
    Window();
    ~Window();

    bool Create(int width, int height, const char* title);
    void Destroy();

    bool ShouldClose() const;
    void PollEvents() const;

    GLFWwindow* GetHandle() const;

private:
    GLFWwindow* m_window = nullptr;
};