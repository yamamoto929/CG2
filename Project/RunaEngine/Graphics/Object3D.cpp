#include "Object3D.h"
#include "AffineMatrix.h"
#include "Model.h"
#include "Camera.h"
#include <cassert>

namespace RunaEngine {
	void Object3D::Initialize(ID3D12Device* device, RunaEngine::Model* model) {

		model_ = model;
		worldMatrix_ = MakeIdentityMatrix();
		wvpMatrix_ = MakeIdentityMatrix();

		transformationMatrix_.Initialize(device);
		cameraBuffer_.Initialize(device);
		transformationMatrixData_.World = worldMatrix_;
		transformationMatrixData_.WVP = wvpMatrix_;
		transformationMatrixData_.WorldInverseTranspose = MakeIdentityMatrix();
	}

	void Object3D::Update(const Matrix4x4& viewMatrix, const Matrix4x4& projectionMatrix, const Vector3& cameraWorldPosition) {

		worldMatrix_ = MakeAffineMatrix(transform_.scale, transform_.rotate, transform_.translate);
		if (camera_) {
			const Matrix4x4& viewProjectionMatrix = camera_->GetViewProjectionMatrix();
			wvpMatrix_ = Multiply(worldMatrix_, viewProjectionMatrix);
			cameraWorldPosition_ = camera_->GetTranslate();
		} else {
			wvpMatrix_ = Multiply(worldMatrix_, Multiply(viewMatrix, projectionMatrix));
			cameraWorldPosition_ = cameraWorldPosition;
		}

		transformationMatrixData_.World = worldMatrix_;
		transformationMatrixData_.WVP = wvpMatrix_;
		transformationMatrixData_.WorldInverseTranspose = MakeNormalMatrix(worldMatrix_);
	}

	void Object3D::Draw(
		ID3D12GraphicsCommandList* commandList,
		TextureManager* textureManager,
		const ModelDrawParameters& parameters
	) {

		commandList->SetGraphicsRootConstantBufferView(
			1,
			transformationMatrix_.Write(transformationMatrixData_)
		);
		commandList->SetGraphicsRootConstantBufferView(
			4,
			cameraBuffer_.Write(parameters.camera.value_or(cameraWorldPosition_))
		);

		auto drawParameters = parameters;
		if (!drawParameters.textureOverride && textureOverride_) {
			drawParameters.textureOverride = textureOverride_;
		}
		model_->Draw(commandList, textureManager, drawParameters);
	}
}
