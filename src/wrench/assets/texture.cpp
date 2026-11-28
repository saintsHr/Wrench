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

#include "wrench/assets/texture.hpp"
#include "wrench/assets/image.hpp"
#include <glad.h>

namespace Wrench::Assets {

namespace {

static GLenum format_internal_to_gl(ImageFormat format) {
    switch (format) {
        case ImageFormat::R8:    return GL_R8;
        case ImageFormat::RG8:   return GL_RG8;
        case ImageFormat::RGB8:  return GL_RGB8;
        case ImageFormat::RGBA8: return GL_RGBA8;
    }

    return GL_RGBA8;
}

static GLenum format_to_gl(ImageFormat format) {
    switch (format) {
        case ImageFormat::R8:    return GL_RED;
        case ImageFormat::RG8:   return GL_RG;
        case ImageFormat::RGB8:  return GL_RGB;
        case ImageFormat::RGBA8: return GL_RGBA;
    }

    return GL_RGBA;
}

static GLenum filter_to_gl(TextureFilter filter) {
    switch (filter) {
        case TextureFilter::Nearest: return GL_NEAREST;
        case TextureFilter::Linear:  return GL_LINEAR;
    }

    return GL_LINEAR;
}

static GLenum wrap_to_gl(TextureWrap wrap) {
    switch (wrap) {
        case TextureWrap::Repeat:         return GL_REPEAT;
        case TextureWrap::RepeatMirrored: return GL_MIRRORED_REPEAT;
        case TextureWrap::ClampToEdge:    return GL_CLAMP_TO_EDGE;
        case TextureWrap::ClampToBorder:  return GL_CLAMP_TO_BORDER;
    }

    return GL_REPEAT;
}

}

Texture::Texture() {
    if (id_ == 0) {
        glCreateTextures(GL_TEXTURE_2D, 1, &id_);
    }
};

Texture::~Texture() {
    if (id_ != 0) {
        glDeleteTextures(1, &id_);
    }
}

void Texture::load(const Wrench::Assets::Image& image) {
    if (id_ != 0) {
        glDeleteTextures(1, &id_);
        id_ = 0;
    }

    if (id_ == 0) {
        glCreateTextures(GL_TEXTURE_2D, 1, &id_);
    }

    glTextureStorage2D(
        id_,
        1,
        format_internal_to_gl(image.format()),
        static_cast<GLsizei>(image.width()),
        static_cast<GLsizei>(image.height())
    );

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glTextureSubImage2D(
        id_,
        0,
        0, 0,
        static_cast<GLsizei>(image.width()),
        static_cast<GLsizei>(image.height()),
        format_to_gl(image.format()),
        GL_UNSIGNED_BYTE,
        image.data().data()
    );

    apply_parameters_();
}

void Texture::setFilter(TextureFilter filter) {
    filter_ = filter;
    apply_parameters_();
}

void Texture::setWrap(TextureWrap wrap) {
    wrap_ = wrap;
    apply_parameters_();
}

TextureFilter Texture::filter() const {
    return filter_;
}

TextureWrap Texture::wrap() const {
    return wrap_;
}

unsigned int Texture::id() const {
    return id_;
}

void Texture::apply_parameters_() {
    glTextureParameteri(id_, GL_TEXTURE_MIN_FILTER, static_cast<GLint>(filter_to_gl(filter_)));
    glTextureParameteri(id_, GL_TEXTURE_MAG_FILTER, static_cast<GLint>(filter_to_gl(filter_)));
    glTextureParameteri(id_, GL_TEXTURE_WRAP_S, static_cast<GLint>(wrap_to_gl(wrap_)));
    glTextureParameteri(id_, GL_TEXTURE_WRAP_T, static_cast<GLint>(wrap_to_gl(wrap_)));
}

}
