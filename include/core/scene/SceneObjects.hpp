#pragma once

#include "../../geometry/Mesh.hpp"
#include "../../geometry/GPUMesh.hpp"
#include "../candidatePipelines/candidatePipeline.hpp"
#include "../../geometry/Transform.hpp"

#include <cstdint>

using SceneObjectID = uint64_t;

struct SceneObject
{

	SceneObjectID objectId = 0;
	PipelineID pipelineId = 0;

	Mesh so_mesh; // so_mesh so as in scene object mesh 
	GPUMesh so_gpuMesh; // same

	Transform so_transform; 
};