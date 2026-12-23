#include "../../../include/core/scene/SceneManager.hpp"
#include "../../../include/log/Logger.hpp"
#include <iostream>


bool SceneManager::registerScene(Scene&& scene)
{
    Logger::Section("SceneManager");

    if (scene.sceneId == 0)
    {
        Logger::Error("Cannot register scene with invalid ID.");
        return false;
    }

    SceneID id = scene.sceneId;

    auto [it, inserted] = m_scenes.try_emplace(
        id,
        std::move(scene)
    );

    if (!inserted)
    {
        Logger::Error(
            "Scene ID already exists: " + std::to_string(id)
        );
        return false;
    }

    Logger::Success(
        "Successfully registered scene with ID: " + std::to_string(id)
    );

    return true;
}


Scene* SceneManager::getScene(SceneID id)
{
	auto it = m_scenes.find(id);
	if (it == m_scenes.end())
	{
		std::cerr << "Scene not found: " << id << '\n';
		return nullptr;
	}
	return &it->second;
}


void SceneManager::destroyScene(SceneID id)
{
	auto it = m_scenes.find(id);
	if (it == m_scenes.end())
	{
		std::cerr << "Scene not found for destruction: " << id << '\n';
		return;
	}
	m_scenes.erase(it);
}

SceneID SceneManager::generateSceneID()
{
	SceneID id = m_nextSceneId + 1;
	m_nextSceneId = id;
	Logger::Info("Generated new scene ID: " + std::to_string(id));
	return id;
}

void SceneManager::destroyAllScenes()
{
	m_scenes.clear();
	Logger::Info("All scenes destroyed.");
}