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

#include "wrench/renderer/target.hpp"
#include "wrench/utils/log.hpp"
#include <glad.h>

namespace {

GLenum color_format_to_gl(Wrench::Renderer::ColorFormat format) {
    switch (format) {
        case Wrench::Renderer::ColorFormat::RGBA8: return GL_RGBA8;
        case Wrench::Renderer::ColorFormat::RGBA16F: return GL_RGBA16F;
    }

    return GL_NONE;
}

GLenum depth_format_to_gl(Wrench::Renderer::DepthFormat format) {
    switch (format) {
        case Wrench::Renderer::DepthFormat::None: return GL_NONE;
        case Wrench::Renderer::DepthFormat::Depth: return GL_DEPTH_COMPONENT24;
        case Wrench::Renderer::DepthFormat::DepthStencil: return GL_DEPTH24_STENCIL8;
    }

    return GL_NONE;
}

GLenum depth_format_to_gl_attachment(Wrench::Renderer::DepthFormat format) {
    switch (format) {
        case Wrench::Renderer::DepthFormat::None: return GL_NONE;
        case Wrench::Renderer::DepthFormat::Depth: return GL_DEPTH_ATTACHMENT;
        case Wrench::Renderer::DepthFormat::DepthStencil: return GL_DEPTH_STENCIL_ATTACHMENT;
    }

    return GL_NONE;
}

}

namespace Wrench::Renderer {

RenderTarget::RenderTarget(const RenderTargetDesc& desc) {
    if (desc.width == 0 || desc.height == 0) {
        Log(
            LogLevel::Error,
            LogCategory::Renderer,
            "Invalid framebuffer dimensions: {}x{}",
            desc.width,
            desc.height
        );

        return;
    }

    desc_ = desc;

    create_();
}

RenderTarget::~RenderTarget() {
    destroy_();
}

RenderTarget::RenderTarget(RenderTarget&& other) noexcept {
    desc_ = other.desc_;
    framebuffer_ = other.framebuffer_;
    texture_color_ = other.texture_color_;
    texture_depth_ = other.texture_depth_;

    other.framebuffer_ = 0;
    other.texture_color_ = 0;
    other.texture_depth_ = 0;
}

RenderTarget& RenderTarget::operator=(RenderTarget&& other) noexcept {
    if (this == &other) return *this;

    destroy_();

    desc_ = other.desc_;
    framebuffer_ = other.framebuffer_;
    texture_color_ = other.texture_color_;
    texture_depth_ = other.texture_depth_;

    other.framebuffer_ = 0;
    other.texture_color_ = 0;
    other.texture_depth_ = 0;

    return *this;
}

void RenderTarget::bind() const {
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_);

    glViewport(
        0,
        0,
        static_cast<GLsizei>(desc_.width),
        static_cast<GLsizei>(desc_.height)
    );
}

void RenderTarget::resize(uint32_t width, uint32_t height) {
    if (width == 0 || height == 0) return;
    if (width == desc_.width && height == desc_.height) return;

    destroy_();

    desc_.width = width;
    desc_.height = height;

    create_();
}

const RenderTargetDesc& RenderTarget::desc() const {
    return desc_;
}

unsigned int RenderTarget::framebuffer() const {
    return framebuffer_;
}

unsigned int RenderTarget::textureColor() const {
    return texture_color_;
}

unsigned int RenderTarget::textureDepth() const {
    return texture_depth_;
}

void RenderTarget::create_() {
    glCreateFramebuffers(1, &framebuffer_);

    glCreateTextures(GL_TEXTURE_2D, 1, &texture_color_);

    glTextureStorage2D(
        texture_color_,
        1,
        color_format_to_gl(desc_.colorFormat),
        static_cast<GLsizei>(desc_.width),
        static_cast<GLsizei>(desc_.height)
    );

    glTextureParameteri(texture_color_, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(texture_color_, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(texture_color_, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(texture_color_, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glNamedFramebufferTexture(
        framebuffer_,
        GL_COLOR_ATTACHMENT0,
        texture_color_,
        0
    );

    if (desc_.depthFormat != DepthFormat::None) {
        glCreateTextures(GL_TEXTURE_2D, 1, &texture_depth_);

        glTextureStorage2D(
            texture_depth_,
            1,
            depth_format_to_gl(desc_.depthFormat),
            static_cast<GLsizei>(desc_.width),
            static_cast<GLsizei>(desc_.height)
        );

        glNamedFramebufferTexture(
            framebuffer_,
            depth_format_to_gl_attachment(desc_.depthFormat),
            texture_depth_,
            0
        );
    }

    GLenum status = glCheckNamedFramebufferStatus(
        framebuffer_,
        GL_FRAMEBUFFER
    );

    if (status != GL_FRAMEBUFFER_COMPLETE) {
        Log(
            LogLevel::Error,
            LogCategory::Renderer,
            "Incomplete framebuffer: ID = {}; Status = {:#x}",
            framebuffer_,
            status
        );
    }
}

void RenderTarget::destroy_() {
    if (desc_.depthFormat != DepthFormat::None && texture_depth_ != 0) {
        glDeleteTextures(1, &texture_depth_);
    }
    glDeleteTextures(1, &texture_color_);
    glDeleteFramebuffers(1, &framebuffer_);

    framebuffer_ = 0;
    texture_color_ = 0;
    texture_depth_ = 0;
}

}
