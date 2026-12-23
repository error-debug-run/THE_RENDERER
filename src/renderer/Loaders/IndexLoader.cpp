#include "../../../include/renderer/Loaders/IndexLoader.hpp"
#include "../../../include/log/Logger.hpp"

// Will get a call from SceneObjectLoader to load the index data of the mesh into a GPU buffer using the provided allocator. The loaded data will be stored in the outMesh structure.

bool IndexLoader::LoadIndex(
	VmaAllocator allocator,
	const Mesh& mesh,
	GPUMesh& outMesh
)
{
	Logger::Section("INDEX LOADER");

	if (mesh.indices.empty()) {
		Logger::Error("Mesh has no indices to load.");
		return false;
	}

	VkDeviceSize indexBufferSize = sizeof(uint32_t) * mesh.indices.size();

	Logger::Info("Loading index buffer of size: " + std::to_string(indexBufferSize) + " bytes.");

	if (!outMesh.indexBuffer.Create(allocator, mesh.indices.data(), indexBufferSize)) {
		Logger::Error("Failed to create index buffer for mesh.");
		return false;
	}

	outMesh.indexCount = static_cast<uint32_t>(mesh.indices.size());

	return true;
}