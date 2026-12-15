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

#include "wrench/core/application.hpp"
#include "wrench/core/engine.hpp"

#include "wrench/window/window.hpp"

#include "wrench/input/keyboard.hpp"
#include "wrench/input/mouse.hpp"

#include "wrench/assets/asset.hpp"
#include "wrench/assets/image.hpp"
#include "wrench/assets/manager.hpp"
#include "wrench/assets/texture.hpp"

#include "wrench/scene/component.hpp"
#include "wrench/scene/entity.hpp"
#include "wrench/scene/scene.hpp"

#include "wrench/scene/components/camera.hpp"
#include "wrench/scene/components/drawable.hpp"
#include "wrench/scene/components/transform.hpp"
#include "wrench/scene/components/rigidbody.hpp"
#include "wrench/scene/components/lights/ambient.hpp"
#include "wrench/scene/components/lights/directional.hpp"

#include "wrench/renderer/material.hpp"
#include "wrench/renderer/mesh.hpp"
#include "wrench/renderer/renderer.hpp"
#include "wrench/renderer/target.hpp"

#include "wrench/renderer/shader/shader.hpp"
#include "wrench/renderer/shader/storage.hpp"

#include "wrench/renderer/passes/fxaa.hpp"
#include "wrench/renderer/passes/hdr.hpp"
#include "wrench/renderer/passes/present.hpp"
#include "wrench/renderer/passes/scene.hpp"

#include "wrench/utils/color.hpp"
#include "wrench/utils/math.hpp"
#include "wrench/utils/timer.hpp"

#include "wrench/utils/vector/vec2.hpp"
#include "wrench/utils/vector/vec3.hpp"
#include "wrench/utils/vector/mat4.hpp"
#include "wrench/utils/vector/quaternion.hpp"
#include "wrench/utils/vector/transform.hpp"
