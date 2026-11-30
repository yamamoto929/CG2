#include "RunaFramework.h"
#include "RunaEngine/RunaEngine.h"
void REFramework::Run() {
	RunaEngine::Initialize(1280, 720, "LE2B_30_ヤマモト_ルナ");
	OnInitialize();
	while (RunaEngine::ProcessMessage()) {
		if (IsEndRequest()) {
			break;
		}
		RunaEngine::BeginFrame();
		OnUpdate();
		OnDraw();
		RunaEngine::EndFrame();
	}
	OnFinalize();
	RunaEngine::Shutdown();
}

void REFramework::RequestExit() {
	endRequest_ = true;
}

void REFramework::OnInitialize() {

}

void REFramework::OnFinalize() {

}

void REFramework::OnUpdate() {

}


