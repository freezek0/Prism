#pragma once

#include <glad/glad.h>
#include <SDL3/SDL.h>

#include <engine/graphic.hpp>
#include <engine/color.hpp>
#include <engine/settings.hpp>
#include <engine/graphicAPI/shader.hpp>

#include <engine/loader.hpp>

#include <iostream>

namespace core {
    namespace graphic {
        struct GraphicLibrary : Graphic {
            GraphicLibrary();

            SDL_PropertiesID initWindowSettings() override;
            bool setContext(Window* win, const uint32_t majorv, const uint32_t minorv, const uint32_t patchv, const std::string name) override;

            graphic::Shader* createShader(const object::Shader& shader);


            void setClearColor(Color col) override;

            void startFrame() override;

            void clearScreen() override;

            void finishFrame() override;
            
            void swapBuffers() override;
        };
    }
}