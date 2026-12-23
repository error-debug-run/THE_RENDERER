#pragma once

#include <vulkan/vulkan.h>
#include <cstdint>
#include <optional>

struct QueueFamilyIndices
{
	std::optional<uint32_t> graphicsFamily;
	std::optional<uint32_t> presentFamily;

	bool graphicsFound = false;
	bool presentFound  = false;

	bool IsComplete() const 
	{
		return graphicsFound && presentFound;
	}

};