#pragma once

#include <cstdint>

namespace core {
    namespace graphic {
        struct Layout {
            uint32_t binding;
            uint32_t format;
            VkVertexInputRate inputRate;
        };
    }
}