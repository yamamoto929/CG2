#pragma once
#include "RunaEngine/Framework/RunaFramework.h"
#include "Scene/SceneManager.h"
class MyGame :public REFramework
{
private:
	SceneManager* sceneManager_ = nullptr;
public:
	void OnInitialize()override;
	void OnFinalize()override;
	void OnUpdate()override;
	void OnDraw()override;
};

