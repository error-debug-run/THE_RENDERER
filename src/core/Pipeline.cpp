#include "../../include/core/Pipeline.hpp"
#include "../../include/log/Logger.hpp"
#include <vector>

Pipeline::Pipeline() = default;
Pipeline::~Pipeline() = default;


bool Pipeline::Create(
	VkDevice device, 
	VkFormat format,
	VkShaderModule vertexShaderModule,
	VkShaderModule fragmentShaderModule
)
{
	Logger::Section("PIPELINE");
	Logger::Info("Creating graphics pipeline with dynamic rendering.");

	m_device = device;

	// Implementation for creating the pipeline
	VkPipelineRenderingCreateInfoKHR renderingInfo{};
	renderingInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO_KHR;
	renderingInfo.colorAttachmentCount = 1;
	renderingInfo.pColorAttachmentFormats = &format;
	renderingInfo.depthAttachmentFormat = VK_FORMAT_UNDEFINED; // idk
	renderingInfo.stencilAttachmentFormat = VK_FORMAT_UNDEFINED; // idk

	VkPipelineShaderStageCreateInfo shaderStages[2]{};
	shaderStages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	shaderStages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
	shaderStages[0].module = vertexShaderModule;
	shaderStages[0].pName = "main";

	shaderStages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	shaderStages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
	shaderStages[1].module = fragmentShaderModule;
	shaderStages[1].pName = "main";


	VkVertexInputBindingDescription vertexBindingDescription{};
	vertexBindingDescription.binding = 0;
	vertexBindingDescription.stride = sizeof(float) * 2; // just position for now
	vertexBindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

	VkVertexInputAttributeDescription vertexAttributeDescriptions{};
	vertexAttributeDescriptions.location = 0;
	vertexAttributeDescriptions.binding = 0;
	vertexAttributeDescriptions.format = VK_FORMAT_R32G32_SFLOAT;
	vertexAttributeDescriptions.offset = 0;
	

	VkPipelineVertexInputStateCreateInfo vertexInputInfo{};
	vertexInputInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
	vertexInputInfo.vertexBindingDescriptionCount = 1;
	vertexInputInfo.pVertexBindingDescriptions = &vertexBindingDescription;
	vertexInputInfo.vertexAttributeDescriptionCount = 1;
	vertexInputInfo.pVertexAttributeDescriptions = &vertexAttributeDescriptions;


	VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
	inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
	inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
	inputAssembly.primitiveRestartEnable = VK_FALSE;


	VkPipelineViewportStateCreateInfo viewportState{};
	viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
	viewportState.viewportCount = 1;
	viewportState.pViewports = nullptr; // or nullptr if dynamic
	viewportState.scissorCount = 1;
	viewportState.pScissors = nullptr;

	std::vector<VkDynamicState> dynamicStates = {
		VK_DYNAMIC_STATE_VIEWPORT,
		VK_DYNAMIC_STATE_SCISSOR
	};

	VkPipelineDynamicStateCreateInfo dynamicState{};
	dynamicState.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
	dynamicState.pNext = nullptr;
	dynamicState.dynamicStateCount = static_cast<uint32_t>(dynamicStates.size());
	dynamicState.pDynamicStates = dynamicStates.data();

	VkPipelineColorBlendAttachmentState colorBlendAttachment{};
	colorBlendAttachment.blendEnable = VK_FALSE;
	colorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;

	VkPipelineColorBlendStateCreateInfo colorBlending{};
	colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
	colorBlending.logicOpEnable = VK_FALSE;
	colorBlending.attachmentCount = 1;
	colorBlending.pAttachments = &colorBlendAttachment;

	VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
	pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
	pipelineLayoutInfo.setLayoutCount = 0; // No descriptor sets for now
	pipelineLayoutInfo.pushConstantRangeCount = 0; // No push constants for now

	VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;

	VkResult layoutResult = vkCreatePipelineLayout(
		device,
		&pipelineLayoutInfo,
		nullptr,
		&pipelineLayout
	);

	if (layoutResult != VK_SUCCESS)
	{
		Logger::Error(
			"Failed to create pipeline layout. VkResult = " +
			std::to_string(layoutResult)
		);
		return false;
	}

	m_pipelineLayout = pipelineLayout;

	VkPipelineMultisampleStateCreateInfo multisampleCreateInfo{};
	multisampleCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
	multisampleCreateInfo.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT; // 1 sample = No MSAA
	multisampleCreateInfo.sampleShadingEnable = VK_FALSE;
	multisampleCreateInfo.minSampleShading = 1.0f;
	multisampleCreateInfo.pSampleMask = nullptr;
	multisampleCreateInfo.alphaToCoverageEnable = VK_FALSE;
	multisampleCreateInfo.alphaToOneEnable = VK_FALSE;


	VkPipelineRasterizationStateCreateInfo rasterizationInfo{};
	rasterizationInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
	rasterizationInfo.depthClampEnable = VK_FALSE;
	rasterizationInfo.rasterizerDiscardEnable = VK_FALSE;
	rasterizationInfo.polygonMode = VK_POLYGON_MODE_FILL;
	rasterizationInfo.lineWidth = 1.0f;
	rasterizationInfo.cullMode = VK_CULL_MODE_BACK_BIT;
	rasterizationInfo.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
	rasterizationInfo.depthBiasEnable = VK_FALSE;

	// Implementaion for creating the graphics pipeline
	VkGraphicsPipelineCreateInfo graphicsInfo{};
	graphicsInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
	graphicsInfo.pNext = &renderingInfo;
	graphicsInfo.renderPass = VK_NULL_HANDLE; // Not used with dynamic rendering
	graphicsInfo.stageCount = 2;
	graphicsInfo.pStages = shaderStages;
	graphicsInfo.pVertexInputState = &vertexInputInfo;
	graphicsInfo.pInputAssemblyState = &inputAssembly;
	graphicsInfo.pViewportState = &viewportState;
	graphicsInfo.pDynamicState = &dynamicState;
	graphicsInfo.pColorBlendState = &colorBlending;
	graphicsInfo.layout = pipelineLayout; // Set the pipeline layout
	graphicsInfo.pMultisampleState = &multisampleCreateInfo;
	graphicsInfo.pRasterizationState = &rasterizationInfo;


	VkPipeline newPipeline = VK_NULL_HANDLE;

	VkResult result = vkCreateGraphicsPipelines(
		device,
		VK_NULL_HANDLE,
		1,
		&graphicsInfo,
		nullptr,
		&newPipeline
	);

	if (result != VK_SUCCESS)
	{
		Logger::Error(
			"Failed to create graphics pipeline. VkResult = " +
			std::to_string(result)
		);

		vkDestroyPipelineLayout(device, pipelineLayout, nullptr);
		return false;
	}

	m_device = device;
	m_pipelineLayout = pipelineLayout;
	m_pipeline = newPipeline;

	Logger::Success("Graphics pipeline created successfully.");
	return true;
}

void Pipeline::Destroy()
{
    if (m_pipeline != VK_NULL_HANDLE)
    {
        vkDestroyPipeline(m_device, m_pipeline, nullptr);
        m_pipeline = VK_NULL_HANDLE;
    }

    if (m_pipelineLayout != VK_NULL_HANDLE)
    {
        vkDestroyPipelineLayout(m_device, m_pipelineLayout, nullptr);
        m_pipelineLayout = VK_NULL_HANDLE;
    }

    Logger::Info("Graphics pipeline resources destroyed.");
}

VkPipeline Pipeline::GetHandle() const
{
	return m_pipeline;
}