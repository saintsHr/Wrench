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

#include "wrench/renderer/passes/scene.hpp"
#include "wrench/renderer/shader.hpp"
#include "_embedded_shaders.hpp"
#include "wrench/scene/components/drawable.hpp"
#include "wrench/scene/components/transform.hpp"
#include "wrench/utils/log.hpp"
#include <glad.h>
#include <memory>

namespace Wrench::Renderer::Passes {

ScenePass::ScenePass() {
    shader_ = std::make_unique<Shader>(
        Wrench::Renderer::EmbeddedShaders::scene_vertex_glsl,
		Wrench::Renderer::EmbeddedShaders::scene_fragment_glsl
    );

    shader_->setUniformInt("uTexture", 0);
}

ScenePass::~ScenePass() = default;

void ScenePass::execute(
    Scene::Scene& scene,
    const Mat4& view,
    const Mat4& projection,
    const RenderTarget& target
) const {
    target.bind();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_STENCIL_TEST);
    glEnable(GL_CULL_FACE);

    glDepthFunc(GL_LESS);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT |
        GL_STENCIL_BUFFER_BIT
    );

    shader_->use();

    auto drawables = scene.getComponentsOfType<Scene::DrawableComponent>();

    for (auto* drawable : drawables) {
        Scene::Node* ownerNode = scene.getNode(drawable->owner);

        if (drawable->mesh == nullptr) {
            Log(
                LogLevel::Warning, LogCategory::Renderer,
                "Skipping drawable on node '{}': invalid mesh.",
                (ownerNode && !ownerNode->name.empty()) ? ownerNode->name : "(unnamed)"
            );
            continue;
        }

        auto* transform = scene.getComponentOfType<Scene::TransformComponent>(drawable->owner);
        if (transform == nullptr) {
            Log(
                LogLevel::Warning, LogCategory::Renderer,
                "Skipping drawable on node '{}': no TransformComponent.",
                ownerNode->name.empty() ? "(unnamed)" : ownerNode->name
            );
            continue;
        }

        Mat4 model = transform->getWorldMatrix();

        shader_->setUniformMat4("uModel", model);
        shader_->setUniformMat4("uView", view);
        shader_->setUniformMat4("uProjection", projection);

        shader_->setUniformColor("uAmbientLightColor", scene.ambientLight.color);
        shader_->setUniformFloat("uAmbientLightIntensity", scene.ambientLight.intensity);

        shader_->setUniformColor("uColor", drawable->material.color);
        shader_->setUniformVec2("uTiling", drawable->material.tiling);
        if (drawable->material.texture != nullptr) {
            glBindTextureUnit(0, drawable->material.texture->id());
            shader_->setUniformBool("uHasTexture", true);
        } else {
            glBindTextureUnit(0, 0);
            shader_->setUniformBool("uHasTexture", false);
        }

        drawable->mesh->draw();
    }
}

}
