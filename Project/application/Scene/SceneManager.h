#pragma once
#include "RunaEngine/Framework/Scene/BaseScene.h"
#include <string>
class AbstractSceneFactory;
class SceneManager
{
private:
	// シーンファクトリー
	SceneManager() {};
	SceneManager(const SceneManager&);
	SceneManager& operator=(const SceneManager&);
	~SceneManager();
	BaseScene* scene_ = nullptr;
	BaseScene* nextScene_ = nullptr;
	AbstractSceneFactory* sceneFactory_ = nullptr;
public:
	static SceneManager& GetInstance() {
		static SceneManager instance;
		return instance;
	}
	// void SetNextScene(BaseScene* nextScene) { nextScene_ = nextScene; }
	void ChangeScene(const std::string& sceneName);
	void SetSceneFactory(AbstractSceneFactory* sceneFactory) {
		if (!sceneFactory) {
			return;
		}
		sceneFactory_ = sceneFactory;
	};

	void Update();
	void Draw();
	void Shutdown();
};

