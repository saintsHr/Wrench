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

#include <cstddef>
#include <vector>

namespace Wrench::Renderer {

class ShaderStorage {
public:
    ShaderStorage(unsigned int binding = 0);
    ~ShaderStorage();

    ShaderStorage(const ShaderStorage&) = delete;
    ShaderStorage& operator=(const ShaderStorage&) = delete;
    ShaderStorage(ShaderStorage&& other) = delete;
    ShaderStorage& operator=(ShaderStorage&& other) = delete;

    void add(const void *src, size_t size);
    void clear();

    void upload();

    void bind();
    void unbind();

private:
    unsigned int ssbo_ = 0;
    unsigned int binding_ = 0;

    std::vector<std::byte> data_;
};

}
