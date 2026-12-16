#pragma once

#include <string>

namespace core {
    namespace object {
        struct Object
        {
            Object() = default;
            virtual ~Object() = default;

            uint32_t type;
            uint32_t id;
        };

        struct NamedObject : Object
        {
            std::string* name;

            ~NamedObject() override {
                delete name;
            }
        };
    }
}