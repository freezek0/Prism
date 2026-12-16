#pragma once

#include <engine/vector.hpp>

#include <engine/file.hpp>
#include <engine/registry.hpp>
#include <engine/object/object.hpp>
#include <engine/graphic.hpp>

#include <string>

namespace core {
    struct ManifestData {
        std::string* name;

        uint32_t majorv;
        uint32_t minorv;
        uint32_t patchv;

        Vector2I size;

        std::string* mainScene;

        inline ~ManifestData() {}

        void free();
    };

    struct SceneData {

    };

    ManifestData loadManifest(std::string path);
    SceneData loadScene(std::string path, graphic::Graphic* graphic, Registry* registry);
}