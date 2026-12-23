#pragma once

#include <vulkan/vulkan.h>
#include "vk_mem_alloc.h"
#include <cstdint>


#include "../renderer/Allocations/VertexBuffer.hpp"
#include "../renderer/Allocations/IndexBuffer.hpp"


struct GPUMesh {
	
	VertexBuffer vertexBuffer;
	IndexBuffer indexBuffer;
	
	uint32_t vertexCount = 0;
	uint32_t indexCount = 0;

};