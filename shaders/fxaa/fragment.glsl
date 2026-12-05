#version 460 core

in vec2 vUV;

uniform sampler2D uTexture;
uniform vec2 uInverseResolution;

out vec4 vColor;

#define FXAA_LINEAR_INPUT

const float FXAA_EDGE_THRESHOLD = 0.166;
const float FXAA_EDGE_THRESHOLD_MIN = 0.0833;
const float FXAA_SUBPIXEL_QUALITY = 0.75;
const float FXAA_SEARCH_THRESHOLD = 0.25;

const int FXAA_SEARCH_STEPS = 12;
const float FXAA_SEARCH_STEP_SIZES[FXAA_SEARCH_STEPS] = float[FXAA_SEARCH_STEPS](
    1.0, 1.0, 1.0, 1.0, 1.0, 1.5, 2.0, 2.0, 2.0, 2.0, 4.0, 8.0
);

#define OFFSET_LUMA(x, y) getLuma(textureLodOffset(uTexture, vUV, 0.0, ivec2(x, y)).rgb)

float getLuma(vec3 color) {
    #ifdef FXAA_LINEAR_INPUT
        return sqrt(dot(color, vec3(0.299, 0.587, 0.114)));
    #else
        return dot(color, vec3(0.299, 0.587, 0.114));
    #endif
}

float getSampleLuma(vec2 uv) {
    return getLuma(textureLod(uTexture, uv, 0.0).rgb);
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
        lumaEndDelta = getSampleLuma(uv + edgeStep * travelled) - lumaLocalAverage;

        if (abs(lumaEndDelta) >= gradientScaled) {
            break;
        }
    }

    return travelled;
}

void main() {
    vec3  centerColor = textureLod(uTexture, vUV, 0.0).rgb;
    float lM = getLuma(centerColor);
    float lD = OFFSET_LUMA(0, -1);
    float lU = OFFSET_LUMA(0, 1);
    float lL = OFFSET_LUMA(1, 0);
    float lR = OFFSET_LUMA(1, 0);

    float crossMin = min(lM, min(min(lD, lU), min(lL, lR)));
    float crossMax = max(lM, max(max(lD, lU), max(lL, lR)));

    if ((crossMax - crossMin) < max(FXAA_EDGE_THRESHOLD_MIN, crossMax * FXAA_EDGE_THRESHOLD)) {
        vColor = vec4(centerColor, 1.0);
        return;
    }

    float lDL = OFFSET_LUMA(-1, -1);
    float lDR = OFFSET_LUMA(1, -1);
    float lUL = OFFSET_LUMA(-1, 1);
    float lUR = OFFSET_LUMA(1, 1);

    float lumaMin = min(crossMin, min(min(lDL, lDR), min(lUL, lUR)));
    float lumaMax = max(crossMax, max(max(lDL, lDR), max(lUL, lUR)));
    float lumaRange = lumaMax - lumaMin;

    float horizontalScore =
        abs(lDL - 2.0 * lL + lUL) +
        abs(lD  - 2.0 * lM + lU) * 2.0 +
        abs(lDR - 2.0 * lR + lUR);

    float verticalScore =
        abs(lUL - 2.0 * lU + lUR) +
        abs(lL  - 2.0 * lM + lR) * 2.0 +
        abs(lDL - 2.0 * lD + lDR);

    bool isHorizontal = horizontalScore >= verticalScore;

    float luma1 = isHorizontal ? lD : lL;
    float luma2 = isHorizontal ? lU : lR;

    float gradient1 = luma1 - lM;
    float gradient2 = luma2 - lM;

    bool  is1Steepest = abs(gradient1) >= abs(gradient2);
    float gradientScaled = FXAA_SEARCH_THRESHOLD * max(abs(gradient1), abs(gradient2));

    float normalLength = isHorizontal ? uInverseResolution.y : uInverseResolution.x;
    float normalSign = is1Steepest ? -1.0 : 1.0;

    vec2 normalDirection = isHorizontal
        ? vec2(0.0, normalSign * normalLength)
        : vec2(normalSign * normalLength, 0.0);

    vec2 edgeStep = isHorizontal
        ? vec2(uInverseResolution.x, 0.0)
        : vec2(0.0, uInverseResolution.y);

    float lumaLocalAverage = 0.5 * ((is1Steepest ? luma1 : luma2) + lM);
    vec2  edgeUV = vUV + normalDirection * 0.5;

    float lumaEndDelta1;
    float lumaEndDelta2;
    float distance1 = searchEdge(edgeUV, -edgeStep, lumaLocalAverage, gradientScaled, lumaEndDelta1);
    float distance2 = searchEdge(edgeUV,  edgeStep, lumaLocalAverage, gradientScaled, lumaEndDelta2);

    bool  isDirection1 = distance1 < distance2;
    float nearestDistance = min(distance1, distance2);
    float edgeLength = distance1 + distance2;
    float pixelOffset = 0.5 - nearestDistance / edgeLength;

    float nearestEndDelta = isDirection1 ? lumaEndDelta1 : lumaEndDelta2;
    bool  isCenterSmaller = lM < lumaLocalAverage;
    bool  isCorrectVariation = (nearestEndDelta < 0.0) != isCenterSmaller;

    float edgeOffset = isCorrectVariation ? pixelOffset : 0.0;

    float lumaAverage = (2.0 * (lD + lU + lL + lR) + lDL + lDR + lUL + lUR) / 12.0;
    float subBlend = smoothstep(0.0, 1.0, clamp(abs(lumaAverage - lM) / lumaRange, 0.0, 1.0));
    float subpixelOffset = subBlend * subBlend * FXAA_SUBPIXEL_QUALITY;

    float finalOffset = max(edgeOffset, subpixelOffset);

    vColor = vec4(textureLod(uTexture, vUV + normalDirection * finalOffset, 0.0).rgb, 1.0);
}
