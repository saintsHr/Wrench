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
#include "wrench/renderer/shader/shader.hpp"
#include "_embedded_shaders.hpp"
#include "wrench/scene/components/drawable.hpp"
#include "wrench/scene/components/transform.hpp"
#include "wrench/utils/log.hpp"
#include "wrench/utils/vector/mat4.hpp"
#include <glad.h>
#include <memory>
#include <vector>

namespace {

struct alignas(16) AmbientLightData {
    float color[3];
    float intensity;
};

struct alignas(16) DirectionalLightData {
    float direction[3];
    float padding_;
    float color[3];
    float intensity;
};

}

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
) {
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

    Vec3 cameraPosition = Vec3(
        view.inverse()(3, 0),
        view.inverse()(3, 1),
        view.inverse()(3, 2)
    );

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
        shader_->setUniformVec3("uViewPosition", cameraPosition);

        shader_->setUniformColor("uColor", drawable->material.color);
        shader_->setUniformVec2("uTiling", drawable->material.tiling);
        shader_->setUniformFloat("uShininess", drawable->material.shininess);
        shader_->setUniformFloat("uSpecular", drawable->material.specular);

        if (drawable->material.texture != nullptr) {
            glBindTextureUnit(0, drawable->material.texture->id());
            shader_->setUniformBool("uHasTexture", true);
        } else {
            glBindTextureUnit(0, 0);
            shader_->setUniformBool("uHasTexture", false);
        }

        lights_.clear();

        AmbientLightData ambient_light;

        ambient_light.color[0] = scene.getAmbientLight()->color.r;
        ambient_light.color[1] = scene.getAmbientLight()->color.g;
        ambient_light.color[2] = scene.getAmbientLight()->color.b;
        ambient_light.intensity = scene.getAmbientLight()->intensity;

        std::vector<DirectionalLightData> directional_lights;

        for (auto light : scene.getDirectionalLights()) {
            DirectionalLightData data;

            data.color[0] = light->color.r;
            data.color[1] = light->color.g;
            data.color[2] = light->color.b;
            data.direction[0] = light->direction.x;
            data.direction[1] = light->direction.y;
            data.direction[2] = light->direction.z;
            data.intensity = light->intensity;

            directional_lights.push_back(data);
        }

        lights_.add(&ambient_light, sizeof(ambient_light));
        lights_.add(
            directional_lights.data(),
            directional_lights.size() * sizeof(DirectionalLightData)
        );

        lights_.upload();
        lights_.bind();

        shader_->setUniformUint(
            "uDirectionalLightsCount",
            static_cast<unsigned int>(directional_lights.size())
        );

        drawable->mesh->draw();
    }
}

}
