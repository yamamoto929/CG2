#include "TitleScene.h"
#include "SceneManager.h"
#include "RunaEngine/RunaEngine.h"
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <numbers>

void TitleScene::Initialize() {
	auto& pointLight = RunaEngine::GetPointLight();
	pointLight.SetColor({ 1.0f, 0.32f, 0.1f, 1.0f });
	pointLight.SetPosition({ 1.4f, 0.7f, -1.8f });
	pointLight.SetIntensity(2.0f); // 0 で消灯
	pointLight.SetRadius(5.0f);
	pointLight.SetDecay(2.0f);
	RunaEngine::GetDirectionalLight().SetIntensity(0.0f);

	auto& spotLight = *RunaEngine::GetSpotLight().GetData();
	spotLight = {};
	spotLight.color = { 0.25f, 0.5f, 1.0f, 1.0f };
	spotLight.position = { -1.4f, 2.0f, -1.8f };
	spotLight.intensity = 2.0f;

	model_ = RunaEngine::CreateModel("resources/terrain.obj");
	param_.blendMode = RunaEngine::BlendMode::NONE;
	param_.color = { 1.0f,1.0f,1.0f,1.0f };
	param_.lightingMode = LightingMode::LAMBERT;

	transform_.scale = { 1.0f,1.0f,1.0f };
	transform_.rotate = { 0.0f,0.0f,0.0f };
	transform_.translate = { 0.0f,0.0f,0.0f };
}
void TitleScene::Finalize() {
	RunaEngine::GetSpotLight().GetData()->intensity = 0.0f;
	RunaEngine::DestroyModel(model_);
}
void TitleScene::Update() {
	if (RunaEngine::IsTriggerKey(Key::Return)) {
		SceneManager::GetInstance().ChangeScene("GAMEPLAY");
	}

#ifdef USE_IMGUI
	constexpr float degreesToRadians = std::numbers::pi_v<float> / 180.0f;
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

	ImGui::SetNextWindowPos(ImVec2(20.0f, 20.0f), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSize(ImVec2(360.0f, 0.0f), ImGuiCond_FirstUseEver);
	if (ImGui::Begin("Point Light")) {
		auto* pointLight = RunaEngine::GetPointLight().GetData();
		ImGui::ColorEdit4("Color", &pointLight->color.x);
		ImGui::DragFloat3("Position", &pointLight->position.x, 0.01f);
		ImGui::DragFloat("Intensity", &pointLight->intensity, 0.01f, 0.0f, FLT_MAX, "%.2f", ImGuiSliderFlags_AlwaysClamp);
		ImGui::DragFloat("Radius", &pointLight->radius, 0.1f, 0.01f, FLT_MAX, "%.2f", ImGuiSliderFlags_AlwaysClamp);
		ImGui::DragFloat("Decay", &pointLight->decay, 0.05f, 0.01f, FLT_MAX, "%.2f", ImGuiSliderFlags_AlwaysClamp);
	}
	ImGui::End();

	ImGui::SetNextWindowPos(ImVec2(400.0f, 20.0f), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSize(ImVec2(360.0f, 0.0f), ImGuiCond_FirstUseEver);
	if (ImGui::Begin("Spot Light")) {
		auto* spotLight = RunaEngine::GetSpotLight().GetData();
		ImGui::ColorEdit3("Color", &spotLight->color.x);
		ImGui::DragFloat3("Position", &spotLight->position.x, 0.01f);
		ImGui::DragFloat3("Direction", &spotLight->direction.x, 0.01f);
		ImGui::DragFloat("Intensity", &spotLight->intensity, 0.01f, 0.0f, FLT_MAX, "%.2f", ImGuiSliderFlags_AlwaysClamp);
		ImGui::DragFloat("Distance", &spotLight->distance, 0.1f, 0.01f, FLT_MAX, "%.2f", ImGuiSliderFlags_AlwaysClamp);
		ImGui::DragFloat("Decay", &spotLight->decay, 0.05f, 0.01f, FLT_MAX, "%.2f", ImGuiSliderFlags_AlwaysClamp);

		constexpr float minOuterHalfAngle = 1.0f;
		constexpr float maxOuterHalfAngle = 90.0f;
		constexpr float minFalloffWidth = 0.1f;
		float outerHalfAngle = std::clamp(
			std::acos(std::clamp(spotLight->cosAngle, -1.0f, 1.0f)) / degreesToRadians,
			minOuterHalfAngle, maxOuterHalfAngle);
		const bool outerAngleChanged = ImGui::DragFloat("Outer Half Angle (deg)", &outerHalfAngle,
			0.25f, minOuterHalfAngle, maxOuterHalfAngle, "%.1f", ImGuiSliderFlags_AlwaysClamp);

		const float maxInnerHalfAngle = outerHalfAngle - minFalloffWidth;
		float innerHalfAngle = std::clamp(
			std::acos(std::clamp(spotLight->cosFalloffStart, -1.0f, 1.0f)) / degreesToRadians,
			0.0f, maxInnerHalfAngle);
		const bool innerAngleChanged = ImGui::DragFloat("Inner Half Angle (deg)", &innerHalfAngle,
			0.25f, 0.0f, maxInnerHalfAngle, "%.1f", ImGuiSliderFlags_AlwaysClamp);
		if (outerAngleChanged || innerAngleChanged) {
			spotLight->cosAngle = std::cos(outerHalfAngle * degreesToRadians);
			spotLight->cosFalloffStart = std::cos(innerHalfAngle * degreesToRadians);
		}
	}
	ImGui::End();

	ImGui::SetNextWindowPos(ImVec2(20.0f, 200.0f), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSize(ImVec2(360.0f, 0.0f), ImGuiCond_FirstUseEver);
	if (ImGui::Begin("Camera")) {
		auto cameraTransform = RunaEngine::GetCameraTransform();
		float position[] = {
			cameraTransform.translate.x, cameraTransform.translate.y, cameraTransform.translate.z
		};
		float rotationDegrees[] = {
			cameraTransform.rotate.x / degreesToRadians,
			cameraTransform.rotate.y / degreesToRadians,
			cameraTransform.rotate.z / degreesToRadians
		};

		const bool positionChanged = ImGui::DragFloat3("Position", position, 0.05f);
		const bool rotationChanged = ImGui::DragFloat3("Rotation (deg)", rotationDegrees, 0.25f);
		if (rotationChanged) {
			cameraTransform.rotate = {
				rotationDegrees[0] * degreesToRadians,
				rotationDegrees[1] * degreesToRadians,
				rotationDegrees[2] * degreesToRadians
			};
		}
		if (positionChanged || rotationChanged) {
			cameraTransform.translate = { position[0], position[1], position[2] };
			RunaEngine::SetCameraTransform(cameraTransform);
		}
	}
	ImGui::End();
#endif
}
void TitleScene::Draw() {

	RunaEngine::DrawModel(model_, transform_, param_);
}
