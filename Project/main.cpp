#include <Windows.h>
#include <memory>
#include "application/MyGame.h"
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {
	auto game = std::make_unique<MyGame>();
	game->Run();
	return 0;
}
