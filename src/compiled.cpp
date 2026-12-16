#define STB_IMAGE_IMPLEMENTATION
#define VOLK_IMPLEMENTATION
#define VMA_IMPLEMENTATION

#include <stb_image.h>

#include <iostream>
#include <vector>







////#includ <engine/logger.hpp>

#include <fstream>
//#includ <string>
//#includ <vector>
#include <filesystem>

namespace core {
    bool writeFile(const std::string& text, const std::string& path, const bool rewrite = false);

    std::string loadFile(const std::string& path);

    std::vector<uint32_t> loadSPIRV(const std::string& path);
}


//iostream already included
//string already included

namespace core {
    namespace logger {

        inline void clear() {
            writeFile("", "logs.txt", true);
        }

        inline void error(const unsigned int code, const std::string text) {
            const std::string errorText = "error " + std::to_string(code) + ": " + text + "\n";
            std::cerr << errorText << std::endl;
            writeFile(errorText, "logs.txt");
        }
        inline void warning(const unsigned int code, const std::string text) {
            const std::string warningText = "warning " + std::to_string(code) + ": " + text + "\n";
            std::cerr << warningText << std::endl;
            writeFile(warningText, "logs.txt");
        }
        inline void log(const std::string text) {
            const std::string logText = "log: " + text + "\n";
            std::cerr << logText << std::endl;
            writeFile(logText, "logs.txt");
        }
    }
}




#include <cstdint>

namespace core {
    struct Vector4 {
        float x,y,z,w;

        inline Vector4(float x,float y,float z,float w) : x(x),y(y),z(z),w(w) {}
        inline Vector4() : x(0.0f),y(0.0f),z(0.0f),w(0.0f) {}

        //V4
        inline Vector4 operator+(const Vector4& r) const {
            return Vector4(this->x+r.x,this->y+r.y,this->z+r.z,this->w+r.w);
        }
        inline Vector4 operator-(const Vector4& r) const {
            return Vector4(this->x-r.x,this->y-r.y,this->z-r.z,this->w-r.w);
        }
        inline Vector4 operator*(const Vector4& r) const {
            return Vector4(this->x*r.x,this->y*r.y,this->z*r.z,this->w*r.w);
        }
        inline Vector4 operator/(const Vector4& r) const {
            return Vector4(this->x+r.x,this->y+r.y,this->z/r.z,this->w/r.w);
        }

        //Float
        inline Vector4 operator+(const float& r) const {
            return Vector4(this->x+r,this->y+r,this->z+r,this->w+r);
        }
        inline Vector4 operator-(const float& r) const {
            return Vector4(this->x-r,this->y-r,this->z-r,this->w-r);
        }
        inline Vector4 operator*(const float& r) const {
            return Vector4(this->x*r,this->y*r,this->z*r,this->w*r);
        }
        inline Vector4 operator/(const float& r) const {
            return Vector4(this->x/r,this->y/r,this->z/r,this->w/r);
        }

        //=V4
        inline Vector4& operator+=(const Vector4& r) {
            this->x=this->x+r.x;
            this->y=this->y+r.y;
            this->z=this->z+r.z;
            this->w=this->w+r.w;
        }
        inline Vector4& operator-=(const Vector4& r) {
            this->x=this->x-r.x;
            this->y=this->y-r.y;
            this->z=this->z-r.z;
            this->w=this->w-r.w;
        }
        inline Vector4& operator*=(const Vector4& r) {
            this->x=this->x*r.x;
            this->y=this->y*r.y;
            this->z=this->z*r.z;
            this->w=this->w*r.w;
        }
        inline Vector4& operator/=(const Vector4& r) {
            this->x=this->x/r.x;
            this->y=this->y/r.y;
            this->z=this->z/r.z;
            this->w=this->w/r.w;
        }

        //=Float
        inline Vector4& operator+=(const float& r) {
            this->x=this->x+r;
            this->y=this->y+r;
            this->z=this->z+r;
            this->w=this->w+r;
        }
        inline Vector4& operator-=(const float& r) {
            this->x=this->x-r;
            this->y=this->y-r;
            this->z=this->z-r;
            this->w=this->w-r;
        }
        inline Vector4& operator*=(const float& r) {
            this->x=this->x*r;
            this->y=this->y*r;
            this->z=this->z*r;
            this->w=this->w*r;
        }
        inline Vector4& operator/=(const float& r) {
            this->x=this->x/r;
            this->y=this->y/r;
            this->z=this->z/r;
            this->w=this->w/r;
        }
    };
    struct Vector4I {
        int32_t x,y,z,w;

        inline Vector4I(int32_t x,int32_t y,int32_t z,int32_t w) : x(x),y(y),z(z),w(w) {}
        inline Vector4I() : x(0),y(0),z(0),w(0) {}

        //V4
        inline Vector4I operator+(const Vector4I& r) const {
            return Vector4I(this->x+r.x,this->y+r.y,this->z+r.z,this->w+r.w);
        }
        inline Vector4I operator-(const Vector4I& r) const {
            return Vector4I(this->x-r.x,this->y-r.y,this->z-r.z,this->w-r.w);
        }
        inline Vector4I operator*(const Vector4I& r) const {
            return Vector4I(this->x*r.x,this->y*r.y,this->z*r.z,this->w*r.w);
        }
        inline Vector4I operator/(const Vector4I& r) const {
            return Vector4I(this->x+r.x,this->y+r.y,this->z/r.z,this->w/r.w);
        }

        //Float
        inline Vector4I operator+(const int32_t& r) const {
            return Vector4I(this->x+r,this->y+r,this->z+r,this->w+r);
        }
        inline Vector4I operator-(const int32_t& r) const {
            return Vector4I(this->x-r,this->y-r,this->z-r,this->w-r);
        }
        inline Vector4I operator*(const int32_t& r) const {
            return Vector4I(this->x*r,this->y*r,this->z*r,this->w*r);
        }
        inline Vector4I operator/(const int32_t& r) const {
            return Vector4I(this->x/r,this->y/r,this->z/r,this->w/r);
        }

        //=V4
        inline Vector4I& operator+=(const Vector4I& r) {
            this->x=this->x+r.x;
            this->y=this->y+r.y;
            this->z=this->z+r.z;
            this->w=this->w+r.w;
        }
        inline Vector4I& operator-=(const Vector4I& r) {
            this->x=this->x-r.x;
            this->y=this->y-r.y;
            this->z=this->z-r.z;
            this->w=this->w-r.w;
        }
        inline Vector4I& operator*=(const Vector4I& r) {
            this->x=this->x*r.x;
            this->y=this->y*r.y;
            this->z=this->z*r.z;
            this->w=this->w*r.w;
        }
        inline Vector4I& operator/=(const Vector4I& r) {
            this->x=this->x/r.x;
            this->y=this->y/r.y;
            this->z=this->z/r.z;
            this->w=this->w/r.w;
        }

        //=int32_t
        inline Vector4I& operator+=(const int32_t& r) {
            this->x=this->x+r;
            this->y=this->y+r;
            this->z=this->z+r;
            this->w=this->w+r;
        }
        inline Vector4I& operator-=(const int32_t& r) {
            this->x=this->x-r;
            this->y=this->y-r;
            this->z=this->z-r;
            this->w=this->w-r;
        }
        inline Vector4I& operator*=(const int32_t& r) {
            this->x=this->x*r;
            this->y=this->y*r;
            this->z=this->z*r;
            this->w=this->w*r;
        }
        inline Vector4I& operator/=(const int32_t& r) {
            this->x=this->x/r;
            this->y=this->y/r;
            this->z=this->z/r;
            this->w=this->w/r;
        }
    };

    struct Vector3 {
        float x,y,z;

        inline Vector3(float x,float y,float z) : x(x),y(y),z(z) {}
        inline Vector3() : x(0.0f),y(0.0f),z(0.0f) {}

        //V3
        inline Vector3 operator+(const Vector3& r) const {
            return Vector3(this->x+r.x,this->y+r.y,this->z+r.z);
        }
        inline Vector3 operator-(const Vector3& r) const {
            return Vector3(this->x-r.x,this->y-r.y,this->z-r.z);
        }
        inline Vector3 operator*(const Vector3& r) const {
            return Vector3(this->x*r.x,this->y*r.y,this->z*r.z);
        }
        inline Vector3 operator/(const Vector3& r) const {
            return Vector3(this->x+r.x,this->y+r.y,this->z/r.z);
        }

        //Float
        inline Vector3 operator+(const float& r) const {
            return Vector3(this->x+r,this->y+r,this->z+r);
        }
        inline Vector3 operator-(const float& r) const {
            return Vector3(this->x-r,this->y-r,this->z-r);
        }
        inline Vector3 operator*(const float& r) const {
            return Vector3(this->x*r,this->y*r,this->z*r);
        }
        inline Vector3 operator/(const float& r) const {
            return Vector3(this->x/r,this->y/r,this->z/r);
        }

        //=V3
        inline Vector3& operator+=(const Vector3& r) {
            this->x=this->x+r.x;
            this->y=this->y+r.y;
            this->z=this->z+r.z;
        }
        inline Vector3& operator-=(const Vector3& r) {
            this->x=this->x-r.x;
            this->y=this->y-r.y;
            this->z=this->z-r.z;
        }
        inline Vector3& operator*=(const Vector3& r) {
            this->x=this->x*r.x;
            this->y=this->y*r.y;
            this->z=this->z*r.z;
        }
        inline Vector3& operator/=(const Vector3& r) {
            this->x=this->x/r.x;
            this->y=this->y/r.y;
            this->z=this->z/r.z;
        }

        //=Float
        inline Vector3& operator+=(const float& r) {
            this->x=this->x+r;
            this->y=this->y+r;
            this->z=this->z+r;
        }
        inline Vector3& operator-=(const float& r) {
            this->x=this->x-r;
            this->y=this->y-r;
            this->z=this->z-r;
        }
        inline Vector3& operator*=(const float& r) {
            this->x=this->x*r;
            this->y=this->y*r;
            this->z=this->z*r;
        }
        inline Vector3& operator/=(const float& r) {
            this->x=this->x/r;
            this->y=this->y/r;
            this->z=this->z/r;
        }
    };
    struct Vector3I {
        int32_t x,y,z;

        inline Vector3I(int32_t x,int32_t y,int32_t z) : x(x),y(y),z(z) {}
        inline Vector3I() : x(0),y(0),z(0) {}

        //V3
        inline Vector3I operator+(const Vector3I& r) const {
            return Vector3I(this->x+r.x,this->y+r.y,this->z+r.z);
        }
        inline Vector3I operator-(const Vector3I& r) const {
            return Vector3I(this->x-r.x,this->y-r.y,this->z-r.z);
        }
        inline Vector3I operator*(const Vector3I& r) const {
            return Vector3I(this->x*r.x,this->y*r.y,this->z*r.z);
        }
        inline Vector3I operator/(const Vector3I& r) const {
            return Vector3I(this->x+r.x,this->y+r.y,this->z/r.z);
        }

        //int32_t
        inline Vector3I operator+(const int32_t& r) const {
            return Vector3I(this->x+r,this->y+r,this->z+r);
        }
        inline Vector3I operator-(const int32_t& r) const {
            return Vector3I(this->x-r,this->y-r,this->z-r);
        }
        inline Vector3I operator*(const int32_t& r) const {
            return Vector3I(this->x*r,this->y*r,this->z*r);
        }
        inline Vector3I operator/(const int32_t& r) const {
            return Vector3I(this->x/r,this->y/r,this->z/r);
        }

        //=V3
        inline Vector3I& operator+=(const Vector3I& r) {
            this->x=this->x+r.x;
            this->y=this->y+r.y;
            this->z=this->z+r.z;
        }
        inline Vector3I& operator-=(const Vector3I& r) {
            this->x=this->x-r.x;
            this->y=this->y-r.y;
            this->z=this->z-r.z;
        }
        inline Vector3I& operator*=(const Vector3I& r) {
            this->x=this->x*r.x;
            this->y=this->y*r.y;
            this->z=this->z*r.z;
        }
        inline Vector3I& operator/=(const Vector3I& r) {
            this->x=this->x/r.x;
            this->y=this->y/r.y;
            this->z=this->z/r.z;
        }

        //=Iloat
        inline Vector3I& operator+=(const int32_t& r) {
            this->x=this->x+r;
            this->y=this->y+r;
            this->z=this->z+r;
        }
        inline Vector3I& operator-=(const int32_t& r) {
            this->x=this->x-r;
            this->y=this->y-r;
            this->z=this->z-r;
        }
        inline Vector3I& operator*=(const int32_t& r) {
            this->x=this->x*r;
            this->y=this->y*r;
            this->z=this->z*r;
        }
        inline Vector3I& operator/=(const int32_t& r) {
            this->x=this->x/r;
            this->y=this->y/r;
            this->z=this->z/r;
        }
    };

    struct Vector2 {
        float x,y;

        inline Vector2(float x,float y) : x(x),y(y) {}
        inline Vector2() : x(0.0f),y(0.0f) {}

        //V2
        inline Vector2 operator+(const Vector2& r) const {
            return Vector2(this->x+r.x,this->y+r.y);
        }
        inline Vector2 operator-(const Vector2& r) const {
            return Vector2(this->x-r.x,this->y-r.y);
        }
        inline Vector2 operator*(const Vector2& r) const {
            return Vector2(this->x*r.x,this->y*r.y);
        }
        inline Vector2 operator/(const Vector2& r) const {
            return Vector2(this->x/r.x,this->y/r.y);
        }

        //Float
        inline Vector2 operator+(const float& r) const {
            return Vector2(this->x+r,this->y+r);
        }
        inline Vector2 operator-(const float& r) const {
            return Vector2(this->x-r,this->y-r);
        }
        inline Vector2 operator*(const float& r) const {
            return Vector2(this->x*r,this->y*r);
        }
        inline Vector2 operator/(const float& r) const {
            return Vector2(this->x/r,this->y/r);
        }

        //=V2
        inline Vector2& operator+=(const Vector2& r) {
            this->x=this->x+r.x;
            this->y=this->y+r.y;
        }
        inline Vector2& operator-=(const Vector2& r) {
            this->x=this->x-r.x;
            this->y=this->y-r.y;
        }
        inline Vector2& operator*=(const Vector2& r) {
            this->x=this->x*r.x;
            this->y=this->y*r.y;
        }
        inline Vector2& operator/=(const Vector2& r) {
            this->x=this->x/r.x;
            this->y=this->y/r.y;
        }

        //=Float
        inline Vector2& operator+=(const float& r) {
            this->x=this->x+r;
            this->y=this->y+r;
        }
        inline Vector2& operator-=(const float& r) {
            this->x=this->x-r;
            this->y=this->y-r;
        }
        inline Vector2& operator*=(const float& r) {
            this->x=this->x*r;
            this->y=this->y*r;
        }
        inline Vector2& operator/=(const float& r) {
            this->x=this->x/r;
            this->y=this->y/r;
        }
    };
    struct Vector2I {
        int32_t x,y;

        inline Vector2I(int32_t x,int32_t y) : x(x),y(y) {}
        inline Vector2I() : x(0),y(0) {}

        //V2
        inline Vector2I operator+(const Vector2I& r) const {
            return Vector2I(this->x+r.x,this->y+r.y);
        }
        inline Vector2I operator-(const Vector2I& r) const {
            return Vector2I(this->x-r.x,this->y-r.y);
        }
        inline Vector2I operator*(const Vector2I& r) const {
            return Vector2I(this->x*r.x,this->y*r.y);
        }
        inline Vector2I operator/(const Vector2I& r) const {
            return Vector2I(this->x/r.x,this->y/r.y);
        }

        //int32_t
        inline Vector2I operator+(const int32_t& r) const {
            return Vector2I(this->x+r,this->y+r);
        }
        inline Vector2I operator-(const int32_t& r) const {
            return Vector2I(this->x-r,this->y-r);
        }
        inline Vector2I operator*(const int32_t& r) const {
            return Vector2I(this->x*r,this->y*r);
        }
        inline Vector2I operator/(const int32_t& r) const {
            return Vector2I(this->x/r,this->y/r);
        }

        //=V2
        inline Vector2I& operator+=(const Vector2I& r) {
            this->x=this->x+r.x;
            this->y=this->y+r.y;
        }
        inline Vector2I& operator-=(const Vector2I& r) {
            this->x=this->x-r.x;
            this->y=this->y-r.y;
        }
        inline Vector2I& operator*=(const Vector2I& r) {
            this->x=this->x*r.x;
            this->y=this->y*r.y;
        }
        inline Vector2I& operator/=(const Vector2I& r) {
            this->x=this->x/r.x;
            this->y=this->y/r.y;
        }

        //=int32_t
        inline Vector2I& operator+=(const int32_t& r) {
            this->x=this->x+r;
            this->y=this->y+r;
        }
        inline Vector2I& operator-=(const int32_t& r) {
            this->x=this->x-r;
            this->y=this->y-r;
        }
        inline Vector2I& operator*=(const int32_t& r) {
            this->x=this->x*r;
            this->y=this->y*r;
        }
        inline Vector2I& operator/=(const int32_t& r) {
            this->x=this->x/r;
            this->y=this->y/r;
        }
    };
}

//engine/file.hpp already included



//string already included

#include <SDL3/SDL.h>

//engine/vector.hpp already included



#define DEBUG

//#define GRAPHIC_API_GL
#define GRAPHIC_API_VULKAN

#define V_MAJOR 0
#define V_MINOR 0
#define V_PATCH 1

#define GL_V_MAJOR 4
#define GL_V_MINOR 1

#define VK_V_MAJOR 4
#define VK_V_MINOR 1


#define X64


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
        float dt = 0.0f;

        Window(Vector2I size, std::string name, SDL_PropertiesID props, bool& code);
        ~Window();

        void poolEvents(bool& sholdClose);

        inline float getDeltaTime() {
            return dt;
        }
    };
}





//string already included

//SDL3/SDL.h already included

//engine/window.hpp already included



//cstdint already included

namespace core {
    struct Color {
        uint8_t r,g,b,a;

        inline Color(float r,float g,float b, float a) : r((int)(r*255)),g((int)(g*255)),b((int)(b*255)),a((int)(a*255)) {}
        inline Color(uint8_t r,uint8_t g,uint8_t b, uint8_t a) : r(r),g(g),b(b),a(a) {}
        inline Color(int r,int g,int b, int a) : r(r),g(g),b(b),a(a) {}
    };
}





//engine/vector.hpp already included

//engine/file.hpp already included






#include <bit>
//cstdint already included

//engine/settings.hpp already included

#define __builtin_ctzll(v) std::countr_zero(v)

namespace core {
    struct Chunk 
    {
        char* data;
        uint32_t objectLen;

        #ifdef X64
            uint64_t mask;
            uint64_t* underMasks;
            uint64_t dataMask;
        #else
            uint32_t mask;
            uint32_t* underMasks;
            uint32_t dataMask;
        #endif

        Chunk() : data(0), objectLen(0) {}

        Chunk(uint32_t chunkLen, uint32_t objectLen);

        char* add(bool& full);

        void free();
    };
    

    struct ChunkArray {
        Chunk* chunks;

        uint32_t chunkCount;

        #ifdef X64
            uint64_t chunksMask;
        #else
            uint32_t chunksMask;
        #endif

        ChunkArray(uint32_t objectLen, uint32_t chunkLen=16384, uint32_t chunkCount=16);

        char* add();

        void free();
    };
}





//string already included

namespace core {
    namespace object {
        struct Object {
            Object() = default;
            ~Object() = default;
        };

        struct NamedObject : Object
        {
            std::string name;
        };
    }
}




//engine/object/object.hpp already included


//engine/graphic.hpp already included
//engine/vector.hpp already included

namespace core {
    namespace object {
        struct Mesh : NamedObject
        {
            graphic::VertexBuffer* vertexes;
            uint32_t len;

            inline void use(graphic::Graphic* graphic) {
                graphic->drawVertexBuffer(this->vertexes, this->len);
            }
        };
    }
}




//engine/object/object.hpp already included
//engine/object/mesh.hpp already included
//#include <engine/object/material.hpp>


//engine/graphic.hpp already included

namespace core {
    namespace object {
        struct RenderObject : NamedObject {
            Mesh* mesh;
            //Material material;

            inline void use(graphic::Graphic* graphic) {
                this->mesh->use(graphic);
            }
        };
    }
}




//engine/object/object.hpp already included



//engine/object/object.hpp already included
//engine/vector.hpp already included

namespace core {
    namespace object {
        struct Transform : NamedObject
        {
            Vector3 position;
            Vector3 rotation;
            Vector3 scale;
        };
    }
}

//engine/object/renderObject.hpp already included

namespace core {
    namespace object {
        struct GameObject : NamedObject {
            Transform* transform;
            RenderObject* renderObject;
        };
    }
}


namespace core {
    struct Registry
    {
        ChunkArray* objects;
        ChunkArray* gameObjects;
        ChunkArray* renderObjects;
        ChunkArray* transforms;

        Registry();

        ~Registry();
    };
    
}

//engine/object/object.hpp already included

//string already included

namespace core {
    struct LoadData {
        std::string name;

        uint32_t majorv;
        uint32_t minorv;
        uint32_t patchv;

        Vector2I size;

        inline ~LoadData() {}

        void free();
    };

    LoadData loadProject(std::string path, Registry* objectList);
}


namespace core {
    namespace object {
        struct Shader;
    }

    namespace graphic {
        struct Shader;
        struct VertexBuffer;

        struct Graphic {
            Graphic() = default;
            virtual ~Graphic() = default;

            Window* win = nullptr;

            virtual SDL_PropertiesID initWindowSettings() = 0;
            virtual bool setContext(Window* win, const uint32_t majorv, const uint32_t minorv, const uint32_t patchv, const std::string name) = 0;

            //shader
            virtual Shader* createShader(const object::Shader& shader) = 0;
            virtual VertexBuffer* createVertexBuffer(const float* data, const uint32_t size, const bool CPUAvable) = 0;

            //graphic
            virtual void setClearColor(const Color col) = 0;
            virtual void startFrame() = 0;
            virtual void clearScreen() = 0;
            virtual void swapBuffers() = 0;
            virtual void finishFrame() = 0;

            virtual void drawVertexBuffer(VertexBuffer* buffer, const uint32_t vertexCount) = 0;
        };
    }
}

//engine/chunkArray.hpp already included
//engine/registry.hpp already included
//engine/loader.hpp already included

//engine/object/object.hpp already included
//engine/object/gameObject.hpp already included
//engine/object/mesh.hpp already included
//engine/object/renderObject.hpp already included

//engine/settings.hpp already included

#ifdef GRAPHIC_API_GL 
    


#include <glad/glad.h>
//SDL3/SDL.h already included

//engine/graphic.hpp already included
//engine/color.hpp already included
//engine/settings.hpp already included



//glad/glad.h already included
#include <Volk/volk.h>
#include <vma/vk_mem_alloc.h>
#include <spirv_cross/spirv_glsl.hpp>

//engine/graphic.hpp already included
//engine/logger.hpp already included



//engine/object/object.hpp already included



//cstdint already included

namespace core {
    namespace graphic {
        struct layout {
            uint32_t binding;
            uint32_t step;
            uint32_t format;
        };
    }
}


namespace core {
    namespace object {
        struct Shader : NamedObject
        {
            uint32_t* vertexSource;
            uint32_t vertexLen;
            uint32_t* fragmentSource;
            uint32_t fragmentLen;

            uint32_t layoutc;
            graphic::layout* layouts;
        };
    }
}


//engine/settings.hpp already included



#define PRISM_GLSL_SHADER 0x11000001
#define PRISM_HLSL_SHADER 0x11000002

#define VECTOR_2 0x12000001
#define VECTOR_3 0x12000002
#define VECTOR_4 0x12000002


namespace core {
    namespace graphic {
        struct Shader {
            Shader() = default;
            ~Shader() = default;

            virtual void use() = 0;
            virtual void unUse() = 0;
        };

        struct GLShader : Shader {
            unsigned int programId;

            bool checkShaderErrors(unsigned int shader);
            bool checkProgramLinkErrors(unsigned int program);


            unsigned int compileShader(const uint32_t* code, const unsigned int len, const unsigned int type);\

            bool linkProgram();


            GLShader(object::Shader shader);

            ~GLShader();

            void use();
            void unUse();
        };

        struct VkShader : Shader {
            VkDevice device;
    
            VkShaderModule vertexModule = VK_NULL_HANDLE;
            VkShaderModule fragmentModule = VK_NULL_HANDLE;
            
            VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
            VkPipeline pipeline = VK_NULL_HANDLE;

            VkCommandBuffer* commandBuffers = nullptr;
            uint32_t* frameIndex = 0;

            VkShaderModule createShaderModule(const uint32_t* code, uint32_t len);

            VkShader(VkDevice device, uint32_t* frameIndex, VkCommandBuffer* commandBuffers, VkRenderPass renderPass, core::object::Shader shader, VkExtent2D extent);

            ~VkShader();

            void use() override;

            void unUse() override;
        };
    }
}


//engine/loader.hpp already included

//iostream already included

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

#else
    #ifdef GRAPHIC_API_VULKAN
        


//engine/settings.hpp already included

//Volk/volk.h already included
//vma/vk_mem_alloc.h already included

#include <vulkan/vulkan.h>

//glad/glad.h already included
//SDL3/SDL.h already included
#include <SDL3/SDL_vulkan.h>

//engine/graphic.hpp already included
//engine/color.hpp already included

//engine/graphicAPI/shader.hpp already included

//engine/loader.hpp already included




namespace core {
    namespace graphic {
        struct VertexBuffer {};
    }
}


//iostream already included
//vector already included

namespace core {
    namespace graphic {
        struct Vulkan : Graphic {
            VkInstance instance = VK_NULL_HANDLE;
            VmaAllocator allocator = VK_NULL_HANDLE;
            VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
            VkDevice device = VK_NULL_HANDLE;

            VkQueue graphicsQueue = VK_NULL_HANDLE;
            VkQueue computeQueue  = VK_NULL_HANDLE;
            VkQueue transferQueue = VK_NULL_HANDLE;
            
            uint32_t graphicsFamilyIndex = 0;
            uint32_t computeFamilyIndex = 0;
            uint32_t transferFamilyIndex = 0;
            VkSurfaceKHR surface = VK_NULL_HANDLE;

            //stoppers
            VkSemaphore* imageAvailables = VK_NULL_HANDLE;
            VkSemaphore* renderFinisheds = VK_NULL_HANDLE;
            VkFence* fences = VK_NULL_HANDLE;

            //___RENDER___
            VkSwapchainKHR swapchain = VK_NULL_HANDLE;

            VkCommandPool graphicsCommandPool = VK_NULL_HANDLE;
            VkCommandBuffer* graphicsCommandBuffers = VK_NULL_HANDLE;
            VkCommandPool computeCommandPool = VK_NULL_HANDLE;
            VkCommandBuffer* computeCommandBuffers = VK_NULL_HANDLE;
            VkCommandPool transferCommandPool = VK_NULL_HANDLE;
            VkCommandBuffer* transferCommandBuffers = VK_NULL_HANDLE;
            
            //resources
            VkRenderPass renderPass = VK_NULL_HANDLE;
            uint32_t frameCount = 0;
            VkImage* frames = nullptr;
            VkImageView* frameViews;
            VkFramebuffer* framebuffers;
            VkExtent2D swapchainResolution = { 0, 0 }; 

            VkFormat depthFormat = VK_FORMAT_UNDEFINED;
            VkImage depthFrame = VK_NULL_HANDLE;
            VkImageView depthView = VK_NULL_HANDLE;
            VmaAllocation depthImageAllocation = VK_NULL_HANDLE;

            VkClearColorValue clearColor = { 0.0f, 0.0f, 0.0f, 1.0f }; 
            uint32_t frameIndex = 0;
            bool imageAvableIndex = 0;

            Vulkan();
            ~Vulkan();

            SDL_PropertiesID initWindowSettings() override;
            
            bool setContext(Window* win, const uint32_t majorv, const uint32_t minorv, const uint32_t patchv, const std::string name) override;

            graphic::Shader* createShader(const object::Shader& shader) override;
            VertexBuffer* createVertexBuffer(const float* data, const uint32_t size, const bool CPUAvable) override;

            void setClearColor(Color col) override;
            void startFrame() override;
            void clearScreen() override;
            void swapBuffers() override;
            void finishFrame() override;

            void drawVertexBuffer(VertexBuffer* buffer, const uint32_t vertexCount) override;
        };

        struct VulkanVertexBuffer : VertexBuffer{
            VkBuffer buffer = VK_NULL_HANDLE;
            VmaAllocation allocation = nullptr;
        };
    }
}

    #endif
#endif

//string already included
#include <iostream>

struct program {
    core::graphic::Graphic* graphic = nullptr;
    core::Registry* registry = nullptr;

    void exit(unsigned int code, std::string massage) {
        if (code != 0) {
            std::cerr << "Fatal error with code " << code << " and massage \"" << massage << '"' << std::endl;
        }

        core::Window::terminateSDL();
        
        if (this->graphic) delete graphic;
        if (this->registry) delete registry;
    }

    int run() {
        SDL_PropertiesID props = SDL_CreateProperties();

        bool APICode = 0;

        #ifdef GRAPHIC_API_GL 
            graphic = new core::graphic::GraphicLibrary();
        #else
            #ifdef GRAPHIC_API_VULKAN
                this->graphic = new core::graphic::Vulkan();
            #endif
        #endif

        APICode = core::Window::initSDL();

        if (!APICode) {
            exit(110, "Cannot init GLFW");
            return -1;
        }

        props = this->graphic->initWindowSettings();
        
        this->registry = new core::Registry;
        core::LoadData data = core::loadProject("C:/Users/burki/Desktop/PrismProject/project.prism", this->registry);

        core::Window win(data.size, data.name, props, APICode);

        if (!APICode) {
            exit(120, "Cannot create window");
            return -1;
        }

        APICode = this->graphic->setContext(&win, data.majorv,data.minorv,data.patchv, data.name);

        if (!APICode) {
            exit(121, "Cannot set graphic context or load API");
            return -1;
        }
        

        float vertexes[9] = {
           -0.5f, -0.5f, 0.0f,
            0.5f, -0.5f, 0.0f,
            0.0f,  0.5f, 0.0f
        };

        core::graphic::VertexBuffer* trvertexes = this->graphic->createVertexBuffer(vertexes, sizeof(vertexes), false); 
        core::object::Mesh triangleMesh;
        triangleMesh.vertexes = trvertexes;
        triangleMesh.len = sizeof(vertexes) / 3 / sizeof(float);

        core::object::RenderObject triangleRender;
        triangleRender.mesh = &triangleMesh;

        core::object::RenderObject* triangle = (core::object::RenderObject*) this->registry->renderObjects->add();
        *triangle = triangleRender;


        core::graphic::layout vertexInput{};
        vertexInput.binding = 0;
        vertexInput.step = sizeof(float) * 3;
        vertexInput.format = VECTOR_3;

        std::vector<uint32_t> vertCode = core::loadSPIRV("C:/Users/burki/Desktop/PrismProject/shaders/vert.spv");
        std::vector<uint32_t> fragCode = core::loadSPIRV("C:/Users/burki/Desktop/PrismProject/shaders/frag.spv");

        core::object::Shader shaderObj = {};
        shaderObj.layouts = &vertexInput;
        shaderObj.layoutc = 1;

        shaderObj.vertexSource   = vertCode.data();
        shaderObj.vertexLen      = static_cast<uint32_t>(vertCode.size());
        shaderObj.fragmentSource = fragCode.data();
        shaderObj.fragmentLen    = static_cast<uint32_t>(fragCode.size());

        core::graphic::Shader* mainShader = this->graphic->createShader(shaderObj);


        this->graphic->setClearColor(core::Color(50, 75, 100, 255));

        SDL_Event event;
        bool shouldClose = false;
        while (!shouldClose) {
            win.poolEvents(shouldClose);
            this->graphic->startFrame();

            this->graphic->clearScreen();

            //std::cout << 1.0f / win.getDeltaTime() << std::endl;

            mainShader->use();
            triangle->use(this->graphic);

            this->graphic->finishFrame();
            this->graphic->swapBuffers();
        }

        exit(0, "");

        return 0;
    }
};

int main() {
    program prog;
    prog.run();
}