#pragma once

#include "application/Scene/SceneFactory.h"
class REFramework
{
private:
	bool endRequest_ = false;
	virtual void OnInitialize();
	virtual void OnFinalize();
	virtual void OnUpdate();
	virtual void OnDraw() = 0;
	bool IsEndRequest() const { return endRequest_; }

protected:
	void RequestExit();
	// シーンファクトリー
	AbstractSceneFactory* sceneFactory_ = nullptr;
	
public:
	virtual ~REFramework() = default;
	void Run();
};

