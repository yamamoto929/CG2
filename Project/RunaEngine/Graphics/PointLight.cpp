#include "PointLight.h"

void PointLight::Initialize(ID3D12Device* device) {
	// main.cpp で設定した光源の値を保持し、GPU 用のバッファだけを初期化する。
	buffer_.Initialize(device);
}

void PointLight::SetCommand(ID3D12GraphicsCommandList* commandList, UINT rootParameterIndex) {
	commandList->SetGraphicsRootConstantBufferView(rootParameterIndex, buffer_.Write(data_));
}
