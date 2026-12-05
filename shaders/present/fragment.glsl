#version 460 core

in vec2 vUV;

uniform sampler2D uTexture;

out vec4 vColor;

vec3 linearToSRGB(vec3 color) {
    vec3 low = color * 12.92;
    vec3 high = 1.055 * pow(color, vec3(1.0 / 2.4)) - 0.055;

    return mix(
        high, low,
        lessThanEqual(color, vec3(0.0031308))
    );
}

void main() {
    vec4 finalColor = texture(uTexture, vUV);

    finalColor.rgb = linearToSRGB(finalColor.rgb);

    vColor = finalColor;
}
