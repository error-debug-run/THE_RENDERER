#define VMA_IMPLEMENTATION
#include "vk_mem_alloc.h"

#include "include/window/Window.hpp"
#include "include/core/Instance.hpp"
#include "include/core/Surface.hpp"
#include "include/core/PhysicalDevice.hpp"
#include "include/core/DebugMessenger.hpp"
#include "include/core/LogicalDevice.hpp"
#include "include/core/Swapchain.hpp"
#include "include/core/CommandPool.hpp"
#include "include/core/CommandBuffer.hpp"
#include "include/renderer/Renderer.hpp"
#include "include/log/Logger.hpp"

#include <iostream>

#include "include/renderer/ShaderDeps/ShaderCompiler.hpp"
#include <fstream>
#include <sstream>



int main()
{

	//TestShaderCompiler();

    Logger::Info("Renderer Starting.");

    Window window;

    if (!window.Create(
        1280,
        720,
        "THE_NEW_RENDERER"
    ))
    {
        return -1;
    }

    Renderer renderer;

    if (!renderer.Create(window))
    {
        return -1;
    }

    while (!window.ShouldClose())
    {
        window.PollEvents();
        renderer.DrawFrame();
    }

    renderer.Destroy();



    return 0;
}