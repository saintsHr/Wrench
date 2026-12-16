/*
MIT License

Copyright (c) 2026 Athumjs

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

#include <wrench/physics/physics.hpp>
#include <wrench/scene/entity.hpp>
#include <wrench/scene/components/rigidbody.hpp>
#include <wrench/scene/components/transform.hpp>

namespace Wrench::Physics {

void Physics::physicsScene(Scene::Scene &scene, float dt) {
    const float DT = 1.0f / 60.0f;
    if (dt > 0.25f) dt = 0.25f;
    accumulator += dt;

    while (accumulator >= DT) {
        applyPhysics(scene, DT);
        accumulator -= DT;
    }

    const float alpha = accumulator / DT;
    std::vector<Scene::Entity> entities = scene.getEntities();
    for (size_t i = 0; i < entities.size(); i++) {
        Scene::Entity entity = entities[i];
        auto entity_rc = entity.getComponent<Scene::RigidBodyComponent>();
        auto entity_tc = entity.getComponent<Scene::TransformComponent>();
        if (!entity_rc || !entity_tc || entity_rc->mass <= 0.0f || !entity_rc->initialized) continue;
        entity_tc->setPosition(entity_rc->currentPosition * alpha + entity_rc->previousPosition * (1.0f - alpha));
    }
}

void Physics::setGravity(Vec3 gravity) {
    this->gravity = gravity;
}

Vec3 Physics::getGravity() {
    return this->gravity;
}

void Physics::applyPhysics(Scene::Scene &scene, float dt) {
    std::vector<Scene::Entity> entities = scene.getEntities();
    for (size_t i = 0; i < entities.size(); i++) {
        Scene::Entity entity = entities[i];
        auto entity_rc = entity.getComponent<Scene::RigidBodyComponent>();
        auto entity_tc = entity.getComponent<Scene::TransformComponent>();
        if (!entity_rc || !entity_tc || entity_rc->mass <= 0.0f) continue;
        if (!entity_rc->initialized) {
            entity_rc->currentPosition = entity_tc->getPosition();
            entity_rc->initialized = true;
        }

        Vec3 accelaration = gravity + (entity_rc->getForce() / entity_rc->mass);
        entity_rc->setSpeed(entity_rc->getSpeed() + (accelaration * dt));
        entity_rc->previousPosition = entity_rc->currentPosition;
        entity_rc->currentPosition += entity_rc->getSpeed() * dt;
        entity_rc->setForce(Vec3(0.0f, 0.0f, 0.0f));
    }
}

}
