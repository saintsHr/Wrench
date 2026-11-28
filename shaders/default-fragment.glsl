#version 460 core

uniform vec3 uColor;
uniform sampler2D uTexture;
uniform bool uHasTexture;

in vec3 vPosition;
in vec3 vNormal;
in vec2 vUV;

out vec4 fragColor;

void main() {
    vec4 finalColor = vec4(1.0, 1.0, 1.0, 1.0);

    finalColor *= vec4(uColor, 1.0);
    if (uHasTexture) finalColor *= texture(uTexture, vUV);

    fragColor = finalColor;
}
