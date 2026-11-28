#ifndef GUARD_PLATFORM_VULKAN_SHADER_H
#define GUARD_PLATFORM_VULKAN_SHADER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <vulkan/vulkan.h>

void VulkanShader_SetExecutablePath(const char *argv0);
bool VulkanShader_Init(VkInstance instance, VkPhysicalDevice physicalDevice,
                       VkDevice device, VkQueue queue);
void VulkanShader_Shutdown(void);
bool VulkanShader_IsActive(void);
bool VulkanShader_RenderFrame(VkCommandBuffer commandBuffer,
                              VkImage srcImage, VkFormat srcFormat,
                              uint32_t srcWidth, uint32_t srcHeight,
                              VkImage dstImage, VkFormat dstFormat,
                              uint32_t dstWidth, uint32_t dstHeight,
                              float vpX, float vpY,
                              uint32_t vpWidth, uint32_t vpHeight);

#endif // GUARD_PLATFORM_VULKAN_SHADER_H
