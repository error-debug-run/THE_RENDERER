#include "../../include/renderer/Renderer.hpp"
#include "../../include/window/Window.hpp"
#include "../../include/core/Instance.hpp"
#include "../../include/core/Surface.hpp"
#include "../../include/core/PhysicalDevice.hpp"
#include "../../include/core/DebugMessenger.hpp"
#include "../../include/core/LogicalDevice.hpp"
#include "../../include/core/Swapchain.hpp"
#include "../../include/core/CommandPool.hpp"
#include "../../include/core/CommandBuffer.hpp"
#include "../../include/log/Logger.hpp"
#include "../../include/core/Pipeline.hpp"
#include "../../include/core/SyncObjects.hpp"
#include "../../include/core/scene/SceneObjects.hpp"
#include "../../include/core/scene/Scene.hpp"
#include "../../include/renderer/ShaderDeps/ShaderCompiler.hpp"
#include "../../include/renderer/ShaderDeps/ShaderModule.hpp"
#include "../../include/renderer/ShaderDeps/ShaderSource.hpp"
#include "../../include/renderer/Allocations/VertexBuffer.hpp"
#include "../../include/renderer/Allocations/memAllocator.hpp"
#include "../../include/geometry/sphere/SphereGenerator.hpp"
#include "../../include/renderer/Loaders/SceneObjectLoader.hpp"
#include "../../include/geometry/shaderGenerator/shaderGenerator.hpp"

#include <vulkan/vulkan.h>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>
#include <format>
#include <string>
#include <array>


Renderer::Renderer() = default;
Renderer::~Renderer() = default;

VkFormat Renderer::FindDepthFormat(VkPhysicalDevice phys)
{
    VkFormat candidates[] = {
        VK_FORMAT_D32_SFLOAT,
        VK_FORMAT_D32_SFLOAT_S8_UINT,
        VK_FORMAT_D24_UNORM_S8_UINT
    };
    for (VkFormat f : candidates) {
        VkFormatProperties props;
        vkGetPhysicalDeviceFormatProperties(phys, f, &props);
        if (props.optimalTilingFeatures & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT)
            return f;
    }
    throw std::runtime_error("No supported depth format");
}

uint32_t Renderer::FindMemoryType(VkPhysicalDevice phys, uint32_t typeBits, VkMemoryPropertyFlags properties)
{
    VkPhysicalDeviceMemoryProperties memProps;
    vkGetPhysicalDeviceMemoryProperties(phys, &memProps);

    for (uint32_t i = 0; i < memProps.memoryTypeCount; i++) {
        bool allowed = typeBits & (1u << i);
        bool hasProps = (memProps.memoryTypes[i].propertyFlags & properties) == properties;
        if (allowed && hasProps)
            return i;
    }

    throw std::runtime_error("Failed to find suitable memory type");
}

bool Renderer::Create(const Window& window)
{
    if (!m_instance.Create())
    {
        std::cerr << "Failed to create Vulkan instance.\n";
        return false;
    }

    

    if (!m_surface.Create(m_instance.GetHandle(), window.GetHandle()))
    {
        std::cerr << "Failed to create window surface.\n";
        return false;
    }


    

    if (!m_debugMessenger.Create(m_instance.GetHandle()))
    {
        std::cerr << "Failed to create debug messenger.\n";
        return false;
    }

    

    if (!m_physicalDevice.Pick(
        m_instance.GetHandle(),
        m_surface.GetHandle()
    ))
    {
        std::cerr << "Failed to find suitable physical device.\n";
        return false;
    }

    QueueFamilyIndices queueFamilies =
        m_physicalDevice.GetQueueFamilyIndices(
            m_surface.GetHandle()
        );

    

    if (!m_logicalDevice.Create(
        m_physicalDevice.GetHandle(),
        queueFamilies.graphicsFamily.value(),
        queueFamilies.presentFamily.value()
    ))
    {
        std::cerr << "Failed to create logical device.\n";
        return false;
    }


    if (!m_swapchain.Create(
        m_logicalDevice.GetHandle(),
        m_physicalDevice.GetHandle(),
        m_surface.GetHandle(),
        window.GetHandle(),
        queueFamilies.graphicsFamily.value(),
        queueFamilies.presentFamily.value()
    ))
    {
        std::cerr << "Failed to create swapchain.\n";
        return false;
    }
    

    if (!m_allocator.Create(m_logicalDevice.GetHandle(), m_physicalDevice.GetHandle(), m_instance.GetHandle()))
    {
        std::cerr << "Failed to create memory allocator.\n";
        return false;
    }


    /* INSTEAD OF THIS

    file = gettheSceneFIle();

    SCF.redererParser(file);
    */


	//-----------------------------TEST FOR NOW---------------------------------

    shaderGenerator::generate3DShader("testSphere");

    std::string testvert;
    std::string testfrag;
    std::vector<uint32_t> testvertSPIRV;
    std::vector<uint32_t> testfragSPIRV;

    if (!ShaderSource::Load(
        "D:/SHADERS/vertexShaders/testSphere.vert",
        testvert)
        ) {
        std::cerr << "failedvertbuffer!\n";
    }
    if (!ShaderSource::Load(
        "D:/SHADERS/fragmentShaders/testSphere.frag",
        testfrag)
        ) {
        std::cerr << "failedfragbuffer!\n";
    }

    if (!m_shaderCompiler.CompileShader(testvert, ShaderStage::Vertex, testvertSPIRV)) { std::cerr << "failedcompile!"; }
    if (!m_shaderCompiler.CompileShader(testfrag, ShaderStage::Fragment, testfragSPIRV)) { std::cerr << "failedfragcompile"; }

    if (!m_vertexShader.Create(m_logicalDevice.GetHandle(), testvertSPIRV)) { std::cerr << "Failed to create vertex shader module.\n"; return false; }
    if (!m_fragmentShader.Create(m_logicalDevice.GetHandle(), testfragSPIRV)) { std::cerr << "Failed to create fragment shader module.\n"; return false; }

    PipelineCandidate testPipeline;

    m_testPipelineID = m_pipelineManager.generateID();

    if (!m_pipelineManager.buildPipeline(
        m_testPipelineID,
        m_logicalDevice.GetHandle(),
        m_swapchain.GetImageFormat(),
        m_vertexShader.GetHandle(),
        m_fragmentShader.GetHandle(),
        testPipeline))
    {
        Logger::Error("Failed to build candidate pipeline.");
        return false;
    }

    Logger::Success("Candidate pipeline built.");

    if (!m_pipelineManager.registerPipeline(std::move(testPipeline)))
    {
        Logger::Error("Failed to register candidate pipeline.");
        return false;
    }

    Logger::Success("Candidate pipeline registered.");

    
	//making the sphere for radius 5.0f, 8 segments and 8 rings
    std::array<float, 4> red = { 1.0f, 0.0f, 0.0f, 1.0f };
    std::array<float, 4> green = { 0.0f, 1.0f, 0.0f, 1.0f };
	Mesh testSphere = SphereGenerator::generateSphere(5.0f, 30, 30, red);
    Mesh testSphere2 = SphereGenerator::generateSphere(3.0f, 30, 30, green);
    SceneObjectID testID = 1;
    SceneObjectID testID2 = 2;
    PipelineID testPipelineID = 1;
    GPUMesh testGPUSphere;
    SceneObjectLoader::LoadSceneObject(m_allocator.GetHandle(), testSphere, testGPUSphere);
    GPUMesh testGPUSphere2;
    SceneObjectLoader::LoadSceneObject(m_allocator.GetHandle(), testSphere2, testGPUSphere2);
    Transform testTransform{
        .position = {0.0f, 2.0f, 0.0f},
        .rotation = {1.0f, 0.0f, 0.0f, 0.0f},
        .scale = {1.0f, 1.0f, 1.0f}
    };
    Transform testTransform2{
        .position = { 0.0f, 7.0f, 0.0f },
        .rotation = { 1.0f, 0.0f, 0.0f, 0.0f },
        .scale = { 1.0f, 1.0f, 1.0f }
    };
    SceneObject sphereObject{
        .objectId = testID,
        .pipelineId = testPipelineID,
        .so_mesh = testSphere,
        .so_gpuMesh = std::move(testGPUSphere),
        .so_transform = testTransform
    };
    SceneObject sphereObject2{
        .objectId = testID2,
        .pipelineId = testPipelineID,
        .so_mesh = testSphere2,
        .so_gpuMesh = std::move(testGPUSphere2),
        .so_transform = testTransform2

    };

    Scene testScene;
    testScene.sceneId = 1;
    testScene.sceneObjects.push_back(std::move(sphereObject)); 
    testScene.sceneObjects.push_back(std::move(sphereObject2));

    m_activeScene = std::move(testScene);

	//-----------------------------TEST FOR NOW---------------------------------


    
    if (!m_commandPool.Create(
        m_logicalDevice.GetHandle(),
        queueFamilies.graphicsFamily.value()
    ))
    {
        std::cerr << "Failed to create command pool.\n";
        return false;
    }

    if (!m_commandBuffer.Create(
        m_logicalDevice.GetHandle(),
        m_commandPool.GetHandle(),
        static_cast<uint32_t>(
            m_swapchain.GetImages().size()
            )
    ))
    {
        std::cerr << "Failed to create command buffers.\n";
        return false;
    }

    if (!m_syncObjects.Create(
        m_logicalDevice.GetHandle(),
        static_cast<uint32_t>(
            m_swapchain.GetImages().size()
        )
    ))
    {
        std::cerr << "Failed to create SyncObjects. \n";
        return false;
    };



    //PipelineCandidate candidate;

    //m_testPipelineID = m_pipelineManager.generateID();

    //if (!m_pipelineManager.buildPipeline(
    //    m_testPipelineID,
    //    m_logicalDevice.GetHandle(),
    //    m_swapchain.GetImageFormat(),
    //    m_vertexShader.GetHandle(),
    //    m_fragmentShader.GetHandle(),
    //    candidate))
    //{
    //    Logger::Error("Failed to build candidate pipeline.");
    //    return false;
    //}

    //Logger::Success("Candidate pipeline built.");

    //if (!m_pipelineManager.registerPipeline(std::move(candidate)))
    //{
    //    Logger::Error("Failed to register candidate pipeline.");
    //    return false;
    //}

    //Logger::Success("Candidate pipeline registered.");




    return true;
};

void Renderer::Destroy()
{
	// Wait for the device to be idle before destroying resources so that it doesn't throw errors about resources being in use.
	VkDevice device = m_logicalDevice.GetHandle();
	vkDeviceWaitIdle(device);

	m_sceneManager.destroyAllScenes();
    m_pipelineManager.DestroyAll();
    m_commandBuffer.Destroy(m_logicalDevice.GetHandle(), m_commandPool.GetHandle());
    m_commandPool.Destroy(m_logicalDevice.GetHandle());
	m_syncObjects.Destroy();
	m_pipeline.Destroy();
    m_vertexShader.Destroy();
    m_fragmentShader.Destroy();
    m_swapchain.Destroy();
	m_vertexBuffer.Destroy();
	m_allocator.Destroy();
    m_logicalDevice.Destroy();
    m_physicalDevice.~PhysicalDevice();
    m_debugMessenger.Destroy(m_instance.GetHandle());
    m_surface.Destroy(m_instance.GetHandle());    
};


void Renderer::DrawFrame()
    {

        /*
        - imageIndex: identifies the acquired swapchain image and its command buffer.
        - inFlight  : identifies the submission whose completion you're waiting for.
        */

	    Logger::Section("DRAW FRAME");

        VkDevice device = m_logicalDevice.GetHandle();
        VkFence inFlight = m_syncObjects.GetInFlight();

        // 1. Wait for the previous frame to finish
        vkWaitForFences(
            device,
            1,
            &inFlight,
            VK_TRUE,
            UINT64_MAX
        );

        // 2. Acquire the next swapchain image
        uint32_t imageIndex = 0;

        VkResult result = vkAcquireNextImageKHR(
            device,
            m_swapchain.GetHandle(),
            UINT64_MAX,
            m_syncObjects.GetImageAvailable(),
            VK_NULL_HANDLE,
            &imageIndex
        );

        bool recreateAfterPresent = false;

        if (result == VK_ERROR_OUT_OF_DATE_KHR)
        {
            m_swapchain.RecreateSwapchain();
            return;
        }
        else if (result == VK_SUBOPTIMAL_KHR)
        {
            recreateAfterPresent = true;
        }
        else if (result != VK_SUCCESS)
        {
            throw std::runtime_error("Failed to acquire swap chain image!");
        }
        
    

        // 3. Record command buffer
        if (!m_commandBuffer.Begin(imageIndex))
        {
            Logger::Error("Failed to begin command buffer.");
            return;
        }

        VkCommandBuffer commandBuffer =
            m_commandBuffer.GetBuffer()[imageIndex];

	    if (commandBuffer == VK_NULL_HANDLE)
	    {
		    Logger::Error("Command buffer is null.");
		    return;
	    }

        VkImageMemoryBarrier2 barrier{};
        barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
        barrier.srcStageMask                    = VK_PIPELINE_STAGE_NONE;
        barrier.srcAccessMask                   = VK_ACCESS_2_NONE;
        barrier.dstStageMask                    = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
        barrier.dstAccessMask                   = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
        barrier.oldLayout                       = VK_IMAGE_LAYOUT_UNDEFINED;
        barrier.newLayout                       = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        barrier.image                           = m_swapchain.GetImages()[imageIndex];
        barrier.subresourceRange.aspectMask     = VK_IMAGE_ASPECT_COLOR_BIT;
        barrier.subresourceRange.baseMipLevel   = 0;
        barrier.subresourceRange.levelCount     = 1;
        barrier.subresourceRange.baseArrayLayer = 0;
        barrier.subresourceRange.layerCount     = 1;
        barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;

	
        VkImageView imageView = m_swapchain.GetImageViews()[imageIndex];
        
        VkClearValue clearColor{};
        clearColor = {0.0f, 0.0f, 0.0f, 1.0f};
        	
        VkRenderingAttachmentInfo colorAttachment{};
	    colorAttachment.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
	    colorAttachment.imageView = imageView;
	    colorAttachment.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
	    colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	    colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        colorAttachment.clearValue = clearColor;
    

        VkImageView depthImageView = VK_NULL_HANDLE;

        VkImage depthImage;

        VkFormat depthFormat = Renderer::FindDepthFormat(m_physicalDevice.GetHandle());

        VkImageCreateInfo imageInfo{};
        imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        imageInfo.imageType = VK_IMAGE_TYPE_2D;
        imageInfo.format = depthFormat;
        imageInfo.extent = { m_swapchain.GetExtent().width, m_swapchain.GetExtent().height, 1};
        imageInfo.mipLevels = 1;
        imageInfo.arrayLayers = 1;
        imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;      // must match your color attachment
        imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        imageInfo.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
        imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        vkCreateImage(device, &imageInfo, nullptr, &depthImage);

        VkMemoryRequirements req;
        vkGetImageMemoryRequirements(m_logicalDevice.GetHandle(), depthImage, &req);

        VkMemoryAllocateInfo alloc{ VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
        alloc.allocationSize = req.size;
        alloc.memoryTypeIndex = FindMemoryType(m_physicalDevice.GetHandle(), req.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        VkDeviceMemory depthMemory;
        vkAllocateMemory(device, &alloc, nullptr, &depthMemory);
        vkBindImageMemory(device, depthImage, depthMemory, 0);

        VkImageMemoryBarrier2 depthBarrier{};
        depthBarrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
        depthBarrier.srcStageMask = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
        depthBarrier.srcAccessMask = VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
        depthBarrier.dstStageMask = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
        depthBarrier.dstAccessMask = VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT;
        depthBarrier.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        depthBarrier.newLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;
        depthBarrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        depthBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        depthBarrier.image = depthImage;   
        depthBarrier.subresourceRange = { VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, 1 };

        VkImageMemoryBarrier2 Ibarriers[] = { barrier, depthBarrier };

        VkDependencyInfo dependencyInfo{};
        dependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
        dependencyInfo.imageMemoryBarrierCount = 2;
        dependencyInfo.pImageMemoryBarriers = Ibarriers;

        vkCmdPipelineBarrier2(commandBuffer, &dependencyInfo);

        VkImageViewCreateInfo imageViewInfo{};
        imageViewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        imageViewInfo.image = depthImage;
        imageViewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        imageViewInfo.format = depthFormat;
        imageViewInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
        imageViewInfo.subresourceRange.baseMipLevel = 0;
        imageViewInfo.subresourceRange.levelCount = 1;
        imageViewInfo.subresourceRange.baseArrayLayer = 0;
        imageViewInfo.subresourceRange.layerCount = 1;

        if (vkCreateImageView(m_logicalDevice.GetHandle(), &imageViewInfo, nullptr, &depthImageView) != VK_SUCCESS) 
        {
            std::cerr << "Failed to create depthImageView";
        }

        VkRenderingAttachmentInfo depthAttachment{};
        depthAttachment.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
        depthAttachment.imageView = depthImageView;   
        depthAttachment.imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;
        depthAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        depthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        depthAttachment.clearValue.depthStencil = { 1.0f, 0 };
        

    
        VkRenderingInfo renderingInfo{};
        renderingInfo.sType = VK_STRUCTURE_TYPE_RENDERING_INFO;
        renderingInfo.renderArea.offset = { 0, 0 };
        renderingInfo.renderArea.extent = m_swapchain.GetExtent();
        renderingInfo.layerCount = 1;
        renderingInfo.colorAttachmentCount = 1;
        renderingInfo.pColorAttachments = &colorAttachment;
		renderingInfo.pDepthAttachment = &depthAttachment;

        vkCmdBeginRendering(
            commandBuffer,
            &renderingInfo
        );


        VkExtent2D extent = m_swapchain.GetExtent();

        VkViewport viewport{};
        viewport.x = 0.0f;
        viewport.y = static_cast<float>(extent.height);
        viewport.width = static_cast<float>(extent.width);
        viewport.height = -static_cast<float>(extent.height);
        viewport.minDepth = 0.0f;
        viewport.maxDepth = 1.0f;

        VkRect2D scissor{};
        scissor.offset = { 0, 0 };
        scissor.extent = extent;


        Logger::Info("Viewport: " +
             std::to_string(extent.width) + " x " +
             std::to_string(extent.height));

        vkCmdSetViewport(
            commandBuffer,
            0,
            1,
            &viewport
        );
        
        vkCmdSetScissor(
            commandBuffer,
            0,
            1,
            &scissor
        );

        
		//-----------------------------------TEST FOR NOW-----------------------------------

        
        VkPipeline bound = VK_NULL_HANDLE;

        for (const SceneObject& obj : m_activeScene.sceneObjects) 
        {
            //Logger::Info();
            
			PipelineCandidate* p = m_pipelineManager.GetPipeline(obj.pipelineId);
			if (!p || p->pipeline == VK_NULL_HANDLE)
			{
				Logger::Error("Pipeline not found for object.");
				continue;
			}
            if (p->pipeline != bound) {
                vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, p->pipeline);
                bound = p->pipeline;
            }
            //vkCmdBindDescriptorSets(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, p->pipelineLayout, );
            VkBuffer verteksBuffer = obj.so_gpuMesh.vertexBuffer.GetHandle();
            VkDeviceSize offset = 0;
            vkCmdBindVertexBuffers(commandBuffer, 0, 1, &verteksBuffer, &offset);
            VkBuffer indeksBuffer = obj.so_gpuMesh.indexBuffer.GetHandle();
            vkCmdBindIndexBuffer(commandBuffer, indeksBuffer, 0, VK_INDEX_TYPE_UINT32);
            glm::mat4 model = obj.so_transform.GetMatrix();
            glm::mat4 view = glm::lookAt(
                glm::vec3(0.0f, 4.0f, 20.0f), // Camera back at Z = 20 looking at the spheres
                glm::vec3(0.0f, 4.0f, 0.0f),  // Look at midpoint between Y=2 and Y=7
                glm::vec3(0.0f, 1.0f, 0.0f)   // +Y is up (matches your negative viewport height)
            );
            glm::mat4 proj = glm::perspective(
                glm::radians(45.0f),
                static_cast<float>(extent.width) / static_cast<float>(extent.height),
                0.1f,
                100.0f
            );

            struct PushConstants {
                glm::mat4 model;
                glm::mat4 viewProj;
            };

            PushConstants pc{};
            pc.model = model;              
            pc.viewProj = proj * view;
            vkCmdPushConstants(commandBuffer, p->pipelineLayout, VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT,0, sizeof(pc), &pc);
            vkCmdDrawIndexed(commandBuffer, obj.so_gpuMesh.indexCount, 1, 0, 0, 0);
        };


		//-----------------------------------TEST FOR NOW-----------------------------------

        vkCmdEndRendering(commandBuffer);


	    VkImageMemoryBarrier2 barrierEnd{};
        barrierEnd.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
        barrierEnd.srcStageMask                    = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
        barrierEnd.srcAccessMask                   = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
        barrierEnd.dstStageMask                    = VK_PIPELINE_STAGE_2_NONE;
        barrierEnd.dstAccessMask                   = VK_ACCESS_2_NONE;
        barrierEnd.oldLayout                       = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        barrierEnd.newLayout                       = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        barrierEnd.image                           = m_swapchain.GetImages()[imageIndex];
        barrierEnd.subresourceRange.aspectMask     = VK_IMAGE_ASPECT_COLOR_BIT;
        barrierEnd.subresourceRange.baseMipLevel   = 0;
        barrierEnd.subresourceRange.levelCount     = 1;
        barrierEnd.subresourceRange.baseArrayLayer = 0;
        barrierEnd.subresourceRange.layerCount     = 1;
        barrierEnd.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrierEnd.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;

    
	    VkDependencyInfo dependencyInfoEnd{};
	    dependencyInfoEnd.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
	    dependencyInfoEnd.imageMemoryBarrierCount = 1;
	    dependencyInfoEnd.pImageMemoryBarriers = &barrierEnd;


	    vkCmdPipelineBarrier2(
		    commandBuffer,
		    &dependencyInfoEnd
	    );


   

        if (!m_commandBuffer.End(imageIndex))
        {
            Logger::Error("Failed to end command buffer.");
            return;
        }

        // 5. Submit command buffer
        VkSemaphore waitSemaphores[] = {
            m_syncObjects.GetImageAvailable()
        };

        VkPipelineStageFlags waitStages[] = {
            VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT
        };

        VkSemaphore signalSemaphores[] = {
            m_syncObjects.GetRenderFinished(imageIndex)
        };

        vkResetFences(
            device,
            1,
            &inFlight
        );

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.waitSemaphoreCount = 1;
        submitInfo.pWaitSemaphores = waitSemaphores;
        submitInfo.pWaitDstStageMask = waitStages;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &commandBuffer;
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.pSignalSemaphores = signalSemaphores;

        result = vkQueueSubmit(
            m_logicalDevice.getGraphicsQueue(),
            1,
            &submitInfo,
            m_syncObjects.GetInFlight()
        );

        if (result != VK_SUCCESS)
        {
            Logger::Error("Failed to submit command buffer.");
            return;
        }

        // 6. Present the rendered image
        VkSwapchainKHR swapchains[] = {
            m_swapchain.GetHandle()
        };

        VkPresentInfoKHR presentInfo{};
        presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

        presentInfo.waitSemaphoreCount = 1;
        presentInfo.pWaitSemaphores = signalSemaphores;

        presentInfo.swapchainCount = 1;
        presentInfo.pSwapchains = swapchains;
        presentInfo.pImageIndices = &imageIndex;

        result = vkQueuePresentKHR(
            m_logicalDevice.getPresentQueue(),
            &presentInfo
        );

        if (result == VK_ERROR_OUT_OF_DATE_KHR ||
            result == VK_SUBOPTIMAL_KHR ||
            recreateAfterPresent)
        {
            m_swapchain.RecreateSwapchain();
        }
        else if (result != VK_SUCCESS)
        {
            Logger::Error("Failed to present swapchain image.");
        }
    }