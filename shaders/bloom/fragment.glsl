#version 460 core

in vec2 vUV;

uniform sampler2D uTexture;

out vec4 vColor;

void main() {
    vColor = texture(uTexture, vUV);
}
