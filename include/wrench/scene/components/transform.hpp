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
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#pragma once

#include "wrench/scene/scene.hpp"
#include "wrench/utils/vector/transform.hpp"
#include "wrench/utils/vector/vec3.hpp"

namespace Wrench::Scene {

class TransformComponent : public Component {
public:
    Mat4 getMatrix() const;
    Mat4 getWorldMatrix() const;

    Vec3 getPosition() const;
    Vec3 getRotation() const;
    Vec3 getScale() const;

    Vec3 getWorldPosition() const;
    Vec3 getWorldRotation() const;
    Vec3 getWorldScale() const;

    void setPosition(
        const Vec3& position,
        const TransformOptions& options = {}
    );

    void setRotation(
        const Vec3& rotation,
        const TransformOptions& options = {}
    );

    void setScale(
        const Vec3& scale,
        const TransformOptions& options = {}
    );

    void moveBy(
        const Vec3& deltaPosition,
        const TransformOptions& options = {}
    );

    void rotateBy(
        const Vec3& deltaRotation,
        const TransformOptions& options = {}
    );

    void scaleBy(
        const Vec3& deltaScale,
        const TransformOptions& options = {}
    );

    void lookAt(const Vec3& target);

    Vec3 forward() const;
    Vec3 right() const;
    Vec3 up() const;

protected:

private:
    Transform local_;
};

}
