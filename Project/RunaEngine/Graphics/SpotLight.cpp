#include "SpotLight.h"

void SpotLight::Initialize(ID3D12Device* device) {
	buffer_.Initialize(device);
}

void SpotLight::SetCommand(ID3D12GraphicsCommandList* commandList, UINT rootParameterIndex) {
	if (-1.0f <= data_.cosAngle&&
		data_.cosAngle<data_.cosFalloffStart&&
		data_.cosFalloffStart<=1.0f) {

	} else {
		data_.cosAngle = 0.70710678f;
		data_.cosFalloffStart = 0.8660254f;
	}
	commandList->SetGraphicsRootConstantBufferView(rootParameterIndex, buffer_.Write(data_));
}
