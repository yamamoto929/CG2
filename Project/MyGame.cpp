#include "MyGame.h"
#include "RunaEngine/RunaEngine.h"
using namespace RunaEngine;
void MyGame::OnInitialize() {
	
}

void MyGame::OnUpdate() {
#ifdef USE_IMGUI
	ImGui::Begin("ImGui");
	ImGui::End();
#endif
	if (IsPushKey(Key::ESCAPE)) {
		RequestExit();
	}
}

void MyGame::OnDraw() {
	
}

void MyGame::OnFinalize() {
	
}