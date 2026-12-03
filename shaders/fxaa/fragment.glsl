#version 460 core

in vec2 vUV;

uniform sampler2D uTexture;
uniform vec2 uInverseResolution;

out vec4 vColor;

const float FXAA_EDGE_THRESHOLD = 0.166;
const float FXAA_EDGE_THRESHOLD_MIN = 0.0833;
const float FXAA_SUBPIXEL_QUALITY = 0.75;
const float FXAA_SEARCH_THRESHOLD = 0.25;
const float FXAA_LUMA_EPSILON = 0.0001;

const int FXAA_SEARCH_STEPS = 12;
const float FXAA_SEARCH_STEP_SIZES[FXAA_SEARCH_STEPS] = float[FXAA_SEARCH_STEPS](
    1.0, 1.0, 1.0, 1.0, 1.0, 1.5, 2.0, 2.0, 2.0, 2.0, 4.0, 8.0
);

vec3 getSampleColor(vec2 position, vec2 offset) {
    return textureLod(
        uTexture,
        position + offset * uInverseResolution,
        0.0
    ).rgb;
}

float getLuma(vec3 color) {
    return dot(color, vec3(0.299, 0.587, 0.114));
}

float getSampleLuma(vec2 position) {
    return getLuma(textureLod(uTexture, position, 0.0).rgb);
}

void collectSampleColors(vec2 uv, out vec3 colors[3][3]) {
    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 3; x++) {
            vec2 offset = vec2(float(x - 1), float(y - 1));
            colors[y][x] = getSampleColor(uv, offset);
        }
    }
}

void collectSampleLumas(
    in vec3 colors[3][3],
    out float lumas[3][3]
) {
    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 3; x++) {
            lumas[y][x] = getLuma(colors[y][x]);
        }
    }
}

float getLumaMin(in float lumas[3][3]) {
    float result = lumas[0][0];

    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 3; x++) {
            result = min(result, lumas[y][x]);
        }
    }

    return result;
}

float getLumaMax(in float lumas[3][3]) {
    float result = lumas[0][0];

    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 3; x++) {
            result = max(result, lumas[y][x]);
        }
    }

    return result;
}

float getHorizontalEdgeScore(in float lumas[3][3]) {
    return
        abs(lumas[0][0] - 2.0 * lumas[1][0] + lumas[2][0]) +
        abs(lumas[0][1] - 2.0 * lumas[1][1] + lumas[2][1]) * 2.0 +
        abs(lumas[0][2] - 2.0 * lumas[1][2] + lumas[2][2]);
}

float getVerticalEdgeScore(in float lumas[3][3]) {
    return
        abs(lumas[2][0] - 2.0 * lumas[2][1] + lumas[2][2]) +
        abs(lumas[1][0] - 2.0 * lumas[1][1] + lumas[1][2]) * 2.0 +
        abs(lumas[0][0] - 2.0 * lumas[0][1] + lumas[0][2]);
}

float getSubpixelBlend(
    in float lumas[3][3],
    float lumaRange
) {
    if (lumaRange < FXAA_LUMA_EPSILON) {
        return 0.0;
    }

    float lumaAverage = (
        2.0 * (
            lumas[0][1] +
            lumas[1][0] +
            lumas[1][2] +
            lumas[2][1]
        ) +
        lumas[0][0] +
        lumas[0][2] +
        lumas[2][0] +
        lumas[2][2]
    ) / 12.0;

    float blend = clamp(
        abs(lumaAverage - lumas[1][1]) / lumaRange,
        0.0,
        1.0
    );

    blend = smoothstep(0.0, 1.0, blend);

    return blend * blend * FXAA_SUBPIXEL_QUALITY;
}

float searchEdge(
    vec2 uv,
    vec2 edgeStep,
    float lumaLocalAverage,
    float gradientScaled,
    out float lumaEndDelta
) {
    float travelled = 0.0;

    lumaEndDelta = 0.0;

    for (int i = 0; i < FXAA_SEARCH_STEPS; i++) {
        travelled += FXAA_SEARCH_STEP_SIZES[i];

        vec2 sampleUV = uv + edgeStep * travelled;

        lumaEndDelta = getSampleLuma(sampleUV) - lumaLocalAverage;

        if (abs(lumaEndDelta) >= gradientScaled) {
            break;
        }
    }

    return travelled;
}

void main() {
    vec3 sampleColors[3][3];
    float sampleLumas[3][3];

    collectSampleColors(vUV, sampleColors);
    collectSampleLumas(sampleColors, sampleLumas);

    float lumaMin = getLumaMin(sampleLumas);
    float lumaMax = getLumaMax(sampleLumas);
    float centerLuma = sampleLumas[1][1];

    float lumaRange = lumaMax - lumaMin;
    float threshold = max(FXAA_EDGE_THRESHOLD_MIN, lumaMax * FXAA_EDGE_THRESHOLD);

    if (lumaRange < threshold) {
        vColor = vec4(sampleColors[1][1], 1.0);
        return;
    }

    float horizontalScore = getHorizontalEdgeScore(sampleLumas);
    float verticalScore = getVerticalEdgeScore(sampleLumas);

    bool isHorizontal = horizontalScore >= verticalScore;

    float luma1 = isHorizontal ? sampleLumas[0][1] : sampleLumas[1][0];
    float luma2 = isHorizontal ? sampleLumas[2][1] : sampleLumas[1][2];

    float gradient1 = luma1 - centerLuma;
    float gradient2 = luma2 - centerLuma;

    bool is1Steepest = abs(gradient1) >= abs(gradient2);

    float gradientScaled = FXAA_SEARCH_THRESHOLD * max(abs(gradient1), abs(gradient2));

    float normalLength = isHorizontal
        ? uInverseResolution.y
        : uInverseResolution.x;

    float normalSign = is1Steepest ? -1.0 : 1.0;

    vec2 normalDirection = isHorizontal
        ? vec2(0.0, normalSign * normalLength)
        : vec2(normalSign * normalLength, 0.0);

    vec2 edgeStep = isHorizontal
        ? vec2(uInverseResolution.x, 0.0)
        : vec2(0.0, uInverseResolution.y);

    float lumaLocalAverage = 0.5 * (
        (is1Steepest ? luma1 : luma2) + centerLuma
    );

    vec2 edgeUV = vUV + normalDirection * 0.5;

    float lumaEndDelta1;
    float lumaEndDelta2;

    float distance1 = searchEdge(
        edgeUV,
        -edgeStep,
        lumaLocalAverage,
        gradientScaled,
        lumaEndDelta1
    );

    float distance2 = searchEdge(
        edgeUV,
        edgeStep,
        lumaLocalAverage,
        gradientScaled,
        lumaEndDelta2
    );

    bool isDirection1 = distance1 < distance2;

    float nearestDistance = min(distance1, distance2);
    float edgeLength = distance1 + distance2;

    float pixelOffset = 0.5 - nearestDistance / edgeLength;

    bool isCenterSmaller = centerLuma < lumaLocalAverage;

    float nearestEndDelta = isDirection1 ? lumaEndDelta1 : lumaEndDelta2;

    bool isCorrectVariation = (nearestEndDelta < 0.0) != isCenterSmaller;

    float edgeOffset = isCorrectVariation ? pixelOffset : 0.0;

    float subpixelOffset = getSubpixelBlend(sampleLumas, lumaRange);

    float finalOffset = max(edgeOffset, subpixelOffset);

    vec2 finalUV = vUV + normalDirection * finalOffset;

    vColor = vec4(textureLod(uTexture, finalUV, 0.0).rgb, 1.0);
}
