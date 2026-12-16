#pragma once

#include <bit>
#include <cstdint>

#include <engine/settings.hpp>

#define ctz(v) std::countr_zero(v)

namespace core {
    struct Chunk 
    {
        char* data = 0;
        uint32_t objectLen = 0;
        uint32_t chunkLen = 0;

        #ifdef X64
            uint64_t mask = 0;
            uint64_t* underMasks = 0;
            uint64_t dataMask = 0;
        #else
            uint32_t mask = 0;
            uint32_t* underMasks = 0;
            uint32_t dataMask = 0;
        #endif

        Chunk() : data(0), objectLen(0) {}

        Chunk(uint32_t chunkLen, uint32_t objectLen);

        void* add(bool& full);
        bool remove(void* ptr);

        uint8_t isFree(void* ptr);

        void free();
    };

    struct PtrChunk 
    {
        char* data = 0;
        uint32_t chunkLen = 0;

        #ifdef X64
            uint64_t mask = 0;
            uint64_t* underMasks = 0;
            uint64_t dataMask = 0;
        #else
            uint32_t mask = 0;
            uint32_t* underMasks = 0;
            uint32_t dataMask = 0;
        #endif

        PtrChunk() : data(0) {}

        PtrChunk(uint32_t chunkLen);

        void* add(bool& full);
        bool remove(void* ptr);

        uint8_t isFree(void* ptr);

        void destroy();

        template <typename T>
        inline void free() {
            #ifdef X64
                for (uint32_t i=0; i<64; i++) {
                    for (uint32_t j=0; j<64; j++) {
                        if (this->underMasks[i] & (1ULL << j)) {
                            T* ptr = *(T**)(data + (i*64 + j)*sizeof(int*));
                            delete ptr;
                        }
                    }
                }
            #else
                for (uint32_t i=0; i<32; i++) {
                    for (uint32_t j=0; j<32; j++) {
                        if (this->underMasks[i] & (1UL << j)) {
                            T* ptr = *(T**)(data + (i*32 + j)*sizeof(int*));
                            delete ptr;
                        }
                    }
                }
            #endif

            delete[] data;
            delete[] underMasks;
            data = nullptr;
        }
    };
    

    struct ChunkArray {
        Chunk* chunks = 0;

        uint32_t chunkCount = 0;
        uint32_t chunkLen = 0;
        uint32_t allocChunkCount = 0;
        uint32_t objectLen = 0;

        #ifdef X64
            uint64_t chunksMask = 0;
            uint64_t memoryChunksMask = 0;
        #else
            uint32_t chunksMask = 0;
            uint32_t memoryChunksMask = 0;
        #endif

        ChunkArray(uint32_t objectLen, uint32_t chunkLen, uint32_t chunkCount=16);

        void* add();
        void remove(void* ptr);

        bool isFree(void* ptr);

        void free();
    };

    struct PtrChunkArray {
        PtrChunk* chunks = 0;

        uint32_t chunkCount = 0;
        uint32_t chunkLen = 0;
        uint32_t allocChunkCount = 0;
        uint32_t objectLen = 0;

        #ifdef X64
            uint64_t chunksMask = 0;
            uint64_t memoryChunksMask = 0;
        #else
            uint32_t chunksMask = 0;
            uint32_t memoryChunksMask = 0;
        #endif

        PtrChunkArray(uint32_t objectLen, uint32_t chunkLen=16384, uint32_t chunkCount=16);

        void* add();
        void remove(void* ptr);

        bool isFree(void* ptr);

        template <typename T>
        inline void free() {
            for (uint32_t i=0; i<this->chunkCount; i++) {
                #ifdef X64
                    if (this->memoryChunksMask & (1ULL << i)) this->chunks[i].free<T>();
                #else
                    if (this->memoryChunksMask & (1UL << i)) this->chunks[i].free<T>();
                #endif
            }
            delete[] chunks;
        }
    };

    struct ChunkWalker {
        uint32_t chunk = 0;
        uint32_t chunkMask = 0;
        uint32_t chunkMaskPos = 0;

        ChunkArray* array = 0;


        ChunkWalker(ChunkArray* array) : array(array) {}

        inline void step() {chunkMaskPos++;}
        bool jump();

        inline void restart() {
            chunk = 0;
            chunkMask = 0;
            chunkMaskPos = 0;
        }


        inline void* get() {
            #ifdef X64
                uint32_t objIdx = chunkMask * 64 + chunkMaskPos;
            #else
                uint32_t objIdx = chunkMask * 32 + chunkMaskPos;
            #endif

            char* chunkData = array->chunks[chunk].data;

            return (void*)(chunkData + (objIdx * array->objectLen));
        }
    };

    struct PtrChunkWalker {
        uint32_t chunk = 0;
        uint32_t chunkMask = 0;
        uint32_t chunkMaskPos = 0;

        PtrChunkArray* array = 0;


        PtrChunkWalker(PtrChunkArray* array) : array(array) {}

        inline void step() {chunkMaskPos++;}
        bool jump();

        inline void restart() {
            chunk = 0;
            chunkMask = 0;
            chunkMaskPos = 0;
        }


        inline void* get() {
            #ifdef X64
                uint32_t objIdx = chunkMask * 64 + chunkMaskPos;
            #else
                uint32_t objIdx = chunkMask * 32 + chunkMaskPos;
            #endif

            char* chunkData = array->chunks[chunk].data;

            return (void*)(chunkData + (objIdx * array->objectLen));
        }
    };
}