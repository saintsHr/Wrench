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

#include "wrench/assets/image.hpp"
#include "stb_image.h"
#include "wrench/utils/log.hpp"
#include <cstdint>

namespace Wrench::Assets {

namespace {

static ImageFormat channels_to_format(int channels) {
    return static_cast<ImageFormat>(channels);
}

}

Image::Image() = default;
Image::~Image() = default;

bool Image::load(const std::string& filename) {
    uint8_t *read = nullptr;

    int read_width = 0;
    int read_height = 0;
    int read_channels = 0;

    read = stbi_load(
        filename.c_str(),
        &read_width,
        &read_height,
        &read_channels,
        0
    );

    if (read == nullptr) {
        Log(
    		LogLevel::Error,
    		LogCategory::Assets,
    		"Failed to load image '{}'.",
    		filename
        );

        return false;
    }

    data_.assign(read, read + (read_width * read_height * read_channels));
    width_ = static_cast<uint32_t>(read_width);
    height_ = static_cast<uint32_t>(read_height);
    format_ = channels_to_format(read_channels);

    stbi_image_free(read);

    Log(
		LogLevel::Info,
		LogCategory::Assets,
		"Loaded image '{}'.",
		filename
    );

    return true;
}

uint32_t Image::width() const {
    return width_;
}

uint32_t Image::height() const {
    return height_;
}

ImageFormat Image::format() const {
    return format_;
}

}
