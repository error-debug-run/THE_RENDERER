#pragma once

#include <cstdint>
#include <vector>

struct Vertex { 
	/*
	@brief a single vertex(i.e, point) in 3D space, 
	*/
	float position[3]; // where in the virtual world the vertex is located
	float normal[3]; // where the vertex is facing
	float color[4]; // the color of the vertex
};

struct Mesh{

	std::vector<Vertex> vertices;
	std::vector<uint32_t> indices;

};