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

#include "wrench/renderer/passes/present.hpp"
#include "wrench/renderer/shader.hpp"
#include "_embedded_shaders.hpp"
#include <cstdint>
#include <glad.h>
#include <memory>

namespace {

void bind_screen(uint32_t width, uint32_t height) {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, static_cast<GLsizei>(width), static_cast<GLsizei>(height));
}

}

namespace Wrench::Renderer::Passes {

PresentPass::PresentPass() {
    shader_ = std::make_unique<Shader>(
	    Wrench::Renderer::EmbeddedShaders::present_vertex_glsl,
		Wrench::Renderer::EmbeddedShaders::present_fragment_glsl
	);

    shader_->setUniformInt("uTexture", 0);

    glCreateVertexArrays(1, &vao_);
}

PresentPass::~PresentPass() {
    if (vao_ != 0) {
        glDeleteVertexArrays(1, &vao_);
    }
}

void PresentPass::execute(unsigned int texture, uint32_t width, uint32_t height) const {
    bind_screen(width, height);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_CULL_FACE);

    shader_->use();
    glBindTextureUnit(0, texture);
    glBindVertexArray(vao_);

    glDrawArrays(GL_TRIANGLES, 0, 3);
}

}
