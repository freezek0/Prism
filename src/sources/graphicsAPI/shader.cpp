#include <engine/graphicAPI/shader.hpp>

namespace core {
    namespace graphic {
        bool GLShader::checkShaderErrors(unsigned int shader) {
            GLint success;
            GLchar infoLog[1024];
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
            if (!success) {
                glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
                logger::error(2110, infoLog);
                return true;
            }
            return false;
        }

        bool GLShader::checkProgramLinkErrors(unsigned int program) {
            GLint success;
            GLchar infoLog[1024];
            glGetProgramiv(program, GL_LINK_STATUS, &success);
            if (!success) {
                glGetProgramInfoLog(program, 1024, nullptr, infoLog);
                logger::error(2120, infoLog);
                return true;
            }
            return false;
        }

        unsigned int GLShader::compileShader(const uint32_t* code, const unsigned int len, const unsigned int type) {
            #if GL_V_MAJOR > 3 && GL_V_MINOR > 5
                GLuint shaderSource = glCreateShader(type);

                glShaderBinary(
                    1,
                    &shaderSource,
                    GL_SHADER_BINARY_FORMAT_SPIR_V,
                    code,
                    len
                );

                glSpecializeShader(shaderSource, "main", 0, nullptr, nullptr);

                return shaderSource;
            #else
                spirv_cross::CompilerGLSL compiler(code, len);

                spirv_cross::CompilerGLSL::Options options;
                options.version = 330;
                options.es = true;
                compiler.set_common_options(options);

                std::string glslCode = compiler.compile();
                
                GLuint shaderSource = glCreateShader(type);
                const char* codePtr = glslCode.c_str();
                glShaderSource(shaderSource, 1, &codePtr, nullptr);
                glCompileShader(shaderSource);
                
                return shaderSource;
            #endif
        }

        bool GLShader::linkProgram() {
            glLinkProgram(this->programId);
            return !checkProgramLinkErrors(this->programId);
        }

        GLShader::GLShader(object::Shader shader) {
            this->programId = glCreateProgram();
            GLuint vertShader = compileShader(shader.vertexSource, shader.vertexLen, GL_VERTEX_SHADER);
            GLuint fragShader = compileShader(shader.fragmentSource, shader.fragmentLen, GL_FRAGMENT_SHADER);

            if (vertShader != 0) glAttachShader(this->programId, vertShader);
            glDeleteShader(vertShader);
            if (fragShader != 0) glAttachShader(this->programId, fragShader);
            glDeleteShader(fragShader);

            if (!linkProgram()) {
                glDeleteProgram(this->programId);
                this->programId = 0;
                return;
            }
        }

        GLShader::~GLShader() {
            if (this->programId != 0) {
                glDeleteProgram(this->programId);
            }
        }

        void GLShader::use() {
            glUseProgram(this->programId);
        }

        void GLShader::unUse() {
            glUseProgram(0);
        }

        VkShaderModule VkShader::createShaderModule(const uint32_t* code, uint32_t len) {
            VkShaderModuleCreateInfo createInfo{};
            createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
            createInfo.codeSize = len * sizeof(uint32_t); 
            createInfo.pCode = code;

            VkShaderModule module;
            if (vkCreateShaderModule(this->device, &createInfo, nullptr, &module) != VK_SUCCESS) {
                logger::error(2210, "Failed to create VkShaderModule");
                return VK_NULL_HANDLE;
            }
            return module;
        }

        VkShader::VkShader(VkDevice device, uint32_t* frameIndex, VkCommandBuffer* commandBuffers, VkRenderPass renderPass, core::object::Shader shader, VkExtent2D extent) {
            this->device = device;
            this->commandBuffers = commandBuffers;
            this->frameIndex = frameIndex;

            // creating shaders
            this->vertexModule = createShaderModule(shader.vertexSource, shader.vertexLen);
            this->fragmentModule = createShaderModule(shader.fragmentSource, shader.fragmentLen);

            // shader settings
            VkPipelineShaderStageCreateInfo shaderStages[2]{};
            
            // vertex
            shaderStages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
            shaderStages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
            shaderStages[0].module = this->vertexModule;
            shaderStages[0].pName = "main"; 

            // fragment
            shaderStages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
            shaderStages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
            shaderStages[1].module = this->fragmentModule;
            shaderStages[1].pName = "main"; 

            // vertex input
            VkVertexInputBindingDescription* bindingDescriptions = shader.layoutCount > 0
                ? new VkVertexInputBindingDescription[shader.layoutCount]
                : nullptr;
            VkVertexInputAttributeDescription* attributeDescriptions = shader.layoutSize > 0
                ? new VkVertexInputAttributeDescription[shader.layoutSize]
                : nullptr;

            uint32_t attrIndex = 0;

            for (uint32_t i = 0; i < shader.layoutCount; i++) {
                bindingDescriptions[i].binding = i; 
                bindingDescriptions[i].inputRate = shader.layouts[i].inputRate;

                VkFormat format;
                uint32_t rows = 1;
                uint32_t step = 0;

                switch (shader.layouts[i].format) {
                    case VECTOR_2: format = VK_FORMAT_R32G32_SFLOAT; step = 2; rows = 1; break;
                    case VECTOR_3: format = VK_FORMAT_R32G32B32_SFLOAT; step = 3; rows = 1; break;
                    case VECTOR_4: format = VK_FORMAT_R32G32B32A32_SFLOAT; step = 4; rows = 1; break;

                    case MATRIX2X2: format = VK_FORMAT_R32G32_SFLOAT; step = 4; rows = 2; break;
                    case MATRIX3X3: format = VK_FORMAT_R32G32B32_SFLOAT; step = 9; rows = 3; break;
                    case MATRIX4X4: format = VK_FORMAT_R32G32B32A32_SFLOAT; step = 16; rows = 4; break;

                    default: {
                        logger::error(2230, std::string("Unsupported data format in layout: ") + std::to_string(shader.layouts[i].format));
                        delete[] bindingDescriptions;
                        delete[] attributeDescriptions;
                        vkDestroyShaderModule(this->device, this->vertexModule, nullptr);
                        vkDestroyShaderModule(this->device, this->fragmentModule, nullptr);
                        this->vertexModule = VK_NULL_HANDLE;
                        this->fragmentModule = VK_NULL_HANDLE;
                        return;
                    }
                }

                bindingDescriptions[i].stride = sizeof(float) * step;

                uint32_t baseLocation = shader.layouts[i].binding;
                uint32_t floatsPerRow = step / rows;

                for (uint32_t r = 0; r < rows; r++) {
                    attributeDescriptions[attrIndex].binding = i; 
                    attributeDescriptions[attrIndex].location = baseLocation + r;
                    attributeDescriptions[attrIndex].format = format;
                    attributeDescriptions[attrIndex].offset = r * sizeof(float) * floatsPerRow; 
                    
                    attrIndex++;
                }
            }

            VkPipelineVertexInputStateCreateInfo layoutsInfo{};
            layoutsInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
            layoutsInfo.vertexBindingDescriptionCount = shader.layoutCount;
            layoutsInfo.pVertexBindingDescriptions = bindingDescriptions;
            layoutsInfo.vertexAttributeDescriptionCount = attrIndex; 
            layoutsInfo.pVertexAttributeDescriptions = attributeDescriptions;

            // drawing
            VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
            inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
            inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

            VkViewport viewport{};
            viewport.x = 0.0f;
            viewport.y = (float)extent.height;
            viewport.width = (float)extent.width;
            viewport.height = -(float)extent.height;
            viewport.minDepth = 0.0f;
            viewport.maxDepth = 1.0f;

            VkRect2D scissor{};
            scissor.offset = {0, 0};
            scissor.extent = extent;

            VkPipelineViewportStateCreateInfo viewportState{};
            viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
            viewportState.viewportCount = 1;
            viewportState.pViewports = &viewport;
            viewportState.scissorCount = 1;
            viewportState.pScissors = &scissor;

            // rasterisation
            VkPipelineRasterizationStateCreateInfo rasterizer{};
            rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
            rasterizer.polygonMode = VK_POLYGON_MODE_FILL; 
            rasterizer.lineWidth = 1.0f;
            rasterizer.cullMode = VK_CULL_MODE_BACK_BIT;
            rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;

            // multisampling
            VkPipelineMultisampleStateCreateInfo multisampling{};
            multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
            multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

            VkPipelineDepthStencilStateCreateInfo depthStencil{};
            depthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
            depthStencil.depthTestEnable = VK_FALSE;
            depthStencil.depthWriteEnable = VK_FALSE;
            depthStencil.depthCompareOp = VK_COMPARE_OP_LESS;
            depthStencil.depthBoundsTestEnable = VK_FALSE;
            depthStencil.stencilTestEnable = VK_FALSE;

            // blending
            VkPipelineColorBlendAttachmentState colorBlendAttachment{};
            colorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
            colorBlendAttachment.blendEnable = VK_FALSE;

            VkPipelineColorBlendStateCreateInfo colorBlending{};
            colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
            colorBlending.attachmentCount = 1;
            colorBlending.pAttachments = &colorBlendAttachment;

            // descriptor set layouts & pipeline layout
            this->descriptorSetLayoutCount = shader.setCount;
            if (shader.setCount > 0) {
                this->descriptorSetLayouts = new VkDescriptorSetLayout[shader.setCount]{};
                uint32_t* bindingCounts = new uint32_t[shader.setCount]{};

                // Подсчет биндингов в каждом set
                for (uint32_t i = 0; i < shader.uniformCount; i++) {
                    bindingCounts[shader.uniforms[i].set]++;
                }

                VkDescriptorSetLayoutBinding** setBindings = new VkDescriptorSetLayoutBinding*[shader.setCount]{};
                uint32_t* currentIndices = new uint32_t[shader.setCount]{};

                for (uint32_t s = 0; s < shader.setCount; s++) {
                    if (bindingCounts[s] > 0) {
                        setBindings[s] = new VkDescriptorSetLayoutBinding[bindingCounts[s]]{};
                    }
                }

                // Заполнение структур VkDescriptorSetLayoutBinding
                for (uint32_t i = 0; i < shader.uniformCount; i++) {
                    const graphic::Uniform& u = shader.uniforms[i];
                    uint32_t idx = currentIndices[u.set]++;

                    VkDescriptorType descType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
                    switch (u.type) {
                        case UNIFORM_BUFFER: descType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER; break;
                        case STORAGE_BUFFER: descType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER; break;
                        case SAMPLER_2D:     descType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER; break;
                        default:
                            logger::error(2240, std::string("Unsupported uniform type: ") + std::to_string(u.type));
                            break;
                    }

                    VkShaderStageFlags stageFlags = 0;
                    if (u.stageFlags & STAGE_VERTEX)   stageFlags |= VK_SHADER_STAGE_VERTEX_BIT;
                    if (u.stageFlags & STAGE_FRAGMENT) stageFlags |= VK_SHADER_STAGE_FRAGMENT_BIT;
                    if (stageFlags == 0)               stageFlags = VK_SHADER_STAGE_ALL_GRAPHICS;

                    setBindings[u.set][idx].binding = u.binding;
                    setBindings[u.set][idx].descriptorType = descType;
                    setBindings[u.set][idx].descriptorCount = u.count > 0 ? u.count : 1;
                    setBindings[u.set][idx].stageFlags = stageFlags;
                    setBindings[u.set][idx].pImmutableSamplers = nullptr;
                }

                // Создание VkDescriptorSetLayout для каждого set
                bool setCreationFailed = false;
                for (uint32_t s = 0; s < shader.setCount; s++) {
                    VkDescriptorSetLayoutCreateInfo setLayoutInfo{};
                    setLayoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
                    setLayoutInfo.bindingCount = bindingCounts[s];
                    setLayoutInfo.pBindings = setBindings[s];

                    if (vkCreateDescriptorSetLayout(this->device, &setLayoutInfo, nullptr, &this->descriptorSetLayouts[s]) != VK_SUCCESS) {
                        logger::error(2241, std::string("Failed to create VkDescriptorSetLayout for set ") + std::to_string(s));
                        setCreationFailed = true;
                    }
                    delete[] setBindings[s];
                }

                delete[] setBindings;
                delete[] bindingCounts;
                delete[] currentIndices;

                if (setCreationFailed) {
                    delete[] bindingDescriptions;
                    delete[] attributeDescriptions;
                    return;
                }
            }

            VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
            pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
            pipelineLayoutInfo.setLayoutCount = this->descriptorSetLayoutCount;
            pipelineLayoutInfo.pSetLayouts = this->descriptorSetLayouts;
            pipelineLayoutInfo.pushConstantRangeCount = 0;
            pipelineLayoutInfo.pPushConstantRanges = nullptr;

            if (vkCreatePipelineLayout(device, &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
                logger::error(2242, "Failed to create VkPipelineLayout");
                delete[] bindingDescriptions;
                delete[] attributeDescriptions;
                return;
            }

            // building pipeline
            VkGraphicsPipelineCreateInfo pipelineInfo{};
            pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
            pipelineInfo.stageCount = 2;
            pipelineInfo.pStages = shaderStages;
            pipelineInfo.pVertexInputState = &layoutsInfo;
            pipelineInfo.pInputAssemblyState = &inputAssembly;
            pipelineInfo.pViewportState = &viewportState;
            pipelineInfo.pRasterizationState = &rasterizer;
            pipelineInfo.pMultisampleState = &multisampling;
            pipelineInfo.pColorBlendState = &colorBlending;
            pipelineInfo.pDepthStencilState = &depthStencil;
            pipelineInfo.pDynamicState = nullptr;
            pipelineInfo.layout = pipelineLayout;
            pipelineInfo.renderPass = renderPass;
            pipelineInfo.subpass = 0;

            if (vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &pipeline) != VK_SUCCESS) {
                logger::error(2220, "Failed to create Graphics Pipeline");
            }

            delete[] bindingDescriptions;
            delete[] attributeDescriptions;
        }

        VkShader::~VkShader() {
            if (this->pipeline != VK_NULL_HANDLE) {
                vkDestroyPipeline(this->device, this->pipeline, nullptr);
            }
            if (this->pipelineLayout != VK_NULL_HANDLE) {
                vkDestroyPipelineLayout(this->device, this->pipelineLayout, nullptr);
            }
            if (this->descriptorSetLayouts != nullptr) {
                for (uint32_t i = 0; i < this->descriptorSetLayoutCount; i++) {
                    if (this->descriptorSetLayouts[i] != VK_NULL_HANDLE) {
                        vkDestroyDescriptorSetLayout(this->device, this->descriptorSetLayouts[i], nullptr);
                    }
                }
                delete[] this->descriptorSetLayouts;
            }
            if (this->vertexModule != VK_NULL_HANDLE) {
                vkDestroyShaderModule(this->device, this->vertexModule, nullptr);
            }
            if (this->fragmentModule != VK_NULL_HANDLE) {
                vkDestroyShaderModule(this->device, this->fragmentModule, nullptr);
            }
        }

        void VkShader::use() {
            VkCommandBuffer currentCmd = this->commandBuffers[*this->frameIndex];
            vkCmdBindPipeline(currentCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, this->pipeline);
        }

        void VkShader::unUse() {} 
    }
}