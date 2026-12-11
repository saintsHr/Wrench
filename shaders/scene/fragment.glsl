#version 460 core

struct AmbientLightData {
    vec3 color;
    float intensity;
};

struct DirectionalLightData {
    vec3 direction;
    vec3 color;
    float intensity;
};

uniform vec3 uColor;
uniform sampler2D uTexture;
uniform bool uHasTexture;

layout(std430, binding = 0) readonly buffer lightsBuffer {
    AmbientLightData ambientLight;
    DirectionalLightData directionalLights[];
};

uniform uint uDirectionalLightsCount;

uniform vec3 uViewPosition;

uniform float uShininess;
uniform float uSpecular;

in vec3 vPosition;
in vec3 vNormal;
in vec2 vUV;

out vec4 vColor;

vec3 calculateDirectionalLight(DirectionalLightData light, vec3 normal) {
    vec3 lightDir = normalize(-light.direction);
    vec3 viewDir = normalize(uViewPosition - vPosition);
    vec3 reflectDir = reflect(-lightDir, normal);

    float diffuseFactor = max(dot(normal, lightDir), 0.0);
    float specularFactor = 0.0;

    if (diffuseFactor > 0.0) {
        specularFactor = pow(max(dot(viewDir, reflectDir), 0.0), uShininess);
    }

    vec3 diffuse = diffuseFactor * light.color;
    vec3 specular = uSpecular * specularFactor * light.color;

    return (diffuse + specular) * light.intensity;
}

void main() {
    vec4 albedo = vec4(0.0, 0.0, 0.0, 1.0);
    vec3 lighting = vec3(0.0, 0.0, 0.0);

    albedo += vec4(uColor, 0.0);
    if (uHasTexture) albedo *= texture(uTexture, vUV);

    lighting += ambientLight.color * ambientLight.intensity;

    for (uint i = 0; i < uDirectionalLightsCount; i++) {
        lighting += calculateDirectionalLight(
            directionalLights[i],
            normalize(vNormal)
        );
    }

    vColor = vec4(albedo.rgb * lighting, albedo.a);
}
