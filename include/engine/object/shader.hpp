#pragma once

#include <cstring>
#include <engine/enum.hpp>
#include <engine/object/object.hpp>
#include <engine/graphicAPI/layout.hpp>
#include <engine/graphicAPI/uniform.hpp>

namespace core {
    namespace object {
        struct Shader : NamedObject
        {
            uint32_t* vertexSource;
            uint32_t vertexLen;
            uint32_t* fragmentSource;
            uint32_t fragmentLen;

            uint32_t layoutCount;
            uint32_t layoutSize;
            graphic::Layout* layouts = nullptr;

            uint32_t setCount = 0;

            uint32_t uniformCount;
            graphic::Uniform* uniforms = nullptr;

            Shader(uint32_t* vertexSource, uint32_t vertexLen, uint32_t* fragmentSource, uint32_t fragmentLen, uint32_t layoutCount, graphic::Layout* layouts, uint32_t uniformCount, graphic::Uniform* uniforms) :
                vertexSource(vertexSource), vertexLen(vertexLen), fragmentSource(fragmentSource), fragmentLen(fragmentLen), layoutCount(layoutCount), uniformCount(uniformCount)
            {
                if (layoutCount > 0 && layouts != nullptr) {
                    this->layouts = new graphic::Layout[layoutCount];
                    std::memcpy(this->layouts, layouts, layoutCount * sizeof(graphic::Layout));
                }

                if (uniformCount > 0 && uniforms != nullptr) {
                    this->uniforms = new graphic::Uniform[uniformCount];
                    std::memcpy(this->uniforms, uniforms, uniformCount * sizeof(graphic::Uniform));
                }

                int32_t maxSet = -1;
                for (uint32_t i = 0; i < uniformCount; i++) {
                    if (static_cast<int32_t>(uniforms[i].set) > maxSet) {
                        maxSet = static_cast<int32_t>(uniforms[i].set);
                    }
                }
                this->setCount = static_cast<uint32_t>(maxSet + 1);

                this->layoutSize = 0;
                for (uint32_t i = 0; i < layoutCount; i++) {
                    switch (layouts[i].format)
                    {
                    case VECTOR_2:
                    case VECTOR_3:
                    case VECTOR_4:
                        this->layoutSize += 1;
                        break;
                    case MATRIX2X2:
                        this->layoutSize += 2;
                        break;
                    case MATRIX3X3:
                        this->layoutSize += 3;
                        break;
                    case MATRIX4X4:
                        this->layoutSize += 4;
                        break;
                    default:
                        break;
                    }
                }
            }

            Shader(const Shader& other) :
                NamedObject(other),
                vertexSource(other.vertexSource), vertexLen(other.vertexLen),
                fragmentSource(other.fragmentSource), fragmentLen(other.fragmentLen),
                layoutCount(other.layoutCount), layoutSize(other.layoutSize),
                setCount(other.setCount), uniformCount(other.uniformCount)
            {
                if (layoutCount > 0 && other.layouts != nullptr) {
                    this->layouts = new graphic::Layout[layoutCount];
                    std::memcpy(this->layouts, other.layouts, layoutCount * sizeof(graphic::Layout));
                }
                if (uniformCount > 0 && other.uniforms != nullptr) {
                    this->uniforms = new graphic::Uniform[uniformCount];
                    std::memcpy(this->uniforms, other.uniforms, uniformCount * sizeof(graphic::Uniform));
                }
            }

            Shader& operator=(const Shader& other) {
                if (this == &other) return *this;
                delete[] this->layouts;
                delete[] this->uniforms;
                this->layouts = nullptr;
                this->uniforms = nullptr;

                NamedObject::operator=(other);
                vertexSource = other.vertexSource;
                vertexLen = other.vertexLen;
                fragmentSource = other.fragmentSource;
                fragmentLen = other.fragmentLen;
                layoutCount = other.layoutCount;
                layoutSize = other.layoutSize;
                setCount = other.setCount;
                uniformCount = other.uniformCount;

                if (layoutCount > 0 && other.layouts != nullptr) {
                    this->layouts = new graphic::Layout[layoutCount];
                    std::memcpy(this->layouts, other.layouts, layoutCount * sizeof(graphic::Layout));
                }
                if (uniformCount > 0 && other.uniforms != nullptr) {
                    this->uniforms = new graphic::Uniform[uniformCount];
                    std::memcpy(this->uniforms, other.uniforms, uniformCount * sizeof(graphic::Uniform));
                }
                return *this;
            }

            ~Shader() {
                delete[] this->layouts;
                delete[] this->uniforms;
            }
        };
    }
}