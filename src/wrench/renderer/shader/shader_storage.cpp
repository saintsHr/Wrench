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

#include "wrench/renderer/shader/shader_storage.hpp"
#include <cstring>
#include <glad.h>

namespace Wrench::Renderer {

ShaderStorage::ShaderStorage(unsigned int binding) {
    binding_ = binding;

    if (ssbo_ == 0) {
        glCreateBuffers(1, &ssbo_);
    }

    glNamedBufferData(ssbo_, 0, nullptr, GL_DYNAMIC_DRAW);
}

ShaderStorage::~ShaderStorage() {
    if (ssbo_ != 0) {
        glDeleteBuffers(1, &ssbo_);
    }
}

void ShaderStorage::add(const void *src, size_t size) {
    size_t offset = data_.size();

    data_.resize(offset + size);

    std::memcpy(data_.data() + offset, src, size);
}

void ShaderStorage::clear() {
    data_.clear();
    upload();
}

void ShaderStorage::upload() {
    glNamedBufferData(
        ssbo_,
        static_cast<GLsizeiptr>(data_.size()),
        data_.empty() ? nullptr : data_.data(),
        GL_DYNAMIC_DRAW
    );
}

void ShaderStorage::bind() {
    glBindBufferBase(
        GL_SHADER_STORAGE_BUFFER,
        binding_,
        ssbo_
    );
}

void ShaderStorage::unbind() {
    glBindBufferBase(
        GL_SHADER_STORAGE_BUFFER,
        binding_,
        0
    );
}

}
