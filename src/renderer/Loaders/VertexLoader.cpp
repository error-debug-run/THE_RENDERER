#include "../../../include/renderer/Loaders/VertexLoader.hpp"
#include "../../../include/log/Logger.hpp"


// Will get a call from SceneObjectLoader to load the vertex data of the mesh into a GPU buffer using the provided allocator. The loaded data will be stored in the outMesh structure.

bool VertexLoader::LoadVertex(
	VmaAllocator allocator,
	const Mesh& mesh,
	GPUMesh& outMesh
)
{
	Logger::Section("VERTEX LOADER");
	Logger::Info("Loading vertex data.");

	if (mesh.vertices.empty()) {
		Logger::Error("Mesh has no vertices to load.");
		return false;
	}
	
	VkDeviceSize vertexBufferSize = sizeof(Vertex) * mesh.vertices.size();

	Logger::Info("Loading vertex buffer of size: " + std::to_string(vertexBufferSize) + " bytes.");

	if (!outMesh.vertexBuffer.Create(allocator, mesh.vertices.data(), vertexBufferSize)) {
		Logger::Error("Failed to create vertex buffer for mesh.");
		return false;
	}

	outMesh.vertexCount = static_cast<uint32_t>(mesh.vertices.size());
	
	return true;
}