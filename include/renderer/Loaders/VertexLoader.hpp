#pragma once

#include "../../geometry/Mesh.hpp"
#include "../../geometry/GPUMesh.hpp"

#include <vk_mem_alloc.h>

class VertexLoader
{
public:
    static bool LoadVertex(
        VmaAllocator allocator,
        const Mesh& mesh,
        GPUMesh& outMesh
    );
};