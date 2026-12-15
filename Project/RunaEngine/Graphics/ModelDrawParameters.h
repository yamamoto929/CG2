#pragma once
#include "BlendMode.h"
#include "LightingMode.h"
#include "Matrix4x4.h"
#include "Vector3.h"
#include "Vector4.h"
#include <optional>
#include <cstdint>

namespace RunaEngine {
	struct ModelDrawParameters {
		Vector4 color{ 1.0f, 1.0f, 1.0f, 1.0f };
		LightingMode lightingMode = LightingMode::HALF_LAMBERT;
		Matrix4x4 uvTransform = MakeIdentityMatrix();
		// 指定時は鏡面反射の視点に使う。未指定時は描画カメラの位置を使う。
		std::optional<Vector3> camera;
		std::optional<uint32_t> textureOverride;
		// 未指定ならObject3Dの設定を使う。指定はこの描画だけに適用する。
		std::optional<BlendMode> blendMode;
	};
}
