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
#include "wrench/renderer/passes/scene.hpp"
#include "wrench/renderer/target.hpp"
#include "wrench/scene/components/camera.hpp"
#include "wrench/scene/scene.hpp"
#include "wrench/utils/log.hpp"
#include "wrench/window/window.hpp"

#include <glad.h>
#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <memory>
#include <sys/cdefs.h>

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
		"Configuring Renderer..."
	);

	int framebuffer_width;
	int framebuffer_height;

	glfwGetFramebufferSize(
        window.nativeHandle(),
        &framebuffer_width,
        &framebuffer_height
	);

	framebuffer_width_ = static_cast<uint32_t>(framebuffer_width);
	framebuffer_height_ = static_cast<uint32_t>(framebuffer_height);

	window.setFramebufferSizeCallback(
        [this](uint32_t width, uint32_t height) {
            framebuffer_size_callback_(width, height);
        }
    );

	scene_target_ = std::make_unique<RenderTarget>(
        RenderTargetDesc(
            framebuffer_width_,
            framebuffer_height_,
            ColorFormat::RGBA16F,
            DepthFormat::DepthStencil
        )
	);

	fxaa_target_ = std::make_unique<RenderTarget>(
        RenderTargetDesc(
            framebuffer_width_,
            framebuffer_height_,
            ColorFormat::RGBA16F,
            DepthFormat::None
        )
	);

	hdr_target_ = std::make_unique<RenderTarget>(
        RenderTargetDesc(
            framebuffer_width_,
            framebuffer_height_,
            ColorFormat::RGBA16F,
            DepthFormat::None
        )
	);

	bloom_target_ = std::make_unique<RenderTarget>(
        RenderTargetDesc(
            framebuffer_width_,
            framebuffer_height_,
            ColorFormat::RGBA16F,
            DepthFormat::None
        )
	);

	scene_pass_ = std::make_unique<Passes::ScenePass>();
	fxaa_pass_ = std::make_unique<Passes::FXAAPass>();
	hdr_pass_ = std::make_unique<Passes::HDRPass>();
	bloom_pass_ = std::make_unique<Passes::BloomPass>();

	present_pass_ = std::make_unique<Passes::PresentPass>();

	Log(
		LogLevel::Info,
		LogCategory::Renderer,
		"Configurated Renderer."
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

    cameraComp->aspectRatio =
        static_cast<float>(scene_target_->desc().width) /
        static_cast<float>(scene_target_->desc().height);

    Mat4 view = cameraComp->getViewMatrix();
    Mat4 projection = cameraComp->getProjectionMatrix();

    scene_pass_->execute(
        scene,
        view,
        projection,
        *scene_target_
    );

    bloom_pass_->execute(
        scene_target_->textureColor(),
        *bloom_target_
    );

    hdr_pass_->execute(
        bloom_target_->textureColor(),
        *hdr_target_,
        cameraComp->exposure
    );

    fxaa_pass_->execute(
        hdr_target_->textureColor(),
        *fxaa_target_
    );

    present_pass_->execute(
        fxaa_target_->textureColor(),
        fxaa_target_->desc().width,
        fxaa_target_->desc().height,
        framebuffer_width_,
        framebuffer_height_
    );
}

void Renderer::framebuffer_size_callback_(
    uint32_t width,
    uint32_t height
) {
    if (width == 0 || height == 0) {
        return;
    }

    framebuffer_width_ = width;
    framebuffer_height_ = height;

    scene_target_->resize(width, height);
    fxaa_target_->resize(width, height);
    hdr_target_->resize(width, height);
    bloom_target_->resize(width, height);

    Log(
        LogLevel::Debug,
        LogCategory::Renderer,
        "Framebuffer resized: {}x{}.",
        width,
        height
    );
}

}
