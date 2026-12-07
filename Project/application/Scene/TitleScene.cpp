#include "TitleScene.h"
#include "SceneManager.h"
#include "RunaEngine/RunaEngine.h"
void TitleScene::Initialize() {
	
}
void TitleScene::Finalize() {

}
void TitleScene::Update() {
	if (RunaEngine::IsTriggerKey(Key::Return)) {
		SceneManager::GetInstance().ChangeScene("GAMEPLAY");
	}
}
void TitleScene::Draw() {
	
}
