#version 460 core

in vec2 vUV;

uniform sampler2D uTexture;
uniform float uExposure;

out vec4 vColor;

const mat3 ACES_INPUT = mat3(
    vec3(0.59719, 0.07600, 0.02840),
    vec3(0.35458, 0.90834, 0.13383),
    vec3(0.04823, 0.01566, 0.83777)
);

const mat3 ACES_OUTPUT = mat3(
    vec3( 1.60475, -0.10208, -0.00327),
    vec3(-0.53108,  1.10813, -0.07276),
    vec3(-0.07367, -0.00605,  1.07602)
);

vec3 RTTAndODTFit(vec3 v) {
    vec3 a = v * (v + 0.0245786) - 0.000090537;
    vec3 b = v * (0.983729 * v + 0.4329510) + 0.238081;
    return a / b;
}

vec3 acesTonemap(vec3 color) {
    color = max(color, vec3(0.0));

    color = ACES_INPUT * color;
    color = RTTAndODTFit(color);
    color = ACES_OUTPUT * color;

    return clamp(color, 0.0, 1.0);
}

void main() {
    vec4 finalColor = texture(uTexture, vUV);

    finalColor.rgb *= uExposure;
    finalColor.rgb = acesTonemap(finalColor.rgb);

    vColor = finalColor;
}
