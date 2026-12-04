#pragma once

#include "wrench/assets/asset.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace Wrench::Assets {

enum class ImageFormat {
    R8,
    RG8,
    RGB8,
    RGBA8,

    R32F,
    RG32F,
    RGB32F,
    RGBA32F
};

class Image : public Asset {
public:
    Image();
    ~Image();

    Image(const Image&) = delete;
    Image& operator=(const Image&) = delete;
    Image(Image&& other) noexcept;
    Image& operator=(Image&& other) noexcept;

    bool load(const std::string& filename);

    uint32_t width() const;
    uint32_t height() const;
    ImageFormat format() const;

    bool isHDR() const;

    const std::vector<uint8_t>& data() const;
    const std::vector<float>& dataFloat() const;

private:
    uint32_t width_ = 0;
    uint32_t height_ = 0;

    ImageFormat format_ = ImageFormat::RGBA8;

    std::vector<uint8_t> data_;
    std::vector<float> data_float_;
};

}
