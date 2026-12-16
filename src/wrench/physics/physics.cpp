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

#include "wrench/utils/vector/vec3.hpp"
#include <wrench/physics/physics.hpp>
#include <wrench/scene/entity.hpp>
#include <wrench/scene/components/rigidbody.hpp>
#include <wrench/scene/components/transform.hpp>

namespace {

constexpr float physics_dt = 1.0f / 60.0f;

}

namespace Wrench::Physics {

void Physics::physicsScene(Scene::Scene &scene, float dt) {
    if (dt <= 0.0f) return;
    if (dt > 0.25f) dt = 0.25f;

    accumulator_ += dt;

    auto entities = scene.getEntities();
    bool simulated = false;

    while (accumulator_ >= physics_dt) {
        simulated = true;

        for (auto &entity : entities) {
            apply_physics_entity_(entity);
        }

        accumulator_ -= physics_dt;
    }

    if (simulated) {
        for (auto &entity : entities) {
            clean_physics_entity_(entity);
        }
    }
}

void Physics::apply_physics_entity_(Scene::Entity &entity) {
    auto rigidBody = entity.getComponent<Scene::RigidBodyComponent>();
    auto transform = entity.getComponent<Scene::TransformComponent>();

    if (
        !rigidBody ||
        !transform ||
        rigidBody->mass <= 0.0f
    ) {
        return;
    }

    Vec3 acceleration = gravity + (rigidBody->force / rigidBody->mass);

    rigidBody->speed += acceleration * physics_dt;

    transform->setPosition(
        transform->getPosition() + rigidBody->speed * physics_dt
    );
}

void Physics::clean_physics_entity_(Scene::Entity &entity) {
    auto rigidBody = entity.getComponent<Scene::RigidBodyComponent>();

    if (!rigidBody) {
        return;
    }

    rigidBody->force = Vec3(0.0f, 0.0f, 0.0f);
}

}
