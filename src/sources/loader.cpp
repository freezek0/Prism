#include <engine/loader.hpp>

#include <engine/graphic.hpp>

#include <engine/object/object.hpp>
#include <engine/object/mesh.hpp>
#include <engine/object/component/renderObject.hpp>
#include <engine/object/gameObject.hpp>

#include <engine/enum.hpp>

#include <iostream>

namespace core {
    inline std::string* buildString(char* data) {
        std::string* string = new std::string();

        for (uint32_t i=0; data[i] != '\0'; i++) {
            *string += data[i];
        }

        return string;
    }


    void ManifestData::free() {
        delete name;
        delete mainScene;
    }

    ManifestData loadManifest(std::string path) {
        //init
        ManifestData data;

        std::string charData = loadFile(path);
        char* chars = charData.data();

        uint32_t sh = 0;


        //version
        std::memcpy(&data.majorv, chars+sh+0, 4);
        std::memcpy(&data.minorv, chars+sh+4, 4);
        std::memcpy(&data.patchv, chars+sh+8, 4);
        sh += 12;


        //project name
        data.name = buildString(chars+sh);

        if (data.name->length() > 150 || data.name->length() == 0) return {};

        sh += data.name->length()+1;


        //size
        std::memcpy(&data.size.x, chars+sh+0, 4);
        std::memcpy(&data.size.y, chars+sh+4, 4);
        sh += 8;


        data.mainScene = buildString(chars + sh);
        sh += data.mainScene->length() + 1;

        return data;
    }

    SceneData loadScene(std::string path, graphic::Graphic* graphic, Registry* registry) {
        SceneData data;

        std::string charData = loadFile(path);
        char* chars = charData.data();

        uint32_t sh = 0;


        //objects
        bool cond = 1;
        for (uint32_t i=0; cond;) {
            switch (*(uint32_t*)(chars+sh)) {
                case 1329876549:
                    sh += 4;
                    cond = 0;
                    break;

                case 1213416781: {
                    sh += 4;
                    object::Object** ptr = (object::Object**)registry->objects->add();

                    object::Mesh* mesh = new object::Mesh();
                    mesh->type = MESH;

                    mesh->name = buildString(chars+sh);
                    sh += mesh->name->length() + 1;

                    std::memcpy(&mesh->id, chars+sh+0, 4);
                    std::memcpy(&mesh->len, chars+sh+4, 4);
                    sh += 8;

                    float* vertexes = new float[mesh->len*3];
                    std::memcpy(vertexes, (float*)(chars+sh), mesh->len*3*sizeof(float));
                    sh += mesh->len*3*sizeof(float);

                    mesh->vertexes = graphic->createVertexBuffer(vertexes, sizeof(float)*3, mesh->len, 0);
                    delete[] vertexes;

                    *ptr = (object::Object*)mesh;
                    registry->table->push_back((object::Object*)mesh);

                    break;
                }

                case 1112491346: {
                    sh += 4;
                    object::component::RenderObject* obj = (object::component::RenderObject*)registry->renderObjects->add();

                    obj->type = RENDER_OBJECT;

                    std::memcpy(&obj->id, chars+sh+0, 4);
                    uint32_t meshId;
                    std::memcpy(&meshId, chars+sh+4, 4);
                    object::Object* meshObj = *(registry->table->data() + meshId);
                    sh += 8;

                    if (meshObj->type == MESH) {
                        obj->mesh = (object::Mesh*)meshObj;
                    }
                    else {
                        obj->mesh = nullptr;
                    }

                    registry->table->push_back((object::Object*)obj);

                    break;
                }

                case 1112490311: {
                    sh += 4;
                    object::GameObject* obj = (object::GameObject*)registry->gameObjects->add();


                    std::string* name = buildString(chars+sh);
                    sh += name->length() + 1;


                    uint32_t id;
                    std::memcpy(&id, chars+sh+0, 4);

                    uint32_t trfmId;
                    std::memcpy(&trfmId, chars+sh+4, 4);
                    sh += 8;
                    object::Object* trfmObj = *(registry->table->data() + trfmId);

                    object::component::Transform* trfm = nullptr;
                    if (trfmObj->type == TRANSFORM) {
                        trfm = (object::component::Transform*)trfmObj;
                    }

                    
                    uint32_t compCount;
                    std::memcpy(&compCount, chars+sh, 4);
                    sh += 4;

                    new (obj) object::GameObject(trfm, compCount), sizeof(object::GameObject);

                    for (uint32_t i = 0; i < compCount; i++) {
                        uint32_t compId;
                        std::memcpy(&compId, chars+sh, 4);
                        sh += 4;

                        object::Object* compObj = *(registry->table->data() + compId);
                        if (compObj->type == RENDER_OBJECT) {
                            obj->addComponent((object::component::Component*)compObj);
                        }
                        else {
                            continue;
                        }
                    }


                    registry->table->push_back((object::Object*)obj);

                    break;
                }

                case 1296454228: {
                    sh += 4;
                    object::component::Transform* trfm = (object::component::Transform*)registry->transforms->add();

                    trfm->transform = trfm;
                    trfm->type = TRANSFORM;

                    std::memcpy(&trfm->id, chars+sh, 4);
                    sh += 4;

                    Vector3 euler = Vector3();
                    std::memcpy(&trfm->position, chars+sh+0, 12);
                    std::memcpy(&euler, chars+sh+12, 12);
                    trfm->rotation = Quaternion::euler(euler);
                    std::memcpy(&trfm->scale, chars+sh+24, 12);

                    sh += 36;


                    registry->table->push_back((object::Object*) trfm);


                    break;
                }

                
                default:
                    sh++;
                    break;
            }
        }

        return data;
    }
}