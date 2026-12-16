#include <engine/chunkArray.hpp>
#include <iostream>

namespace core {
    Chunk::Chunk(uint32_t chunkLen, uint32_t objectLen) : chunkLen(chunkLen * objectLen), objectLen(objectLen), mask(0) {
        #ifdef X64
            if (this->chunkLen > 32768) return;
            this->underMasks = new uint64_t[64]();
        #else
            if (this->chunkLen > 8192)  return;
            this->underMasks = new uint32_t[32]();
        #endif

        data = new char[this->chunkLen];
    }

    void* Chunk::add(bool& full) {
        #ifdef X64
            //find first free big chunk
            if (this->mask == UINT64_MAX) return 0;
            uint8_t chunk = ctz(~this->mask); 

            //find first free small chunk
            if (this->underMasks[chunk] == UINT64_MAX) {
                mask |= (1ULL << chunk);
                return add(full);
            }
            uint8_t ptrsh = ctz(~this->underMasks[chunk]); 

            underMasks[chunk] |= (1ULL << ptrsh); //block adress
            if (underMasks[chunk] == UINT64_MAX) this->mask |= (1ULL << chunk); //block global adress
            if (mask == UINT64_MAX) full = true; //block chunk

            //return pointer
            return this->data + (chunk * 64 + ptrsh) * this->objectLen;
        #else
            //find first free big chunk
            if (this->mask == UINT32_MAX) return 0;
            uint8_t chunk = __builtin_ctz(~this->mask); 

            //find first free small chunk
            if (this->underMasks[chunk] == UINT32_MAX) {
                mask |= (1UL << chunk);
                return add(full);
            }
            uint8_t ptrsh = __builtin_ctz(~this->underMasks[chunk]); 

            underMasks[chunk] |= (1UL << ptrsh); //block adress
            if (underMasks[chunk] == UINT32_MAX) this->mask |= (1UL << chunk); //block global adress
            if (mask == UINT32_MAX) full = true; //block chunk

            //return pointer
            return this->data + (chunk * 32 + ptrsh) * this->objectLen;
        #endif
    }

    bool Chunk::remove(void* ptr) {
        if (this->data > ptr || ptr >= this->data + this->chunkLen) return 0;

        uint32_t bitPos = ((uintptr_t)ptr - (uintptr_t)this->data) / this->objectLen;

        #ifdef X64
            uint32_t maskPos = bitPos >> 6;
            uint32_t underMaskPos = bitPos & 63;

            underMasks[maskPos] &= ~(1ULL << underMaskPos);
            mask &= ~(1ULL << maskPos); 
        #else
            uint32_t maskPos = bitPos >> 5;
            uint32_t underMaskPos = bitPos & 31;

            underMasks[maskPos] &= ~(1UL << underMaskPos);
            mask &= ~(1UL << maskPos);
        #endif

        return 1;
    }


    uint8_t Chunk::isFree(void* ptr) {
        if ((uintptr_t)this->data > (uintptr_t)ptr || 
            (uintptr_t)ptr >= (uintptr_t)this->data + this->chunkLen) {
            return 3;
        }

        uintptr_t byteOffset = (uintptr_t)ptr - (uintptr_t)this->data;
        uint32_t objIdx = (uint32_t)(byteOffset / this->objectLen);

        #ifdef X64
            uint32_t maskPos = objIdx >> 6;
            uint32_t underMaskPos = objIdx & 63;
            
            return (underMasks[maskPos] & (1ULL << underMaskPos)) != 0;
        #else
            uint32_t maskPos = objIdx >> 5;
            uint32_t underMaskPos = objIdx & 31;

            return (underMasks[maskPos] & (1UL << underMaskPos)) != 0;
        #endif
    }

    inline void Chunk::free() {
        delete[] data;
        delete[] underMasks;
        data = nullptr;
    }


    PtrChunk::PtrChunk(uint32_t chunkLen) : chunkLen(chunkLen), mask(0) {
        #ifdef X64
            if (chunkLen > 32768) return;
            this->underMasks = new uint64_t[64]();
        #else
            if (chunkLen > 8192)  return;
            this->underMasks = new uint32_t[32]();
        #endif

        data = new char[chunkLen];
    }

    void* PtrChunk::add(bool& full) {
        #ifdef X64
            //find first free big chunk
            if (this->mask == UINT64_MAX) return 0;
            uint8_t chunk = ctz(~this->mask); 

            //find first free small chunk
            if (this->underMasks[chunk] == UINT64_MAX) {
                mask |= (1ULL << chunk);
                return add(full);
            }
            uint8_t ptrsh = ctz(~this->underMasks[chunk]); 

            underMasks[chunk] |= (1ULL << ptrsh); //block adress
            if (underMasks[chunk] == UINT64_MAX) this->mask |= (1ULL << chunk); //block global adress
            if (mask == UINT64_MAX) full = true; //block chunk

            //return pointer
            return this->data + (chunk * 64 + ptrsh) * sizeof(int*);
        #else
            //find first free big chunk
            if (this->mask == UINT32_MAX) return 0;
            uint8_t chunk = __builtin_ctz(~this->mask); 

            //find first free small chunk
            if (this->underMasks[chunk] == UINT32_MAX) {
                mask |= (1UL << chunk);
                return add(full);
            }
            uint8_t ptrsh = __builtin_ctz(~this->underMasks[chunk]); 

            underMasks[chunk] |= (1UL << ptrsh); //block adress
            if (underMasks[chunk] == UINT32_MAX) this->mask |= (1UL << chunk); //block global adress
            if (mask == UINT32_MAX) full = true; //block chunk

            //return pointer
            return this->data + (chunk * 32 + ptrsh) * sizeof(int*);
        #endif
    }

    bool PtrChunk::remove(void* ptr) {
        if (this->data > ptr || ptr >= this->data + this->chunkLen) return 0;

        uint32_t bitPos = ((uintptr_t)ptr - (uintptr_t)this->data) / sizeof(int*);

        #ifdef X64
            uint32_t maskPos = bitPos >> 6;
            uint32_t underMaskPos = bitPos & 63;

            underMasks[maskPos] &= ~(1ULL << underMaskPos);
            mask &= ~(1ULL << maskPos); 
        #else
            uint32_t maskPos = bitPos >> 5;
            uint32_t underMaskPos = bitPos & 31;

            underMasks[maskPos] &= ~(1UL << underMaskPos);
            mask &= ~(1UL << maskPos);
        #endif

        return 1;
    }

    uint8_t PtrChunk::isFree(void* ptr) {
        if ((uintptr_t)this->data > (uintptr_t)ptr || 
            (uintptr_t)ptr >= (uintptr_t)this->data + this->chunkLen) {
            return 3;
        }

        uintptr_t byteOffset = (uintptr_t)ptr - (uintptr_t)this->data;
        uint32_t objIdx = (uint32_t)(byteOffset / sizeof(int*));

        #ifdef X64
            uint32_t maskPos = objIdx >> 6;
            uint32_t underMaskPos = objIdx & 63;
            
            return (underMasks[maskPos] & (1ULL << underMaskPos)) != 0;
        #else
            uint32_t maskPos = objIdx >> 5;
            uint32_t underMaskPos = objIdx & 31;

            return (underMasks[maskPos] & (1UL << underMaskPos)) != 0;
        #endif
    }

    inline void PtrChunk::destroy() {
        delete[] data;
        delete[] underMasks;
        data = nullptr;
    }





    ChunkArray::ChunkArray(uint32_t objectLen, uint32_t chunkLen, uint32_t chunkCount) 
        : chunkCount(chunkCount), chunkLen(chunkLen), objectLen(objectLen), chunksMask(0), memoryChunksMask(1) {
        #ifdef X64
            if (chunkCount > 64 || chunkLen > 32768 || chunkCount > 32768) return;
        #else
            if (chunkCount > 32 || chunkLen > 8192 || chunkCount > 8192)   return;
        #endif
        this->chunks = new Chunk[chunkCount];
        this->chunks[0] = Chunk(chunkLen, objectLen);
    }

    void* ChunkArray::add() {
        // find first free chunk
        #ifdef X64
            if (this->chunksMask == UINT64_MAX) return 0;
            uint8_t chunk = ctz(~this->chunksMask); 
        #else
            if (this->chunksMask == UINT32_MAX) return 0;
            uint8_t chunk = ctz(~this->chunksMask); 
        #endif

        #ifdef X64
            bool isAllocated = (this->memoryChunksMask & (1ULL << chunk)) != 0;
        #else
            bool isAllocated = (this->memoryChunksMask & (1UL << chunk)) != 0;
        #endif

        if (!isAllocated) {
            this->chunks[chunk] = Chunk(this->chunkLen, this->objectLen);
            #ifdef X64
                this->memoryChunksMask |= (1ULL << chunk);
            #else
                this->memoryChunksMask |= (1UL << chunk);
            #endif
        }

        // return pointer
        bool full = false;
        void* ptr = this->chunks[chunk].add(full);
        #ifdef X64
            if (full) this->chunksMask |= (1ULL << chunk); // block address
        #else
            if (full) this->chunksMask |= (1UL << chunk); // block address
        #endif
        return ptr;
    }

    void ChunkArray::remove(void* ptr) {
        for (uint8_t i=0; i<this->chunkCount; i++) {
            #ifdef X64
                if (!(this->memoryChunksMask & (1ULL << i))) continue;
            #else
                if (!(this->memoryChunksMask & (1UL << i))) continue;
            #endif

            if (this->chunks[i].remove(ptr)) {
                #ifdef X64
                    this->chunksMask &= ~(1ULL << i);
                #else
                    this->chunksMask &= ~(1UL << i);
                #endif

                if (chunks[i].mask == 0) {
                    chunks[i].free();
                    #ifdef X64
                        this->memoryChunksMask &= ~(1ULL << i);
                    #else
                        this->memoryChunksMask &= ~(1UL << i);
                    #endif
                }
                return;
            }
        }
    }

    bool ChunkArray::isFree(void* ptr) {
        for (uint8_t i=0; i<this->chunkCount; i++) {
            #ifdef X64
                if (!(this->memoryChunksMask & (1ULL << i))) continue;
            #else
                if (!(this->memoryChunksMask & (1UL << i))) continue;
            #endif

            uint8_t free = this->chunks[i].isFree(ptr);
            if (free != 3) return free;
        }
        return true;
    }

    void ChunkArray::free() {
        for (uint32_t i=0; i<this->chunkCount; i++) {
            #ifdef X64
                if (this->memoryChunksMask & (1ULL << i)) this->chunks[i].free();
            #else
                if (this->memoryChunksMask & (1UL << i)) this->chunks[i].free();
            #endif
        }
        delete[] chunks;
    }


    PtrChunkArray::PtrChunkArray(uint32_t objectLen, uint32_t chunkLen, uint32_t chunkCount) 
        : chunkCount(chunkCount), chunkLen(chunkLen), objectLen(objectLen), chunksMask(0), memoryChunksMask(1) {
        #ifdef X64
            if (chunkCount > 64 || chunkLen > 32768 || chunkCount > 32768) return;
        #else
            if (chunkCount > 32 || chunkLen > 8192 || chunkCount > 8192)   return;
        #endif
        this->chunks = new PtrChunk[chunkCount];
        this->chunks[0] = PtrChunk(chunkLen);
    }

    void* PtrChunkArray::add() {
        // find first free chunk
        #ifdef X64
            if (this->chunksMask == UINT64_MAX) return 0;
            uint8_t chunk = ctz(~this->chunksMask); 
        #else
            if (this->chunksMask == UINT32_MAX) return 0;
            uint8_t chunk = ctz(~this->chunksMask); 
        #endif

        #ifdef X64
            bool isAllocated = (this->memoryChunksMask & (1ULL << chunk)) != 0;
        #else
            bool isAllocated = (this->memoryChunksMask & (1UL << chunk)) != 0;
        #endif

        if (!isAllocated) {
            this->chunks[chunk] = PtrChunk(this->chunkLen);
            #ifdef X64
                this->memoryChunksMask |= (1ULL << chunk);
            #else
                this->memoryChunksMask |= (1UL << chunk);
            #endif
        }

        // return pointer
        bool full = false;
        void* ptr = this->chunks[chunk].add(full);
        #ifdef X64
            if (full) this->chunksMask |= (1ULL << chunk); // block address
        #else
            if (full) this->chunksMask |= (1UL << chunk); // block address
        #endif
        return ptr;
    }

    void PtrChunkArray::remove(void* ptr) {
        for (uint8_t i=0; i<this->chunkCount; i++) {
            #ifdef X64
                if (!(this->memoryChunksMask & (1ULL << i))) continue;
            #else
                if (!(this->memoryChunksMask & (1UL << i))) continue;
            #endif

            if (this->chunks[i].remove(ptr)) {
                #ifdef X64
                    this->chunksMask &= ~(1ULL << i);
                #else
                    this->chunksMask &= ~(1UL << i);
                #endif

                if (chunks[i].mask == 0) {
                    chunks[i].destroy();
                    #ifdef X64
                        this->memoryChunksMask &= ~(1ULL << i);
                    #else
                        this->memoryChunksMask &= ~(1UL << i);
                    #endif
                }
                return;
            }
        }
    }

    bool PtrChunkArray::isFree(void* ptr) {
        for (uint8_t i=0; i<this->chunkCount; i++) {
            #ifdef X64
                if (!(this->memoryChunksMask & (1ULL << i))) continue;
            #else
                if (!(this->memoryChunksMask & (1UL << i))) continue;
            #endif

            uint8_t free = this->chunks[i].isFree(ptr);
            if (free != 3) return free;
        }
        return true;
    }



    bool ChunkWalker::jump() {
        #ifdef X64
            const uint32_t maxMasks = 64;
        #else
            const uint32_t maxMasks = 32;
        #endif

        while (chunk < array->chunkCount) {
            #ifdef X64
                bool isAllocated = (array->memoryChunksMask & (1ULL << chunk)) != 0;
            #else
                bool isAllocated = (array->memoryChunksMask & (1UL << chunk)) != 0;
            #endif

            if (!isAllocated || array->chunks[chunk].underMasks == nullptr) {
                chunk++;
                chunkMask = 0;
                chunkMaskPos = 0;
                continue;
            }

            if (chunkMaskPos >= maxMasks) {
                chunkMask++;
                chunkMaskPos = 0;
            }

            Chunk& chunkObj = array->chunks[chunk];

            while (chunkMask < maxMasks) {
                #ifdef X64
                    uint64_t mask = chunkObj.underMasks[chunkMask];
                #else
                    uint32_t mask = chunkObj.underMasks[chunkMask];
                #endif

                mask >>= chunkMaskPos;

                if (mask != 0) {
                    #ifdef X64
                        uint32_t bitOffset = ctz(mask);
                    #else
                        uint32_t bitOffset = ctz(mask);
                    #endif

                    chunkMaskPos += bitOffset;
                    return 1; // Нашли объект
                }

                chunkMask++;
                chunkMaskPos = 0;
            }

            chunk++;
            chunkMask = 0;
            chunkMaskPos = 0;
        }

        return 0;
    }

    bool PtrChunkWalker::jump() {
        #ifdef X64
            const uint32_t maxMasks = 64;
        #else
            const uint32_t maxMasks = 32;
        #endif

        while (chunk < array->chunkCount) {
            #ifdef X64
                bool isAllocated = (array->memoryChunksMask & (1ULL << chunk)) != 0;
            #else
                bool isAllocated = (array->memoryChunksMask & (1UL << chunk)) != 0;
            #endif

            if (!isAllocated || array->chunks[chunk].underMasks == nullptr) {
                chunk++;
                chunkMask = 0;
                chunkMaskPos = 0;
                continue;
            }

            if (chunkMaskPos >= maxMasks) {
                chunkMask++;
                chunkMaskPos = 0;
            }

            PtrChunk& chunkObj = array->chunks[chunk];

            while (chunkMask < maxMasks) {
                #ifdef X64
                    uint64_t mask = chunkObj.underMasks[chunkMask];
                #else
                    uint32_t mask = chunkObj.underMasks[chunkMask];
                #endif

                mask >>= chunkMaskPos;

                if (mask != 0) {
                    #ifdef X64
                        uint32_t bitOffset = ctz(mask);
                    #else
                        uint32_t bitOffset = ctz(mask);
                    #endif

                    chunkMaskPos += bitOffset;
                    return 1; // Нашли объект
                }

                chunkMask++;
                chunkMaskPos = 0;
            }

            chunk++;
            chunkMask = 0;
            chunkMaskPos = 0;
        }

        return 0;
    }
}