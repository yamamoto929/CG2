#pragma once
#include "RunaEngine/Framework/RunaFramework.h"
class MyGame :public REFramework
{
public:
	void OnInitialize()override;
	void OnFinalize()override;
	void OnUpdate()override;
	void OnDraw()override;
};

