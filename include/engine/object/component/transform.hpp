#pragma once

#include <engine/object/component/component.hpp>
#include <engine/vector.hpp>
#include <engine/quaternion.hpp>

namespace core {
    namespace object {
        namespace component {
            struct Transform : Component
            {
                Vector3 position;
                Quaternion rotation;
                Vector3 scale;
            };
        }
    }
}