#pragma once

#include <engine/graphicAPI/vulkan.hpp>

#include <string>

#include <engine/settings.hpp>

namespace core {
    namespace graphic {
        namespace utils {
            inline VkCommandBufferBeginInfo createBeginInfo() {
                VkCommandBufferBeginInfo beginInfo{};
                beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
                beginInfo.flags = 0; // Можно добавить флаги при желании
                return beginInfo;
            }

            inline void copyBuffer(Vulkan& vk, VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size) {
                //create buffer
                VkCommandBufferAllocateInfo allocInfo{};
                allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
                allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
                allocInfo.commandPool = vk.transferCommandPool;
                allocInfo.commandBufferCount = 1;

                VkCommandBuffer tempCommandBuffer;
                if (vkAllocateCommandBuffers(vk.device, &allocInfo, &tempCommandBuffer) != VK_SUCCESS) {
                    logger::error(0, "Failed to allocate temporary transfer command buffer");
                    return;
                }

                //writing
                VkCommandBufferBeginInfo beginInfo{};
                beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
                beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT; 

                vkBeginCommandBuffer(tempCommandBuffer, &beginInfo);

                //copy
                VkBufferCopy copyRegion{};
                copyRegion.srcOffset = 0;
                copyRegion.dstOffset = 0;
                copyRegion.size = size;   

                vkCmdCopyBuffer(tempCommandBuffer, srcBuffer, dstBuffer, 1, &copyRegion);

                //end writing
                vkEndCommandBuffer(tempCommandBuffer);

                //submit
                VkSubmitInfo submitInfo{};
                submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
                submitInfo.commandBufferCount = 1;
                submitInfo.pCommandBuffers = &tempCommandBuffer;

                vkQueueSubmit(vk.transferQueue, 1, &submitInfo, VK_NULL_HANDLE);
                
                //wait
                vkQueueWaitIdle(vk.transferQueue);

                //delete buffer
                vkFreeCommandBuffers(vk.device, vk.transferCommandPool, 1, &tempCommandBuffer);
            }

            inline void copyBufferToImage(Vulkan& vk, VkBuffer buffer, VkImage image, uint32_t width, uint32_t height) {
                // 1. Выделяем командный буфер (лучше из графического пула)
                VkCommandBufferAllocateInfo allocInfo{};
                allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
                allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
                allocInfo.commandPool = vk.graphicsCommandPool; // или vk.transferCommandPool, если это одна и та же очередь
                allocInfo.commandBufferCount = 1;

                VkCommandBuffer tempCommandBuffer;
                if (vkAllocateCommandBuffers(vk.device, &allocInfo, &tempCommandBuffer) != VK_SUCCESS) {
                    logger::error(0, "Failed to allocate temporary image copy command buffer");
                    return;
                }

                // 2. Начинаем запись
                VkCommandBufferBeginInfo beginInfo{};
                beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
                beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

                vkBeginCommandBuffer(tempCommandBuffer, &beginInfo);

                // 3. Барьер 1: UNDEFINED -> TRANSFER_DST_OPTIMAL
                VkImageMemoryBarrier barrier{};
                barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
                barrier.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
                barrier.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
                barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
                barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
                barrier.image = image;
                barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
                barrier.subresourceRange.baseMipLevel = 0;
                barrier.subresourceRange.levelCount = 1;
                barrier.subresourceRange.baseArrayLayer = 0;
                barrier.subresourceRange.layerCount = 1;
                barrier.srcAccessMask = 0;
                barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;

                vkCmdPipelineBarrier(
                    tempCommandBuffer,
                    VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                    0,
                    0, nullptr,
                    0, nullptr,
                    1, &barrier
                );

                // 4. Копирование буфера в картинку
                VkBufferImageCopy region{};
                region.bufferOffset = 0;
                region.bufferRowLength = 0;
                region.bufferImageHeight = 0;
                region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
                region.imageSubresource.mipLevel = 0;
                region.imageSubresource.baseArrayLayer = 0;
                region.imageSubresource.layerCount = 1;
                region.imageOffset = { 0, 0, 0 };
                region.imageExtent = { width, height, 1 };

                vkCmdCopyBufferToImage(
                    tempCommandBuffer,
                    buffer,
                    image,
                    VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                    1,
                    &region
                );

                // 5. Барьер 2: TRANSFER_DST_OPTIMAL -> SHADER_READ_ONLY_OPTIMAL
                barrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
                barrier.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
                barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
                barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

                vkCmdPipelineBarrier(
                    tempCommandBuffer,
                    VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                    0,
                    0, nullptr,
                    0, nullptr,
                    1, &barrier
                );

                // 6. Заканчиваем запись и отправляем в очередь
                vkEndCommandBuffer(tempCommandBuffer);

                VkSubmitInfo submitInfo{};
                submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
                submitInfo.commandBufferCount = 1;
                submitInfo.pCommandBuffers = &tempCommandBuffer;

                vkQueueSubmit(vk.graphicsQueue, 1, &submitInfo, VK_NULL_HANDLE);
                vkQueueWaitIdle(vk.graphicsQueue);

                // 7. Освобождаем временный буфер
                vkFreeCommandBuffers(vk.device, vk.graphicsCommandPool, 1, &tempCommandBuffer);
            }
        }
    }
}