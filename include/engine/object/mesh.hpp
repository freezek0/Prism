#pragma once

#include <engine/object/object.hpp>


#include <engine/graphic.hpp>
#include <engine/vector.hpp>

namespace core {
    namespace object {
        struct Mesh : NamedObject
        {
            graphic::GraphicBuffer* vertexes;
            uint32_t len;

            inline void draw(graphic::Graphic* graphic) {
                graphic->bindBuffer(this->vertexes, 0);
                graphic->drawBuffer(this->vertexes);
            }
        };
    }
}