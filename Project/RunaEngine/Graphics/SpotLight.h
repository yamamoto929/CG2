#pragma once
#include "ConstantBuffer.h"
#include "RunaEngine/Math/Vector3.h"
#include "RunaEngine/Math/Vector4.h"
#include <cstddef>

struct SpotLightData {
	RunaEngine::Vector4 color{ 1.0f, 1.0f, 1.0f, 1.0f };
	RunaEngine::Vector3 position{};
	float intensity = 0.0f;
	RunaEngine::Vector3 direction{ 0.0f, -1.0f, 0.0f };
	float distance = 5.0f;
	float decay = 2.0f;
	float cosAngle = 0.70710678f; // 円錐の半角は 45 度
	float cosFalloffStart = 0.8660254f;
	float padding[1]{};
};
static_assert(sizeof(SpotLightData) == 64);
static_assert(offsetof(SpotLightData, position) == 16);
static_assert(offsetof(SpotLightData, direction) == 32);
static_assert(offsetof(SpotLightData, decay) == 48);

class SpotLight {
public:
	void Initialize(ID3D12Device* device);
	void BeginFrame() { buffer_.BeginFrame(); }
	void Shutdown() { buffer_.Clear(); }
	void SetCommand(ID3D12GraphicsCommandList* commandList, UINT rootParameterIndex);

	SpotLightData* GetData() { return &data_; }
	const SpotLightData* GetData() const { return &data_; }

private:
	FrameBuffer<SpotLightData> buffer_;
	SpotLightData data_{};
};
