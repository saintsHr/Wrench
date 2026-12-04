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
#include "wrench/utils/log.hpp"
#include <algorithm>
#include <cmath>
#include <glad.h>

namespace Wrench::Assets {

namespace {

static GLenum format_to_gl(ImageFormat format) {
    switch (format) {
        case ImageFormat::R8:
        case ImageFormat::R32F:
            return GL_RED;

        case ImageFormat::RG8:
        case ImageFormat::RG32F:
            return GL_RG;

        case ImageFormat::RGB8:
        case ImageFormat::RGB32F:
            return GL_RGB;

        case ImageFormat::RGBA8:
        case ImageFormat::RGBA32F:
            return GL_RGBA;
    }

    return GL_NONE;
}

static GLenum format_internal_to_gl(ImageFormat format) {
    switch (format) {
        case ImageFormat::R8:      return GL_R8;
        case ImageFormat::RG8:     return GL_RG8;
        case ImageFormat::RGB8:    return GL_SRGB8;
        case ImageFormat::RGBA8:   return GL_SRGB8_ALPHA8;

        case ImageFormat::R32F:    return GL_R32F;
        case ImageFormat::RG32F:   return GL_RG32F;
        case ImageFormat::RGB32F:  return GL_RGB32F;
        case ImageFormat::RGBA32F: return GL_RGBA32F;
    }

    return GL_NONE;
}

static GLenum wrap_to_gl(TextureWrap wrap) {
    switch (wrap) {
        case TextureWrap::Repeat:         return GL_REPEAT;
        case TextureWrap::RepeatMirrored: return GL_MIRRORED_REPEAT;
        case TextureWrap::ClampToEdge:    return GL_CLAMP_TO_EDGE;
        case TextureWrap::ClampToBorder:  return GL_CLAMP_TO_BORDER;
    }

    return GL_NONE;
}

static GLenum filter_mag_to_gl(TextureFilter filter) {
    switch (filter) {
        case TextureFilter::Nearest: return GL_NEAREST;
        case TextureFilter::Linear:  return GL_LINEAR;
    }

    return GL_NONE;
}

static GLenum filter_min_to_gl(
    TextureFilter filter,
    TextureFilter mipmapFilter,
    unsigned int mipmapLevels
) {
    if (mipmapLevels <= 1) return filter_mag_to_gl(filter);

    if (filter == TextureFilter::Nearest) {
        return
            mipmapFilter == TextureFilter::Nearest
                ? GL_NEAREST_MIPMAP_NEAREST
                : GL_NEAREST_MIPMAP_LINEAR
        ;
    }

    return
        mipmapFilter == TextureFilter::Nearest
            ? GL_LINEAR_MIPMAP_NEAREST
            : GL_LINEAR_MIPMAP_LINEAR
    ;
}

static GLenum format_type_to_gl(ImageFormat format) {
    switch (format) {
        case ImageFormat::R8:
        case ImageFormat::RG8:
        case ImageFormat::RGB8:
        case ImageFormat::RGBA8:
            return GL_UNSIGNED_BYTE;

        case ImageFormat::R32F:
        case ImageFormat::RG32F:
        case ImageFormat::RGB32F:
        case ImageFormat::RGBA32F:
            return GL_FLOAT;
    }

    return GL_NONE;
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
    if (image.width() == 0 || image.height() == 0) return;

    if (
        image.width() > static_cast<unsigned int>(std::numeric_limits<GLsizei>::max()) ||
        image.height() > static_cast<unsigned int>(std::numeric_limits<GLsizei>::max())
    ) return;

    const GLsizei width = static_cast<GLsizei>(image.width());
    const GLsizei height = static_cast<GLsizei>(image.height());

    const GLenum format = format_to_gl(image.format());
    const GLenum internal_format = format_internal_to_gl(image.format());
    const GLenum type = format_type_to_gl(image.format());

    if (
        format == GL_NONE ||
        internal_format == GL_NONE ||
        type == GL_NONE
    ) return;

    mipmap_levels_max_ = 1 + static_cast<unsigned int>(
        std::floor(std::log2(std::max(width, height)))
    );

    mipmaps_levels_ = std::clamp(
        mipmaps_levels_,
        1u,
        mipmap_levels_max_
    );

    is_hdr_ = image.isHDR();

    if (id_ != 0) {
        glDeleteTextures(1, &id_);
        id_ = 0;
    }

    glCreateTextures(GL_TEXTURE_2D, 1, &id_);

    glTextureStorage2D(
        id_,
        static_cast<GLsizei>(mipmap_levels_max_),
        internal_format,
        width,
        height
    );

    GLint previous_unpack_alignment;
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &previous_unpack_alignment);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    const void* pixels = image.isHDR()
        ? static_cast<const void*>(image.dataFloat().data())
        : static_cast<const void*>(image.data().data());

    glTextureSubImage2D(
        id_,
        0,
        0, 0,
        width,
        height,
        format,
        type,
        pixels
    );

    glPixelStorei(GL_UNPACK_ALIGNMENT, previous_unpack_alignment);

    glGenerateTextureMipmap(id_);

    apply_parameters_();

    Log(
        LogLevel::Info,
        LogCategory::Assets,
        "Loaded {} texture (ID: {}).",
        isHDR() ? "HDR" : "LDR",
        id_
    );
}

void Texture::setFilter(TextureFilter filter) {
    filter_ = filter;
    apply_parameters_();
}

void Texture::setMipmapFilter(TextureFilter filter) {
    mipmaps_filter_ = filter;
    apply_parameters_();
}

void Texture::setMipmapLevels(unsigned int levels) {
    mipmaps_levels_ = std::clamp(levels, 1u, mipmap_levels_max_);
    apply_parameters_();
}

void Texture::setWrap(TextureWrap wrap) {
    wrap_ = wrap;
    apply_parameters_();
}

bool Texture::isHDR() const {
    return is_hdr_;
}

TextureFilter Texture::filter() const {
    return filter_;
}

TextureFilter Texture::mipmapFilter() const {
    return mipmaps_filter_;
}

unsigned int Texture::mipmapLevels() const {
    return mipmaps_levels_;
}

unsigned int Texture::mipmapLevelsMax() const {
    return mipmap_levels_max_;
}

TextureWrap Texture::wrap() const {
    return wrap_;
}

unsigned int Texture::id() const {
    return id_;
}

void Texture::apply_parameters_() {
    if (id_ == 0) return;

    glTextureParameteri(
        id_,
        GL_TEXTURE_MIN_FILTER,
        static_cast<GLint>(
            filter_min_to_gl(filter_, mipmaps_filter_, mipmaps_levels_)
        )
    );

    glTextureParameteri(
        id_,
        GL_TEXTURE_MAG_FILTER,
        static_cast<GLint>(
            filter_mag_to_gl(filter_)
        )
    );

    glTextureParameteri(
        id_,
        GL_TEXTURE_WRAP_S,
        static_cast<GLint>(wrap_to_gl(wrap_))
    );

    glTextureParameteri(
        id_,
        GL_TEXTURE_WRAP_T,
        static_cast<GLint>(wrap_to_gl(wrap_))
    );

    glTextureParameteri(
        id_,
        GL_TEXTURE_MAX_LEVEL,
        static_cast<GLint>(mipmaps_levels_ - 1)
    );
}

}
