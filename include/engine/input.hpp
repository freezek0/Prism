#pragma once

#include <engine/window.hpp>


class Input {
    private:
        inline static int numKeys = 0;
        inline static const bool* keys = nullptr;


    public:
        inline static void init(core::Window* window) {
            keys = SDL_GetKeyboardState(&numKeys);
            SDL_SetWindowRelativeMouseMode(window->win, true);
        }

        inline static Vector2 getMouseDelta() {
            Vector2 out;
            SDL_GetRelativeMouseState(&out.x, &out.y);
            return out;
        }

        inline static bool isKeyDown(uint32_t key) {
            if (!keys || key >= (uint32_t)numKeys) return false;
            return keys[key];
        }
};