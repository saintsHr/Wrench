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

#include "wrench/assets/image.hpp"

namespace Wrench::Assets {

enum class TextureFilter {
    Nearest,
    Linear
};

enum class TextureWrap {
    Repeat,
    RepeatMirrored,
    ClampToEdge,
    ClampToBorder
};

class Texture : public Asset {
public:
    Texture();
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;

    void load(const Wrench::Assets::Image& image);

    void setFilter(TextureFilter filter);
    void setMipmapFilter(TextureFilter filter);
    void setMipmapLevels(unsigned int levels);
    void setWrap(TextureWrap wrap);

    bool isHDR() const;

    TextureFilter filter() const;
    TextureFilter mipmapFilter() const;
    unsigned int mipmapLevels() const;
    unsigned int mipmapLevelsMax() const;
    TextureWrap wrap() const;
    unsigned int id() const;

protected:

private:
    void apply_parameters_();

    TextureFilter filter_ = TextureFilter::Linear;
    TextureFilter mipmaps_filter_ = TextureFilter::Linear;
    unsigned int mipmaps_levels_ = 1;
    unsigned int mipmap_levels_max_ = 1;
    TextureWrap wrap_ = TextureWrap::Repeat;

    bool is_hdr_ = false;

    unsigned int id_ = 0;
};

}
