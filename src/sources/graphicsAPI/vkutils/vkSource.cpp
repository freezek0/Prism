#include <engine/graphicAPI/vulkan.hpp>
#include <engine/graphicAPI/vkutils/init.hpp>
#include <engine/graphicAPI/vkutils/util.hpp>

namespace core {
    namespace graphic {
        Vulkan::Vulkan() {

        }

        Vulkan::~Vulkan() {
            if (this->device) vkDeviceWaitIdle(device);

            if (this->descriptorPool != VK_NULL_HANDLE) {
                vkDestroyDescriptorPool(this->device, this->descriptorPool, nullptr);
            }

            for (int i=0; i<frameCount; i++) {
                vkDestroyFramebuffer(this->device, framebuffers[i], nullptr);
            }
            for (int i=0; i<frameCount; i++) {
                vkDestroyImageView(this->device, frameViews[i], nullptr);
            }
            if (this->renderPass != VK_NULL_HANDLE) {
                vkDestroyRenderPass(this->device, this->renderPass, nullptr);
            }
            if (this->frames) delete[] this->frames;

            if (this->graphicsCommandBuffers) delete[] this->graphicsCommandBuffers;
            if (this->imageAvailables) delete[] this->imageAvailables;
            if (this->renderFinisheds) delete[] this->renderFinisheds;
            if (this->fences) delete[] this->fences;
        }


        SDL_PropertiesID Vulkan::initWindowSettings() {
            SDL_PropertiesID props = SDL_CreateProperties();
            SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_VULKAN_BOOLEAN, 1);
            return props;
        }

        bool Vulkan::setContext(Window* win, const uint32_t majorv, const uint32_t minorv, const uint32_t patchv, const std::string name) {
            this->win = win;
            this->swapchainResolution = {(uint32_t)win->size.x, (uint32_t)win->size.y};

            if (volkInitialize() != VK_SUCCESS) return 0;

            if (!utils::createVkInstance(majorv, minorv, patchv, name, *this)) return 0;
            volkLoadInstance(this->instance);
            
            if (!utils::getDevice(*this)) return 0;

            volkLoadDevice(device);
            vkGetDeviceQueue(this->device, this->graphicsFamilyIndex, 0, &this->graphicsQueue);
            vkGetDeviceQueue(this->device, this->computeFamilyIndex, 0, &this->computeQueue);
            vkGetDeviceQueue(this->device, this->transferFamilyIndex, 0, &this->transferQueue);
            
            if (!utils::initVma(*this)) return 0;

            if (!SDL_Vulkan_CreateSurface(win->win, this->instance, nullptr, &surface)) return 0;
            if (!utils::createSwapChain(*this)) return 0;

            //descriptors count
            vkGetSwapchainImagesKHR(device, swapchain, &this->frameCount, nullptr);
            this->frames = new VkImage[this->frameCount];
            vkGetSwapchainImagesKHR(device, swapchain, &this->frameCount, this->frames);

            //render pass
            if (!utils::findDepthFormat(*this)) return 0;

            if (!utils::createDepthResources(*this)) return 0;
            if (!utils::initRenderPass(*this)) return 0;

            //stopers and pool !after render!
            if (!utils::createStoppers(*this)) return 0;

            // Создание общего VkDescriptorPool для текстур (и UBO при необходимости)
            VkDescriptorPoolSize poolSizes[2]{};
            poolSizes[0].type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            poolSizes[0].descriptorCount = 1024;
            poolSizes[1].type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
            poolSizes[1].descriptorCount = 1024;

            VkDescriptorPoolCreateInfo poolInfo{};
            poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
            poolInfo.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
            poolInfo.poolSizeCount = 2;
            poolInfo.pPoolSizes = poolSizes;
            poolInfo.maxSets = 2048;

            if (vkCreateDescriptorPool(this->device, &poolInfo, nullptr, &this->descriptorPool) != VK_SUCCESS) {
                return 0;
            }

            // Создание базового VkDescriptorSetLayout для текстуры (1 sampler на binding = 0)
            VkDescriptorSetLayoutBinding samplerBinding{};
            samplerBinding.binding = 0;
            samplerBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            samplerBinding.descriptorCount = 1;
            samplerBinding.stageFlags = VK_SHADER_STAGE_ALL_GRAPHICS;
            samplerBinding.pImmutableSamplers = nullptr;

            VkDescriptorSetLayoutCreateInfo textureLayoutInfo{};
            textureLayoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
            textureLayoutInfo.bindingCount = 1;
            textureLayoutInfo.pBindings = &samplerBinding;

            if (vkCreateDescriptorSetLayout(this->device, &textureLayoutInfo, nullptr, &this->textureSetLayout) != VK_SUCCESS) {
                return 0;
            }

            //commands
            graphicsCommandBuffers = new VkCommandBuffer[this->frameCount];
            if (!utils::createCommandPool(*this, this->graphicsFamilyIndex, this->frameCount, this->graphicsCommandPool, this->graphicsCommandBuffers)) return 0;
            computeCommandBuffers = new VkCommandBuffer[0];
            if (!utils::createCommandPool(*this, this->computeFamilyIndex, 0, this->computeCommandPool, this->computeCommandBuffers)) return 0;
            transferCommandBuffers = new VkCommandBuffer[0];
            if (!utils::createCommandPool(*this, this->transferFamilyIndex, 0, this->transferCommandPool, this->transferCommandBuffers)) return 0;

            return 1;
        }

        graphic::Shader* Vulkan::createShader(const object::Shader& shader) {
            return new VkShader(this->device, &this->frameIndex, this->graphicsCommandBuffers, this->renderPass, shader, this->swapchainResolution);
        }
        
        GraphicBuffer* Vulkan::createVertexBuffer(const float* data, const uint32_t objectSize, const uint32_t count, const bool CPUAvable) {
            VulkanBuffer* buffer = new VulkanBuffer;
            buffer->vertexCount = count;

            uint32_t size = objectSize * count;

            //description
            VkBufferCreateInfo bufferInfo{};
            bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
            bufferInfo.size = size;
            bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

            //CPUAvable
            bufferInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
            if (!CPUAvable) {
                bufferInfo.usage |= VK_BUFFER_USAGE_TRANSFER_DST_BIT;
            }

            //memory
            VmaAllocationCreateInfo allocInfo{};
            if (CPUAvable) {
                allocInfo.usage = VMA_MEMORY_USAGE_AUTO_PREFER_HOST; 
                allocInfo.flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT |
                                VMA_ALLOCATION_CREATE_MAPPED_BIT; 
            } else {
                allocInfo.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
            }

            VmaAllocationInfo allocationInfo{};

            //creating
            if (vmaCreateBuffer(allocator, &bufferInfo, &allocInfo, &buffer->buffer, &buffer->allocation, &allocationInfo) != VK_SUCCESS) {
                return (GraphicBuffer*)buffer;
            }

            if (data != nullptr && size > 0) {
                if (CPUAvable && allocationInfo.pMappedData != nullptr) {
                    memcpy(allocationInfo.pMappedData, data, static_cast<size_t>(size));
                } 
                else if (!CPUAvable) {
                    VkBufferCreateInfo stagingBufferInfo{};
                    stagingBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
                    stagingBufferInfo.size = size;
                    stagingBufferInfo.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
                    stagingBufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

                    VmaAllocationCreateInfo stagingAllocInfo{};
                    stagingAllocInfo.usage = VMA_MEMORY_USAGE_AUTO_PREFER_HOST;
                    stagingAllocInfo.flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT |
                                            VMA_ALLOCATION_CREATE_MAPPED_BIT;

                    VkBuffer stagingBuffer;
                    VmaAllocation stagingAllocation;
                    VmaAllocationInfo stagingAllocInfoOut;

                    vmaCreateBuffer(allocator, &stagingBufferInfo, &stagingAllocInfo, &stagingBuffer, &stagingAllocation, &stagingAllocInfoOut);

                    memcpy(stagingAllocInfoOut.pMappedData, data, static_cast<size_t>(size));
                    utils::copyBuffer(*this, stagingBuffer, buffer->buffer, size);
                    vmaDestroyBuffer(allocator, stagingBuffer, stagingAllocation);
                }
            }

            return (GraphicBuffer*)buffer;
        }

        Texture* Vulkan::createTexture(
            uint32_t width,
            uint32_t height,
            uint32_t type,
            uint32_t minFilter,
            uint32_t magFilter,
            uint32_t wrapU,
            uint32_t wrapV,
            bool anisotropy,
            float maxAnisotropy
        ) {
            VkTexture* tex = new VkTexture(width, height, type, &device);

            if (tex->format == VK_FORMAT_UNDEFINED) {
                return tex;
            }

            VkImageCreateInfo imageInfo{};
            imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
            imageInfo.imageType = VK_IMAGE_TYPE_2D;
            imageInfo.extent.width = width;
            imageInfo.extent.height = height;
            imageInfo.extent.depth = 1;
            imageInfo.mipLevels = 1;
            imageInfo.arrayLayers = 1;
            imageInfo.format = tex->format;
            imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
            imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
            imageInfo.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
            imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
            imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;

            VmaAllocationCreateInfo allocInfo{};
            allocInfo.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;

            if (vmaCreateImage(this->allocator, &imageInfo, &allocInfo, &tex->image, &tex->allocation, nullptr) != VK_SUCCESS) {
                return tex;
            }

            VkImageViewCreateInfo viewInfo{};
            viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
            viewInfo.image = tex->image;
            viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
            viewInfo.format = tex->format;
            viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            viewInfo.subresourceRange.baseMipLevel = 0;
            viewInfo.subresourceRange.levelCount = 1;
            viewInfo.subresourceRange.baseArrayLayer = 0;
            viewInfo.subresourceRange.layerCount = 1;

            if (vkCreateImageView(this->device, &viewInfo, nullptr, &tex->view) != VK_SUCCESS) {
                return tex;
            }

            VkSamplerCreateInfo samplerInfo{};
            samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
            samplerInfo.magFilter = VkTexture::toVkFilter(magFilter);
            samplerInfo.minFilter = VkTexture::toVkFilter(minFilter);
            samplerInfo.addressModeU = VkTexture::toVkAddressMode(wrapU);
            samplerInfo.addressModeV = VkTexture::toVkAddressMode(wrapV);
            samplerInfo.addressModeW = VkTexture::toVkAddressMode(wrapU);
            samplerInfo.anisotropyEnable = anisotropy ? VK_TRUE : VK_FALSE;
            samplerInfo.maxAnisotropy = maxAnisotropy;
            samplerInfo.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK;
            samplerInfo.unnormalizedCoordinates = VK_FALSE;
            samplerInfo.mipmapMode = (minFilter == FILTER_NEAREST) ? VK_SAMPLER_MIPMAP_MODE_NEAREST : VK_SAMPLER_MIPMAP_MODE_LINEAR;

            vkCreateSampler(this->device, &samplerInfo, nullptr, &tex->sampler);

            return tex;
        }

        void Vulkan::updateBufferData(GraphicBuffer* buffer, const void* data, uint32_t size) {
            VmaAllocationInfo allocInfo;
            VulkanBuffer* vkbuf = (VulkanBuffer*) buffer; 
            vmaGetAllocationInfo(allocator, vkbuf->allocation, &allocInfo);
            if (allocInfo.pMappedData != nullptr) {
                std::memcpy(allocInfo.pMappedData, data, size);
            }
        }

        void Vulkan::uploadTexture(Texture* texture, Image* image) {
            if (!texture || !image || !image->data ||
            texture->width != image->width || texture->height != image->height) return;
            VkTexture* vkTetxure = (VkTexture*)texture;

            uint32_t channels;
            switch (vkTetxure->type) {
                case R8_BYTE:
                case R8_NORMALIZED:    channels = 1; break;
                case R16_BYTE:
                case RG8_BYTE:
                case RG8_NORMALIZED:   channels = 2; break;
                case RGB8_BYTE:
                case RGB8_NORMALIZED:  channels = 3; break;
                case RG16_BYTE:
                case RGBA8_BYTE:
                case RGBA8_NORMALIZED: channels = 4; break;
                case RGB16_BYTE:       channels = 6; break;
                case RGBA16_BYTE:      channels = 8; break;
                default: return;
            }

            VkDeviceSize imageSize = vkTetxure->width * vkTetxure->height * channels;

            VkBufferCreateInfo bufferInfo = { VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO };
            bufferInfo.size = imageSize;
            bufferInfo.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;

            VmaAllocationCreateInfo allocInfo = {};
            allocInfo.usage = VMA_MEMORY_USAGE_AUTO;
            allocInfo.flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT;

            VkBuffer stagingBuffer;
            VmaAllocation stagingAllocation;
            VmaAllocationInfo stagingAllocInfo;

            if (vmaCreateBuffer(allocator, &bufferInfo, &allocInfo, &stagingBuffer, &stagingAllocation, &stagingAllocInfo) != VK_SUCCESS) {
                return;
            }

            memcpy(stagingAllocInfo.pMappedData, image->data, (size_t)imageSize);

            utils::copyBufferToImage(*this, stagingBuffer, vkTetxure->image, vkTetxure->width, vkTetxure->height);

            vmaDestroyBuffer(allocator, stagingBuffer, stagingAllocation);

            // Выделяем VkDescriptorSet при загрузке текстуры (если еще не выделен)
            if (vkTetxure->descriptorSet == VK_NULL_HANDLE) {
                VkDescriptorSetAllocateInfo descAllocInfo{};
                descAllocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
                descAllocInfo.descriptorPool = this->descriptorPool;
                descAllocInfo.descriptorSetCount = 1;
                descAllocInfo.pSetLayouts = &this->textureSetLayout;

                if (vkAllocateDescriptorSets(this->device, &descAllocInfo, &vkTetxure->descriptorSet) != VK_SUCCESS) {
                    return;
                }
            }

            // Привязываем view и sampler загруженной текстуры к ее VkDescriptorSet
            VkDescriptorImageInfo descImageInfo{};
            descImageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
            descImageInfo.imageView = vkTetxure->view;
            descImageInfo.sampler = vkTetxure->sampler;

            VkWriteDescriptorSet descriptorWrite{};
            descriptorWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            descriptorWrite.dstSet = vkTetxure->descriptorSet;
            descriptorWrite.dstBinding = 0;
            descriptorWrite.dstArrayElement = 0;
            descriptorWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            descriptorWrite.descriptorCount = 1;
            descriptorWrite.pImageInfo = &descImageInfo;

            vkUpdateDescriptorSets(this->device, 1, &descriptorWrite, 0, nullptr);
        }

        void Vulkan::destroyTexture(Texture* texture) {
            VkTexture* vktex = (VkTexture*) texture;

            if (vktex->descriptorSet != VK_NULL_HANDLE && this->descriptorPool != VK_NULL_HANDLE) {
                vkFreeDescriptorSets(device, this->descriptorPool, 1, &vktex->descriptorSet);
                vktex->descriptorSet = VK_NULL_HANDLE;
            }

            if (vktex->view != VK_NULL_HANDLE) {
                vkDestroyImageView(device, vktex->view, nullptr);
                vktex->view = VK_NULL_HANDLE;
            }

            if (vktex->image != VK_NULL_HANDLE) {
                vmaDestroyImage(this->allocator, vktex->image, vktex->allocation);
                vktex->image = VK_NULL_HANDLE;
                vktex->allocation = VK_NULL_HANDLE;
            }

            if (vktex->sampler != VK_NULL_HANDLE) {
                vkDestroySampler(device, vktex->sampler, nullptr);
                vktex->sampler = VK_NULL_HANDLE;
            }
        }


        void Vulkan::setClearColor(Color col) {
            this->clearColor.float32[0] = col.r / 255.0f;
            this->clearColor.float32[1] = col.g / 255.0f;
            this->clearColor.float32[2] = col.b / 255.0f;
            this->clearColor.float32[3] = col.a / 255.0f;
        }

        void Vulkan::startFrame() {
            vkWaitForFences(this->device, 1, &this->fences[this->frameIndex], VK_TRUE, UINT64_MAX);

            vkAcquireNextImageKHR(this->device, this->swapchain, UINT64_MAX, 
                                this->imageAvailables[this->imageAvableIndex], 
                                VK_NULL_HANDLE, &this->frameIndex);

            vkResetFences(this->device, 1, &this->fences[this->frameIndex]);
            vkResetCommandBuffer(this->graphicsCommandBuffers[this->frameIndex], 0);

            VkCommandBufferBeginInfo beginInfo{};
            beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
            
            vkBeginCommandBuffer(this->graphicsCommandBuffers[this->frameIndex], &beginInfo);
        }

        void Vulkan::clearScreen() {
            VkRenderPassBeginInfo renderPassInfo{};
            renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
            renderPassInfo.renderPass = this->renderPass;
            renderPassInfo.framebuffer = this->framebuffers[this->frameIndex]; 
            renderPassInfo.renderArea.offset = {0, 0};
            renderPassInfo.renderArea.extent = this->swapchainResolution;

            VkClearValue clearValues[2]{};
            clearValues[0].color = {{this->clearColor.float32[0], this->clearColor.float32[1], this->clearColor.float32[2], this->clearColor.float32[3]}};
            clearValues[1].depthStencil = { 1.0f, 0 };

            renderPassInfo.clearValueCount = 2;
            renderPassInfo.pClearValues = clearValues;

            vkCmdBeginRenderPass(this->graphicsCommandBuffers[this->frameIndex], &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
        }

        void Vulkan::finishFrame() {
            vkCmdEndRenderPass(this->graphicsCommandBuffers[this->frameIndex]);
            vkEndCommandBuffer(this->graphicsCommandBuffers[this->frameIndex]);

            VkSubmitInfo submitInfo{};
            submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

            VkSemaphore waitSemaphores[] = { this->imageAvailables[this->imageAvableIndex] };
            VkPipelineStageFlags waitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
            submitInfo.waitSemaphoreCount = 1;
            submitInfo.pWaitSemaphores = waitSemaphores;
            submitInfo.pWaitDstStageMask = waitStages;

            submitInfo.commandBufferCount = 1;
            submitInfo.pCommandBuffers = &this->graphicsCommandBuffers[this->frameIndex];

            VkSemaphore signalSemaphores[] = { this->renderFinisheds[this->frameIndex] };
            submitInfo.signalSemaphoreCount = 1;
            submitInfo.pSignalSemaphores = signalSemaphores;

            VkResult result = vkQueueSubmit(this->graphicsQueue, 1, &submitInfo, this->fences[this->frameIndex]);
            if (result != VK_SUCCESS) {
                assert(false && "vkQueueSubmit упал!"); 
            }
        }

        void Vulkan::swapBuffers() {
            VkPresentInfoKHR presentInfo{};
            presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

            VkSemaphore signalSemaphores[] = { this->renderFinisheds[this->frameIndex] };
            presentInfo.waitSemaphoreCount = 1;
            presentInfo.pWaitSemaphores = signalSemaphores;

            VkSwapchainKHR swapchains[] = { this->swapchain };
            presentInfo.swapchainCount = 1;
            presentInfo.pSwapchains = swapchains;
            
            presentInfo.pImageIndices = &this->frameIndex; 

            vkQueuePresentKHR(this->graphicsQueue, &presentInfo);

            this->imageAvableIndex = (this->imageAvableIndex + 1) % this->frameCount;
        }

        void Vulkan::bindBuffer(GraphicBuffer* buffer, uint32_t binding) {
            VkCommandBuffer cmd = this->graphicsCommandBuffers[this->frameIndex];

            VkDeviceSize offsets[] = {0};
            VulkanBuffer* vkBuf = (VulkanBuffer*)(buffer);
            
            vkCmdBindVertexBuffers(cmd, binding, 1, &vkBuf->buffer, offsets);
        }

        void Vulkan::drawBuffer(GraphicBuffer* buffer) {
            VkCommandBuffer cmd = this->graphicsCommandBuffers[this->frameIndex];
            VulkanBuffer* vkBuf = (VulkanBuffer*)(buffer);

            vkCmdDraw(cmd, vkBuf->vertexCount, 1, 0, 0);
        }

        void Vulkan::bindTexture(Texture* texture, Shader* shader, uint32_t set) {
            VkCommandBuffer cmd = this->graphicsCommandBuffers[this->frameIndex];

            VkTexture* vkTex = (VkTexture*) texture;
            VkShader* vkShader_ = (VkShader*) shader;

            vkCmdBindDescriptorSets(
                cmd,
                VK_PIPELINE_BIND_POINT_GRAPHICS,
                vkShader_->pipelineLayout,
                set,
                1,
                &vkTex->descriptorSet,
                0,
                nullptr
            );
        }
    }
}