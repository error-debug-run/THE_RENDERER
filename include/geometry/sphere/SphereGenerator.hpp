#pragma once

#include "../Mesh.hpp"
#include <array>

class SphereGenerator {

public:

	static Mesh generateSphere(float radius, uint32_t segments, uint32_t rings, const std::array<float, 4>& color);

};