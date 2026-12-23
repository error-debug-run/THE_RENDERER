#include "../../../include/renderer/Loaders/SceneObjectLoader.hpp"
#include "../../../include/renderer/Loaders/VertexLoader.hpp"
#include "../../../include/renderer/Loaders/IndexLoader.hpp"
#include "../../../include/log/Logger.hpp"

bool SceneObjectLoader::LoadSceneObject(
	VmaAllocator allocator,
	const Mesh& inMesh,
	GPUMesh& outMesh
)
{
	//	Loads the object data into the buffers.

	Logger::Section("SCENE OBJECT LOADER");
	Logger::Info("Loading scene object data.");

	if (inMesh.indices.empty()) {
		Logger::Info("Scene object has no indices to load. Loading only vertex data.");
		Logger::Info("Attempting to create vertex buffer for scene object.");

		if (!VertexLoader().LoadVertex(allocator, inMesh, outMesh)) {
			Logger::Error("Failed to create vertex buffer for scene object.");
			return false;
		}
	}
	else
	{
		Logger::Info("Attempting to create vertex and index buffers for scene object.");

		if (!VertexLoader().LoadVertex(allocator, inMesh, outMesh))
		{
			Logger::Error("Failed to create vertex buffer for scene object.");
			return false;
		}
		return false;


		if (!IndexLoader().LoadIndex(allocator, inMesh, outMesh))
		{
			Logger::Error("Failed to create index buffer for scene object.");
			return false;
		}

	}

	return true;
}