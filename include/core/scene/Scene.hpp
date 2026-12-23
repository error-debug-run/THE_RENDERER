#pragma once

#include "../candidatePipelines/candidatePipeline.hpp"
#include "SceneObjects.hpp"

#include <cstdint>
#include <vector>

using SceneID = uint64_t;

struct Scene{

	SceneID sceneId = 0;
	
	std::vector<SceneObject> sceneObjects;

	Scene() = default;

	Scene(const Scene&) = delete;
	Scene& operator=(const Scene&) = delete;

	Scene(Scene&&) noexcept = default;
	Scene& operator=(Scene&&) noexcept = default;
};