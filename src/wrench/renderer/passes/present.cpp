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

struct Viewport {
    GLint x;
    GLint y;
    GLsizei width;
    GLsizei height;
};

Viewport calculate_viewport(
    uint32_t source_width,
    uint32_t source_height,
    uint32_t target_width,
    uint32_t target_height
) {
    const float source_aspect =
        static_cast<float>(source_width) /
        static_cast<float>(source_height);

    const float target_aspect =
        static_cast<float>(target_width) /
        static_cast<float>(target_height);

    uint32_t width = target_width;
    uint32_t height = target_height;

    if (source_aspect > target_aspect) {
        height = static_cast<uint32_t>(
            static_cast<float>(target_width) / source_aspect
        );
    } else {
        width = static_cast<uint32_t>(
            static_cast<float>(target_height) * source_aspect
        );
    }

    return {
        static_cast<GLint>((target_width - width) / 2),
        static_cast<GLint>((target_height - height) / 2),
        static_cast<GLsizei>(width),
        static_cast<GLsizei>(height)
    };
}

}

namespace Wrench::Renderer::Passes {

PresentPass::PresentPass() {
    shader_ = std::make_unique<Shader>(
	    Wrench::Renderer::EmbeddedShaders::present_vertex_glsl,
		Wrench::Renderer::EmbeddedShaders::present_fragment_glsl
	);

    shader_->setUniformInt("uTexture", 0);

    if (vao_ == 0) {
        glCreateVertexArrays(1, &vao_);
    }
}

PresentPass::~PresentPass() {
    if (vao_ != 0) {
        glDeleteVertexArrays(1, &vao_);
    }
}

void PresentPass::execute(
    unsigned int texture,
    uint32_t source_width,
    uint32_t source_height,
    uint32_t target_width,
    uint32_t target_height,
    float exposure
) const {
    if (
        source_width == 0 || source_height == 0 ||
        target_width == 0 || target_height == 0
    ) {
        return;
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    glViewport(
        0,
        0,
        static_cast<GLsizei>(target_width),
        static_cast<GLsizei>(target_height)
    );

    glDisable(GL_SCISSOR_TEST);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    const Viewport viewport = calculate_viewport(
        source_width,
        source_height,
        target_width,
        target_height
    );

    glViewport(
        viewport.x,
        viewport.y,
        viewport.width,
        viewport.height
    );

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_CULL_FACE);

    shader_->use();

    shader_->setUniformFloat("uExposure", exposure);

    glBindTextureUnit(0, texture);
    glBindVertexArray(vao_);

    glDrawArrays(GL_TRIANGLES, 0, 3);
}

}
