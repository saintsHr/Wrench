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

#include "wrench/renderer/passes/fxaa.hpp"
#include "_embedded_shaders.hpp"

#include <glad.h>

namespace {



}

namespace Wrench::Renderer::Passes {

FXAAPass::FXAAPass() {
    shader_ = std::make_unique<Shader>(
	    Wrench::Renderer::EmbeddedShaders::fxaa_vertex_glsl,
		Wrench::Renderer::EmbeddedShaders::fxaa_fragment_glsl
	);

    shader_->setUniformInt("uTexture", 0);

    if (vao_ == 0) {
        glCreateVertexArrays(1, &vao_);
    }
}

FXAAPass::~FXAAPass() {
    if (vao_ != 0) {
        glDeleteVertexArrays(1, &vao_);
    }
}

void FXAAPass::execute(
    unsigned int texture,
    const RenderTarget& target
) const {
    if (texture == 0) return;

    if (
        target.desc().width <= 0 ||
        target.desc().height <= 0
    ) return;

    target.bind();

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_CULL_FACE);

    shader_->use();

    Vec2 inverseResolution = Vec2(
        1.0f / static_cast<float>(target.desc().width),
        1.0f / static_cast<float>(target.desc().height)
    );

    shader_->setUniformVec2("uInverseResolution", inverseResolution);

    glBindTextureUnit(0, texture);
    glBindVertexArray(vao_);

    glDrawArrays(GL_TRIANGLES, 0, 3);
}

}
