#define STB_IMAGE_IMPLEMENTATION
#define VOLK_IMPLEMENTATION
#define VMA_IMPLEMENTATION

#include <stb_image.h>

#include <iostream>
#include <vector>
#include <string>

#include <engine/profiler.hpp>

#include <engine/logger.hpp>
#include <engine/vector.hpp>
#include <engine/matrix.hpp>
#include <engine/file.hpp>
#include <engine/window.hpp>
#include <engine/graphic.hpp>
#include <engine/chunkArray.hpp>
#include <engine/registry.hpp>
#include <engine/loader.hpp>
#include <engine/input.hpp>
#include <engine/time.hpp>

#include <engine/object/object.hpp>
#include <engine/object/gameObject.hpp>
#include <engine/object/mesh.hpp>
#include <engine/object/component/renderObject.hpp>
#include <engine/object/component/camera.hpp>
#include <engine/object/component/script.hpp>

#include <engine/settings.hpp>

#ifdef GRAPHIC_API_GL
#include <engine/graphicAPI/graphicLibrary.hpp>
#else
#ifdef GRAPHIC_API_VULKAN
#include <engine/graphicAPI/vulkan.hpp>
#endif
#endif

struct Program
{
    core::graphic::Graphic *graphic = nullptr;
    core::Registry *registry = nullptr;

    void exit(unsigned int code, std::string massage)
    {
        if (code != 0)
        {
            std::cerr << "Fatal error with code " << code << " and massage \"" << massage << '"' << std::endl;
        }

        core::Window::terminateSDL();

        if (this->graphic)
            delete graphic;
        if (this->registry)
            delete registry;

        Profiler::print();
    }

    int run()
    {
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

        if (!APICode)
        {
            exit(110, "Cannot init GLFW");
            return -1;
        }

        props = this->graphic->initWindowSettings();

        this->registry = new core::Registry;
        core::ManifestData data = core::loadManifest("C:/Users/burki/Desktop/PrismProject/Manifest.prism");

        core::Window win(data.size, *data.name, props, APICode);

        if (!APICode)
        {
            exit(120, "Cannot create window");
            return -1;
        }

        APICode = this->graphic->setContext(&win, data.majorv, data.minorv, data.patchv, *data.name);

        if (!APICode)
        {
            exit(121, "Cannot set graphic context or load API");
            return -1;
        }

        Input::init(&win);
        Time::init(&win);

        core::SceneData mainScene = core::loadScene("C:/Users/burki/Desktop/PrismProject/Scenes/Test.scene", this->graphic, this->registry);

        // 1. Входные атрибуты вершин (соответствуют shader.vert: location 0, 1..4, 5)
        core::graphic::Layout vertexInput{};
        vertexInput.binding = 0; // location = 0 (vec3 vertex)
        vertexInput.format = VECTOR_3;
        vertexInput.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

        core::graphic::Layout transformInput{};
        transformInput.binding = 1; // location = 1..4 (mat4 instanceMatrix)
        transformInput.format = MATRIX4X4;
        transformInput.inputRate = VK_VERTEX_INPUT_RATE_INSTANCE;

        core::graphic::Layout texCoordInput{};
        texCoordInput.binding = 5; // location = 5 (vec2 texVertexes)
        texCoordInput.format = VECTOR_2;
        texCoordInput.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

        core::graphic::Layout layouts[3] = {vertexInput, transformInput, texCoordInput};

        // 2. Юниформы (передаем textureInput в массив uniforms)
        core::graphic::Uniform textureInput{};
        textureInput.binding = 0;
        textureInput.set = 2; // В shader.frag должно быть layout(set = 2, binding = 0)
        textureInput.type = SAMPLER_2D;
        textureInput.stageFlags = STAGE_FRAGMENT;

        core::graphic::Uniform uniforms[1] = {textureInput};

        float objectMatrix[16];
        core::graphic::GraphicBuffer *transformMatrixBuffer = graphic->createVertexBuffer(objectMatrix, sizeof(float) * 16, 1, true);

        std::vector<uint32_t> vertCode = core::loadSPIRV("C:/Users/burki/Desktop/PrismProject/Shaders/Vert.spv");
        std::vector<uint32_t> fragCode = core::loadSPIRV("C:/Users/burki/Desktop/PrismProject/Shaders/Frag.spv");

        core::object::Shader shaderObj = core::object::Shader(
            vertCode.data(),
            vertCode.size(),
            fragCode.data(),
            fragCode.size(),
            3, // layoutCount = 3
            layouts,
            1, // uniformCount = 1
            uniforms);
        shaderObj.name = new std::string("Test");

        core::graphic::Shader *mainShader = this->graphic->createShader(shaderObj);

        core::object::GameObject *cameraObject = (core::object::GameObject *)registry->gameObjects->add();

        core::object::component::Transform *cameraTransform = (core::object::component::Transform *)registry->transforms->add();
        cameraTransform->position = Vector3(0, 0, 0);
        cameraTransform->rotation = Quaternion();
        core::object::component::Camera *cameraComponent = new core::object::component::Camera(90, (float)data.size.x / (float)data.size.y, 0.1f, 100);
        new (cameraObject) core::object::GameObject(cameraTransform);
        cameraObject->addComponent(cameraComponent);

        *(core::object::Object **)registry->objects->add() = cameraComponent;

        class CameraScript : public core::object::component::Script
        {
        public:
            float speed = 2;

            void start() override
            {
            }

            void update() override
            {
                float dt = Time::getDeltaTime();
                float speed = 5.0f;
                float sensitivity = 0.1f;

                Vector2 mouseDelta = Input::getMouseDelta();
                Vector3 rotation = transform->rotation.getEuler();
                rotation.y += mouseDelta.x * sensitivity;
                rotation.x += mouseDelta.y * sensitivity;
                transform->rotation = Quaternion::euler(rotation);

                if (rotation.x > 89.0f)
                    rotation.x = 89.0f;
                if (rotation.x < -89.0f)
                    rotation.x = -89.0f;

                Vector3 inp = Vector3();
                inp.x -= Input::isKeyDown(SDL_SCANCODE_A);
                inp.x += Input::isKeyDown(SDL_SCANCODE_D);
                inp.y -= Input::isKeyDown(SDL_SCANCODE_Q);
                inp.y += Input::isKeyDown(SDL_SCANCODE_E);
                inp.z -= Input::isKeyDown(SDL_SCANCODE_S);
                inp.z += Input::isKeyDown(SDL_SCANCODE_W);

                float yawRad = TO_RAD(rotation.y);
                float s = sinf(yawRad);
                float c = cosf(yawRad);

                Vector3 move;
                move.x = inp.x * c + inp.z * s;
                move.y = inp.y;
                move.z = -inp.x * s + inp.z * c;

                transform->position += move * speed * dt;
            }
        };

        CameraScript *cameraScript = new CameraScript;
        new (cameraScript) CameraScript();

        *(CameraScript **)registry->scripts->add() = cameraScript;
        cameraObject->addComponent(cameraScript);

        this->graphic->setClearColor(Color(50, 75, 100, 255));

        bool shouldClose = false;

        // 3. Загружаем изображение в RGBA
        Image *bricksImg = new Image("C:/Users/burki/Desktop/T.png", RGBA);
        core::graphic::Texture* bricks = graphic->createTexture(
            bricksImg->width, bricksImg->height, RGBA8_NORMALIZED,
            FILTER_NEAREST, FILTER_NEAREST, WRAP_CLAMP_TO_EDGE, WRAP_CLAMP_TO_EDGE, false
        );
        graphic->uploadTexture(bricks, bricksImg);
        delete bricksImg;


        float cubeUVs[36 * 2] = {
            // Грань 1 (+Z)
            0.0f, 1.0f,  1.0f, 1.0f,  1.0f, 0.0f,
            0.0f, 1.0f,  1.0f, 0.0f,  0.0f, 0.0f,
            // Грань 2 (-Z)
            0.0f, 1.0f,  1.0f, 1.0f,  1.0f, 0.0f,
            0.0f, 1.0f,  1.0f, 0.0f,  0.0f, 0.0f,
            // Грань 3 (-X)
            0.0f, 1.0f,  1.0f, 1.0f,  1.0f, 0.0f,
            0.0f, 1.0f,  1.0f, 0.0f,  0.0f, 0.0f,
            // Грань 4 (+X)
            0.0f, 1.0f,  1.0f, 1.0f,  1.0f, 0.0f,
            0.0f, 1.0f,  1.0f, 0.0f,  0.0f, 0.0f,
            // Грань 5 (+Y)
            0.0f, 1.0f,  1.0f, 1.0f,  1.0f, 0.0f,
            0.0f, 1.0f,  1.0f, 0.0f,  0.0f, 0.0f,
            // Грань 6 (-Y)
            0.0f, 1.0f,  1.0f, 1.0f,  1.0f, 0.0f,
            0.0f, 1.0f,  1.0f, 0.0f,  0.0f, 0.0f
        };

        core::graphic::GraphicBuffer* uvBuffer = graphic->createVertexBuffer(cubeUVs, sizeof(float) * 2, 36, false);



        core::PtrChunkWalker scriptsWalker = core::PtrChunkWalker(registry->scripts);
        while (scriptsWalker.jump())
        {
            core::object::component::Script **script = (core::object::component::Script **)scriptsWalker.get();
            (*script)->start();
            scriptsWalker.step();
        }

        // static instances
        Matrix4x4 posMat;
        Matrix4x4 rotMat;
        Matrix4x4 scaleMat;
        Matrix4x4 transformMat;
        Matrix4x4 cameraMat;
        Matrix4x4 mat;

        while (!shouldClose)
        {
            PROFILE_SCOPE("FRAME TIME");
            win.poolEvents(shouldClose);

            scriptsWalker.restart();
            while (scriptsWalker.jump())
            {
                core::object::component::Script **script = (core::object::component::Script **)scriptsWalker.get();
                (*script)->update();
                scriptsWalker.step();
            }

            this->graphic->startFrame();
            this->graphic->clearScreen();

            mainShader->use();
            graphic->bindTexture(bricks, mainShader, 2);

            {
                PROFILE_SCOPE("DRAWING OBJECTS");
                core::ChunkWalker reObjsWalker = core::ChunkWalker(registry->renderObjects);
                while (reObjsWalker.jump())
                {
                    PROFILE_SCOPE("DRAWING 1 OBJECT");
                    core::object::component::RenderObject *reobj = (core::object::component::RenderObject *)reObjsWalker.get();

                    reobj->transform->position.z = 3;
                    reobj->transform->rotation.rotate(Vector3(0, 100 * Time::getDeltaTime(), 0));

                    {
                        PROFILE_SCOPE("MAT UPDATING");
                        posMat = Matrix4x4::createPositionMatrix(reobj->transform->position);
                        rotMat = Matrix4x4::createRotationMatrix(reobj->transform->rotation);
                        scaleMat = Matrix4x4::createScaleMatrix(reobj->transform->scale);

                        transformMat = scaleMat * rotMat * posMat;
                        cameraComponent->getMatrix(&cameraMat);
                        mat = transformMat * cameraMat;
                        {
                            PROFILE_SCOPE("MAT BUFFER UPDATING");
                            graphic->updateBufferData(transformMatrixBuffer, mat.data, sizeof(float) * 16);
                            graphic->bindBuffer(transformMatrixBuffer, 1);
                        }
                    }
                    {
                        PROFILE_SCOPE("DRAWING");
                        graphic->bindBuffer(uvBuffer, 2);
                        reobj->draw(graphic);
                    }
                    reObjsWalker.step();
                }
            }
            this->graphic->finishFrame();
            this->graphic->swapBuffers();
        }
        graphic->destroyTexture(bricks);
        delete bricks;
        exit(0, "");
        return 0;
    }
};


int main()
{
    Program program;
    program.run();
}