#pragma once
#include "Matrix4x4.h"
#include "Transform.h"
#include "ConstantBuffer.h"
#include "Material.h"
#include "ModelDrawParameters.h"
#include <d3d12.h>
#pragma comment(lib,"d3d12.lib")
#include "TransformationMatrix.h"
#include "BlendMode.h"

class TextureManager;

namespace RunaEngine {
	class Model;
	class Camera;
	class Object3D {
	private:
		Transform transform_{
			{ 1.0f, 1.0f, 1.0f },
			{ 0.0f, 0.0f, 0.0f },
			{ 0.0f, 0.0f, 0.0f },
		};
		FrameBuffer<TransformationMatrix> transformationMatrix_;
		FrameBuffer<Vector3> cameraBuffer_;
		TransformationMatrix transformationMatrixData_{};
		Vector3 cameraWorldPosition_{};
		std::optional<uint32_t> textureOverride_;
		Model* model_ = nullptr;
		Matrix4x4 worldMatrix_{};
		Matrix4x4 wvpMatrix_{};
		BlendMode blendmode_ = BlendMode::NONE;
		Camera* camera_ = nullptr;
	public:
		void Initialize(ID3D12Device* device, Model* model);

		void SetModel(Model* model) { model_ = model; }
		Model* GetModel() const { return model_; }
		void BeginFrame() {
			transformationMatrix_.BeginFrame();
			cameraBuffer_.BeginFrame();
		}
		void SetTextureHandle(uint32_t handle) { textureOverride_ = handle; }
		void ClearTextureOverride() { textureOverride_.reset(); }
		std::optional<uint32_t> GetTextureOverride() const { return textureOverride_; }

		Transform& GetTransform() { return transform_; }
		const Transform& GetTransform() const { return transform_; }

		const Matrix4x4& GetWorldMatrix() const { return worldMatrix_; }
		const Matrix4x4& GetWVPMatrix() const { return wvpMatrix_; }

		void Update(const Matrix4x4& viewMatrix, const Matrix4x4& projectionMatrix, const Vector3& cameraWorldPosition);
		void Draw(
			ID3D12GraphicsCommandList* commandList,
			TextureManager* textureManager,
			const ModelDrawParameters& parameters
		);
		void SetBlendMode(const BlendMode& blendmode) { blendmode_ = blendmode; }
		BlendMode GetBlendMode() const{ return blendmode_; }

		void SetCamera(Camera* camera) { this->camera_ = camera; }
	};
}
