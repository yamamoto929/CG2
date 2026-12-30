#pragma once
#include "ConstantBuffer.h"
#include "RunaEngine/Math/Vector3.h"
#include "RunaEngine/Math/Vector4.h"

struct PointLightData {
	RunaEngine::Vector4 color{ 1.0f, 1.0f, 1.0f, 1.0f };
	RunaEngine::Vector3 position{};
	float intensity = 0.0f;
	float radius = 5.0f;
	float decay = 2.0f;
	float padding[2]{};
};
static_assert(sizeof(PointLightData) == 48);

class PointLight {
public:
	void Initialize(ID3D12Device* device);
	void BeginFrame() { buffer_.BeginFrame(); }
	void Shutdown() { buffer_.Clear(); }
	void SetCommand(ID3D12GraphicsCommandList* commandList, UINT rootParameterIndex = 5);

	void SetColor(const RunaEngine::Vector4& color) { data_.color = color; }
	void SetPosition(const RunaEngine::Vector3& position) { data_.position = position; }
	void SetIntensity(float intensity) { data_.intensity = intensity; }
	void SetRadius(float radius) { data_.radius = radius; }
	void SetDecay(float decay) { data_.decay = decay; }

	const RunaEngine::Vector4& GetColor() const { return data_.color; }
	const RunaEngine::Vector3& GetPosition() const { return data_.position; }
	float GetIntensity() const { return data_.intensity; }
	float GetRadius() const { return data_.radius; }
	float GetDecay() const { return data_.decay; }

	PointLightData* GetData() { return &data_; }
	const PointLightData* GetData() const { return &data_; }

private:
	FrameBuffer<PointLightData> buffer_;
	PointLightData data_{};
};
