#include <engine/graphicAPI/graphicLibrary.hpp>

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
        GraphicLibrary::GraphicLibrary() {}

        SDL_PropertiesID GraphicLibrary::initWindowSettings() {
            SDL_PropertiesID props = SDL_CreateProperties();
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, GL_V_MAJOR);
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, GL_V_MINOR);
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
            SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_OPENGL_BOOLEAN, 1);

            return props;
        }
        bool GraphicLibrary::setContext(Window* win, const uint32_t majorv, const uint32_t minorv, const uint32_t patchv, const std::string name) {
            this->win = win;

            SDL_GLContext glContext = SDL_GL_CreateContext(win->win);
            if (!glContext) {
                return false;
            }

            if (!SDL_GL_MakeCurrent(win->win, glContext)) {
                return false;
            }

            return gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress);
        }

        graphic::Shader* GraphicLibrary::createShader(const object::Shader& shader) {
            return new GLShader(shader);
        }


        void GraphicLibrary::setClearColor(Color col) {
            glClearColor(
                (float)col.r / 255.0f, 
                (float)col.g / 255.0f, 
                (float)col.b / 255.0f, 
                (float)col.a / 255.0f
            );
        }

        void GraphicLibrary::startFrame() {

        }

        void GraphicLibrary::clearScreen() {
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        }

        void GraphicLibrary::finishFrame() {

        }
        
        void GraphicLibrary::swapBuffers() {
            SDL_GL_SwapWindow(win->win);
        }
    }
}