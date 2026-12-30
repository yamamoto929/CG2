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
struct PointLight
{
    float32_t4 color; // ライトの色
    float32_t3 position; // ライトの位置
    float intensity; // 輝度
    float radius;
    float decay;
};
struct SpotLight
{
    float32_t4 color;
    float32_t3 position;
    float32_t intensity;
    float32_t3 direction;
    float32_t distance;
    float32_t decay;
    float32_t cosAngle;
    float32_t cosFalloffStart;
};

ConstantBuffer<Material> gMaterial : register(b0);
Texture2D<float32_t4> gTexture : register(t0);
SamplerState gSampler : register(s0);
ConstantBuffer<DirectionalLight> gDirectionalLight : register(b1);
ConstantBuffer<Camera> gCamera : register(b2);
ConstantBuffer<PointLight> gPointLight : register(b3);
ConstantBuffer<SpotLight> gSpotLight : register(b4);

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
    
    float32_t3 pointLightDirection = normalize(input.worldPosition - gPointLight.position);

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
    
    float32_t3 diffuseDirectionalLight = gMaterial.color.rgb * textureColor.rgb * gDirectionalLight.color.rgb * cos * gDirectionalLight.intensity;
    
    float32_t3 specularDirectionalLight =
    gDirectionalLight.color.rgb * gDirectionalLight.intensity * specularPow * float32_t3(1.0f, 1.0f, 1.0f);

    float32_t3 normal = normalize(input.normal);
    float32_t distance = length(gPointLight.position - input.worldPosition);
    float32_t factor = pow(saturate(-distance / gPointLight.radius + 1.0), gPointLight.decay);
    float32_t3 pointLightColor = gPointLight.color.rgb * gPointLight.intensity * factor;

    // 拡散反射
    float32_t pointNdotL = dot(normal, -pointLightDirection);
    float32_t pointDiffuseFactor = saturate(pointNdotL);

    if (gMaterial.lightingMode == LIGHTING_HALF_LAMBERT) {
        pointDiffuseFactor = pow(saturate(pointNdotL * 0.5f + 0.5f), 2.0f);
    }

    float32_t3 diffusePointLight =
    baseColor.rgb * pointLightColor * pointDiffuseFactor;

    // 鏡面反射 
    float32_t3 pointReflect = reflect(pointLightDirection, normal);
    float32_t pointRdotE = saturate(dot(pointReflect, toEye));
    float32_t pointSpecularFactor = pow(pointRdotE, gMaterial.shininess);

    float32_t3 specularPointLight = pointLightColor * pointSpecularFactor;
    
    // ============================================
    // スポットライト
    // ============================================
    
    // 拡散反射
    float32_t3 spotLightDirectionOnSurface = normalize(input.worldPosition - gSpotLight.position);
    float32_t spotLightDistance = length(input.worldPosition - gSpotLight.position);
    float32_t attenuationFactor = pow(saturate(1.0f - spotLightDistance / gSpotLight.distance), gSpotLight.decay);
    float32_t cosAngle = dot(spotLightDirectionOnSurface, gSpotLight.direction);
    float32_t falloffFactor = saturate((cosAngle - gSpotLight.cosAngle) / (gSpotLight.cosFalloffStart-gSpotLight.cosAngle));
    float32_t3 spotLightColor = gSpotLight.color.rgb * gSpotLight.intensity * attenuationFactor * falloffFactor;
    
    float32_t spotLightNdotL = dot(normal, -spotLightDirectionOnSurface);
    float32_t spotLightDiffuseFactor = saturate(spotLightNdotL);

    if (gMaterial.lightingMode == LIGHTING_HALF_LAMBERT) {
        spotLightDiffuseFactor = pow(saturate(spotLightNdotL * 0.5f + 0.5f), 2.0f);
    }
    float32_t3 diffuseSpotLight = baseColor.rgb * spotLightColor * spotLightColor;
    
    // 鏡面反射
    float32_t3 spotLightReflect = reflect(spotLightDirectionOnSurface, normal);
    float32_t3 specularSpotLight = spotLightColor * pow(saturate(dot(spotLightReflect, toEye)), gMaterial.shininess);
    output.color.rgb = diffuseDirectionalLight + specularDirectionalLight
                 + diffusePointLight + specularPointLight
                 + diffuseSpotLight + specularSpotLight;
    output.color.a = baseColor.a;
    if (output.color.a == 0.0) {
        discard;
    };
    
    return output;
}

