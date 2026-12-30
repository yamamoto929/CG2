#pragma once
#include <cstdint>
#include <d3d12.h>
#pragma comment(lib,"d3d12.lib")

class DirectXCommon;
class DirectionalLight;
class PointLight;
class SpotLight;
class GraphicsPipeline;
namespace RunaEngine{
	struct ModelDrawParameters;
	class Object3D;
	class Primitive3D;
	class Sprite;
	struct SpriteDrawCommand;
}

class PrimitiveGraphicsPipeline;
class TextureManager;
class SpriteGraphicsPipeline;

class Renderer {
public:
	void Initialize(
		DirectXCommon* directXCommon,
		TextureManager* textureManager,
		GraphicsPipeline* graphicsPipeline,
		PrimitiveGraphicsPipeline* primitiveGraphicsPipeline,
		DirectionalLight* directionalLight,
		PointLight* pointLight,
		SpotLight* spotLight,
		SpriteGraphicsPipeline* spriteGraphicsPipeline
	);

	void Begin();
	void Draw(RunaEngine::Object3D& object, const RunaEngine::ModelDrawParameters& parameters);
	void Draw(RunaEngine::Primitive3D& primitive);
	void Draw(RunaEngine::Sprite& sprite);
	void Draw(RunaEngine::Sprite& sprite, const RunaEngine::SpriteDrawCommand& command, int32_t width, int32_t height);
	void End();

	ID3D12GraphicsCommandList* GetCommandList() const;

private:
	DirectXCommon* directXCommon_ = nullptr;
	TextureManager* textureManager_ = nullptr;
	GraphicsPipeline* graphicsPipeline_ = nullptr;
	PrimitiveGraphicsPipeline* primitiveGraphicsPipeline_ = nullptr;
	DirectionalLight* directionalLight_ = nullptr;
	PointLight* pointLight_ = nullptr;
	SpotLight* spotLight_ = nullptr;
	SpriteGraphicsPipeline* spriteGraphicsPipeline_ = nullptr;
};
