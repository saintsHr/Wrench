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

#include "wrench/assets/manager.hpp"
#include "wrench/core/application.hpp"
#include "wrench/input/keyboard.hpp"
#include "wrench/input/mouse.hpp"
#include "wrench/physics/physics.hpp"
#include "wrench/renderer/renderer.hpp"
#include "wrench/utils/log.hpp"
#include "wrench/utils/timer.hpp"
#include "wrench/window/window.hpp"

namespace Wrench {

class Engine {
public:
	Engine();
	~Engine();

	void run(Application& app);

	Window::Window& window(void);
	const Window::Window& window(void) const;

    Physics::Physics& physics(void);
	const Physics::Physics& physics(void) const;
	
    Renderer::Renderer& renderer(void);
	const Renderer::Renderer& renderer(void) const;

	Input::Keyboard& keyboard(void);
	const Input::Keyboard& keyboard(void) const;

	Input::Mouse& mouse(void);
	const Input::Mouse& mouse(void) const;

	Logger& logger(void);
	const Logger& logger(void) const;

	Assets::Manager& assetsManager(void);
	const Assets::Manager& assetsManager(void) const;

protected:

private:
	bool running_ = false;

	Timer dt_timer_;

	Window::Window window_;
    Physics::Physics physics_;
	Renderer::Renderer renderer_;
	Input::Keyboard keyboard_;
	Input::Mouse mouse_;
	Logger logger_;
	Assets::Manager assets_manager_;
};

}
