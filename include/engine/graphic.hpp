#pragma once

#include <string>

#include <SDL3/SDL.h>

#include <engine/window.hpp>
#include <engine/color.hpp>

#include <engine/graphicAPI/graphicBuffer.hpp>
#include <engine/graphicAPI/texture.hpp>

#include <engine/image.hpp>

namespace core {
    namespace object {
        struct Shader;
    }

    namespace graphic {
        struct Shader;
        struct GraphicBuffer;

        struct Graphic {
            Graphic() = default;
            virtual ~Graphic() = default;

            Window* win = nullptr;

            virtual SDL_PropertiesID initWindowSettings() = 0;
            virtual bool setContext(Window* win, const uint32_t majorv, const uint32_t minorv, const uint32_t patchv, const std::string name) = 0;

            //shader
            virtual Shader* createShader(const object::Shader& shader) = 0;

            virtual GraphicBuffer* createVertexBuffer(const float* data, const uint32_t objectSize, const uint32_t count, const bool CPUAvable) = 0;
            virtual void updateBufferData(GraphicBuffer* buffer, const void* data, uint32_t size) = 0;
            
            virtual Texture* createTexture(
                uint32_t width,
                uint32_t height,
                uint32_t type,
                uint32_t minFilter = FILTER_LINEAR,
                uint32_t magFilter = FILTER_LINEAR,
                uint32_t wrapU = WRAP_REPEAT,
                uint32_t wrapV = WRAP_REPEAT,
                bool anisotropy = true,
                float maxAnisotropy = 16.0f
            ) = 0;

            inline Texture* createTexture(
                Image* image,
                uint32_t minFilter = FILTER_LINEAR,
                uint32_t magFilter = FILTER_LINEAR,
                uint32_t wrapU = WRAP_REPEAT,
                uint32_t wrapV = WRAP_REPEAT,
                bool anisotropy = true,
                float maxAnisotropy = 16.0f
            ) {
                return createTexture(image->width, image->height, image->channels, minFilter, magFilter, wrapU, wrapV, anisotropy, maxAnisotropy);
            }

            virtual void uploadTexture(Texture* tetxure, Image* image) = 0;
            virtual void destroyTexture(Texture* texture) = 0;

            //graphic
            virtual void setClearColor(const Color col) = 0;
            virtual void startFrame() = 0;
            virtual void clearScreen() = 0;
            virtual void swapBuffers() = 0;
            virtual void finishFrame() = 0;

            virtual void bindBuffer(GraphicBuffer* buffer, uint32_t binding) = 0;
            virtual void drawBuffer(GraphicBuffer* buffer) = 0;

            virtual void bindTexture(Texture* texture, Shader* shader, uint32_t set) = 0;
        };
    }
}