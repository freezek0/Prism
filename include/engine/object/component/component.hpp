#pragma once

#include <engine/object/object.hpp>

namespace core {
    namespace object {
        struct GameObject;

        namespace component {
            struct Transform;
            
            struct Component : Object
            {
                GameObject* gameObject;
                Transform* transform;
            };
        }
    }
}