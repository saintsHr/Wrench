/*
MIT License

Copyright (c) 2026 saintsHr

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
*/

#include "wrench/scene/components/camera.hpp"
#include "wrench/scene/components/transform.hpp"

namespace Wrench::Scene {

namespace {

Quaternion quaternionFromWorldMatrix(const Mat4& m, const Vec3& scale) {
    if (scale.x == 0 || scale.y == 0 || scale.z == 0) {
        return Quaternion::identity();
    }

    float m00 = m(0,0) / scale.x;
    float m01 = m(1,0) / scale.y;
    float m02 = m(2,0) / scale.z;

    float m10 = m(0,1) / scale.x;
    float m11 = m(1,1) / scale.y;
    float m12 = m(2,1) / scale.z;

    float m20 = m(0,2) / scale.x;
    float m21 = m(1,2) / scale.y;
    float m22 = m(2,2) / scale.z;

    Quaternion q;
    float trace = m00 + m11 + m22;

    if (trace > 0) {
        float s = std::sqrt(trace + 1.0f) * 2.0f;
        q.w = 0.25f * s;
        q.x = (m21 - m12) / s;
        q.y = (m02 - m20) / s;
        q.z = (m10 - m01) / s;
    } else if (m00 > m11 && m00 > m22) {
        float s = std::sqrt(1.0f + m00 - m11 - m22) * 2.0f;
        q.w = (m21 - m12) / s;
        q.x = 0.25f * s;
        q.y = (m01 + m10) / s;
        q.z = (m02 + m20) / s;
    } else if (m11 > m22) {
        float s = std::sqrt(1.0f + m11 - m00 - m22) * 2.0f;
        q.w = (m02 - m20) / s;
        q.x = (m01 + m10) / s;
        q.y = 0.25f * s;
        q.z = (m12 + m21) / s;
    } else {
        float s = std::sqrt(1.0f + m22 - m00 - m11) * 2.0f;
        q.w = (m10 - m01) / s;
        q.x = (m02 + m20) / s;
        q.y = (m12 + m21) / s;
        q.z = 0.25f * s;
    }

    return q.normalized();
}

}

Mat4 CameraComponent::getViewMatrix() const {
    auto* t = scene().getComponentOfType<TransformComponent>(owner);
    if (!t) {
        return Mat4::identity();
    }

    Vec3 worldPosition = t->getWorldPosition();
    Quaternion worldRotation = quaternionFromWorldMatrix(t->getWorldMatrix(), t->getWorldScale());

    Vec3 forward = worldRotation * Vec3(0, 0, -1);
    Vec3 up = worldRotation * Vec3(0, 1, 0);

    return Mat4::lookAt(
        worldPosition,
        worldPosition + forward,
        up
    );
}

Mat4 CameraComponent::getProjectionMatrix() const {
    return Mat4::perspective(
        fov,
        aspectRatio,
        NEAR_PLANE_,
        FAR_PLANE_
    );
}

}
