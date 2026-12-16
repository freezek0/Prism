#pragma once

#include <engine/object/object.hpp>
#include <engine/object/component/transform.hpp>
#include <engine/object/component/Component.hpp>
#include <engine/enum.hpp>

#include <vector>

namespace core {
    namespace object {
        class GameObject : public NamedObject {
            private:
                component::Transform* transform;

                std::vector<component::Component*>* components; 


            public:
                inline GameObject(component::Transform* transform, uint32_t componentsCount = 0) : transform(transform) {
                    components = new std::vector<component::Component*>();
                    type = GAME_OBJECT;
                    components->reserve(componentsCount+1);
                    addComponent(transform);
                }

                inline component::Transform* getTransform() {
                    return transform;
                }

                inline void addComponent(component::Component* comp) {
                    comp->gameObject = this;
                    comp->transform = transform;
                    components->push_back(comp);
                }
        };
    }
}