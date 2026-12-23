#pragma once

#include "vk_mem_alloc.h"

#include <vulkan/vulkan.h>

#include "../window/Window.hpp"
#include "../core/Instance.hpp"
#include "../core/Surface.hpp"
#include "../core/PhysicalDevice.hpp"
#include "../core/DebugMessenger.hpp"
#include "../core/LogicalDevice.hpp"
#include "../core/Swapchain.hpp"
#include "../core/CommandPool.hpp"
#include "../core/CommandBuffer.hpp"
#include "../log/Logger.hpp"
#include "../core/Pipeline.hpp"
#include "../core/SyncObjects.hpp"
#include "../renderer/ShaderDeps/ShaderCompiler.hpp"
#include "../renderer/ShaderDeps/ShaderModule.hpp"
#include "../renderer/ShaderDeps/ShaderSource.hpp"
#include "../core/candidatePipelines/PipelineManager.hpp"
#include "../core/scene/SceneManager.hpp"
#include "../core/scene/Scene.hpp"
#include "../renderer/Allocations/VertexBuffer.hpp"
#include "../renderer/Allocations/memAllocator.hpp"


class Renderer 
{
public:
	Renderer();
	~Renderer();

	bool Create(const Window& window);
	void DrawFrame();
	void Destroy();
	bool SetActiveScene(SceneID sceneID);
	VkFormat FindDepthFormat(VkPhysicalDevice phys);
	uint32_t FindMemoryType(VkPhysicalDevice phys, uint32_t typeBits, VkMemoryPropertyFlags properties);

private:
	Instance m_instance;
	Surface m_surface;
	DebugMessenger m_debugMessenger;
	PhysicalDevice m_physicalDevice;
	LogicalDevice m_logicalDevice;
	Swapchain m_swapchain;
	CommandPool m_commandPool;
	CommandBuffer m_commandBuffer;
	Pipeline m_pipeline;
	SyncObjects m_syncObjects;
	ShaderCompiler m_shaderCompiler;
	ShaderModule m_vertexShader;
	ShaderModule m_fragmentShader;
	VertexBuffer m_vertexBuffer;
	memAllocator m_allocator;
	PipelineManager m_pipelineManager;
	SceneManager m_sceneManager;
	//--------TEST-----------------
	Scene m_activeScene;
	PipelineID m_testPipelineID = 0;
	SceneID m_testSceneID = 0;
	SceneID m_activeSceneID = 0;
};