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

#include "wrench/renderer/target.hpp"
#include "wrench/renderer/shader/shader.hpp"

#include <memory>

namespace Wrench::Renderer::Passes {

class FXAAPass {
public:
    FXAAPass();
    ~FXAAPass();

    FXAAPass(const FXAAPass&) = delete;
    FXAAPass& operator=(const FXAAPass&) = delete;
    FXAAPass(FXAAPass&& other) = delete;
    FXAAPass& operator=(FXAAPass&& other) = delete;

    void execute(
        unsigned int texture,
        const RenderTarget& target
    ) const;

protected:

private:
    std::unique_ptr<Shader> shader_ = nullptr;
    unsigned int vao_ = 0;
};

}
