#include "Scene.hpp"
#include <vector>
#include <unordered_map>

class SceneManager {
public:
    bool registerScene( Scene&& scene);
    void destroyScene(SceneID id);
	void destroyAllScenes();
	//std::vector<Scene> getScenes() const; Single for now, we will just get the scene by ID. Later we can implement a function to get all scenes if needed.
	Scene* getScene(SceneID id);
    SceneID generateSceneID();

private:
    std::unordered_map<SceneID, Scene> m_scenes;
    SceneID m_nextSceneId = 0;
};