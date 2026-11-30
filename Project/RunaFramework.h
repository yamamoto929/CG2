#pragma once
class REFramework
{
private:
	bool endRequest_ = false;
public:
	virtual ~REFramework() = default;
	virtual void Initialize();
	virtual void Finalize();
	virtual void Update();
	virtual void Draw() = 0;
	virtual bool IsEndRequest() { return endRequest_; }
	void Run();
};

