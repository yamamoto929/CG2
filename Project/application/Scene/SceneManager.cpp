#include "SceneManager.h"
#include "RunaEngine/Framework/Scene/AbstractSceneFactory.h"
#include <assert.h>
SceneManager::~SceneManager() {

}

void SceneManager::Update() {
	if (nextScene_) {

		if (scene_) {
			scene_->Finalize();
			delete scene_;
		}

		// シーン切り替え
		scene_ = nextScene_;
		nextScene_ = nullptr;
		scene_->Initialize();
	}
	scene_->Update();
}

void SceneManager::Draw() {
	scene_->Draw();
}

void SceneManager::Shutdown() {
	if (scene_) {
		scene_->Finalize();
		delete scene_;
	}

	if (nextScene_) {
		delete nextScene_;
	}
}

void SceneManager::ChangeScene(const std::string& sceneName) {
	assert(sceneFactory_);
	if (nextScene_ != nullptr) {
		return;
	}

	nextScene_ = sceneFactory_->CreateScene(sceneName);
}