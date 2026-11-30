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

#include <cstdint>

namespace Wrench::Renderer {

enum class ColorFormat {
    RGBA8,
    RGBA16F
};

enum class DepthFormat {
    None,
    Depth,
    DepthStencil
};

struct RenderTargetDesc {
    uint32_t width = 0;
    uint32_t height = 0;
    ColorFormat colorFormat = ColorFormat::RGBA8;
    DepthFormat depthFormat = DepthFormat::Depth;
};

class RenderTarget {
public:
    explicit RenderTarget(const RenderTargetDesc& desc);
    ~RenderTarget();

    void bind() const;
    void resize(uint32_t width, uint32_t height);

    const RenderTargetDesc& desc() const;
    unsigned int framebuffer() const;
    unsigned int textureColor() const;
    unsigned int textureDepth() const;

    RenderTarget(const RenderTarget&) = delete;
    RenderTarget& operator=(const RenderTarget&) = delete;
    RenderTarget(RenderTarget&& other) noexcept;
    RenderTarget& operator=(RenderTarget&& other) noexcept;
protected:

private:
    void create_();
    void destroy_();

    RenderTargetDesc desc_;

    unsigned int framebuffer_ = 0;
    unsigned int texture_color_ = 0;
    unsigned int texture_depth_ = 0;
};

}
