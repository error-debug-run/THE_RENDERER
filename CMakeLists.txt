cmake_minimum_required(VERSION 3.25)

cmake_policy(SET CMP0091 NEW)

set(CMAKE_MSVC_RUNTIME_LIBRARY
    "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
)

project(THE_RENDERER LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Vulkan REQUIRED)

set(SHADERC_SKIP_TESTS ON CACHE BOOL "" FORCE)
set(SHADERC_SKIP_EXAMPLES ON CACHE BOOL "" FORCE)


set(SHADERC_ENABLE_SHARED_CRT ON CACHE BOOL
    "Use the shared CRT instead of the static CRT" FORCE)

add_subdirectory(third_party/glfw)
add_subdirectory(third_party/shaderc)

# Fetch dependencies
include(FetchContent)

# GLM
FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG        1.0.1
)
FetchContent_MakeAvailable(glm)

# VMA
FetchContent_Declare(
        vma
        GIT_REPOSITORY https://github.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator.git
        GIT_TAG        v3.1.0
)
FetchContent_MakeAvailable(vma)

add_executable(THE_RENDERER


    main.cpp

    src/core/Instance.cpp
    src/core/ValidationLayers.cpp
    src/window/Window.cpp
    src/core/DebugMessenger.cpp
    src/core/Surface.cpp
    src/core/PhysicalDevice.cpp
    src/core/SwapChain.cpp
    src/core/LogicalDevice.cpp
    src/core/CommandPool.cpp
    src/core/CommandBuffer.cpp
    src/core/Pipeline.cpp
    src/core/SyncObjects.cpp
    src/log/Logger.cpp
    src/renderer/Renderer.cpp


    src/renderer/ShaderDeps/ShaderCompiler.cpp
    src/renderer/ShaderDeps/ShaderModule.cpp
    src/renderer/ShaderDeps/ShaderSource.cpp
    src/renderer/Allocations/VertexBuffer.cpp
    src/renderer/Allocations/memAllocator.cpp
    src/core/candidatePipelines/PipelineManager.cpp
    src/core/candidatePipelines/PipelineBuilder.cpp
    src/core/scene/SceneManager.cpp
 "src/geometry/Sphere/SphereGenerator.cpp" "include/geometry/UniversalConstants.hpp" "src/renderer/Allocations/IndexBuffer.cpp" "src/renderer/Loaders/VertexLoader.cpp" "src/renderer/Loaders/IndexLoader.cpp" "src/renderer/Loaders/SceneObjectLoader.cpp" "src/geometry/shaderGenerator/glslvertGenerator.cpp" "src/geometry/shaderGenerator/glslfragGenerator.cpp" "src/geometry/shaderGenerator/shaderGenerator.cpp")

target_link_libraries(THE_RENDERER
    PRIVATE
        glfw
        Vulkan::Vulkan
        shaderc
        GPUOpen::VulkanMemoryAllocator
        glm
)