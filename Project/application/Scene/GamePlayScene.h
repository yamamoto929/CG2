#pragma once

#include "BaseScene.h"
class GamePlayScene:public BaseScene
{
	void Initialize()override;
	void Finalize()override;
	void Update()override;
	void Draw()override;
};

