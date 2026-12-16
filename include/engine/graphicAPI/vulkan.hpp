#pragma once

#include <engine/settings.hpp>

#include <Volk/volk.h>
#include <vma/vk_mem_alloc.h>

#include <vulkan/vulkan.h>

#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <engine/graphic.hpp>
#include <engine/color.hpp>

#include <engine/graphicAPI/shader.hpp>

#include <engine/loader.hpp>

#include <engine/graphicAPI/graphicBuffer.hpp>

#include <iostream>
#include <vector>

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
            VkDescriptorPool descriptorPool = VK_NULL_HANDLE;
            VkDescriptorSetLayout textureSetLayout = VK_NULL_HANDLE;
            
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

            GraphicBuffer* createVertexBuffer(const float* data, const uint32_t objectSize, const uint32_t count, const bool CPUAvable) override;
            void updateBufferData(GraphicBuffer* buffer, const void* data, uint32_t size) override;
            Texture* createTexture(
                uint32_t width,
                uint32_t height,
                uint32_t type,
                uint32_t minFilter,
                uint32_t magFilter,
                uint32_t wrapU,
                uint32_t wrapV,
                bool anisotropy,
                float maxAnisotropy
            ) override;

            void uploadTexture(Texture* tetxure, Image* image) override;
            void destroyTexture(Texture* texture) override;

            void setClearColor(Color col) override;
            void startFrame() override;
            void clearScreen() override;
            void swapBuffers() override;
            void finishFrame() override;


            void bindBuffer(GraphicBuffer* buffer, uint32_t binding) override;
            void drawBuffer(GraphicBuffer* buffer) override;

            void bindTexture(Texture* texture, Shader* shader, uint32_t set);
        };

        struct VulkanBuffer : GraphicBuffer{
            VkBuffer buffer = VK_NULL_HANDLE;
            VmaAllocation allocation = nullptr;
            uint32_t vertexCount;
        };
    }
}