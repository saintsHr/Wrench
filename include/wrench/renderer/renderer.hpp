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

#include "wrench/renderer/passes/bloom.hpp"
#include "wrench/renderer/passes/fxaa.hpp"
#include "wrench/renderer/passes/hdr.hpp"
#include "wrench/renderer/passes/present.hpp"
#include "wrench/renderer/passes/scene.hpp"
#include "wrench/renderer/target.hpp"
#include "wrench/scene/scene.hpp"
#include "wrench/window/window.hpp"
#include <memory>

namespace Wrench::Renderer {

class Renderer {
public:
	void init(Window::Window& window);
	void renderScene(Scene::Scene& scene);
protected:

private:
    void framebuffer_size_callback_(uint32_t width, uint32_t height);

    uint32_t framebuffer_width_ = 0;
    uint32_t framebuffer_height_ = 0;

    std::unique_ptr<RenderTarget> scene_target_ = nullptr;
    std::unique_ptr<RenderTarget> fxaa_target_ = nullptr;
    std::unique_ptr<RenderTarget> hdr_target_ = nullptr;
    std::unique_ptr<RenderTarget> bloom_target_ = nullptr;

    std::unique_ptr<Passes::ScenePass> scene_pass_ = nullptr;
    std::unique_ptr<Passes::FXAAPass> fxaa_pass_ = nullptr;
    std::unique_ptr<Passes::HDRPass> hdr_pass_ = nullptr;
    std::unique_ptr<Passes::BloomPass> bloom_pass_ = nullptr;

	std::unique_ptr<Passes::PresentPass> present_pass_ = nullptr;
};

}
