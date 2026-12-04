#version 460 core

in vec2 vUV;

uniform sampler2D uTexture;
uniform float uExposure;

out vec4 vColor;

vec3 acesToneMapping(vec3 color) {
    const float a = 2.51;
    const float b = 0.03;
    const float c = 2.43;
    const float d = 0.59;
    const float e = 0.14;

    return clamp(
        (color * (a * color + b)) /
        (color * (c * color + d) + e),
        0.0, 1.0
    );
}

vec3 linearToSRGB(vec3 color) {
    vec3 low = color * 12.92;
    vec3 high = 1.055 * pow(color, vec3(1.0 / 2.4)) - 0.055;

    return mix(
        high, low,
        lessThanEqual(color, vec3(0.0031308))
    );
}

void main() {
    vec4 color = texture(uTexture, vUV);

    color.rgb *= uExposure;
    color.rgb = acesToneMapping(color.rgb);
    color.rgb = linearToSRGB(color.rgb);

    vColor = color;
}
