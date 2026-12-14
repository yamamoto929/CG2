#pragma once
#include "RunaEngine/Framework/Scene/BaseScene.h"
#include <RunaEngine.h>
class TitleScene:public BaseScene
{
public:
	void Initialize()override;
	void Finalize()override;
	void Update()override;
	void Draw()override;
private:
	RunaEngine::Sprite* sprite_ = nullptr;
};