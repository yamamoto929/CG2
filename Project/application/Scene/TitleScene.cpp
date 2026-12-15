#include "TitleScene.h"
#include "SceneManager.h"
#include "RunaEngine/RunaEngine.h"
void TitleScene::Initialize() {
	model_ = RunaEngine::CreateModel("resources/teapot.obj");
	param_.blendMode = RunaEngine::BlendMode::NONE;
	param_.color = { 1.0f,1.0f,1.0f,1.0f };
	param_.lightingMode = LightingMode::NONE;
	param_.camera = RunaEngine::GetCameraTransform().translate;

	transform_.scale = { 1.0f,1.0f,1.0f };
	transform_.rotate = { 0.0f,0.0f,0.0f };
	transform_.translate = { 0.0f,0.0f,0.0f };
}
void TitleScene::Finalize() {
	RunaEngine::DestroyModel(model_);
}
void TitleScene::Update() {
	if (RunaEngine::IsTriggerKey(Key::Return)) {
		SceneManager::GetInstance().ChangeScene("GAMEPLAY");
	}

#ifdef USE_IMGUI
	if (ImGui::Begin("model settings")) {
		static constexpr const char* blendModes[] = {
			"None", "Normal", "Add", "Subtract", "Multiply", "Screen"
		};
		int blendMode = static_cast<int>(param_.blendMode.value_or(RunaEngine::BlendMode::NONE));
		if (ImGui::Combo("Blend mode", &blendMode, blendModes, IM_COUNTOF(blendModes))) {
			param_.blendMode = static_cast<RunaEngine::BlendMode>(blendMode);
		}

		float color[] = { param_.color.x, param_.color.y, param_.color.z, param_.color.w };
		if (ImGui::DragFloat4("Color", color, 0.01f, 0.0f, 1.0f)) {
			param_.color = { color[0], color[1], color[2], color[3] };
		}

		ImGui::DragFloat3("scale", &transform_.scale.x, 0.01f);

		ImGui::DragFloat3("rotate", &transform_.rotate.x, 0.01f);

		ImGui::DragFloat3("translate", &transform_.translate.x, 0.01f);

		static constexpr const char* lightingModes[] = { "None", "Half Lambert", "Lambert" };
		int lightingMode = static_cast<int>(param_.lightingMode);
		if (ImGui::Combo("Lighting mode", &lightingMode, lightingModes, IM_COUNTOF(lightingModes))) {
			param_.lightingMode = static_cast<LightingMode>(lightingMode);
		}
	}
	ImGui::End();
#endif
}
void TitleScene::Draw() {

	RunaEngine::DrawModel(model_, transform_, param_);
}
