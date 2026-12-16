#pragma once

#include <vector>

#include <engine/chunkArray.hpp>

#include <engine/object/object.hpp>

namespace core {
    struct Registry
    {
        PtrChunkArray* objects;
        ChunkArray* gameObjects;
        ChunkArray* transforms;

        ChunkArray* renderObjects;
        PtrChunkArray* scripts;

        std::vector<object::Object*>* table;

        Registry();

        ~Registry();
    };
    
}