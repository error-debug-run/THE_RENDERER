#pragma once

#include "candidatePipeline.hpp"

#include <vulkan/vulkan.h>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>

class PipelineBuilder
{
public:
	bool BuildPipeline(
		PipelineID candidateId,
		VkDevice device,
		VkFormat format,
		VkShaderModule vertexShaderModule,
		VkShaderModule fragmentShaderModule,
		PipelineCandidate& outCandidate
	) const;
};