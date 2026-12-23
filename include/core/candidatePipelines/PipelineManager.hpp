#pragma once 

#include "candidatePipeline.hpp"
#include "../../../include/core/candidatePipelines/PipelineBuilder.hpp"
#include <vulkan/vulkan.h>
#include <unordered_map>

class PipelineManager
{
public:
	bool buildPipeline(PipelineID candidateId,
		VkDevice device,
		VkFormat format, 
		VkShaderModule vertexShaderModule, 
		VkShaderModule fragmentShaderModule, 
		PipelineCandidate& outCandidate);

	bool registerPipeline(PipelineCandidate&& candidate);
	

	PipelineCandidate* GetPipeline(PipelineID id);

	PipelineID generateID();

	void Destroy(PipelineID id);
	void DestroyAll();


private:	
	std::unordered_map<PipelineID, PipelineCandidate> m_candidates;
	PipelineID m_nextPipelineId = 0;
	PipelineBuilder m_builder;
};