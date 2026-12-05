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
#include "wrench/utils/vector/mat4.hpp"
#include "wrench/window/window.hpp"

namespace Wrench::Scene {

class CameraComponent : public Component {
public:
    float fov = 70.0f;
    float exposure = 1.0f;

    float aspectRatio =
        Wrench::Window::DEFAULT_WINDOW_SIZE.x /
        Wrench::Window::DEFAULT_WINDOW_SIZE.y;

    Mat4 getViewMatrix() const;
    Mat4 getProjectionMatrix() const;

protected:

private:
    static constexpr float NEAR_PLANE_ = 0.1f;
    static constexpr float FAR_PLANE_ = 1000.0f;
};

}
