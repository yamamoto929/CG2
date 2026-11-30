#pragma once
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
	
public:
	virtual ~REFramework() = default;
	void Run();
};

