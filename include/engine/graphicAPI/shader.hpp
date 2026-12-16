#pragma once

#include <glad/glad.h>
#include <Volk/volk.h>
#include <vma/vk_mem_alloc.h>
#include <spirv_cross/spirv_glsl.hpp>

#include <engine/graphic.hpp>
#include <engine/logger.hpp>
#include <engine/object/shader.hpp>

#include <engine/settings.hpp>
#include <engine/enum.hpp>

namespace core {
    namespace graphic {
        struct Shader {
            Shader() = default;
            virtual ~Shader() = default;

            virtual void use() = 0;
            virtual void unUse() = 0;
        };

        struct GLShader : Shader {
            unsigned int programId;

            bool checkShaderErrors(unsigned int shader);
            bool checkProgramLinkErrors(unsigned int program);

            unsigned int compileShader(const uint32_t* code, const unsigned int len, const unsigned int type);
            bool linkProgram();

            GLShader(object::Shader shader);
            ~GLShader() override;

            void use() override;
            void unUse() override;
        };

        struct VkShader : Shader {
            VkDevice device = VK_NULL_HANDLE;
    
            VkShaderModule vertexModule = VK_NULL_HANDLE;
            VkShaderModule fragmentModule = VK_NULL_HANDLE;
            
            VkDescriptorSetLayout* descriptorSetLayouts = nullptr;
            uint32_t descriptorSetLayoutCount = 0;

            VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
            VkPipeline pipeline = VK_NULL_HANDLE;

            VkCommandBuffer* commandBuffers = nullptr;
            uint32_t* frameIndex = nullptr;

            VkShaderModule createShaderModule(const uint32_t* code, uint32_t len);

            VkShader(VkDevice device, uint32_t* frameIndex, VkCommandBuffer* commandBuffers, VkRenderPass renderPass, core::object::Shader shader, VkExtent2D extent);
            ~VkShader() override;

            void use() override;
            void unUse() override;
        };
    }
}
