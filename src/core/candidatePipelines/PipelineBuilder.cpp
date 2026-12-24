#include "../../../include/core/candidatePipelines/PipelineBuilder.hpp"

// Implementation of the BuildPipeline function 
// This is kinda the same file as the Pipeline.cpp but this is built so that the candidate and the main pipeline be independent of each other. 
// The candidate pipeline is built and destroyed independently of the main pipeline, allowing for more flexibility in managing multiple pipelines.



#include <iostream>
#include <vector>
#include <string>

bool PipelineBuilder::BuildPipeline(
	PipelineID candidateId,
	VkDevice device,
	VkFormat format,
	VkShaderModule vertexShaderModule,
	VkShaderModule fragmentShaderModule,
	PipelineCandidate& outCandidate
) const
{
    if (device == VK_NULL_HANDLE ||
        vertexShaderModule == VK_NULL_HANDLE ||
        fragmentShaderModule == VK_NULL_HANDLE ||
        format == VK_FORMAT_UNDEFINED ||
        candidateId == 0 ||
        !outCandidate.IsEmpty())
    {
		std::cerr << "Any of the required parameters are invalid or the output candidate is already valid.\n";
        return false;
    }

    // All resources remain local until construction succeeds.
    VkPipelineLayout newPipelineLayout = VK_NULL_HANDLE;
    VkPipeline newPipeline = VK_NULL_HANDLE;

    VkPipelineRenderingCreateInfo renderingInfo{};
    renderingInfo.sType =
        VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
    renderingInfo.colorAttachmentCount = 1;
    renderingInfo.pColorAttachmentFormats = &format;
    renderingInfo.depthAttachmentFormat = VK_FORMAT_D32_SFLOAT;
    renderingInfo.stencilAttachmentFormat = VK_FORMAT_UNDEFINED;

    VkPipelineShaderStageCreateInfo shaderStages[2]{};

    shaderStages[0].sType =
        VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    shaderStages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    shaderStages[0].module = vertexShaderModule;
    shaderStages[0].pName = "main";

    shaderStages[1].sType =
        VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    shaderStages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    shaderStages[1].module = fragmentShaderModule;
    shaderStages[1].pName = "main";

    VkVertexInputBindingDescription binding{};
    binding.binding = 0;
    binding.stride = sizeof(float) * 10; //??
    binding.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

    VkVertexInputAttributeDescription attributes[3]{};
    // Location 0: Position (vec3)
    attributes[0].binding = 0;
    attributes[0].location = 0;
    attributes[0].format = VK_FORMAT_R32G32B32A32_SFLOAT;//??
    attributes[0].offset = 0;

    // Location 1: normal (vec3)
    attributes[1].binding = 0;
    attributes[1].location = 1;
    attributes[1].format = VK_FORMAT_R32G32B32A32_SFLOAT;//??
    attributes[1].offset = 12;

    // Location 2: color (vec4)
    attributes[2].binding = 0;
    attributes[2].location = 2;
    attributes[2].format = VK_FORMAT_R32G32B32A32_SFLOAT;//??
    attributes[2].offset = 24;

    VkPipelineVertexInputStateCreateInfo vertexInput{};
    vertexInput.sType =
        VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    vertexInput.vertexBindingDescriptionCount = 1;
    vertexInput.pVertexBindingDescriptions = &binding;
    vertexInput.vertexAttributeDescriptionCount = 3;
    vertexInput.pVertexAttributeDescriptions = attributes;

    VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
    inputAssembly.sType =
        VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    inputAssembly.primitiveRestartEnable = VK_FALSE;

    VkPipelineViewportStateCreateInfo viewportState{};
    viewportState.sType =
        VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewportState.viewportCount = 1;
    viewportState.scissorCount = 1;

    VkDynamicState dynamicStates[] = {
        VK_DYNAMIC_STATE_VIEWPORT,
        VK_DYNAMIC_STATE_SCISSOR
    };

    VkPipelineDynamicStateCreateInfo dynamicState{};
    dynamicState.sType =
        VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    dynamicState.dynamicStateCount = 2;
    dynamicState.pDynamicStates = dynamicStates;

    VkPipelineColorBlendAttachmentState blendAttachment{};
    blendAttachment.blendEnable = VK_FALSE;
    blendAttachment.colorWriteMask =
        VK_COLOR_COMPONENT_R_BIT |
        VK_COLOR_COMPONENT_G_BIT |
        VK_COLOR_COMPONENT_B_BIT |
        VK_COLOR_COMPONENT_A_BIT;

    VkPipelineColorBlendStateCreateInfo colorBlending{};
    colorBlending.sType =
        VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    colorBlending.attachmentCount = 1;
    colorBlending.pAttachments = &blendAttachment;

    VkPipelineMultisampleStateCreateInfo multisampling{};
    multisampling.sType =
        VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    VkPipelineRasterizationStateCreateInfo rasterization{};
    rasterization.sType =
        VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterization.depthClampEnable = VK_FALSE;
    rasterization.rasterizerDiscardEnable = VK_FALSE;
    rasterization.polygonMode = VK_POLYGON_MODE_FILL;
    rasterization.lineWidth = 1.0f;
    rasterization.cullMode = VK_CULL_MODE_NONE;
    // Preserve the front-face setting that currently works
    // in your renderer. Adjust if your viewport convention differs.
    rasterization.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    rasterization.depthBiasEnable = VK_FALSE;

    VkPushConstantRange pushConstantRange{};
    pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT; 
    pushConstantRange.offset = 0;               
    pushConstantRange.size = 2 * sizeof(glm::mat4); 

    //VkDescriptorSetLayoutBinding camBinding{};
    //camBinding.binding = 0;
    //camBinding.descriptorCount = 1;
    //camBinding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    //camBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;

    //VkDescriptorSetLayoutCreateInfo descSetLayoutInfo{};
    //descSetLayoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    //descSetLayoutInfo.flags = 0;
    //descSetLayoutInfo.bindingCount = 1;
    //descSetLayoutInfo.pBindings = &camBinding;
    //VkDescriptorSetLayout descSetLayout;
    //vkCreateDescriptorSetLayout(device, &descSetLayoutInfo, nullptr, &descSetLayout);

    VkPipelineLayoutCreateInfo layoutInfo{};
    layoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layoutInfo.pushConstantRangeCount = 1;
    layoutInfo.pPushConstantRanges = &pushConstantRange;
    layoutInfo.setLayoutCount = 0;
    layoutInfo.pSetLayouts = nullptr;

    VkResult result = vkCreatePipelineLayout(
        device,
        &layoutInfo,
        nullptr,
        &newPipelineLayout
    );
        
    if (result != VK_SUCCESS)
    {
        std::cerr << "PipelineBuilder: layout creation failed: "
            << result << '\n';
        return false;
    }

    VkPipelineDepthStencilStateCreateInfo depthInfo{};
    depthInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    depthInfo.depthTestEnable = VK_TRUE;
    depthInfo.depthWriteEnable = VK_TRUE;
    depthInfo.depthCompareOp = VK_COMPARE_OP_LESS;

    VkGraphicsPipelineCreateInfo pipelineInfo{};
    pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipelineInfo.pNext = &renderingInfo;
    pipelineInfo.renderPass = VK_NULL_HANDLE;
    pipelineInfo.stageCount = 2;
    pipelineInfo.pStages = shaderStages;
    pipelineInfo.pVertexInputState = &vertexInput;
    pipelineInfo.pInputAssemblyState = &inputAssembly;
    pipelineInfo.pViewportState = &viewportState;
    pipelineInfo.pDynamicState = &dynamicState;
    pipelineInfo.pColorBlendState = &colorBlending;
    pipelineInfo.pMultisampleState = &multisampling;
    pipelineInfo.pRasterizationState = &rasterization;
    pipelineInfo.pDepthStencilState = &depthInfo;
    pipelineInfo.layout = newPipelineLayout;

    result = vkCreateGraphicsPipelines(
        device,
        VK_NULL_HANDLE,
        1,
        &pipelineInfo,
        nullptr,
        &newPipeline
    );

    if (result != VK_SUCCESS)
    {
        std::cerr << "PipelineBuilder: graphics pipeline creation failed: "
            << result << '\n';

        vkDestroyPipelineLayout(device, newPipelineLayout, nullptr);
        return false;
    }

	// Commit only after both Vulkan objects exist # Pipeline and PipelineLayout
    outCandidate.id = candidateId;
    outCandidate.device = device;
    outCandidate.pipeline = newPipeline;
    outCandidate.pipelineLayout = newPipelineLayout;

    return true;
}