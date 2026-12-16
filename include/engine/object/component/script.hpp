#pragma once

#include <engine/object/component/component.hpp>

namespace core {
    namespace object {
        namespace component {
            struct Script : Component
            {
                virtual void start() = 0;
                virtual void update() = 0;
            };
        }
    }
}