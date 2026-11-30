#include "RunaFramework.h"
#include "RunaEngine/RunaEngine.h"
void REFramework::Run() {
	Initialize();
	while (RunaEngine::ProcessMessage()) {
		RunaEngine::BeginFrame();
		Update();
		Draw();
		RunaEngine::EndFrame();
		if (IsEndRequest()) {
			break;
		}
	}
	Finalize();
}

void REFramework::Initialize() {
	RunaEngine::Initialize(1280, 720, "LE2B_30_ヤマモト_ルナ");
}

void REFramework::Update() {
	if (RunaEngine::IsPushKey(Key::ESCAPE)) {
		endRequest_ = true;
	}
}

void REFramework::Finalize() {
	RunaEngine::Shutdown();
}