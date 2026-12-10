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

#include <unordered_set>
#include <wrench/utils/vector/vec2.hpp>

namespace Wrench::Window {
    class Window;
}

struct GLFWwindow;

namespace Wrench::Input {

enum class MouseButton {
    Left, Right, Middle,
    Button4, Button5, Button6, Button7, Button8,
    Unknown
};

enum class MouseMode {
    Normal, Hidden, Locked
};

class Mouse {

public:
    void update();

    bool isButtonDown(MouseButton button) const;
    Vec2 getPosition() const;
    Vec2 getDelta() const;

    void setMouseMode(MouseMode mode);
    MouseMode getMouseMode() const;

private:
    friend class Wrench::Window::Window;

    void on_button_event(MouseButton button, bool pressed);
    void on_move_event(Vec2 position);

    GLFWwindow* window_ = nullptr;

    std::unordered_set<MouseButton> pressed_buttons_;
    MouseMode mode_;

    Vec2 position_ = {0, 0};
    Vec2 old_position_ = {0, 0};
    Vec2 delta_ = {0, 0};
};

}
