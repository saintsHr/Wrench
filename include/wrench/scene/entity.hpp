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

#include "wrench/scene/component.hpp"
#include "wrench/scene/scene.hpp"

namespace Wrench::Scene {

class Entity {

friend class Scene;

public:
    Entity() = default;

    explicit operator bool() const {
        return valid();
    }

    template<typename T, typename... Args>
    T* addComponent(Args&&... args) {
        if (!valid()) return nullptr;

        ComponentID cid = scene_->createComponent<T>(
            id_, std::forward<Args>(args)...
        );

        if (cid == InvalidComponent) return nullptr;

        return static_cast<T*>(scene_->getComponent(cid));
    }

    template<typename T>
    bool removeComponent(T* component) {
        if (!component) return false;
        return scene_->removeComponent(component->id);
    }

    template<typename T>
    T* getComponent() {
        return scene_->getComponentOfType<T>(id_);
    }

    template<typename T>
    std::vector<T*> getComponents() {
        return scene_->getComponentsOfType<T>(id_);
    }

    Scene& scene() const;
    NodeID id() const;

    Node* node();
    const Node* node() const;

    bool valid() const;

protected:

private:
    Entity(Scene* scene, NodeID id) : id_(id), scene_(scene) {}

    NodeID id_ = InvalidNode;
    Scene* scene_ = nullptr;
};

}
