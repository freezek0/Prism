#pragma once

#include <cstdint>
#include <Volk/volk.h>
#include <vma/vk_mem_alloc.h>

#include <engine/enum.hpp>

namespace core {
    namespace graphic {
        struct Texture {
            uint32_t width = 0, height = 0;
            uint32_t type = 0;

            Texture() = default;
            virtual ~Texture() = default;
        };

        struct VkTexture : Texture {
            VkDevice device = VK_NULL_HANDLE;
            VkImage image = VK_NULL_HANDLE;
            VmaAllocation allocation = VK_NULL_HANDLE;
            VkImageView view = VK_NULL_HANDLE;
            VkSampler sampler = VK_NULL_HANDLE;
            VkDescriptorSet descriptorSet = VK_NULL_HANDLE;

            VkFormat format = VK_FORMAT_UNDEFINED;
            uint32_t channels = 0;


            static VkFilter toVkFilter(uint32_t filter) {
                return (filter == FILTER_NEAREST) ? VK_FILTER_NEAREST : VK_FILTER_LINEAR;
            }

            static VkSamplerAddressMode toVkAddressMode(uint32_t wrap) {
                switch (wrap) {
                    case WRAP_MIRRORED_REPEAT: return VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
                    case WRAP_CLAMP_TO_EDGE:   return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
                    case WRAP_CLAMP_TO_BORDER: return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER;
                    case WRAP_REPEAT:
                    default:                   return VK_SAMPLER_ADDRESS_MODE_REPEAT;
                }
            }


            VkTexture(uint32_t width, uint32_t height, uint32_t type, VkDevice* device) {
                this->device = *device;

                switch (type)
                {
                case R8_BYTE:        format = VK_FORMAT_R8_UNORM; channels = 1; break;
                case RG8_BYTE:       format = VK_FORMAT_R8G8_UNORM; channels = 2; break;
                case RGB8_BYTE:      format = VK_FORMAT_R8G8B8_UNORM; channels = 3; break;
                case RGBA8_BYTE:     format = VK_FORMAT_R8G8B8A8_UNORM; channels = 4; break;
                case R16_BYTE:       format = VK_FORMAT_R16_UNORM; channels = 1; break;
                case RG16_BYTE:      format = VK_FORMAT_R16G16_UNORM; channels = 2; break;
                case RGB16_BYTE:     format = VK_FORMAT_R16G16B16_UNORM; channels = 3; break;
                case RGBA16_BYTE:    format = VK_FORMAT_R16G16B16A16_UNORM; channels = 4; break;
                case R8_NORMALIZED:  format = VK_FORMAT_R8_SRGB; channels = 1; break;
                case RG8_NORMALIZED: format = VK_FORMAT_R8G8_SRGB; channels = 2; break;
                case RGB8_NORMALIZED:format = VK_FORMAT_R8G8B8_SRGB; channels = 3; break;
                case RGBA8_NORMALIZED:format = VK_FORMAT_R8G8B8A8_SRGB; channels = 4; break;
                default: return;
                }

                this->type = type;
                this->width = width;
                this->height = height;
            }


            ~VkTexture() override {
                if (this->device != VK_NULL_HANDLE) {
                    if (this->sampler != VK_NULL_HANDLE) vkDestroySampler(this->device, this->sampler, nullptr);
                    if (this->view != VK_NULL_HANDLE) vkDestroyImageView(this->device, this->view, nullptr);
                    if (this->image != VK_NULL_HANDLE) vkDestroyImage(this->device, this->image, nullptr);
                }
            }
        };
    }
}