#include "../../../include/core/candidatePipelines/PipelineManager.hpp"

#include "../../../include/log/Logger.hpp"

#include <iostream>
#include <format>

bool PipelineManager::buildPipeline(PipelineID candidateId, //add this in renderer.cpp as [  id = m_pipelineManager.generateID() ]
	VkDevice device,
	VkFormat format,
	VkShaderModule vertexShaderModule,
	VkShaderModule fragmentShaderModule,
	PipelineCandidate& outCandidate)
{
	Logger::Section("PipelineManager");
	Logger::Info("Building pipeline for candidate ID: " + std::to_string(candidateId));
	// Implementation of the buildPipeline function
	// This function is responsible for building a Vulkan pipeline based on the provided parameters.
	// It returns a VkPipeline handle if successful, or VK_NULL_HANDLE if any error occurs.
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
	if (!m_builder.BuildPipeline(candidateId, device, format, vertexShaderModule, fragmentShaderModule, outCandidate))
	{
		Logger::Error("Failed to build pipeline.");
		return false;
	}
	Logger::Info("Successfully built pipeline for candidate ID: " + std::to_string(candidateId));
	return true;
}

bool PipelineManager::registerPipeline(PipelineCandidate&& candidate)
{
	Logger::Section("PipelineManager");
	Logger::Info("Registering pipeline for candidate.");
	
	if (!candidate.IsValid())
	{
		std::cerr << "Cannot register an invalid pipeline candidate.\n";
		return false;
	}

	auto [it, inserted] = m_candidates.try_emplace(
		candidate.id,
		std::move(candidate)
	);

	if (!inserted)
	{
		std::cerr << "Pipeline candidate ID already exists: "
		<< candidate.id << '\n';
		return false;
	}

	
	
	Logger::Info("Successfully registered pipeline.");
	return true;
}

PipelineCandidate* PipelineManager::GetPipeline(PipelineID id)
{
	Logger::Info("Finding Pipeline for pipelineID:" + std::format("{}", id));
	auto it = m_candidates.find(id);

	if (it == m_candidates.end())
	{
		std::cerr << "Pipeline candidate not found: " << id << '\n';
		return nullptr;
	}

	return &it->second;
}

void PipelineManager::Destroy(PipelineID id)
{
	auto it = m_candidates.find(id);
	if (it == m_candidates.end())
	{
		std::cerr << "Pipeline candidate not found for destruction: " << id << '\n';
		return;
	}
	PipelineCandidate& candidate = it->second;
	if (candidate.IsValid())
	{
		vkDestroyPipeline(candidate.device, candidate.pipeline, nullptr);
		vkDestroyPipelineLayout(candidate.device, candidate.pipelineLayout, nullptr);
	}
	m_candidates.erase(it);
}

void PipelineManager::DestroyAll()
{
	Logger::Section("PipelineManager");
	Logger::Info("Destroying all registered pipeline candidates.");

	for (auto& [id, candidate] : m_candidates)
	{
		if (candidate.pipeline != VK_NULL_HANDLE)
		{
			vkDestroyPipeline(
				candidate.device,
				candidate.pipeline,
				nullptr
			);
		}

		if (candidate.pipelineLayout != VK_NULL_HANDLE)
		{
			vkDestroyPipelineLayout(
				candidate.device,
				candidate.pipelineLayout,
				nullptr
			);
		}

		Logger::Info(
			"Destroyed pipeline candidate: " + std::to_string(id)
		);
	}

	m_candidates.clear();

	Logger::Success("All pipeline candidates destroyed.");
}

PipelineID PipelineManager::generateID()
{
	uint64_t id = m_nextPipelineId + 1;
	m_nextPipelineId = id;
	Logger::Info("Generated new pipeline ID: " + std::to_string(id));
	return id;
}