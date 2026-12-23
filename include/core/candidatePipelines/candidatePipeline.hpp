#pragma once

#include <vulkan/vulkan.h>
#include <cstdint>
#include <utility>

using PipelineID = uint64_t;
using BuildAttemptID = uint64_t;

struct PipelineCandidate
{
public:
    PipelineID id = 0;

    VkDevice device = VK_NULL_HANDLE;
    VkPipeline pipeline = VK_NULL_HANDLE;
    VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;

    PipelineCandidate() = default;

    // Copying is forbidden.
    PipelineCandidate(const PipelineCandidate&) = delete;
    PipelineCandidate& operator=(const PipelineCandidate&) = delete;

    // Moving is allowed.
    PipelineCandidate(PipelineCandidate&& other) noexcept
    {
        *this = std::move(other);
    }

    PipelineCandidate& operator=(PipelineCandidate&& other) noexcept
    {
        if (this != &other)
        {
            id = other.id;
            device = other.device;
            pipeline = other.pipeline;
            pipelineLayout = other.pipelineLayout;

            other.id = 0;
            other.device = VK_NULL_HANDLE;
            other.pipeline = VK_NULL_HANDLE;
            other.pipelineLayout = VK_NULL_HANDLE;
        }

        return *this;
    }

    bool IsValid() const
    {
        return device != VK_NULL_HANDLE &&
            pipeline != VK_NULL_HANDLE &&
            pipelineLayout != VK_NULL_HANDLE;
    }

    bool IsEmpty() const
    {
        return id == 0 &&
            device == VK_NULL_HANDLE &&
            pipeline == VK_NULL_HANDLE &&
            pipelineLayout == VK_NULL_HANDLE;
    }
};