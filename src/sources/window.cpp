#include <engine/window.hpp>

#include <SDL3/SDL.h>
#include <engine/vector.hpp>

namespace core {   
    Window::Window(Vector2I size, std::string name, SDL_PropertiesID props, bool& code) : size(size) {
        SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, name.c_str());
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, size.x);
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, size.y);

        this->win = SDL_CreateWindowWithProperties(props);

        if (!this->win) {
            code=0;
            terminateSDL();
            return;
        }

        #ifdef X64
            this->lastTime = (float)SDL_GetTicksNS() * NS_TO_SECONDS;
        #else
            this->lastTime = (float)SDL_GetTicks() * MS_TO_SECONDS;
        #endif
    }
    Window::~Window() {
        if (this->win) {
            SDL_DestroyWindow(this->win);
        }
    }

    void Window::poolEvents(bool& sholdClose) {
        #ifdef X64
            float time = (float)SDL_GetTicksNS() * NS_TO_SECONDS;
            this->deltaTime = time - this->lastTime;
        #else
            float time = (float)SDL_GetTicks() * MS_TO_SECONDS;
            this->deltaTime = time - this->lastTime;
        #endif
        this->lastTime = time;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) sholdClose = true;
        }
    }
}