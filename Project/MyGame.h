#pragma once
#include "RunaFramework.h"
class MyGame :public REFramework
{
public:
	void Initialize()override;
	void Finalize()override;
	void Update()override;
	void Draw()override;
};

