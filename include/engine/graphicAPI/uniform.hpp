#pragma once

#include <cstdint>
#include <engine/enum.hpp>

namespace core {
    namespace graphic {
        struct Uniform {
            uint32_t set = 0;
            uint32_t binding = 0;
            uint32_t type = UNIFORM_BUFFER;
            uint32_t stageFlags = STAGE_ALL;
            uint32_t count = 1;
        };
    }
}