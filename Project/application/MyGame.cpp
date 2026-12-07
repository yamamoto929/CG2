#include "MyGame.h"
#include "RunaEngine/RunaEngine.h"
#include "Scene/SceneFactory.h"
#include "Scene/SceneManager.h"
using namespace RunaEngine;
void MyGame::OnInitialize() {	
	sceneFactory_ = new SceneFactory();
	SceneManager::GetInstance().SetSceneFactory(sceneFactory_);
	SceneManager::GetInstance().ChangeScene("TITLE");
}

void MyGame::OnUpdate() {
#ifdef USE_IMGUI
	ImGui::Begin("ImGui");
	ImGui::End();
#endif
	if (IsPushKey(Key::ESCAPE)) {
		RequestExit();
	}
	SceneManager::GetInstance().Update();
}

void MyGame::OnDraw() {
	SceneManager::GetInstance().Draw();
}

void MyGame::OnFinalize() {
	SceneManager::GetInstance().Shutdown();
	SceneManager::GetInstance().SetSceneFactory(nullptr);
	delete sceneFactory_;
}