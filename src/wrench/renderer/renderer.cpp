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

#include "wrench/renderer/renderer.hpp"
#include "wrench/assets/texture.hpp"
#include "wrench/renderer/material.hpp"
#include "wrench/renderer/passes/scene.hpp"
#include "wrench/renderer/target.hpp"
#include "wrench/scene/components/camera.hpp"
#include "wrench/scene/components/drawable.hpp"
#include "wrench/scene/components/transform.hpp"
#include "wrench/scene/scene.hpp"
#include "wrench/utils/log.hpp"
#include "wrench/window/window.hpp"
#include <glad.h>
#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <memory>
#include <sys/cdefs.h>

namespace {

static void framebuffer_size_callback(
	GLFWwindow* window,
	int width, int height
) {
	static_cast<void>(window);
    glViewport(0, 0, width, height);

    Log(
		Wrench::LogLevel::Debug,
		Wrench::LogCategory::Renderer,
		"Framebuffer resized: {}x{}.",
		width,
		height
	);
}

}

namespace Wrench::Renderer {

void Renderer::init(Window::Window& window) {
	Log(
		LogLevel::Info,
		LogCategory::Renderer,
		"Initializing renderer..."
	);

	if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
		Log(
			LogLevel::Fatal,
			LogCategory::Renderer,
			"Failed to initialize GLAD."
		);
	}

	Log(
		LogLevel::Info,
		LogCategory::Renderer,
		"OpenGL initialized."
	);

	Log(
		LogLevel::Info,
		LogCategory::Renderer,
		"OpenGL version: {}.",
		reinterpret_cast<const char*>(glGetString(GL_VERSION))
	);
	Log(
		LogLevel::Info,
		LogCategory::Renderer,
		"GLSL version: {}.",
		reinterpret_cast<const char*>(glGetString(GL_SHADING_LANGUAGE_VERSION))
	);
	Log(
		LogLevel::Info,
		LogCategory::Renderer,
		"GPU: {}.",
		reinterpret_cast<const char*>(glGetString(GL_RENDERER))
	);
	Log(
		LogLevel::Info,
		LogCategory::Renderer,
		"Vendor: {}.",
		reinterpret_cast<const char*>(glGetString(GL_VENDOR))
	);

	Log(
		LogLevel::Info,
		LogCategory::Renderer,
		"Configuring OpenGL..."
	);

	glfwSetFramebufferSizeCallback(
		window.nativeHandle(), framebuffer_size_callback
	);

	glViewport(
		0, 0,
		static_cast<int>(window.getSize().x),
		static_cast<int>(window.getSize().y)
	);

	scene_target_ = std::make_unique<RenderTarget>(
	    RenderTargetDesc(
			static_cast<uint32_t>(window.getSize().x),
			static_cast<uint32_t>(window.getSize().y),
			ColorFormat::RGBA16F,
			DepthFormat::DepthStencil
		)
	);

	scene_pass_ = std::make_unique<Passes::ScenePass>();
	present_pass_ = std::make_unique<Passes::PresentPass>();

	Log(
		LogLevel::Info,
		LogCategory::Renderer,
		"Configurated OpenGL."
	);

	Log(
		LogLevel::Info,
		LogCategory::Renderer,
		"Renderer initialized."
	);
}

void Renderer::renderScene(Scene::Scene& scene) {
    if (!scene.activeCamera.valid()) {
        Log(
            LogLevel::Warning, LogCategory::Renderer,
            "Cannot render scene: no active camera set."
        );
        return;
    }

    auto* cameraComp = scene.getComponentOfType<Scene::CameraComponent>(scene.activeCamera);
    if (!cameraComp) {
        Log(
            LogLevel::Warning, LogCategory::Renderer,
            "Cannot render scene: active camera node has no CameraComponent."
        );
        return;
    }

    Mat4 view = cameraComp->getViewMatrix();
    Mat4 projection = cameraComp->getProjectionMatrix();

    scene_pass_->execute(
        scene,
        view,
        projection,
        *scene_target_
    );

    present_pass_->execute(
        scene_target_->textureColor(),
        scene_target_->desc().width,
        scene_target_->desc().height
    );
}

}
