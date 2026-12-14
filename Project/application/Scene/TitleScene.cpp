#include "TitleScene.h"
#include "SceneManager.h"
#include "RunaEngine/Graphics/ParticleManager.h"
#include "RunaEngine/Graphics/Camera.h"
#include "RunaEngine/RunaEngine.h"
void TitleScene::Initialize() {
	sprite_ = RunaEngine::CreateSprite("sprite_test");
	ParticleManager::GetInstance().CreateParticleGroup("sparks", "resources/sprite_test.png");
}
void TitleScene::Finalize() {

}
void TitleScene::Update() {
	if (RunaEngine::IsTriggerKey(Key::Return)) {
		SceneManager::GetInstance().ChangeScene("GAMEPLAY");
	}

    auto& particles = ParticleManager::GetInstance();

    if (RunaEngine::IsTriggerKey(Key::Space)) {
        particles.Emit("sparks", { 0.0f, 0.0f, 0.0f }, 24);
    }

    const auto& cameraTransform = RunaEngine::GetCameraTransform();
    RunaEngine::Camera camera;
    camera.SetTranslate(cameraTransform.translate);
    camera.SetRotate(cameraTransform.rotate);
    camera.Update();

    particles.Update(RunaEngine::GetDeltaTime(), camera);
}
void TitleScene::Draw() {
    ParticleManager::GetInstance().Draw();
}
