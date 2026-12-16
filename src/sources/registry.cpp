#include <engine/registry.hpp>

#include <vector>

#include <engine/object/object.hpp>
#include <engine/object/mesh.hpp>
#include <engine/object/gameObject.hpp>

#include <engine/object/component/renderObject.hpp>
#include <engine/object/component/script.hpp>
#include <engine/object/component/transform.hpp>

namespace core {
    Registry::Registry() {
        this->objects = new PtrChunkArray(sizeof(object::Object*));
        this->gameObjects = new ChunkArray(sizeof(object::GameObject), 256);
        this->renderObjects = new ChunkArray(sizeof(object::component::RenderObject), 256);
        this->transforms = new ChunkArray(sizeof(object::component::Transform), 256);
        this->scripts = new PtrChunkArray(sizeof(object::component::Script), 256);

        this->table = new std::vector<object::Object*>;
    }

    Registry::~Registry() {
        this->objects->free<object::Object>();
        this->gameObjects->free();
        this->renderObjects->free();
        this->transforms->free();
        this->scripts->free<object::component::Script>();


        delete this->objects;
        delete this->gameObjects;
        delete this->renderObjects;
        delete this->transforms;

        delete table;
    }
}