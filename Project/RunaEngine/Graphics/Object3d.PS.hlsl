#include "object3d.hlsli"
static const int32_t LIGHTING_NONE = 0;
static const int32_t LIGHTING_HALF_LAMBERT = 1;
static const int32_t LIGHTING_LAMBERT = 2;

struct Material
{
    float32_t4 color;
    int32_t lightingMode;
    float32_t4x4 uvTransform;
    float32_t shininess;
};
struct DirectionalLight
{
    float32_t4 color;
    float32_t3 direction;
    float intensity;
};
struct PixelShaderOutput
{
    float32_t4 color : SV_TARGET0;
};
struct Camera
{
    float32_t3 worldPosition;
};
ConstantBuffer<Material> gMaterial : register(b0);
Texture2D<float32_t4> gTexture : register(t0);
SamplerState gSampler : register(s0);
ConstantBuffer<DirectionalLight> gDirectionalLight : register(b1);
ConstantBuffer<Camera> gCamera : register(b2);

PixelShaderOutput main(VertexShaderOutput input)
{
    PixelShaderOutput output;

    float4 transformedUV =
        mul(float32_t4(input.texcoord, 0.0f, 1.0f), gMaterial.uvTransform);

    float32_t4 textureColor =
        gTexture.Sample(gSampler, transformedUV.xy);
   
    float32_t4 baseColor =
        gMaterial.color * textureColor;
    
    if (baseColor.a == 0.0) {
        discard;
    };
    

    if (gMaterial.lightingMode == LIGHTING_NONE) {
        output.color = baseColor;
        return output;
    }

    float32_t NdotL =
        dot(normalize(input.normal), -gDirectionalLight.direction);

    float32_t cos = 1.0f;

    if (gMaterial.lightingMode == LIGHTING_HALF_LAMBERT) {
        cos = pow(saturate(NdotL * 0.5f + 0.5f), 2.0f);
    } else if (gMaterial.lightingMode == LIGHTING_LAMBERT) {
        cos = saturate(NdotL);
    }
    
    float32_t3 toEye = normalize(gCamera.worldPosition - input.worldPosition);
    float32_t3 reflectLight = reflect(gDirectionalLight.direction, normalize(input.normal));
    float RdotE = dot(reflectLight, toEye);
    
    float32_t3 halfVector = normalize(-gDirectionalLight.direction + toEye);
    float NDotH = dot(normalize(input.normal), halfVector);
    float specularPow = pow(saturate(RdotE), gMaterial.shininess);
    
    float32_t3 diffuse = gMaterial.color.rgb * textureColor.rgb * gDirectionalLight.color.rgb * cos * gDirectionalLight.intensity;
    
    float32_t3 specular =
    gDirectionalLight.color.rgb * gDirectionalLight.intensity * specularPow * float32_t3(1.0f, 1.0f, 1.0f);

    output.color.rgb = diffuse+ specular;

    output.color.a = baseColor.a;
    if (output.color.a == 0.0) {
        discard;
    };
    
    return output;
}

