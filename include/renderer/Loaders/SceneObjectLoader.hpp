#include "../../core/scene/SceneObjects.hpp"

class SceneObjectLoader
{

public:
	static bool LoadSceneObject(
		VmaAllocator allocator,
		const Mesh& inMesh,
		GPUMesh& outMesh
	);

};