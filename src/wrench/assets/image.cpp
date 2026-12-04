
#include "wrench/assets/image.hpp"
#include "stb_image.h"
#include "wrench/utils/log.hpp"

#include <cstdint>
#include <utility>

namespace Wrench::Assets {

namespace {

static ImageFormat channels_to_format(int channels, bool hdr) {
    if (hdr) {
        switch (channels) {
            case 1: return ImageFormat::R32F;
            case 2: return ImageFormat::RG32F;
            case 3: return ImageFormat::RGB32F;
            case 4: return ImageFormat::RGBA32F;
        }
    } else {
        switch (channels) {
            case 1: return ImageFormat::R8;
            case 2: return ImageFormat::RG8;
            case 3: return ImageFormat::RGB8;
            case 4: return ImageFormat::RGBA8;
        }
    }

    return ImageFormat::RGBA8;
}

}

Image::Image() = default;
Image::~Image() = default;

Image::Image(Image&& other) noexcept = default;
Image& Image::operator=(Image&& other) noexcept = default;

bool Image::load(const std::string& filename) {
    int read_width = 0;
    int read_height = 0;
    int read_channels = 0;

    const bool hdr = stbi_is_hdr(filename.c_str()) != 0;

    if (hdr) {
        float* read = stbi_loadf(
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
                "Failed to load HDR image '{}'.",
                filename
            );

            return false;
        }

        const size_t size =
            static_cast<size_t>(read_width) *
            static_cast<size_t>(read_height) *
            static_cast<size_t>(read_channels);

        data_float_.assign(read, read + size);
        data_.clear();

        stbi_image_free(read);
    } else {
        uint8_t* read = stbi_load(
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
                "Failed to load LDR image '{}'.",
                filename
            );

            return false;
        }

        const size_t size =
            static_cast<size_t>(read_width) *
            static_cast<size_t>(read_height) *
            static_cast<size_t>(read_channels);

        data_.assign(read, read + size);
        data_float_.clear();

        stbi_image_free(read);
    }

    width_ = static_cast<uint32_t>(read_width);
    height_ = static_cast<uint32_t>(read_height);

    format_ = channels_to_format(read_channels, hdr);

    Log(
        LogLevel::Info,
        LogCategory::Assets,
        "Loaded {} image '{}'.",
        hdr ? "HDR" : "LDR",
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

bool Image::isHDR() const {
    return
        format_ == ImageFormat::R32F ||
        format_ == ImageFormat::RG32F ||
        format_ == ImageFormat::RGB32F ||
        format_ == ImageFormat::RGBA32F;
}

const std::vector<uint8_t>& Image::data() const {
    return data_;
}

const std::vector<float>& Image::dataFloat() const {
    return data_float_;
}

}
