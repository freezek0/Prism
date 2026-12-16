#pragma once

#include <string>

#include <SDL3/SDL.h>

#include <engine/vector.hpp>
#include <engine/settings.hpp>

#define NS_TO_SECONDS 0.000000001
#define MS_TO_SECONDS 0.001f

namespace core
{
    struct Window {
        inline static bool initSDL() {
            return SDL_Init(SDL_INIT_VIDEO);
        }
        inline static void terminateSDL() {
            SDL_Quit();
        }

        SDL_Window* win;
        Vector2I size;

        float lastTime;
        float deltaTime = 0.0f;

        SDL_Event event;

        Window(Vector2I size, std::string name, SDL_PropertiesID props, bool& code);
        ~Window();

        void poolEvents(bool& sholdClose);
    };
}
