#pragma once

#include <engine/graphicAPI/vulkan.hpp>
#include <engine/loader.hpp>

#include <Volk/volk.h>
#include <vma/vk_mem_alloc.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <string>

#include <engine/settings.hpp>

namespace core {
    namespace graphic {
        namespace utils {
            inline bool createVkInstance(const uint32_t majorv, const uint32_t minorv, const uint32_t patchv, const std::string name, Vulkan& vk) {
                VkInstance instance = VK_NULL_HANDLE;
                //aplication propertis
                VkApplicationInfo appInfo{};
                appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
                appInfo.pApplicationName = name.c_str();
                appInfo.applicationVersion = VK_MAKE_VERSION(majorv, minorv, patchv);
                appInfo.pEngineName = "Prism";
                appInfo.engineVersion = VK_MAKE_VERSION(V_MAJOR, V_MINOR, V_PATCH);
                appInfo.apiVersion = VK_MAKE_API_VERSION(0, VK_V_MAJOR, VK_V_MINOR, 0);

                uint32_t sdlExtensionCount = 0;
                const char* const* sdlExtensions = SDL_Vulkan_GetInstanceExtensions(&sdlExtensionCount);

                if (!sdlExtensions) return 0;

                const char** extensions = new const char*[sdlExtensionCount+1];
                uint32_t totalExtensionCount = sdlExtensionCount;

                for (uint32_t i = 0; i < sdlExtensionCount; ++i) {
                    extensions[i] = sdlExtensions[i];
                }

                extensions[totalExtensionCount++] = VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME;

                //instance
                VkInstanceCreateInfo createInfo{};
                createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
                createInfo.pApplicationInfo = &appInfo;

                createInfo.enabledExtensionCount = sdlExtensionCount;
                createInfo.ppEnabledExtensionNames = extensions;


                const char* validationLayers[] = {
                    "VK_LAYER_KHRONOS_validation"
                };

                createInfo.enabledLayerCount = 1;
                createInfo.ppEnabledLayerNames = validationLayers;

                #ifdef _WIN32
                    _putenv("VK_LAYER_SETTINGS_PATH=");
                    _putenv("VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation");
                    _putenv("VK_KHRONOS_VALIDATION_ENABLES=VK_VALIDATION_FEATURE_ENABLE_DEBUG_PRINTF_EXT");
                #else
                    setenv("VK_KHRONOS_VALIDATION_ENABLES", "VK_VALIDATION_FEATURE_ENABLE_DEBUG_PRINTF_EXT", 1);
                #endif


                VkResult result = vkCreateInstance(&createInfo, nullptr, &instance);
                
                //memory free
                delete[] extensions;

                if (result != VK_SUCCESS) return 0;

                vk.instance = instance;

                return 1;
            }



            inline bool getDevice(Vulkan& vk) {
                VkDevice device = VK_NULL_HANDLE;
                VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;

                //finding devices
                uint32_t deviceCount = 0;
                vkEnumeratePhysicalDevices(vk.instance, &deviceCount, nullptr);
                if (deviceCount == 0) return 0;

                const char** devices = new const char*[deviceCount];
                VkPhysicalDevice* vkDevices = new VkPhysicalDevice[deviceCount];
                vkEnumeratePhysicalDevices(vk.instance, &deviceCount, vkDevices);

                physicalDevice = vkDevices[0]; 

                uint32_t queueFamilyCount = 0;
                vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount, nullptr);
                VkQueueFamilyProperties* queueFamilies = new VkQueueFamilyProperties[queueFamilyCount];
                vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount, queueFamilies);

                uint32_t graphicsFamily = UINT32_MAX;
                uint32_t computeFamily  = UINT32_MAX;
                uint32_t transferFamily = UINT32_MAX;

                //transfer
                for (uint32_t i = 0; i < queueFamilyCount; i++) {
                    if ((queueFamilies[i].queueFlags & VK_QUEUE_TRANSFER_BIT) && 
                    !(queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) && 
                    !(queueFamilies[i].queueFlags & VK_QUEUE_COMPUTE_BIT)) {
                        transferFamily = i;
                        break;
                    }
                }

                //compute
                for (uint32_t i = 0; i < queueFamilyCount; i++) {
                    if ((queueFamilies[i].queueFlags & VK_QUEUE_COMPUTE_BIT) && 
                    !(queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)) {
                        computeFamily = i;
                        break;
                    }
                }

                //graphics
                for (uint32_t i = 0; i < queueFamilyCount; i++) {
                    if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
                        graphicsFamily = i;
                        break;
                    }
                }

                if (graphicsFamily == UINT32_MAX) {
                    delete[] devices;
                    delete[] vkDevices;
                    delete[] queueFamilies;
                    return 0;
                }
                if (computeFamily == UINT32_MAX)  computeFamily = graphicsFamily;
                if (transferFamily == UINT32_MAX) transferFamily = graphicsFamily;


                //commands queue settings
                float queuePriority = 1.0f;

                uint32_t families[3] = {graphicsFamily, computeFamily, transferFamily};
                VkDeviceQueueCreateInfo queueCreateInfos[3] = {};
                uint32_t uniqueQueueCount = 0;

                for (uint32_t i = 0; i < 3; i++) {
                    bool alreadyExists = false;
                    for (uint32_t j = 0; j < uniqueQueueCount; j++) {
                        if (queueCreateInfos[j].queueFamilyIndex == families[i]) {
                            alreadyExists = true;
                            break;
                        }
                    }

                    if (!alreadyExists) {
                        VkDeviceQueueCreateInfo queueCreateInfo{};
                        queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
                        queueCreateInfo.queueFamilyIndex = families[i];
                        queueCreateInfo.queueCount = 1;
                        queueCreateInfo.pQueuePriorities = &queuePriority;
                        
                        queueCreateInfos[uniqueQueueCount] = queueCreateInfo;
                        uniqueQueueCount++;
                    }
                }

                const char* deviceExtensions[] = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };

                VkDeviceCreateInfo deviceCreateInfo{};
                deviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
                deviceCreateInfo.queueCreateInfoCount = uniqueQueueCount;
                deviceCreateInfo.pQueueCreateInfos = queueCreateInfos;
                deviceCreateInfo.enabledExtensionCount = 1;
                deviceCreateInfo.ppEnabledExtensionNames = deviceExtensions;

                if (vkCreateDevice(physicalDevice, &deviceCreateInfo, nullptr, &device) != VK_SUCCESS) {
                    delete[] devices;
                    delete[] vkDevices;
                    delete[] queueFamilies;
                    return 0;
                }

                //memory free
                delete[] devices;
                delete[] vkDevices;
                delete[] queueFamilies;

                vk.device = device;
                vk.physicalDevice = physicalDevice;

                vk.graphicsFamilyIndex = graphicsFamily;
                vk.computeFamilyIndex = computeFamily;
                vk.transferFamilyIndex = transferFamily;

                return 1;
            }


            inline bool initVma(Vulkan& vk) {
                //VMA init
                VmaVulkanFunctions vmaFunctions{};
                vmaFunctions.vkGetInstanceProcAddr = vkGetInstanceProcAddr;
                vmaFunctions.vkGetDeviceProcAddr = vkGetDeviceProcAddr;

                VmaAllocatorCreateInfo allocatorCreateInfo{};
                allocatorCreateInfo.vulkanApiVersion = VK_API_VERSION_1_3;
                allocatorCreateInfo.physicalDevice = vk.physicalDevice;
                allocatorCreateInfo.device = vk.device;
                allocatorCreateInfo.instance = vk.instance;
                allocatorCreateInfo.pVulkanFunctions = &vmaFunctions;

                if (vmaCreateAllocator(&allocatorCreateInfo, &vk.allocator) != VK_SUCCESS) return 0;

                return 1;
            }


            inline bool createSwapChain(Vulkan& vk) {
                //is swapchain support
                VkBool32 presentSupport = VK_FALSE;
                vkGetPhysicalDeviceSurfaceSupportKHR(vk.physicalDevice, vk.graphicsFamilyIndex, vk.surface, &presentSupport);
                if (!presentSupport) return 0;


                //swapchain settings
                VkSurfaceCapabilitiesKHR surfaceCapabilities;
                vkGetPhysicalDeviceSurfaceCapabilitiesKHR(vk.physicalDevice, vk.surface, &surfaceCapabilities);

                VkSwapchainCreateInfoKHR swapchainCreateInfo{};
                swapchainCreateInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
                swapchainCreateInfo.surface = vk.surface;
                
                //buffers count
                uint32_t imageCount = surfaceCapabilities.minImageCount + 1;
                if (surfaceCapabilities.maxImageCount > 0 && imageCount > surfaceCapabilities.maxImageCount) {
                    imageCount = surfaceCapabilities.maxImageCount;
                }
                swapchainCreateInfo.minImageCount = imageCount;

                //color format
                swapchainCreateInfo.imageFormat = VK_FORMAT_B8G8R8A8_UNORM;
                swapchainCreateInfo.imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
                
                //wiveport resolution
                swapchainCreateInfo.imageExtent = surfaceCapabilities.currentExtent;
                swapchainCreateInfo.imageArrayLayers = 1;
                swapchainCreateInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

                swapchainCreateInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
                swapchainCreateInfo.preTransform = surfaceCapabilities.currentTransform;
                swapchainCreateInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
                swapchainCreateInfo.presentMode = VK_PRESENT_MODE_IMMEDIATE_KHR; //vsync
                swapchainCreateInfo.clipped = VK_TRUE;

                if (vkCreateSwapchainKHR(vk.device, &swapchainCreateInfo, nullptr, &vk.swapchain) != VK_SUCCESS) return 0;

                return 1;
            }


            inline bool createStoppers(Vulkan& vk) {
                VkSemaphoreCreateInfo semaphoreInfo{};
                semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

                VkFenceCreateInfo fenceInfo{};
                fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
                fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

                vk.imageAvailables = new VkSemaphore[vk.frameCount];
                vk.renderFinisheds = new VkSemaphore[vk.frameCount];
                vk.fences = new VkFence[vk.frameCount];

                for (uint32_t i=0; i<vk.frameCount; i++) {
                    if (vkCreateSemaphore(vk.device, &semaphoreInfo, nullptr, &vk.imageAvailables[i]) != VK_SUCCESS ||
                        vkCreateSemaphore(vk.device, &semaphoreInfo, nullptr, &vk.renderFinisheds[i]) != VK_SUCCESS ||
                        vkCreateFence(vk.device, &fenceInfo, nullptr, &vk.fences[i]) != VK_SUCCESS
                        ) {
                        return 0;
                    }
                }

                return 1;
            }


            inline bool createCommandPool(Vulkan& vk, const uint32_t familyIndex, const uint32_t bufferCount, VkCommandPool& outPool, VkCommandBuffer* outBuffers) {
                VkCommandPoolCreateInfo poolInfo{};
                poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
                poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT; //reset evry frame
                poolInfo.queueFamilyIndex = familyIndex;

                if (vkCreateCommandPool(vk.device, &poolInfo, nullptr, &outPool) != VK_SUCCESS) return 0;


                if (bufferCount == 0 || outBuffers == nullptr) return true;

                VkCommandBufferAllocateInfo allocInfo{};
                allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
                allocInfo.commandPool = outPool;
                allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
                allocInfo.commandBufferCount = bufferCount;

                if (vkAllocateCommandBuffers(vk.device, &allocInfo, outBuffers) != VK_SUCCESS) {
                    logger::error(0, "Failed to allocate VkCommandBuffers");
                    return false;
                }
                return 1;
            }



            inline bool initRenderPass(Vulkan& vk) {
                //color attachment
                VkAttachmentDescription colorAttachment{};
                colorAttachment.format = VK_FORMAT_B8G8R8A8_UNORM;
                colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
                colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR; 
                colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE; 
                colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
                colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
                colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
                colorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR; 

                VkAttachmentReference colorAttachmentRef{};
                colorAttachmentRef.attachment = 0; //index 0 {->color, z}
                colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

                //z
                VkAttachmentDescription depthAttachment{};

                depthAttachment.format = vk.depthFormat; 
                depthAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
                depthAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
                depthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
                depthAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
                depthAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
                depthAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
                depthAttachment.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

                VkAttachmentReference depthAttachmentRef{};
                depthAttachmentRef.attachment = 1; //index 1 {color, ->z}
                depthAttachmentRef.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;


                //subpass
                VkSubpassDescription subpass{};
                subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
                subpass.colorAttachmentCount = 1;
                subpass.pColorAttachments = &colorAttachmentRef;
                subpass.pDepthStencilAttachment = &depthAttachmentRef;

                //sync
                VkSubpassDependency dependency{};
                dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
                dependency.dstSubpass = 0;  
                dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
                dependency.srcAccessMask = 0;
                dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
                dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;


                VkAttachmentDescription attachments[] = { colorAttachment, depthAttachment };

                //renderpass
                VkRenderPassCreateInfo renderPassInfo{};
                renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
                renderPassInfo.attachmentCount = 2;
                renderPassInfo.pAttachments = attachments;
                renderPassInfo.subpassCount = 1;
                renderPassInfo.pSubpasses = &subpass;
                renderPassInfo.dependencyCount = 1;
                renderPassInfo.pDependencies = &dependency;

                if (vkCreateRenderPass(vk.device, &renderPassInfo, nullptr, &vk.renderPass) != VK_SUCCESS) {
                    std::cerr << "Failed to create render pass!" << std::endl;
                    return 0;
                }

                //views
                vk.frameViews = new VkImageView[vk.frameCount];
                for (uint32_t i = 0; i < vk.frameCount; i++) {
                    VkImageViewCreateInfo createInfo{};
                    createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
                    createInfo.image = vk.frames[i];
                    createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
                    createInfo.format = VK_FORMAT_B8G8R8A8_UNORM;
                    createInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
                    createInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
                    createInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
                    createInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
                    createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
                    createInfo.subresourceRange.baseMipLevel = 0;
                    createInfo.subresourceRange.levelCount = 1;
                    createInfo.subresourceRange.baseArrayLayer = 0;
                    createInfo.subresourceRange.layerCount = 1;

                    if (vkCreateImageView(vk.device, &createInfo, nullptr, &vk.frameViews[i]) != VK_SUCCESS) {
                        return 0;
                    }
                }

                //framebuffers
                vk.framebuffers = new VkFramebuffer[vk.frameCount];
                for (uint32_t i = 0; i < vk.frameCount; i++) {
                    VkImageView fbAttachments[] = { vk.frameViews[i], vk.depthView }; 

                    VkFramebufferCreateInfo framebufferInfo{};
                    framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
                    framebufferInfo.renderPass = vk.renderPass;
                    framebufferInfo.attachmentCount = 2;
                    framebufferInfo.pAttachments = fbAttachments; 
                    framebufferInfo.width = vk.swapchainResolution.width;
                    framebufferInfo.height = vk.swapchainResolution.height;
                    framebufferInfo.layers = 1;

                    if (vkCreateFramebuffer(vk.device, &framebufferInfo, nullptr, &vk.framebuffers[i]) != VK_SUCCESS) {
                        return 0;
                    }
                }

                return 1;
            }

            inline bool findDepthFormat(Vulkan& vk) {
                VkFormat candidates[3] = {
                    VK_FORMAT_D32_SFLOAT, 
                    VK_FORMAT_D32_SFLOAT_S8_UINT, 
                    VK_FORMAT_D24_UNORM_S8_UINT
                };

                for (unsigned int i=0; i<3; i++) {
                    VkFormatProperties props;
                    vkGetPhysicalDeviceFormatProperties(vk.physicalDevice, candidates[i], &props);

                    if ((props.optimalTilingFeatures & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT) == VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT) {
                        vk.depthFormat = candidates[i];
                        return 1;
                    }
                }
                return 0;
            }

            inline bool createDepthResources(Vulkan& vk) {
                VkImageCreateInfo imageInfo{};
                imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
                imageInfo.imageType = VK_IMAGE_TYPE_2D;
                imageInfo.extent.width = vk.swapchainResolution.width;
                imageInfo.extent.height = vk.swapchainResolution.height;
                imageInfo.extent.depth = 1;
                imageInfo.mipLevels = 1;
                imageInfo.arrayLayers = 1;
                imageInfo.format = vk.depthFormat;
                imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
                imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
                imageInfo.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
                imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
                imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

                VmaAllocationCreateInfo allocInfo{};
                allocInfo.usage = VMA_MEMORY_USAGE_AUTO;
                allocInfo.preferredFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;

                if (vmaCreateImage(vk.allocator, &imageInfo, &allocInfo, &vk.depthFrame, &vk.depthImageAllocation, nullptr) != VK_SUCCESS) {
                    return false;
                }

                VkImageViewCreateInfo viewInfo{};
                viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
                viewInfo.image = vk.depthFrame;
                viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
                viewInfo.format = vk.depthFormat;
                viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
                viewInfo.subresourceRange.baseMipLevel = 0;
                viewInfo.subresourceRange.levelCount = 1;
                viewInfo.subresourceRange.baseArrayLayer = 0;
                viewInfo.subresourceRange.layerCount = 1;

                //create depth image view
                if (vkCreateImageView(vk.device, &viewInfo, nullptr, &vk.depthView) != VK_SUCCESS) {
                    return false;
                }

                return true;
            }
        }
    }
}