#include "../../../include/geometry/sphere/SphereGenerator.hpp"
#include "../../../include/geometry/UniversalConstants.hpp"

#include <cmath>
#include <stdexcept>

Mesh SphereGenerator::generateSphere(float radius, uint32_t segments, uint32_t rings, const std::array<float, 4>& color)
{
	if (radius <= 0.0f)
		throw std::invalid_argument("Sphere radius must be positive.");

	if (segments < 3 || rings < 2) {
		throw std::invalid_argument("Segments must be >= 3 and rings must be >= 2.");
	}

	Mesh mesh;
    for (uint32_t y = 0; y <= rings; ++y)
    {
        float theta = UC_PI * static_cast<float>(y) / rings;

        for (uint32_t x = 0; x <= segments; ++x)
        {
            float phi = 2.0f * UC_PI * static_cast<float>(x) / segments;

            float nx = std::sin(theta) * std::cos(phi);
            float ny = std::cos(theta);
            float nz = std::sin(theta) * std::sin(phi);

            Vertex vertex{};

            vertex.position[0] = nx * radius;
            vertex.position[1] = ny * radius;
            vertex.position[2] = nz * radius;

            vertex.normal[0] = nx;
            vertex.normal[1] = ny;
            vertex.normal[2] = nz;


            vertex.color[0] = color[0];
            vertex.color[1] = color[1];
            vertex.color[2] = color[2];
            vertex.color[3] = color[3];

            mesh.vertices.push_back(vertex);
        }
    }

    for (uint32_t y = 0; y < rings; ++y)
    {
        for (uint32_t x = 0; x < segments; ++x)
        {
            uint32_t current = y * (segments + 1) + x;
            uint32_t next = current + segments + 1;

            mesh.indices.push_back(current);
            mesh.indices.push_back(next);
            mesh.indices.push_back(current + 1);

            mesh.indices.push_back(current + 1);
            mesh.indices.push_back(next);
            mesh.indices.push_back(next + 1);
        }
    }

    return mesh;
}