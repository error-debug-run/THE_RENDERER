#pragma once

#include "../../geometry/Mesh.hpp"
#include "../../geometry/GPUMesh.hpp"

#include <vk_mem_alloc.h>

class IndexLoader
{
public:
    static bool LoadIndex(
        VmaAllocator allocator,
        const Mesh& mesh,
        GPUMesh& outMesh
    );
};