#pragma once

#include <engine/window.hpp>


class Time
{
    private:
        inline static float* deltaTime;

    
    public:
        inline static void init(core::Window* window) {
            deltaTime = &window->deltaTime;
        }

        inline static float getDeltaTime() {
            return *deltaTime;
        }
};