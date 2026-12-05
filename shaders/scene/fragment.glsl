#version 460 core

uniform vec3 uColor;
uniform sampler2D uTexture;
uniform bool uHasTexture;

uniform vec3 uAmbientLightColor;
uniform float uAmbientLightIntensity;

in vec3 vPosition;
in vec3 vNormal;
in vec2 vUV;

out vec4 vColor;

void main() {
    vec4 finalColor = vec4(1.0, 1.0, 1.0, 1.0);

    finalColor *= vec4(uColor, 1.0);
    if (uHasTexture) finalColor *= texture(uTexture, vUV);
    finalColor *= vec4(uAmbientLightColor * uAmbientLightIntensity, 1.0);

    vColor = finalColor;
}
