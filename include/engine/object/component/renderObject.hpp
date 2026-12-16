#pragma once

#include <engine/object/object.hpp>
#include <engine/object/mesh.hpp>
#include <engine/object/component/component.hpp>
//#include <engine/object/material.hpp>


#include <engine/graphic.hpp>

namespace core {
    namespace object {
        namespace component {
            struct RenderObject : Component {
                Mesh* mesh;
                //Material* material;

                inline void draw(graphic::Graphic* graphic) {
                    this->mesh->draw(graphic);
                }
            };
        }
    }
}