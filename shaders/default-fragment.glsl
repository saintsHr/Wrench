#version 460 core

uniform vec3 uColor;
uniform sampler2D uTexture;
uniform bool uHasTexture;

in vec3 vPosition;
in vec3 vNormal;
in vec2 vUV;

out vec4 fragColor;

void main() {
    if (uHasTexture) {
        fragColor = texture(uTexture, vUV);
    } else {
        fragColor = vec4(uColor, 1.0);
    }
}
