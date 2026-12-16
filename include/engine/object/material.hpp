#pragma once

#include <engine/object/component/component.hpp>

#include <engine/graphicAPI/shader.hpp>
#include <engine/graphicAPI/texture.hpp>

namespace core {
    namespace object {
        struct Material : NamedObject
        {
            graphic::Shader* shader;
            graphic::Texture* tetxure;
        };
    }
}