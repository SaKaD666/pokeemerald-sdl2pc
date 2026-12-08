#ifdef PLATFORM_VULKAN

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL2/SDL_vulkan.h>
#include <vulkan/vulkan.h>
#include "platform/vulkan_video.h"
#include "platform/ppu_static.h"
#include "platform/ppu_palette.h"
#include "platform/ppu_bg.h"
#include "platform/ppu_oam.h"
#include "platform/gpu_renderer.h"
#include "embedded_gba_compute.h"
#include "embedded_lcd_perfect.h"

#include "global.h"
#include "bg.h"
#include "day_night.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "field_weather.h"
#include "gpu_regs.h"
#include "main.h"
#include "platform/dma.h"
#include "platform/framedraw.h"
#include "platform/debug_tools.h"
#include "sprite.h"
extern uint8_t gFieldUiUpperTiles[0x4000];
void FillGpuFieldSecBuffer(void *dst, uint32_t frameIdx);
void FillGpuOamHandles(uint32_t *dst);
#ifdef __SWITCH__
#include <switch.h>
#include <vulkan/vulkan_vi.h>
#endif

#include "gba/defines.h"

#define VULKAN_FRAMES_IN_FLIGHT 2

struct VulkanVideo
{
    SDL_Window *window;
    VkInstance instance;
    VkSurfaceKHR surface;
    VkPhysicalDevice physicalDevice;
    VkDevice device;
    VkQueue queue;
    uint32_t queueFamily;
    VkSwapchainKHR swapchain;
    VkFormat swapchainFormat;
    VkExtent2D swapchainExtent;
    VkImage *swapchainImages;
    VkSemaphore *renderFinishedSemaphores;
    uint32_t swapchainImageCount;
    VkImage frameImage;
    VkDeviceMemory frameImageMemory;
    VkBuffer gpuVramBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuVramMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuVramMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuPlttBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuPlttMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuPlttMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuOamBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuOamMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuOamMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuScanlineBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuScanlineMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuScanlineMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuBankBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuBankMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuBankMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuFieldUiBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuFieldUiMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuFieldUiMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuFieldSecBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuFieldSecMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuFieldSecMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuOamHandleBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuOamHandleMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuOamHandleMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuOamMatrixBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuOamMatrixMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuOamMatrixMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuGlowBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuGlowMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuGlowMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuPpuStaticBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuPpuStaticMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuPpuStaticMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuPpuPaletteBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuPpuPaletteMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuPpuPaletteMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuPpuPaletteBlendBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuPpuPaletteBlendMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuPpuPaletteBlendMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuPpuBgDynTilesBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuPpuBgDynTilesMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuPpuBgDynTilesMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuPpuBgTilemapsBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuPpuBgTilemapsMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuPpuBgTilemapsMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuPpuBgMetaBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuPpuBgMetaMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuPpuBgMetaMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuPpuOamDynTilesBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuPpuOamDynTilesMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuPpuOamDynTilesMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkBuffer gpuPpuOamEntriesBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkDeviceMemory gpuPpuOamEntriesMemory[VULKAN_FRAMES_IN_FLIGHT];
    void *gpuPpuOamEntriesMapping[VULKAN_FRAMES_IN_FLIGHT];
    VkImageView frameStorageView;
    VkDescriptorSetLayout computeDescLayout;
    VkPipelineLayout computePipelineLayout;
    VkPipeline computePipeline;
    VkDescriptorPool computeDescPool;
    VkDescriptorSet computeDescSets[VULKAN_FRAMES_IN_FLIGHT];
    VkImageView *swapchainImageViews;
    VkFramebuffer *swapchainFramebuffers;
    VkRenderPass lcdRenderPass;
    VkFormat lcdRenderPassFormat;
    VkSampler lcdSampler;
    VkSampler lcdTileSampler;
    VkImage lcdTileImage;
    VkDeviceMemory lcdTileMemory;
    VkImageView lcdTileView;
    int lcdTileScale;
    VkDescriptorSetLayout lcdDescLayout;
    VkPipelineLayout lcdPipelineLayout;
    VkPipeline lcdPipeline;
    VkDescriptorPool lcdDescPool;
    VkDescriptorSet lcdDescSet;
    VkCommandPool commandPool;
    VkCommandBuffer commandBuffer[VULKAN_FRAMES_IN_FLIGHT];
    VkSemaphore imageAvailable[VULKAN_FRAMES_IN_FLIGHT];
    VkFence frameFence[VULKAN_FRAMES_IN_FLIGHT];
    uint32_t currentFrame;
    bool frameImageInitialized;
    bool recreateSwapchain;
    bool initialized;
#ifdef PERF_PROFILE_LOG
    VkQueryPool timestampPool;
    double timestampPeriodMs;
    bool timestampValid[VULKAN_FRAMES_IN_FLIGHT];
    bool timestampHasDraw[VULKAN_FRAMES_IN_FLIGHT];
    double lastGpuDrawMs;
    double lastGpuTotalMs;
#endif
};

static struct VulkanVideo sVulkan;

static bool VulkanCheck(VkResult result, const char *operation)
{
    if (result == VK_SUCCESS)
        return true;

    fprintf(stderr, "Vulkan: %s failed with VkResult %d\n", operation, result);
    return false;
}

static bool FindMemoryType(uint32_t typeBits, VkMemoryPropertyFlags required, uint32_t *index)
{
    VkPhysicalDeviceMemoryProperties properties;
    vkGetPhysicalDeviceMemoryProperties(sVulkan.physicalDevice, &properties);

    for (uint32_t i = 0; i < properties.memoryTypeCount; i++)
    {
        if ((typeBits & (1u << i)) != 0
            && (properties.memoryTypes[i].propertyFlags & required) == required)
        {
            *index = i;
            return true;
        }
    }

    fprintf(stderr, "Vulkan: no compatible memory type for flags 0x%x\n", required);
    return false;
}

static bool HasDeviceExtension(VkPhysicalDevice device, const char *name)
{
    uint32_t count = 0;
    if (!VulkanCheck(vkEnumerateDeviceExtensionProperties(device, NULL, &count, NULL),
                     "vkEnumerateDeviceExtensionProperties"))
        return false;

    VkExtensionProperties *extensions = malloc(sizeof(*extensions) * count);
    if (extensions == NULL)
        return false;

    bool found = false;
    if (VulkanCheck(vkEnumerateDeviceExtensionProperties(device, NULL, &count, extensions),
                    "vkEnumerateDeviceExtensionProperties"))
    {
        for (uint32_t i = 0; i < count; i++)
        {
            if (strcmp(extensions[i].extensionName, name) == 0)
            {
                found = true;
                break;
            }
        }
    }
    free(extensions);
    return found;
}

static bool SupportsBlitFormat(VkPhysicalDevice device, VkFormat format,
                               VkFormatFeatureFlags required)
{
    VkFormatProperties properties;
    vkGetPhysicalDeviceFormatProperties(device, format, &properties);
    return (properties.optimalTilingFeatures & required) == required;
}

static bool FindPhysicalDevice(void)
{
    uint32_t count = 0;
    if (!VulkanCheck(vkEnumeratePhysicalDevices(sVulkan.instance, &count, NULL),
                     "vkEnumeratePhysicalDevices") || count == 0)
    {
        fprintf(stderr, "Vulkan: no physical devices found\n");
        return false;
    }

    VkPhysicalDevice *devices = malloc(sizeof(*devices) * count);
    if (devices == NULL)
        return false;
    if (!VulkanCheck(vkEnumeratePhysicalDevices(sVulkan.instance, &count, devices),
                     "vkEnumeratePhysicalDevices"))
    {
        free(devices);
        return false;
    }

    bool found = false;
    for (uint32_t d = 0; d < count && !found; d++)
    {
        if (!HasDeviceExtension(devices[d], VK_KHR_SWAPCHAIN_EXTENSION_NAME)
            || !SupportsBlitFormat(devices[d], VK_FORMAT_R8G8B8A8_UNORM,
                                   VK_FORMAT_FEATURE_BLIT_SRC_BIT))
            continue;

        uint32_t familyCount = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(devices[d], &familyCount, NULL);
        VkQueueFamilyProperties *families = malloc(sizeof(*families) * familyCount);
        if (families == NULL)
            continue;
        vkGetPhysicalDeviceQueueFamilyProperties(devices[d], &familyCount, families);

        for (uint32_t q = 0; q < familyCount; q++)
        {
            VkBool32 presentSupported = VK_FALSE;
            if ((families[q].queueFlags & VK_QUEUE_GRAPHICS_BIT) == 0
                || vkGetPhysicalDeviceSurfaceSupportKHR(devices[d], q, sVulkan.surface,
                                                        &presentSupported) != VK_SUCCESS
                || !presentSupported)
                continue;

            uint32_t formatCount = 0;
            if (vkGetPhysicalDeviceSurfaceFormatsKHR(devices[d], sVulkan.surface,
                                                     &formatCount, NULL) != VK_SUCCESS
                || formatCount == 0)
                continue;

            VkSurfaceFormatKHR *formats = malloc(sizeof(*formats) * formatCount);
            if (formats == NULL)
                continue;
            if (vkGetPhysicalDeviceSurfaceFormatsKHR(devices[d], sVulkan.surface,
                                                     &formatCount, formats) == VK_SUCCESS)
            {
                for (uint32_t f = 0; f < formatCount; f++)
                {
                    VkFormat format = formats[f].format;
                    VkFormatFeatureFlags features = VK_FORMAT_FEATURE_BLIT_DST_BIT;
                    if ((format == VK_FORMAT_UNDEFINED
                         || SupportsBlitFormat(devices[d], format, features)))
                    {
                        sVulkan.physicalDevice = devices[d];
                        sVulkan.queueFamily = q;
                        found = true;
                        break;
                    }
                }
            }
            free(formats);
            if (found)
                break;
        }
        free(families);
    }
    free(devices);

    if (!found)
        fprintf(stderr, "Vulkan: no graphics/present device supports the required blit formats\n");
    return found;
}

static bool CreateMappedBuffer(VkDeviceSize size, VkBufferUsageFlags usage,
                               VkBuffer *outBuffer, VkDeviceMemory *outMemory, void **outMapping)
{
    VkBufferCreateInfo bufferInfo = {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = size,
        .usage = usage,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
    };
    if (!VulkanCheck(vkCreateBuffer(sVulkan.device, &bufferInfo, NULL, outBuffer), "vkCreateBuffer"))
        return false;

    VkMemoryRequirements requirements;
    vkGetBufferMemoryRequirements(sVulkan.device, *outBuffer, &requirements);
    uint32_t memoryType;
    if (!FindMemoryType(requirements.memoryTypeBits,
                        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                        &memoryType)
        && !FindMemoryType(requirements.memoryTypeBits,
                           VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                           &memoryType))
        return false;

    VkMemoryAllocateInfo allocation = {
        .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
        .allocationSize = requirements.size,
        .memoryTypeIndex = memoryType,
    };
    if (!VulkanCheck(vkAllocateMemory(sVulkan.device, &allocation, NULL, outMemory), "vkAllocateMemory")
        || !VulkanCheck(vkBindBufferMemory(sVulkan.device, *outBuffer, *outMemory, 0), "vkBindBufferMemory")
        || !VulkanCheck(vkMapMemory(sVulkan.device, *outMemory, 0, VK_WHOLE_SIZE, 0, outMapping), "vkMapMemory"))
        return false;

    return true;
}

static void DestroyMappedBuffer(VkBuffer *buffer, VkDeviceMemory *memory, void **mapping)
{
    if (sVulkan.device == VK_NULL_HANDLE)
        return;
    if (*mapping != NULL && *memory != VK_NULL_HANDLE)
    {
        vkUnmapMemory(sVulkan.device, *memory);
        *mapping = NULL;
    }
    if (*buffer != VK_NULL_HANDLE)
    {
        vkDestroyBuffer(sVulkan.device, *buffer, NULL);
        *buffer = VK_NULL_HANDLE;
    }
    if (*memory != VK_NULL_HANDLE)
    {
        vkFreeMemory(sVulkan.device, *memory, NULL);
        *memory = VK_NULL_HANDLE;
    }
}

static bool CreateFrameResources(void)
{
    VkImageCreateInfo imageInfo = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .imageType = VK_IMAGE_TYPE_2D,
        .format = VK_FORMAT_R8G8B8A8_UNORM,
        .extent = { DISPLAY_WIDTH, DISPLAY_HEIGHT, 1 },
        .mipLevels = 1,
        .arrayLayers = 1,
        .samples = VK_SAMPLE_COUNT_1_BIT,
        .tiling = VK_IMAGE_TILING_OPTIMAL,
        .usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT
               | VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_STORAGE_BIT,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
    };
    if (!VulkanCheck(vkCreateImage(sVulkan.device, &imageInfo, NULL, &sVulkan.frameImage),
                     "vkCreateImage"))
        return false;

    VkMemoryRequirements requirements;
    vkGetImageMemoryRequirements(sVulkan.device, sVulkan.frameImage, &requirements);
    uint32_t memoryType;
    if (!FindMemoryType(requirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                        &memoryType))
        return false;

    VkMemoryAllocateInfo allocation = {
        .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
        .allocationSize = requirements.size,
        .memoryTypeIndex = memoryType,
    };
    if (!VulkanCheck(vkAllocateMemory(sVulkan.device, &allocation, NULL,
                                      &sVulkan.frameImageMemory), "vkAllocateMemory")
        || !VulkanCheck(vkBindImageMemory(sVulkan.device, sVulkan.frameImage,
                                          sVulkan.frameImageMemory, 0), "vkBindImageMemory"))
        return false;

    for (uint32_t i = 0; i < VULKAN_FRAMES_IN_FLIGHT; i++)
    {
        if (!CreateMappedBuffer(VRAM_SIZE, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                &sVulkan.gpuVramBuffer[i], &sVulkan.gpuVramMemory[i], &sVulkan.gpuVramMapping[i])
            || !CreateMappedBuffer(PLTT_SIZE, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuPlttBuffer[i], &sVulkan.gpuPlttMemory[i], &sVulkan.gpuPlttMapping[i])
            || !CreateMappedBuffer(OAM_SIZE, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuOamBuffer[i], &sVulkan.gpuOamMemory[i], &sVulkan.gpuOamMapping[i])
            || !CreateMappedBuffer(sizeof(gGpuScanlineStates), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuScanlineBuffer[i], &sVulkan.gpuScanlineMemory[i], &sVulkan.gpuScanlineMapping[i])
            || !CreateMappedBuffer(4096, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuBankBuffer[i], &sVulkan.gpuBankMemory[i], &sVulkan.gpuBankMapping[i])
            || !CreateMappedBuffer(0x4000, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuFieldUiBuffer[i], &sVulkan.gpuFieldUiMemory[i], &sVulkan.gpuFieldUiMapping[i])
            || !CreateMappedBuffer(0x11000, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuFieldSecBuffer[i], &sVulkan.gpuFieldSecMemory[i], &sVulkan.gpuFieldSecMapping[i])
            || !CreateMappedBuffer(1024, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuOamHandleBuffer[i], &sVulkan.gpuOamHandleMemory[i], &sVulkan.gpuOamHandleMapping[i])
            || !CreateMappedBuffer(512, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuOamMatrixBuffer[i], &sVulkan.gpuOamMatrixMemory[i], &sVulkan.gpuOamMatrixMapping[i])
            || !CreateMappedBuffer(1040, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuGlowBuffer[i], &sVulkan.gpuGlowMemory[i], &sVulkan.gpuGlowMapping[i])
            || !CreateMappedBuffer(PPU_STATIC_POOL_BYTES, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuPpuStaticBuffer[i], &sVulkan.gpuPpuStaticMemory[i], &sVulkan.gpuPpuStaticMapping[i])
            || !CreateMappedBuffer(PPU_PALETTE_MAX_SLOTS * PPU_PALETTE_COLORS_PER_SLOT * sizeof(u16), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuPpuPaletteBuffer[i], &sVulkan.gpuPpuPaletteMemory[i], &sVulkan.gpuPpuPaletteMapping[i])
            || !CreateMappedBuffer(PPU_PALETTE_MAX_SLOTS * sizeof(u32), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuPpuPaletteBlendBuffer[i], &sVulkan.gpuPpuPaletteBlendMemory[i], &sVulkan.gpuPpuPaletteBlendMapping[i])
            || !CreateMappedBuffer(PPU_BG_COUNT * PPU_BG_MAX_DYN_TILES_BYTES, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuPpuBgDynTilesBuffer[i], &sVulkan.gpuPpuBgDynTilesMemory[i], &sVulkan.gpuPpuBgDynTilesMapping[i])
            || !CreateMappedBuffer(PPU_BG_COUNT * PPU_BG_MAX_TILEMAP_ENTRIES * sizeof(u16), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuPpuBgTilemapsBuffer[i], &sVulkan.gpuPpuBgTilemapsMemory[i], &sVulkan.gpuPpuBgTilemapsMapping[i])
            || !CreateMappedBuffer(PPU_BG_COUNT * 16u, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuPpuBgMetaBuffer[i], &sVulkan.gpuPpuBgMetaMemory[i], &sVulkan.gpuPpuBgMetaMapping[i])
            || !CreateMappedBuffer(PPU_OBJ_DYN_TILES_BYTES, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuPpuOamDynTilesBuffer[i], &sVulkan.gpuPpuOamDynTilesMemory[i], &sVulkan.gpuPpuOamDynTilesMapping[i])
            || !CreateMappedBuffer(PPU_OAM_MAX_ENTRIES * sizeof(struct PpuOamExtEntry), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                                   &sVulkan.gpuPpuOamEntriesBuffer[i], &sVulkan.gpuPpuOamEntriesMemory[i], &sVulkan.gpuPpuOamEntriesMapping[i]))
            return false;
    }

    return true;
}

static bool CreateComputePipeline(void)
{
    VkImageViewCreateInfo viewInfo = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image = sVulkan.frameImage,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = VK_FORMAT_R8G8B8A8_UNORM,
        .subresourceRange = {
            .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1,
        },
    };
    if (!VulkanCheck(vkCreateImageView(sVulkan.device, &viewInfo, NULL, &sVulkan.frameStorageView),
                     "vkCreateImageView(storage)"))
        return false;

    VkDescriptorSetLayoutBinding bindings[19] = {
        { .binding = 0, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 2, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 3, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 4, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,  .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 5, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 6, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 7, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 8, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 9, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 10, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 11, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 12, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 13, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 14, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 15, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 16, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 17, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
        { .binding = 18, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT },
    };
    VkDescriptorSetLayoutCreateInfo layoutInfo = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .bindingCount = 19,
        .pBindings = bindings,
    };
    if (!VulkanCheck(vkCreateDescriptorSetLayout(sVulkan.device, &layoutInfo, NULL, &sVulkan.computeDescLayout),
                     "vkCreateDescriptorSetLayout(compute)"))
        return false;

    VkPushConstantRange pushRange = {
        .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT,
        .offset = 0,
        .size = 5 * sizeof(uint32_t),
    };
    VkPipelineLayoutCreateInfo pipeLayoutInfo = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
        .setLayoutCount = 1,
        .pSetLayouts = &sVulkan.computeDescLayout,
        .pushConstantRangeCount = 1,
        .pPushConstantRanges = &pushRange,
    };
    if (!VulkanCheck(vkCreatePipelineLayout(sVulkan.device, &pipeLayoutInfo, NULL, &sVulkan.computePipelineLayout),
                     "vkCreatePipelineLayout(compute)"))
        return false;

    VkShaderModuleCreateInfo shaderInfo = {
        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .codeSize = gba_render_spv_len,
        .pCode = (const uint32_t *)gba_render_spv,
    };
    VkShaderModule shaderModule = VK_NULL_HANDLE;
    if (!VulkanCheck(vkCreateShaderModule(sVulkan.device, &shaderInfo, NULL, &shaderModule),
                     "vkCreateShaderModule(compute)"))
        return false;

    VkComputePipelineCreateInfo pipeInfo = {
        .sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,
        .stage = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
            .stage = VK_SHADER_STAGE_COMPUTE_BIT,
            .module = shaderModule,
            .pName = "main",
        },
        .layout = sVulkan.computePipelineLayout,
    };
    VkResult pipeRes = vkCreateComputePipelines(sVulkan.device, VK_NULL_HANDLE, 1, &pipeInfo, NULL,
                                                &sVulkan.computePipeline);
    vkDestroyShaderModule(sVulkan.device, shaderModule, NULL);
    if (!VulkanCheck(pipeRes, "vkCreateComputePipelines"))
        return false;

    VkDescriptorPoolSize poolSizes[2] = {
        { .type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .descriptorCount = 17 * VULKAN_FRAMES_IN_FLIGHT },
        { .type = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,  .descriptorCount = VULKAN_FRAMES_IN_FLIGHT },
    };
    VkDescriptorPoolCreateInfo poolInfo = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .maxSets = VULKAN_FRAMES_IN_FLIGHT,
        .poolSizeCount = 2,
        .pPoolSizes = poolSizes,
    };
    if (!VulkanCheck(vkCreateDescriptorPool(sVulkan.device, &poolInfo, NULL, &sVulkan.computeDescPool),
                     "vkCreateDescriptorPool(compute)"))
        return false;

    VkDescriptorSetLayout layouts[VULKAN_FRAMES_IN_FLIGHT];
    for (uint32_t i = 0; i < VULKAN_FRAMES_IN_FLIGHT; i++)
        layouts[i] = sVulkan.computeDescLayout;

    VkDescriptorSetAllocateInfo allocInfo = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .descriptorPool = sVulkan.computeDescPool,
        .descriptorSetCount = VULKAN_FRAMES_IN_FLIGHT,
        .pSetLayouts = layouts,
    };
    if (!VulkanCheck(vkAllocateDescriptorSets(sVulkan.device, &allocInfo, sVulkan.computeDescSets),
                     "vkAllocateDescriptorSets(compute)"))
        return false;

    for (uint32_t i = 0; i < VULKAN_FRAMES_IN_FLIGHT; i++)
    {
        VkDescriptorBufferInfo bufInfos[18] = {
            { .buffer = sVulkan.gpuVramBuffer[i],      .offset = 0, .range = VRAM_SIZE },
            { .buffer = sVulkan.gpuPlttBuffer[i],      .offset = 0, .range = PLTT_SIZE },
            { .buffer = sVulkan.gpuOamBuffer[i],       .offset = 0, .range = OAM_SIZE },
            { .buffer = sVulkan.gpuScanlineBuffer[i],  .offset = 0, .range = sizeof(gGpuScanlineStates) },
            { .buffer = sVulkan.gpuBankBuffer[i],      .offset = 0, .range = 4096 },
            { .buffer = sVulkan.gpuFieldUiBuffer[i],   .offset = 0, .range = 0x4000 },
            { .buffer = sVulkan.gpuFieldSecBuffer[i],  .offset = 0, .range = 0x11000 },
            { .buffer = sVulkan.gpuOamHandleBuffer[i], .offset = 0, .range = 1024 },
            { .buffer = sVulkan.gpuOamMatrixBuffer[i], .offset = 0, .range = 512 },
            { .buffer = sVulkan.gpuGlowBuffer[i],      .offset = 0, .range = 1040 },
            { .buffer = sVulkan.gpuPpuStaticBuffer[i], .offset = 0, .range = PPU_STATIC_POOL_BYTES },
            { .buffer = sVulkan.gpuPpuPaletteBuffer[i],.offset = 0, .range = PPU_PALETTE_MAX_SLOTS * PPU_PALETTE_COLORS_PER_SLOT * sizeof(u16) },
            { .buffer = sVulkan.gpuPpuBgDynTilesBuffer[i], .offset = 0, .range = PPU_BG_COUNT * PPU_BG_MAX_DYN_TILES_BYTES },
            { .buffer = sVulkan.gpuPpuBgTilemapsBuffer[i], .offset = 0, .range = PPU_BG_COUNT * PPU_BG_MAX_TILEMAP_ENTRIES * sizeof(u16) },
            { .buffer = sVulkan.gpuPpuBgMetaBuffer[i],     .offset = 0, .range = PPU_BG_COUNT * 16u },
            { .buffer = sVulkan.gpuPpuOamDynTilesBuffer[i],.offset = 0, .range = PPU_OBJ_DYN_TILES_BYTES },
            { .buffer = sVulkan.gpuPpuOamEntriesBuffer[i], .offset = 0, .range = PPU_OAM_MAX_ENTRIES * sizeof(struct PpuOamExtEntry) },
            { .buffer = sVulkan.gpuPpuPaletteBlendBuffer[i], .offset = 0, .range = PPU_PALETTE_MAX_SLOTS * sizeof(u32) },
        };
        VkDescriptorImageInfo imgInfo = {
            .imageView = sVulkan.frameStorageView,
            .imageLayout = VK_IMAGE_LAYOUT_GENERAL,
        };
        VkWriteDescriptorSet writes[19] = {
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 0, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[0] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 1, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[1] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 2, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[2] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 3, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[3] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 4, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,  .pImageInfo  = &imgInfo },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 5, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[4] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 6, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[5] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 7, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[6] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 8, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[7] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 9, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[8] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 10, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[9] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 11, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[10] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 12, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[11] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 13, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[12] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 14, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[13] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 15, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[14] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 16, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[15] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 17, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[16] },
            { .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = sVulkan.computeDescSets[i], .dstBinding = 18, .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, .pBufferInfo = &bufInfos[17] },
        };
        vkUpdateDescriptorSets(sVulkan.device, 19, writes, 0, NULL);
    }

    return true;
}

static void DestroyLcdSwapchainResources(void)
{
    if (sVulkan.swapchainFramebuffers != NULL)
    {
        for (uint32_t i = 0; i < sVulkan.swapchainImageCount; i++)
        {
            if (sVulkan.swapchainFramebuffers[i] != VK_NULL_HANDLE)
                vkDestroyFramebuffer(sVulkan.device, sVulkan.swapchainFramebuffers[i], NULL);
        }
        free(sVulkan.swapchainFramebuffers);
        sVulkan.swapchainFramebuffers = NULL;
    }
    if (sVulkan.swapchainImageViews != NULL)
    {
        for (uint32_t i = 0; i < sVulkan.swapchainImageCount; i++)
        {
            if (sVulkan.swapchainImageViews[i] != VK_NULL_HANDLE)
                vkDestroyImageView(sVulkan.device, sVulkan.swapchainImageViews[i], NULL);
        }
        free(sVulkan.swapchainImageViews);
        sVulkan.swapchainImageViews = NULL;
    }
}

static bool CreateLcdSwapchainResources(void)
{
    if (sVulkan.lcdRenderPass == VK_NULL_HANDLE || sVulkan.swapchainImageCount == 0)
        return true;

    sVulkan.swapchainImageViews = calloc(sVulkan.swapchainImageCount, sizeof(VkImageView));
    sVulkan.swapchainFramebuffers = calloc(sVulkan.swapchainImageCount, sizeof(VkFramebuffer));
    if (sVulkan.swapchainImageViews == NULL || sVulkan.swapchainFramebuffers == NULL)
    {
        DestroyLcdSwapchainResources();
        return false;
    }

    for (uint32_t i = 0; i < sVulkan.swapchainImageCount; i++)
    {
        VkImageViewCreateInfo viewInfo = {
            .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
            .image = sVulkan.swapchainImages[i],
            .viewType = VK_IMAGE_VIEW_TYPE_2D,
            .format = sVulkan.swapchainFormat,
            .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
        };
        if (vkCreateImageView(sVulkan.device, &viewInfo, NULL, &sVulkan.swapchainImageViews[i]) != VK_SUCCESS)
        {
            DestroyLcdSwapchainResources();
            return false;
        }
        VkFramebufferCreateInfo fbInfo = {
            .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
            .renderPass = sVulkan.lcdRenderPass,
            .attachmentCount = 1,
            .pAttachments = &sVulkan.swapchainImageViews[i],
            .width = sVulkan.swapchainExtent.width,
            .height = sVulkan.swapchainExtent.height,
            .layers = 1,
        };
        if (vkCreateFramebuffer(sVulkan.device, &fbInfo, NULL, &sVulkan.swapchainFramebuffers[i]) != VK_SUCCESS)
        {
            DestroyLcdSwapchainResources();
            return false;
        }
    }
    return true;
}

static void DestroyLcdTileResources(void)
{
    if (sVulkan.device == VK_NULL_HANDLE)
        return;
    if (sVulkan.lcdTileView != VK_NULL_HANDLE)
        vkDestroyImageView(sVulkan.device, sVulkan.lcdTileView, NULL);
    if (sVulkan.lcdTileImage != VK_NULL_HANDLE)
        vkDestroyImage(sVulkan.device, sVulkan.lcdTileImage, NULL);
    if (sVulkan.lcdTileMemory != VK_NULL_HANDLE)
        vkFreeMemory(sVulkan.device, sVulkan.lcdTileMemory, NULL);
    sVulkan.lcdTileView = VK_NULL_HANDLE;
    sVulkan.lcdTileImage = VK_NULL_HANDLE;
    sVulkan.lcdTileMemory = VK_NULL_HANDLE;
    sVulkan.lcdTileScale = 0;
}

static void DestroyLcdPerfectPipeline(void)
{
    DestroyLcdSwapchainResources();
    DestroyLcdTileResources();
    if (sVulkan.device == VK_NULL_HANDLE)
        return;
    if (sVulkan.lcdPipeline != VK_NULL_HANDLE)
        vkDestroyPipeline(sVulkan.device, sVulkan.lcdPipeline, NULL);
    if (sVulkan.lcdPipelineLayout != VK_NULL_HANDLE)
        vkDestroyPipelineLayout(sVulkan.device, sVulkan.lcdPipelineLayout, NULL);
    if (sVulkan.lcdDescPool != VK_NULL_HANDLE)
        vkDestroyDescriptorPool(sVulkan.device, sVulkan.lcdDescPool, NULL);
    if (sVulkan.lcdDescLayout != VK_NULL_HANDLE)
        vkDestroyDescriptorSetLayout(sVulkan.device, sVulkan.lcdDescLayout, NULL);
    if (sVulkan.lcdTileSampler != VK_NULL_HANDLE)
        vkDestroySampler(sVulkan.device, sVulkan.lcdTileSampler, NULL);
    if (sVulkan.lcdSampler != VK_NULL_HANDLE)
        vkDestroySampler(sVulkan.device, sVulkan.lcdSampler, NULL);
    if (sVulkan.lcdRenderPass != VK_NULL_HANDLE)
        vkDestroyRenderPass(sVulkan.device, sVulkan.lcdRenderPass, NULL);
    sVulkan.lcdPipeline = VK_NULL_HANDLE;
    sVulkan.lcdPipelineLayout = VK_NULL_HANDLE;
    sVulkan.lcdDescPool = VK_NULL_HANDLE;
    sVulkan.lcdDescLayout = VK_NULL_HANDLE;
    sVulkan.lcdTileSampler = VK_NULL_HANDLE;
    sVulkan.lcdSampler = VK_NULL_HANDLE;
    sVulkan.lcdRenderPass = VK_NULL_HANDLE;
}

static double ClampD(double v, double lo, double hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static double SmoothstepD(double e0, double e1, double x)
{
    double t = ClampD((x - e0) / (e1 - e0), 0.0, 1.0);
    return t * t * (3.0 - 2.0 * t);
}

static void BuildLcdTile2D(int scale, float *tile)
{
    const double TAU       = 6.283185307179586;
    const double PI        = 3.141592653589793;
    const double COS_TAU_6 = 0.5;
    const double SIN_TAU_6 = 0.866025403784439;

    const float cfg_grid       = 0.30f;
    const float cfg_balance    = 0.60f;
    const float cfg_subpixels  = 0.20f;
    const float cfg_layout     = 0.0f;
    const float cfg_brightness = 1.25f;

    if (scale != 4 && scale != 6)
        scale = 4;

    double f    = 1.0 / (double)scale;
    double fade = 1.0 - SmoothstepD(0.34, 0.5, f);
    double hh   = 0.4995 * f;
    double sinY = sin(TAU * hh);

    double amp_x     = ClampD(cfg_grid * 2.0 * cfg_balance, 0.0, 1.0) * fade;
    double amp_y     = ClampD(cfg_grid * 2.0 * (1.0 - cfg_balance), 0.0, 1.0) * fade;
    double k_x       = amp_x / TAU;
    double k_y       = amp_y / TAU;
    double invNorm_x = 1.0 / (2.0 * hh * (1.0 + amp_x));
    double invNorm_y = 1.0 / (2.0 * hh * (1.0 + amp_y));

    double ac = 0.0;
    double invSqrtCorr[3] = { 1.0, 1.0, 1.0 };
    if (cfg_subpixels > 0.0f) {
        double sx   = PI * f;
        double sinc = sin(sx) / sx;
        ac          = cfg_subpixels * sinc * fade;
        double M    = amp_x * sinc;
        double c_rb = 1.0 - 0.5 * M * ac * COS_TAU_6;
        double c_g  = 1.0 - 0.5 * M * ac * (-1.0);
        invSqrtCorr[0] = 1.0 / sqrt(fmax(c_rb, 1e-3));
        invSqrtCorr[1] = 1.0 / sqrt(fmax(c_g,  1e-3));
        invSqrtCorr[2] = invSqrtCorr[0];
    }

    double mx[6][3];
    double my[6];
    for (int r = 0; r < scale; r++) {
        double X    = TAU * ((double)r / (double)scale);
        double sinX = sin(X);
        double cosX = cos(X);

        double gx = fmax(2.0 * hh - k_x * (2.0 * cosX * sinY), 1e-6) * invNorm_x;
        double gy = fmax(2.0 * hh - k_y * (2.0 * cosX * sinY), 1e-6) * invNorm_y;

        double st[3] = { 1.0, 1.0, 1.0 };
        if (cfg_subpixels > 0.0f) {
            double cr = 1.0 + ac * (COS_TAU_6 * cosX + SIN_TAU_6 * sinX);
            double cg = 1.0 + ac * (-cosX);
            double cb = 3.0 - cr - cg;
            st[0] = cr * invSqrtCorr[0];
            st[1] = cg * invSqrtCorr[1];
            st[2] = cb * invSqrtCorr[2];
            if (cfg_layout >= 0.5f) {
                double tmp = st[0]; st[0] = st[2]; st[2] = tmp;
            }
        }

        double base = gx * cfg_brightness;
        mx[r][0] = sqrt(fmax(st[0] * base, 0.0));
        mx[r][1] = sqrt(fmax(st[1] * base, 0.0));
        mx[r][2] = sqrt(fmax(st[2] * base, 0.0));
        my[r]    = sqrt(fmax(gy, 0.0));
    }

    for (int y = 0; y < scale; y++) {
        for (int x = 0; x < scale; x++) {
            int i = (y * scale + x) * 4;
            tile[i + 0] = (float)(mx[x][0] * my[y]);
            tile[i + 1] = (float)(mx[x][1] * my[y]);
            tile[i + 2] = (float)(mx[x][2] * my[y]);
            tile[i + 3] = 1.0f;
        }
    }
}

static bool UpdateLcdTile2D(int scale)
{
    if (scale != 4 && scale != 6)
        scale = 4;
    if (sVulkan.lcdTileScale == scale && sVulkan.lcdTileView != VK_NULL_HANDLE)
        return true;

    DestroyLcdTileResources();
    float tile[6 * 6 * 4];
    BuildLcdTile2D(scale, tile);
    size_t byteSize = (size_t)scale * (size_t)scale * 4 * sizeof(float);

    VkImageCreateInfo imgInfo = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .imageType = VK_IMAGE_TYPE_2D,
        .format = VK_FORMAT_R32G32B32A32_SFLOAT,
        .extent = { (uint32_t)scale, (uint32_t)scale, 1 },
        .mipLevels = 1,
        .arrayLayers = 1,
        .samples = VK_SAMPLE_COUNT_1_BIT,
        .tiling = VK_IMAGE_TILING_OPTIMAL,
        .usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
    };
    if (vkCreateImage(sVulkan.device, &imgInfo, NULL, &sVulkan.lcdTileImage) != VK_SUCCESS)
        return false;

    VkMemoryRequirements memReq;
    vkGetImageMemoryRequirements(sVulkan.device, sVulkan.lcdTileImage, &memReq);
    uint32_t memIdx = 0;
    if (!FindMemoryType(memReq.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, &memIdx))
        return false;
    VkMemoryAllocateInfo allocInfo = {
        .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
        .allocationSize = memReq.size,
        .memoryTypeIndex = memIdx,
    };
    if (vkAllocateMemory(sVulkan.device, &allocInfo, NULL, &sVulkan.lcdTileMemory) != VK_SUCCESS)
        return false;
    if (vkBindImageMemory(sVulkan.device, sVulkan.lcdTileImage, sVulkan.lcdTileMemory, 0) != VK_SUCCESS)
        return false;

    VkImageViewCreateInfo viewInfo = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image = sVulkan.lcdTileImage,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = VK_FORMAT_R32G32B32A32_SFLOAT,
        .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
    };
    if (vkCreateImageView(sVulkan.device, &viewInfo, NULL, &sVulkan.lcdTileView) != VK_SUCCESS)
        return false;

    VkBuffer stagingBuf = VK_NULL_HANDLE;
    VkDeviceMemory stagingMem = VK_NULL_HANDLE;
    VkBufferCreateInfo bufInfo = {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = byteSize,
        .usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
    };
    if (vkCreateBuffer(sVulkan.device, &bufInfo, NULL, &stagingBuf) != VK_SUCCESS)
        return false;
    VkMemoryRequirements bufReq;
    vkGetBufferMemoryRequirements(sVulkan.device, stagingBuf, &bufReq);
    uint32_t stgIdx = 0;
    if (!FindMemoryType(bufReq.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, &stgIdx))
        return false;
    VkMemoryAllocateInfo stgAlloc = {
        .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
        .allocationSize = bufReq.size,
        .memoryTypeIndex = stgIdx,
    };
    if (vkAllocateMemory(sVulkan.device, &stgAlloc, NULL, &stagingMem) != VK_SUCCESS)
        return false;
    vkBindBufferMemory(sVulkan.device, stagingBuf, stagingMem, 0);
    void *mapped = NULL;
    vkMapMemory(sVulkan.device, stagingMem, 0, byteSize, 0, &mapped);
    memcpy(mapped, tile, byteSize);
    vkUnmapMemory(sVulkan.device, stagingMem);

    VkCommandBufferAllocateInfo cmdAlloc = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = sVulkan.commandPool,
        .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = 1,
    };
    VkCommandBuffer cmd = VK_NULL_HANDLE;
    vkAllocateCommandBuffers(sVulkan.device, &cmdAlloc, &cmd);
    VkCommandBufferBeginInfo beginInfo = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
    };
    vkBeginCommandBuffer(cmd, &beginInfo);

    VkImageMemoryBarrier toTransfer = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
        .srcAccessMask = 0,
        .dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
        .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
        .newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image = sVulkan.lcdTileImage,
        .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
    };
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                         0, 0, NULL, 0, NULL, 1, &toTransfer);

    VkBufferImageCopy region = {
        .bufferOffset = 0,
        .bufferRowLength = 0,
        .bufferImageHeight = 0,
        .imageSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 },
        .imageOffset = { 0, 0, 0 },
        .imageExtent = { (uint32_t)scale, (uint32_t)scale, 1 },
    };
    vkCmdCopyBufferToImage(cmd, stagingBuf, sVulkan.lcdTileImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);

    VkImageMemoryBarrier toShader = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
        .srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
        .dstAccessMask = VK_ACCESS_SHADER_READ_BIT,
        .oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
        .newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image = sVulkan.lcdTileImage,
        .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
    };
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                         0, 0, NULL, 0, NULL, 1, &toShader);

    vkEndCommandBuffer(cmd);
    VkSubmitInfo submitInfo = {
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .commandBufferCount = 1,
        .pCommandBuffers = &cmd,
    };
    vkQueueSubmit(sVulkan.queue, 1, &submitInfo, VK_NULL_HANDLE);
    vkQueueWaitIdle(sVulkan.queue);
    vkFreeCommandBuffers(sVulkan.device, sVulkan.commandPool, 1, &cmd);
    vkDestroyBuffer(sVulkan.device, stagingBuf, NULL);
    vkFreeMemory(sVulkan.device, stagingMem, NULL);

    VkDescriptorImageInfo tileInfo = {
        .sampler = sVulkan.lcdTileSampler,
        .imageView = sVulkan.lcdTileView,
        .imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
    };
    VkWriteDescriptorSet write = {
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = sVulkan.lcdDescSet,
        .dstBinding = 1,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .pImageInfo = &tileInfo,
    };
    vkUpdateDescriptorSets(sVulkan.device, 1, &write, 0, NULL);
    sVulkan.lcdTileScale = scale;
    return true;
}

static bool CreateLcdPerfectPipeline(void)
{
    VkSamplerCreateInfo samplerInfo = {
        .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
        .magFilter = VK_FILTER_LINEAR,
        .minFilter = VK_FILTER_LINEAR,
        .mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST,
        .addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
        .addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
        .addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
        .maxLod = 1.0f,
    };
    if (vkCreateSampler(sVulkan.device, &samplerInfo, NULL, &sVulkan.lcdSampler) != VK_SUCCESS)
        return false;

    VkSamplerCreateInfo tileSamplerInfo = {
        .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
        .magFilter = VK_FILTER_NEAREST,
        .minFilter = VK_FILTER_NEAREST,
        .mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST,
        .addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT,
        .addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT,
        .addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT,
        .maxLod = 1.0f,
    };
    if (vkCreateSampler(sVulkan.device, &tileSamplerInfo, NULL, &sVulkan.lcdTileSampler) != VK_SUCCESS)
        return false;

    VkAttachmentDescription colorAttachment = {
        .format = sVulkan.swapchainFormat,
        .samples = VK_SAMPLE_COUNT_1_BIT,
        .loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
        .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
        .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
        .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
        .finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
    };
    VkAttachmentReference colorRef = {
        .attachment = 0,
        .layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
    };
    VkSubpassDescription subpass = {
        .pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
        .colorAttachmentCount = 1,
        .pColorAttachments = &colorRef,
    };
    VkSubpassDependency dependencies[2] = {
        {
            .srcSubpass = VK_SUBPASS_EXTERNAL,
            .dstSubpass = 0,
            .srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
            .dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
            .srcAccessMask = 0,
            .dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
        },
        {
            .srcSubpass = 0,
            .dstSubpass = VK_SUBPASS_EXTERNAL,
            .srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
            .dstStageMask = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
            .srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
            .dstAccessMask = 0,
        },
    };
    VkRenderPassCreateInfo rpInfo = {
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
        .attachmentCount = 1,
        .pAttachments = &colorAttachment,
        .subpassCount = 1,
        .pSubpasses = &subpass,
        .dependencyCount = 2,
        .pDependencies = dependencies,
    };
    if (vkCreateRenderPass(sVulkan.device, &rpInfo, NULL, &sVulkan.lcdRenderPass) != VK_SUCCESS)
        return false;
    sVulkan.lcdRenderPassFormat = sVulkan.swapchainFormat;

    VkDescriptorSetLayoutBinding bindings[2] = {
        {
            .binding = 0,
            .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
            .descriptorCount = 1,
            .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
        },
        {
            .binding = 1,
            .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
            .descriptorCount = 1,
            .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
        },
    };
    VkDescriptorSetLayoutCreateInfo dslInfo = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .bindingCount = 2,
        .pBindings = bindings,
    };
    if (vkCreateDescriptorSetLayout(sVulkan.device, &dslInfo, NULL, &sVulkan.lcdDescLayout) != VK_SUCCESS)
        return false;

    VkDescriptorPoolSize poolSize = {
        .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .descriptorCount = 2,
    };
    VkDescriptorPoolCreateInfo poolInfo = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .maxSets = 1,
        .poolSizeCount = 1,
        .pPoolSizes = &poolSize,
    };
    if (vkCreateDescriptorPool(sVulkan.device, &poolInfo, NULL, &sVulkan.lcdDescPool) != VK_SUCCESS)
        return false;

    VkDescriptorSetAllocateInfo allocInfo = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .descriptorPool = sVulkan.lcdDescPool,
        .descriptorSetCount = 1,
        .pSetLayouts = &sVulkan.lcdDescLayout,
    };
    if (vkAllocateDescriptorSets(sVulkan.device, &allocInfo, &sVulkan.lcdDescSet) != VK_SUCCESS)
        return false;

    VkDescriptorImageInfo imgInfo = {
        .sampler = sVulkan.lcdSampler,
        .imageView = sVulkan.frameStorageView,
        .imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
    };
    VkWriteDescriptorSet write = {
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = sVulkan.lcdDescSet,
        .dstBinding = 0,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .pImageInfo = &imgInfo,
    };
    vkUpdateDescriptorSets(sVulkan.device, 1, &write, 0, NULL);

    VkPipelineLayoutCreateInfo plInfo = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
        .setLayoutCount = 1,
        .pSetLayouts = &sVulkan.lcdDescLayout,
        .pushConstantRangeCount = 0,
        .pPushConstantRanges = NULL,
    };
    if (vkCreatePipelineLayout(sVulkan.device, &plInfo, NULL, &sVulkan.lcdPipelineLayout) != VK_SUCCESS)
        return false;

    VkShaderModule vertMod = VK_NULL_HANDLE;
    VkShaderModule fragMod = VK_NULL_HANDLE;
    VkShaderModuleCreateInfo vertInfo = {
        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .codeSize = lcd_perfect_vert_spv_len,
        .pCode = (const uint32_t *)lcd_perfect_vert_spv,
    };
    VkShaderModuleCreateInfo fragInfo = {
        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .codeSize = lcd_perfect_frag_spv_len,
        .pCode = (const uint32_t *)lcd_perfect_frag_spv,
    };
    if (vkCreateShaderModule(sVulkan.device, &vertInfo, NULL, &vertMod) != VK_SUCCESS
     || vkCreateShaderModule(sVulkan.device, &fragInfo, NULL, &fragMod) != VK_SUCCESS)
    {
        if (vertMod != VK_NULL_HANDLE) vkDestroyShaderModule(sVulkan.device, vertMod, NULL);
        if (fragMod != VK_NULL_HANDLE) vkDestroyShaderModule(sVulkan.device, fragMod, NULL);
        return false;
    }

    VkPipelineShaderStageCreateInfo stages[2] = {
        {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
            .stage = VK_SHADER_STAGE_VERTEX_BIT,
            .module = vertMod,
            .pName = "main",
        },
        {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
            .stage = VK_SHADER_STAGE_FRAGMENT_BIT,
            .module = fragMod,
            .pName = "main",
        },
    };
    VkPipelineVertexInputStateCreateInfo vertexInput = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
    };
    VkPipelineInputAssemblyStateCreateInfo inputAssembly = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
        .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
    };
    VkPipelineViewportStateCreateInfo viewportState = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
        .viewportCount = 1,
        .scissorCount = 1,
    };
    VkPipelineRasterizationStateCreateInfo rasterizer = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
        .polygonMode = VK_POLYGON_MODE_FILL,
        .cullMode = VK_CULL_MODE_NONE,
        .frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE,
        .lineWidth = 1.0f,
    };
    VkPipelineMultisampleStateCreateInfo multisample = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
        .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT,
    };
    VkPipelineColorBlendAttachmentState blendAttachment = {
        .colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT
                        | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT,
    };
    VkPipelineColorBlendStateCreateInfo colorBlend = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
        .attachmentCount = 1,
        .pAttachments = &blendAttachment,
    };
    VkDynamicState dynStates[2] = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR };
    VkPipelineDynamicStateCreateInfo dynamicState = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
        .dynamicStateCount = 2,
        .pDynamicStates = dynStates,
    };
    VkGraphicsPipelineCreateInfo pipeInfo = {
        .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
        .stageCount = 2,
        .pStages = stages,
        .pVertexInputState = &vertexInput,
        .pInputAssemblyState = &inputAssembly,
        .pViewportState = &viewportState,
        .pRasterizationState = &rasterizer,
        .pMultisampleState = &multisample,
        .pColorBlendState = &colorBlend,
        .pDynamicState = &dynamicState,
        .layout = sVulkan.lcdPipelineLayout,
        .renderPass = sVulkan.lcdRenderPass,
        .subpass = 0,
    };
    VkResult res = vkCreateGraphicsPipelines(sVulkan.device, VK_NULL_HANDLE, 1, &pipeInfo, NULL, &sVulkan.lcdPipeline);
    vkDestroyShaderModule(sVulkan.device, vertMod, NULL);
    vkDestroyShaderModule(sVulkan.device, fragMod, NULL);
    if (res != VK_SUCCESS)
        return false;

    return CreateLcdSwapchainResources();
}

static void DestroySwapchain(void)
{
    DestroyLcdSwapchainResources();
    if (sVulkan.renderFinishedSemaphores != NULL)
    {
        for (uint32_t i = 0; i < sVulkan.swapchainImageCount; i++)
        {
            if (sVulkan.renderFinishedSemaphores[i] != VK_NULL_HANDLE)
                vkDestroySemaphore(sVulkan.device, sVulkan.renderFinishedSemaphores[i], NULL);
        }
    }
    free(sVulkan.renderFinishedSemaphores);
    sVulkan.renderFinishedSemaphores = NULL;
    if (sVulkan.swapchain != VK_NULL_HANDLE)
        vkDestroySwapchainKHR(sVulkan.device, sVulkan.swapchain, NULL);
    sVulkan.swapchain = VK_NULL_HANDLE;
    free(sVulkan.swapchainImages);
    sVulkan.swapchainImages = NULL;
    sVulkan.swapchainImageCount = 0;
}

#ifdef PERF_PROFILE_LOG
static char sPresentModeLog[128] = "";
#endif

static bool RecreateSwapchain(void)
{
    int drawableWidth, drawableHeight;
#ifdef __SWITCH__
    SDL_GetWindowSize(sVulkan.window, &drawableWidth, &drawableHeight);
#else
    SDL_Vulkan_GetDrawableSize(sVulkan.window, &drawableWidth, &drawableHeight);
#endif
    if (drawableWidth <= 0 || drawableHeight <= 0)
        return false;

    if (!VulkanCheck(vkDeviceWaitIdle(sVulkan.device), "vkDeviceWaitIdle"))
        return false;

    VkSurfaceCapabilitiesKHR capabilities;
    if (!VulkanCheck(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(sVulkan.physicalDevice,
                                                               sVulkan.surface, &capabilities),
                     "vkGetPhysicalDeviceSurfaceCapabilitiesKHR"))
        return false;

    uint32_t formatCount = 0;
    if (!VulkanCheck(vkGetPhysicalDeviceSurfaceFormatsKHR(sVulkan.physicalDevice, sVulkan.surface,
                                                          &formatCount, NULL),
                     "vkGetPhysicalDeviceSurfaceFormatsKHR") || formatCount == 0)
        return false;
    VkSurfaceFormatKHR *formats = malloc(sizeof(*formats) * formatCount);
    if (formats == NULL)
        return false;
    if (!VulkanCheck(vkGetPhysicalDeviceSurfaceFormatsKHR(sVulkan.physicalDevice, sVulkan.surface,
                                                          &formatCount, formats),
                     "vkGetPhysicalDeviceSurfaceFormatsKHR"))
    {
        free(formats);
        return false;
    }

    VkSurfaceFormatKHR selected = formats[0];
    bool selectedSupportsBlit = false;
    const VkFormat preferred[] = {
        VK_FORMAT_B8G8R8A8_UNORM,
        VK_FORMAT_R8G8B8A8_UNORM,
        VK_FORMAT_B8G8R8A8_SRGB,
        VK_FORMAT_R8G8B8A8_SRGB,
    };
    for (uint32_t p = 0; p < sizeof(preferred) / sizeof(preferred[0]); p++)
    {
        for (uint32_t f = 0; f < formatCount; f++)
        {
            if (formats[f].format == preferred[p]
                && SupportsBlitFormat(sVulkan.physicalDevice, formats[f].format,
                                      VK_FORMAT_FEATURE_BLIT_DST_BIT))
            {
                selected = formats[f];
                selectedSupportsBlit = true;
                p = sizeof(preferred) / sizeof(preferred[0]);
                break;
            }
        }
    }
    if (!selectedSupportsBlit)
    {
        for (uint32_t f = 0; f < formatCount; f++)
        {
            if (formats[f].format != VK_FORMAT_UNDEFINED
                && SupportsBlitFormat(sVulkan.physicalDevice, formats[f].format,
                                      VK_FORMAT_FEATURE_BLIT_DST_BIT))
            {
                selected = formats[f];
                selectedSupportsBlit = true;
                break;
            }
        }
    }
    free(formats);
    if (selected.format == VK_FORMAT_UNDEFINED)
        selected.format = VK_FORMAT_B8G8R8A8_UNORM;
    if ((!selectedSupportsBlit
         && !SupportsBlitFormat(sVulkan.physicalDevice, selected.format,
                                VK_FORMAT_FEATURE_BLIT_DST_BIT))
        || (capabilities.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_DST_BIT) == 0)
    {
        fprintf(stderr, "Vulkan: swapchain images cannot be used as blit destinations\n");
        return false;
    }

    VkExtent2D extent;
    if (capabilities.currentExtent.width != UINT32_MAX)
        extent = capabilities.currentExtent;
    else
    {
        extent.width = (uint32_t)drawableWidth;
        extent.height = (uint32_t)drawableHeight;
        if (extent.width < capabilities.minImageExtent.width)
            extent.width = capabilities.minImageExtent.width;
        if (extent.width > capabilities.maxImageExtent.width)
            extent.width = capabilities.maxImageExtent.width;
        if (extent.height < capabilities.minImageExtent.height)
            extent.height = capabilities.minImageExtent.height;
        if (extent.height > capabilities.maxImageExtent.height)
            extent.height = capabilities.maxImageExtent.height;
    }

    uint32_t imageCount = capabilities.minImageCount + 1;
    if (capabilities.maxImageCount != 0 && imageCount > capabilities.maxImageCount)
        imageCount = capabilities.maxImageCount;
    VkCompositeAlphaFlagBitsKHR compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    if ((capabilities.supportedCompositeAlpha & compositeAlpha) == 0)
    {
        const VkCompositeAlphaFlagBitsKHR choices[] = {
            VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR,
            VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR,
            VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR,
        };
        for (uint32_t i = 0; i < sizeof(choices) / sizeof(choices[0]); i++)
        {
            if ((capabilities.supportedCompositeAlpha & choices[i]) != 0)
            {
                compositeAlpha = choices[i];
                break;
            }
        }
    }

    VkImageUsageFlags imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    if ((capabilities.supportedUsageFlags & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT) != 0)
        imageUsage |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    else if (sVulkan.lcdPipeline != VK_NULL_HANDLE)
        DestroyLcdPerfectPipeline();

    VkPresentModeKHR presentMode = VK_PRESENT_MODE_FIFO_KHR;
    {
        uint32_t pmCount = 0;
        if (vkGetPhysicalDeviceSurfacePresentModesKHR(sVulkan.physicalDevice, sVulkan.surface, &pmCount, NULL) == VK_SUCCESS && pmCount > 0)
        {
            VkPresentModeKHR modes[16];
            uint32_t cap = pmCount > 16 ? 16 : pmCount;
            if (vkGetPhysicalDeviceSurfacePresentModesKHR(sVulkan.physicalDevice, sVulkan.surface, &cap, modes) == VK_SUCCESS)
            {
                bool hasMailbox = false;
                bool hasFifoRelaxed = false;
                for (uint32_t i = 0; i < cap; i++)
                {
                    if (modes[i] == VK_PRESENT_MODE_MAILBOX_KHR)
                        hasMailbox = true;
                    else if (modes[i] == VK_PRESENT_MODE_FIFO_RELAXED_KHR)
                        hasFifoRelaxed = true;
                }
                if (hasMailbox)
                    presentMode = VK_PRESENT_MODE_MAILBOX_KHR;
                else if (hasFifoRelaxed)
                    presentMode = VK_PRESENT_MODE_FIFO_RELAXED_KHR;
            }
        }
    }

    VkSwapchainCreateInfoKHR createInfo = {
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        .surface = sVulkan.surface,
        .minImageCount = imageCount,
        .imageFormat = selected.format,
        .imageColorSpace = selected.colorSpace,
        .imageExtent = extent,
        .imageArrayLayers = 1,
        .imageUsage = imageUsage,
        .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .preTransform = capabilities.currentTransform,
        .compositeAlpha = compositeAlpha,
        .presentMode = presentMode,
        .clipped = VK_TRUE,
        .oldSwapchain = sVulkan.swapchain,
    };
    VkSwapchainKHR newSwapchain = VK_NULL_HANDLE;
    if (!VulkanCheck(vkCreateSwapchainKHR(sVulkan.device, &createInfo, NULL, &newSwapchain),
                     "vkCreateSwapchainKHR"))
        return false;

    uint32_t newCount = 0;
    if (!VulkanCheck(vkGetSwapchainImagesKHR(sVulkan.device, newSwapchain, &newCount, NULL),
                     "vkGetSwapchainImagesKHR"))
    {
        vkDestroySwapchainKHR(sVulkan.device, newSwapchain, NULL);
        return false;
    }
    VkImage *newImages = malloc(sizeof(*newImages) * newCount);
    if (newImages == NULL
        || !VulkanCheck(vkGetSwapchainImagesKHR(sVulkan.device, newSwapchain, &newCount, newImages),
                        "vkGetSwapchainImagesKHR"))
    {
        free(newImages);
        vkDestroySwapchainKHR(sVulkan.device, newSwapchain, NULL);
        return false;
    }

    VkSemaphore *newRenderFinishedSemaphores = calloc(newCount,
                                                       sizeof(*newRenderFinishedSemaphores));
    if (newRenderFinishedSemaphores == NULL)
    {
        free(newImages);
        vkDestroySwapchainKHR(sVulkan.device, newSwapchain, NULL);
        return false;
    }
    VkSemaphoreCreateInfo semaphoreInfo = { .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
    uint32_t createdSemaphoreCount = 0;
    for (; createdSemaphoreCount < newCount; createdSemaphoreCount++)
    {
        if (!VulkanCheck(vkCreateSemaphore(sVulkan.device, &semaphoreInfo, NULL,
                                           &newRenderFinishedSemaphores[createdSemaphoreCount]),
                         "vkCreateSemaphore"))
            break;
    }
    if (createdSemaphoreCount != newCount)
    {
        for (uint32_t i = 0; i < createdSemaphoreCount; i++)
            vkDestroySemaphore(sVulkan.device, newRenderFinishedSemaphores[i], NULL);
        free(newRenderFinishedSemaphores);
        free(newImages);
        vkDestroySwapchainKHR(sVulkan.device, newSwapchain, NULL);
        return false;
    }

    DestroySwapchain();
    sVulkan.swapchain = newSwapchain;
    sVulkan.swapchainImages = newImages;
    sVulkan.renderFinishedSemaphores = newRenderFinishedSemaphores;
    sVulkan.swapchainImageCount = newCount;
    sVulkan.swapchainFormat = selected.format;
    sVulkan.swapchainExtent = extent;
    sVulkan.recreateSwapchain = false;
    return CreateLcdSwapchainResources();
}

static bool CreateInstanceAndSurface(void)
{
#ifdef __SWITCH__
    const char *extensions[] = {
        VK_KHR_SURFACE_EXTENSION_NAME,
        VK_NN_VI_SURFACE_EXTENSION_NAME,
    };
    unsigned int extensionCount = 2;
#else
    unsigned int extensionCount = 0;
    if (!SDL_Vulkan_GetInstanceExtensions(sVulkan.window, &extensionCount, NULL))
    {
        fprintf(stderr, "SDL Vulkan extensions: %s\n", SDL_GetError());
        return false;
    }
    const char **extensions = malloc(sizeof(*extensions) * extensionCount);
    if (extensions == NULL)
        return false;
    if (!SDL_Vulkan_GetInstanceExtensions(sVulkan.window, &extensionCount, extensions))
    {
        fprintf(stderr, "SDL Vulkan extensions: %s\n", SDL_GetError());
        free(extensions);
        return false;
    }
#endif

    VkApplicationInfo applicationInfo = {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pApplicationName = "pokeemerald",
        .applicationVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
        .pEngineName = "pokeemerald",
        .engineVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
        .apiVersion = VK_API_VERSION_1_0,
    };
    VkInstanceCreateInfo instanceInfo = {
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo = &applicationInfo,
        .enabledExtensionCount = extensionCount,
        .ppEnabledExtensionNames = extensions,
    };
    VkResult result = vkCreateInstance(&instanceInfo, NULL, &sVulkan.instance);
#ifndef __SWITCH__
    free(extensions);
#endif
    if (!VulkanCheck(result, "vkCreateInstance"))
        return false;

#ifdef __SWITCH__
    VkViSurfaceCreateInfoNN surfaceInfo = {
        .sType = VK_STRUCTURE_TYPE_VI_SURFACE_CREATE_INFO_NN,
        .window = nwindowGetDefault(),
    };
    if (!VulkanCheck(vkCreateViSurfaceNN(sVulkan.instance, &surfaceInfo, NULL, &sVulkan.surface),
                     "vkCreateViSurfaceNN"))
        return false;
#else
    if (!SDL_Vulkan_CreateSurface(sVulkan.window, sVulkan.instance, &sVulkan.surface))
    {
        fprintf(stderr, "SDL Vulkan surface: %s\n", SDL_GetError());
        return false;
    }
#endif
    return true;
}

static bool CreateDevice(void)
{
    float priority = 1.0f;
    VkDeviceQueueCreateInfo queueInfo = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
        .queueFamilyIndex = sVulkan.queueFamily,
        .queueCount = 1,
        .pQueuePriorities = &priority,
    };
    const char *extensions[] = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };
    VkDeviceCreateInfo deviceInfo = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .queueCreateInfoCount = 1,
        .pQueueCreateInfos = &queueInfo,
        .enabledExtensionCount = 1,
        .ppEnabledExtensionNames = extensions,
    };
    if (!VulkanCheck(vkCreateDevice(sVulkan.physicalDevice, &deviceInfo, NULL, &sVulkan.device),
                     "vkCreateDevice"))
        return false;
    vkGetDeviceQueue(sVulkan.device, sVulkan.queueFamily, 0, &sVulkan.queue);
    return true;
}

static bool CreateCommandResources(void)
{
    VkCommandPoolCreateInfo poolInfo = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
        .queueFamilyIndex = sVulkan.queueFamily,
    };
    if (!VulkanCheck(vkCreateCommandPool(sVulkan.device, &poolInfo, NULL, &sVulkan.commandPool),
                     "vkCreateCommandPool"))
        return false;

    VkCommandBufferAllocateInfo commandInfo = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = sVulkan.commandPool,
        .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = VULKAN_FRAMES_IN_FLIGHT,
    };
    if (!VulkanCheck(vkAllocateCommandBuffers(sVulkan.device, &commandInfo,
                                              sVulkan.commandBuffer), "vkAllocateCommandBuffers"))
        return false;

#ifdef PERF_PROFILE_LOG
    {
        VkPhysicalDeviceProperties props;
        vkGetPhysicalDeviceProperties(sVulkan.physicalDevice, &props);
        if (props.limits.timestampPeriod > 0.0f)
        {
            sVulkan.timestampPeriodMs = (double)props.limits.timestampPeriod * 1e-6;
            VkQueryPoolCreateInfo qpInfo = {
                .sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO,
                .queryType = VK_QUERY_TYPE_TIMESTAMP,
                .queryCount = VULKAN_FRAMES_IN_FLIGHT * 4,
            };
            if (vkCreateQueryPool(sVulkan.device, &qpInfo, NULL, &sVulkan.timestampPool) != VK_SUCCESS)
                sVulkan.timestampPool = VK_NULL_HANDLE;
        }
    }
#endif

    VkSemaphoreCreateInfo semaphoreInfo = { .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
    VkFenceCreateInfo fenceInfo = {
        .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
        .flags = VK_FENCE_CREATE_SIGNALED_BIT,
    };
    for (uint32_t i = 0; i < VULKAN_FRAMES_IN_FLIGHT; i++)
    {
        if (!VulkanCheck(vkCreateSemaphore(sVulkan.device, &semaphoreInfo, NULL,
                                           &sVulkan.imageAvailable[i]), "vkCreateSemaphore")
            || !VulkanCheck(vkCreateFence(sVulkan.device, &fenceInfo, NULL,
                                          &sVulkan.frameFence[i]), "vkCreateFence"))
            return false;
    }
    return true;
}

bool PlatformVulkan_Init(SDL_Window *window)
{
    memset(&sVulkan, 0, sizeof(sVulkan));
    sVulkan.window = window;

    if (!CreateInstanceAndSurface()
        || !FindPhysicalDevice()
        || !CreateDevice()
        || !CreateFrameResources()
        || !CreateComputePipeline()
        || !CreateCommandResources()
        || !RecreateSwapchain())
    {
        PlatformVulkan_Shutdown();
        return false;
    }

    sVulkan.initialized = true;
    CreateLcdPerfectPipeline();
    return true;
}

static void GetAspectFitRect(VkExtent2D extent, VkOffset3D *topLeft, VkOffset3D *bottomRight)
{
    uint32_t width = extent.width;
    uint32_t height = extent.height;
    uint32_t scaleX = width / DISPLAY_WIDTH;
    uint32_t scaleY = height / DISPLAY_HEIGHT;
    uint32_t scale = scaleX < scaleY ? scaleX : scaleY;

    if (scale != 0)
    {
        width = DISPLAY_WIDTH * scale;
        height = DISPLAY_HEIGHT * scale;
    }
    else if ((uint64_t)width * DISPLAY_HEIGHT > (uint64_t)height * DISPLAY_WIDTH)
    {
        width = (uint32_t)((uint64_t)height * DISPLAY_WIDTH / DISPLAY_HEIGHT);
    }
    else
    {
        height = (uint32_t)((uint64_t)width * DISPLAY_HEIGHT / DISPLAY_WIDTH);
    }

    if (width == 0)
        width = 1;
    if (height == 0)
        height = 1;

    uint32_t x = (extent.width - width) / 2;
    uint32_t y = (extent.height - height) / 2;
    *topLeft = (VkOffset3D){ (int32_t)x, (int32_t)y, 0 };
    *bottomRight = (VkOffset3D){ (int32_t)(x + width), (int32_t)(y + height), 1 };
}

static void RecordFrameBlit(VkCommandBuffer cmd, VkImage destination)
{
    VkOffset3D destinationOffsets[2];
    GetAspectFitRect(sVulkan.swapchainExtent, &destinationOffsets[0], &destinationOffsets[1]);
    if (destinationOffsets[0].x != 0 || destinationOffsets[0].y != 0
        || (uint32_t)destinationOffsets[1].x != sVulkan.swapchainExtent.width
        || (uint32_t)destinationOffsets[1].y != sVulkan.swapchainExtent.height)
    {
        VkClearColorValue background = { .float32 = { 0.0f, 0.0f, 0.0f, 1.0f } };
        VkImageSubresourceRange colorRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
        vkCmdClearColorImage(cmd, destination,
                             VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &background, 1, &colorRange);

        VkMemoryBarrier clearToBlit = {
            .sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER,
            .srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
            .dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
        };
        vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT,
                             VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 1, &clearToBlit, 0, NULL, 0, NULL);
    }

    VkOffset3D sourceOffsets[2] = {
        { 0, 0, 0 },
        { DISPLAY_WIDTH, DISPLAY_HEIGHT, 1 },
    };
    VkImageBlit blit = {
        .srcSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 },
        .srcOffsets = { sourceOffsets[0], sourceOffsets[1] },
        .dstSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 },
        .dstOffsets = { destinationOffsets[0], destinationOffsets[1] },
    };
    vkCmdBlitImage(cmd, sVulkan.frameImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                   destination, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                   1, &blit, VK_FILTER_NEAREST);
}

bool PlatformVulkan_RenderFrame(const uint16_t *pixels)
{
    if (!sVulkan.initialized)
        return false;

    int drawableWidth, drawableHeight;
#ifdef __SWITCH__
    SDL_GetWindowSize(sVulkan.window, &drawableWidth, &drawableHeight);
#else
    SDL_Vulkan_GetDrawableSize(sVulkan.window, &drawableWidth, &drawableHeight);
#endif
    if (drawableWidth <= 0 || drawableHeight <= 0)
    {
        SDL_Delay(16);
        return true;
    }

    if (sVulkan.recreateSwapchain
        || sVulkan.swapchainExtent.width != (uint32_t)drawableWidth
        || sVulkan.swapchainExtent.height != (uint32_t)drawableHeight)
    {
        if (!RecreateSwapchain())
            return false;
    }

    uint32_t frameIdx = sVulkan.currentFrame;
    VkCommandBuffer cmd = sVulkan.commandBuffer[frameIdx];

    if (!VulkanCheck(vkWaitForFences(sVulkan.device, 1, &sVulkan.frameFence[frameIdx], VK_TRUE, UINT64_MAX),
                     "vkWaitForFences"))
        return false;

#ifdef PERF_PROFILE_LOG
    if (sVulkan.timestampPool != VK_NULL_HANDLE && sVulkan.timestampValid[frameIdx])
    {
        uint64_t ts[4] = {0};
        if (vkGetQueryPoolResults(sVulkan.device, sVulkan.timestampPool, frameIdx * 4, 4,
                                  sizeof(ts), ts, sizeof(uint64_t), VK_QUERY_RESULT_64_BIT) == VK_SUCCESS)
        {
            sVulkan.lastGpuTotalMs = (ts[3] >= ts[0]) ? (double)(ts[3] - ts[0]) * sVulkan.timestampPeriodMs : 0.0;
            sVulkan.lastGpuDrawMs = (sVulkan.timestampHasDraw[frameIdx] && ts[2] >= ts[1])
                ? (double)(ts[2] - ts[1]) * sVulkan.timestampPeriodMs : 0.0;
        }
        sVulkan.timestampValid[frameIdx] = false;
    }
#endif

    uint32_t imageIndex;
    VkResult acquire = vkAcquireNextImageKHR(sVulkan.device, sVulkan.swapchain, UINT64_MAX,
                                             sVulkan.imageAvailable[frameIdx], VK_NULL_HANDLE, &imageIndex);
    if (acquire == VK_ERROR_OUT_OF_DATE_KHR)
    {
        sVulkan.recreateSwapchain = true;
        return true;
    }
    if (acquire != VK_SUCCESS && acquire != VK_SUBOPTIMAL_KHR)
        return VulkanCheck(acquire, "vkAcquireNextImageKHR");
    bool acquiredSuboptimal = acquire == VK_SUBOPTIMAL_KHR;

    if (!VulkanCheck(vkResetFences(sVulkan.device, 1, &sVulkan.frameFence[frameIdx]), "vkResetFences")
        || !VulkanCheck(vkResetCommandBuffer(cmd, 0), "vkResetCommandBuffer"))
        return false;

    VkCommandBufferBeginInfo beginInfo = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
    };
    if (!VulkanCheck(vkBeginCommandBuffer(cmd, &beginInfo), "vkBeginCommandBuffer"))
        return false;

#ifdef PERF_PROFILE_LOG
    if (sVulkan.timestampPool != VK_NULL_HANDLE)
    {
        vkCmdResetQueryPool(cmd, sVulkan.timestampPool, frameIdx * 4, 4);
        vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, sVulkan.timestampPool, frameIdx * 4 + 0);
        sVulkan.timestampHasDraw[frameIdx] = false;
    }
#endif

    bool useShader = (sVulkan.lcdPipeline != VK_NULL_HANDLE && sVulkan.swapchainFramebuffers != NULL);
    if (pixels != NULL)
    {
        static bool sVramDirty[VULKAN_FRAMES_IN_FLIGHT] = { true, true };
        static bool sPlttDirty[VULKAN_FRAMES_IN_FLIGHT] = { true, true };
        static bool sOamDirty[VULKAN_FRAMES_IN_FLIGHT]  = { true, true };

        // Until all game writes go through explicit dirty setters (TODOMOMORY.md),
        // assume buffers may have changed each frame.
        sVramDirty[frameIdx] = true;
        sPlttDirty[frameIdx] = true;
        sOamDirty[frameIdx]  = true;

        const void *srcVram = gGpuSnapshotValid ? (const void *)gGpuSnapshotVram : (const void *)VRAM_;
        const void *srcPltt = gGpuSnapshotValid ? (const void *)gGpuSnapshotPltt : (const void *)PLTT;
        const void *srcOam  = gGpuSnapshotValid ? (const void *)gGpuSnapshotOam  : (const void *)OAM;
        if (sVramDirty[frameIdx])
        {
            memcpy(sVulkan.gpuVramMapping[frameIdx], srcVram, 0x18000);
            memcpy((uint8_t *)sVulkan.gpuVramMapping[frameIdx] + 0x20000, (const uint8_t *)srcVram + 0x20000, 0x10000);
            sVramDirty[frameIdx] = false;
        }
        if (sPlttDirty[frameIdx])
        {
            memcpy(sVulkan.gpuPlttMapping[frameIdx], srcPltt, PLTT_SIZE);
            sPlttDirty[frameIdx] = false;
        }
        if (sOamDirty[frameIdx])
        {
            memcpy(sVulkan.gpuOamMapping[frameIdx], srcOam, OAM_SIZE);
            sOamDirty[frameIdx] = false;
        }
        memcpy(sVulkan.gpuScanlineMapping[frameIdx], gGpuScanlineStates, sizeof(gGpuScanlineStates));
        if ((gGpuScanlineStates[0].viewFlags & GPU_VIEW_FLAG_WIDE_FIELD_UI) != 0u)
            memcpy(sVulkan.gpuFieldUiMapping[frameIdx], gFieldUiUpperTiles, sizeof(gFieldUiUpperTiles));
        FillGpuFieldSecBuffer(sVulkan.gpuFieldSecMapping[frameIdx], frameIdx);
        {
            static uint32_t sLastBgDynGen[VULKAN_FRAMES_IN_FLIGHT] = { 0, 0 };
            static uint32_t sLastBgMapGen[VULKAN_FRAMES_IN_FLIGHT] = { 0, 0 };
            static uint32_t sLastBgMetaGen[VULKAN_FRAMES_IN_FLIGHT] = { 0, 0 };
            static uint32_t sLastOamDynGen[VULKAN_FRAMES_IN_FLIGHT] = { 0, 0 };
            static uint32_t sLastOamEntGen[VULKAN_FRAMES_IN_FLIGHT] = { 0, 0 };
            static uint32_t sLastPlttGen[VULKAN_FRAMES_IN_FLIGHT] = { 0, 0 };
            static uint32_t sLastPlttBlendGen[VULKAN_FRAMES_IN_FLIGHT] = { 0, 0 };
            static uint32_t sLastStaticGen[VULKAN_FRAMES_IN_FLIGHT] = { 0, 0 };

            uint32_t bgDynGen = PpuBg_GetDynTilesGeneration();
            if (bgDynGen != sLastBgDynGen[frameIdx])
            {
                uint8_t *dst = (uint8_t *)sVulkan.gpuPpuBgDynTilesMapping[frameIdx];
                for (uint32_t bg = 0; bg < PPU_BG_COUNT; bg++)
                {
                    const struct PpuBgLayerMem *layer = PpuBg_GetLayer((u8)bg);
                    if (layer != NULL && layer->dynTilesBytes > 0)
                        memcpy(dst + bg * PPU_BG_MAX_DYN_TILES_BYTES, layer->dynTiles, layer->dynTilesBytes);
                }
                sLastBgDynGen[frameIdx] = bgDynGen;
            }

            uint32_t bgMapGen = PpuBg_GetTilemapGeneration();
            if (bgMapGen != sLastBgMapGen[frameIdx])
            {
                uint8_t *dst = (uint8_t *)sVulkan.gpuPpuBgTilemapsMapping[frameIdx];
                uint32_t stride = PPU_BG_MAX_TILEMAP_ENTRIES * sizeof(u16);
                for (uint32_t bg = 0; bg < PPU_BG_COUNT; bg++)
                {
                    const struct PpuBgLayerMem *layer = PpuBg_GetLayer((u8)bg);
                    if (layer != NULL && layer->tilemapEntries > 0)
                        memcpy(dst + bg * stride, layer->tilemap, layer->tilemapEntries * sizeof(u16));
                }
                sLastBgMapGen[frameIdx] = bgMapGen;
            }

            uint32_t bgMetaGen = PpuBg_GetMetaGeneration();
            if (bgMetaGen != sLastBgMetaGen[frameIdx])
            {
                uint32_t *dst = (uint32_t *)sVulkan.gpuPpuBgMetaMapping[frameIdx];
                for (uint32_t bg = 0; bg < PPU_BG_COUNT; bg++)
                {
                    const struct PpuBgLayerMem *layer = PpuBg_GetLayer((u8)bg);
                    uint32_t active = (layer != NULL && layer->active) ? 1u : 0u;
                    uint32_t staticOff = 0u;
                    if (layer != NULL && layer->staticTileset != PPU_ASSET_INVALID)
                    {
                        const struct PpuStaticAsset *asset = PpuStatic_Get(layer->staticTileset);
                        if (asset != NULL)
                            staticOff = asset->offset;
                    }
                    dst[bg * 4 + 0] = active;
                    dst[bg * 4 + 1] = staticOff;
                    dst[bg * 4 + 2] = PPU_BG_MAX_DYN_TILES_BYTES;
                    dst[bg * 4 + 3] = PPU_BG_MAX_TILEMAP_ENTRIES * sizeof(u16);
                }
                sLastBgMetaGen[frameIdx] = bgMetaGen;
            }

            uint32_t oamDynGen = PpuOam_GetDynTilesGeneration();
            if (oamDynGen != sLastOamDynGen[frameIdx])
            {
                u32 usedBytes = 0;
                const u8 *src = PpuOam_GetDynTiles(&usedBytes);
                if (src != NULL && usedBytes > 0)
                    memcpy(sVulkan.gpuPpuOamDynTilesMapping[frameIdx], src, usedBytes);
                sLastOamDynGen[frameIdx] = oamDynGen;
            }

            uint32_t oamEntGen = PpuOam_GetEntriesGeneration();
            if (oamEntGen != sLastOamEntGen[frameIdx])
            {
                u32 count = PpuOam_GetEntryCount();
                struct PpuOamExtEntry *dst = (struct PpuOamExtEntry *)sVulkan.gpuPpuOamEntriesMapping[frameIdx];
                for (u32 idx = 0; idx < count; idx++)
                {
                    const struct PpuOamExtEntry *e = PpuOam_GetEntry(idx);
                    if (e != NULL)
                        dst[idx] = *e;
                    else
                        memset(&dst[idx], 0, sizeof(dst[idx]));
                }
                sLastOamEntGen[frameIdx] = oamEntGen;
            }

            uint32_t plttGen = PpuPalette_GetGeneration();
            if (plttGen != sLastPlttGen[frameIdx])
            {
                PpuPalette_UploadUnfadedBuffer((u16 *)sVulkan.gpuPpuPaletteMapping[frameIdx]);
                sLastPlttGen[frameIdx] = plttGen;
            }

            uint32_t plttBlendGen = PpuPalette_GetBlendGeneration();
            if (plttBlendGen != sLastPlttBlendGen[frameIdx])
            {
                PpuPalette_UploadBlendParams((u32 *)sVulkan.gpuPpuPaletteBlendMapping[frameIdx]);
                sLastPlttBlendGen[frameIdx] = plttBlendGen;
            }

            u32 dirtyOffset = 0, dirtySize = 0;
            uint32_t staticGen = PpuStatic_GetGeneration(&dirtyOffset, &dirtySize);
            if (staticGen != sLastStaticGen[frameIdx])
            {
                u32 usedBytes = 0;
                const u8 *src = PpuStatic_GetPoolBuffer(&usedBytes);
                if (src != NULL && usedBytes > 0)
                {
                    if (sLastStaticGen[frameIdx] == 0 || dirtySize == 0 || dirtyOffset + dirtySize > usedBytes)
                        memcpy(sVulkan.gpuPpuStaticMapping[frameIdx], src, usedBytes);
                    else
                        memcpy((uint8_t *)sVulkan.gpuPpuStaticMapping[frameIdx] + dirtyOffset, src + dirtyOffset, dirtySize);
                }
                sLastStaticGen[frameIdx] = staticGen;
            }
        }
        if (gGpuSnapshotValid)
        {
            memcpy(sVulkan.gpuOamHandleMapping[frameIdx], gGpuSnapshotOamHandles, 255 * sizeof(uint32_t));
            memcpy(sVulkan.gpuOamMatrixMapping[frameIdx], gGpuSnapshotOamMatrices, 512);
        }
        else
        {
            FillGpuOamHandles((uint32_t *)sVulkan.gpuOamHandleMapping[frameIdx]);
            memcpy(sVulkan.gpuOamMatrixMapping[frameIdx], gPublishedOamMatrices, 512);
        }
        DayNight_FillGpuGlowData(sVulkan.gpuGlowMapping[frameIdx]);
        {
            uint8_t *dstBanks = (uint8_t *)sVulkan.gpuBankMapping[frameIdx];
            for (int bg = 0; bg < 4; bg++)
            {
                uint32_t count = 0;
                uint8_t entrySize = ((gGpuScanlineStates[0].dispcnt & 7u) != 0u && bg >= 2)
                    ? (uint8_t)sizeof(uint8_t)
                    : (uint8_t)sizeof(uint16_t);
                const uint8_t *src = GetPublishedBgTilemapPackedBanks((uint8_t)bg, (uint16_t)gGpuScanlineStates[0].bgcnt[bg],
                                                                      entrySize, &count);
                uint32_t bytes = (count + 3u) >> 2;
                if (bytes > 1024u)
                    bytes = 1024u;
                if (src != NULL && bytes > 0)
                    memcpy(dstBanks + bg * 1024, src, bytes);
                if (bytes < 1024u)
                    memset(dstBanks + bg * 1024 + bytes, 0, 1024u - bytes);
            }
        }

        VkImageMemoryBarrier frameToCompute = {
            .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
            .srcAccessMask = sVulkan.frameImageInitialized
                ? (useShader ? VK_ACCESS_SHADER_READ_BIT : VK_ACCESS_TRANSFER_READ_BIT)
                : 0,
            .dstAccessMask = VK_ACCESS_SHADER_WRITE_BIT,
            .oldLayout = sVulkan.frameImageInitialized
                ? (useShader ? VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL : VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL)
                : VK_IMAGE_LAYOUT_UNDEFINED,
            .newLayout = VK_IMAGE_LAYOUT_GENERAL,
            .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .image = sVulkan.frameImage,
            .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
        };
        vkCmdPipelineBarrier(cmd,
                             sVulkan.frameImageInitialized
                                 ? (useShader ? VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT : VK_PIPELINE_STAGE_TRANSFER_BIT)
                                 : VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                             VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, 0, 0, NULL, 0, NULL, 1, &frameToCompute);

        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, sVulkan.computePipeline);
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, sVulkan.computePipelineLayout,
                                0, 1, &sVulkan.computeDescSets[frameIdx], 0, NULL);
        {
            uint32_t ppuOffsets[5] = { 0x4000u, 0x800u, 0x10000u, 0x20000u, PpuOam_GetEntryCount() };
            vkCmdPushConstants(cmd, sVulkan.computePipelineLayout, VK_SHADER_STAGE_COMPUTE_BIT,
                               0, sizeof(ppuOffsets), ppuOffsets);
        }
#ifdef PERF_PROFILE_LOG
        if (sVulkan.timestampPool != VK_NULL_HANDLE)
            vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, sVulkan.timestampPool, frameIdx * 4 + 1);
#endif
        vkCmdDispatch(cmd, (DISPLAY_WIDTH + 31) / 32, (DISPLAY_HEIGHT + 7) / 8, 1);
#ifdef PERF_PROFILE_LOG
        if (sVulkan.timestampPool != VK_NULL_HANDLE)
        {
            vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, sVulkan.timestampPool, frameIdx * 4 + 2);
            sVulkan.timestampHasDraw[frameIdx] = true;
        }
#endif

        VkImageMemoryBarrier computeToRead = {
            .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
            .srcAccessMask = VK_ACCESS_SHADER_WRITE_BIT,
            .dstAccessMask = useShader ? VK_ACCESS_SHADER_READ_BIT : VK_ACCESS_TRANSFER_READ_BIT,
            .oldLayout = VK_IMAGE_LAYOUT_GENERAL,
            .newLayout = useShader ? VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
                                   : VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
            .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .image = sVulkan.frameImage,
            .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
        };
        vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
                             useShader ? VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT : VK_PIPELINE_STAGE_TRANSFER_BIT,
                             0, 0, NULL, 0, NULL, 1, &computeToRead);
        sVulkan.frameImageInitialized = true;
    }

    if (useShader)
    {
        VkOffset3D destinationOffsets[2];
        GetAspectFitRect(sVulkan.swapchainExtent, &destinationOffsets[0], &destinationOffsets[1]);

        if (destinationOffsets[0].x > 0 || destinationOffsets[0].y > 0)
        {
            VkImageMemoryBarrier swapToClear = {
                .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
                .srcAccessMask = 0,
                .dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
                .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
                .newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                .image = sVulkan.swapchainImages[imageIndex],
                .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
            };
            vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, NULL, 0, NULL,
                                 1, &swapToClear);

            VkClearColorValue black = { .float32 = { 0.0f, 0.0f, 0.0f, 1.0f } };
            VkImageSubresourceRange clearRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
            vkCmdClearColorImage(cmd, sVulkan.swapchainImages[imageIndex],
                                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &black, 1, &clearRange);

            VkImageMemoryBarrier swapToColor = {
                .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
                .srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
                .dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
                .oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                .newLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                .image = sVulkan.swapchainImages[imageIndex],
                .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
            };
            vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, 0, 0, NULL, 0, NULL,
                                 1, &swapToColor);
        }

        {
            VkClearValue clearColor = { .color = { .float32 = { 0.0f, 0.0f, 0.0f, 1.0f } } };
            VkRenderPassBeginInfo rpBegin = {
                .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
                .renderPass = sVulkan.lcdRenderPass,
                .framebuffer = sVulkan.swapchainFramebuffers[imageIndex],
                .renderArea = { .offset = { 0, 0 }, .extent = sVulkan.swapchainExtent },
                .clearValueCount = 1,
                .pClearValues = &clearColor,
            };
            float dstW = (float)(destinationOffsets[1].x - destinationOffsets[0].x);
            float dstH = (float)(destinationOffsets[1].y - destinationOffsets[0].y);
            VkViewport viewport = {
                .x = (float)destinationOffsets[0].x,
                .y = (float)destinationOffsets[0].y,
                .width = dstW,
                .height = dstH,
                .minDepth = 0.0f,
                .maxDepth = 1.0f,
            };
            VkRect2D scissor = {
                .offset = { destinationOffsets[0].x, destinationOffsets[0].y },
                .extent = { (uint32_t)dstW, (uint32_t)dstH },
            };
            int scale = ((int)dstH >= 1000) ? 6 : 4;
            UpdateLcdTile2D(scale);
            vkCmdBeginRenderPass(cmd, &rpBegin, VK_SUBPASS_CONTENTS_INLINE);
            vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, sVulkan.lcdPipeline);
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, sVulkan.lcdPipelineLayout,
                                    0, 1, &sVulkan.lcdDescSet, 0, NULL);
            vkCmdSetViewport(cmd, 0, 1, &viewport);
            vkCmdSetScissor(cmd, 0, 1, &scissor);
            vkCmdDraw(cmd, 3, 1, 0, 0);
            vkCmdEndRenderPass(cmd);
        }
    }
    else
    {
        VkImageMemoryBarrier swapToBlit = {
            .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
            .srcAccessMask = 0,
            .dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
            .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .image = sVulkan.swapchainImages[imageIndex],
            .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
        };
        vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                             VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, NULL, 0, NULL, 1, &swapToBlit);

        RecordFrameBlit(cmd, sVulkan.swapchainImages[imageIndex]);

        VkImageMemoryBarrier swapToPresent = {
            .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
            .srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
            .dstAccessMask = 0,
            .oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            .newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
            .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .image = sVulkan.swapchainImages[imageIndex],
            .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
        };
        vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT,
                             VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, 0, 0, NULL, 0, NULL, 1,
                             &swapToPresent);
    }
#ifdef PERF_PROFILE_LOG
    if (sVulkan.timestampPool != VK_NULL_HANDLE)
    {
        vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, sVulkan.timestampPool, frameIdx * 4 + 3);
        sVulkan.timestampValid[frameIdx] = true;
    }
#endif
    if (!VulkanCheck(vkEndCommandBuffer(cmd), "vkEndCommandBuffer"))
        return false;

    VkPipelineStageFlags waitStage = useShader
        ? (VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT)
        : VK_PIPELINE_STAGE_TRANSFER_BIT;
    VkSubmitInfo submit = {
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .waitSemaphoreCount = 1,
        .pWaitSemaphores = &sVulkan.imageAvailable[frameIdx],
        .pWaitDstStageMask = &waitStage,
        .commandBufferCount = 1,
        .pCommandBuffers = &cmd,
        .signalSemaphoreCount = 1,
        .pSignalSemaphores = &sVulkan.renderFinishedSemaphores[imageIndex],
    };
    if (!VulkanCheck(vkQueueSubmit(sVulkan.queue, 1, &submit, sVulkan.frameFence[frameIdx]), "vkQueueSubmit"))
        return false;
    sVulkan.frameImageInitialized = true;
    sVulkan.currentFrame = (frameIdx + 1) % VULKAN_FRAMES_IN_FLIGHT;

    VkPresentInfoKHR present = {
        .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
        .waitSemaphoreCount = 1,
        .pWaitSemaphores = &sVulkan.renderFinishedSemaphores[imageIndex],
        .swapchainCount = 1,
        .pSwapchains = &sVulkan.swapchain,
        .pImageIndices = &imageIndex,
    };
    VkResult result = vkQueuePresentKHR(sVulkan.queue, &present);
    if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR || acquiredSuboptimal)
        sVulkan.recreateSwapchain = true;
    else if (result != VK_SUCCESS)
        return VulkanCheck(result, "vkQueuePresentKHR");

    return true;
}

void PlatformVulkan_Shutdown(void)
{
    if (sVulkan.device != VK_NULL_HANDLE)
        vkDeviceWaitIdle(sVulkan.device);
    DestroyLcdPerfectPipeline();
    DestroySwapchain();
    for (uint32_t i = 0; i < VULKAN_FRAMES_IN_FLIGHT; i++)
    {
        if (sVulkan.device != VK_NULL_HANDLE && sVulkan.frameFence[i] != VK_NULL_HANDLE)
            vkDestroyFence(sVulkan.device, sVulkan.frameFence[i], NULL);
        if (sVulkan.device != VK_NULL_HANDLE && sVulkan.imageAvailable[i] != VK_NULL_HANDLE)
            vkDestroySemaphore(sVulkan.device, sVulkan.imageAvailable[i], NULL);
        DestroyMappedBuffer(&sVulkan.gpuVramBuffer[i], &sVulkan.gpuVramMemory[i], &sVulkan.gpuVramMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuPlttBuffer[i], &sVulkan.gpuPlttMemory[i], &sVulkan.gpuPlttMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuOamBuffer[i], &sVulkan.gpuOamMemory[i], &sVulkan.gpuOamMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuScanlineBuffer[i], &sVulkan.gpuScanlineMemory[i], &sVulkan.gpuScanlineMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuBankBuffer[i], &sVulkan.gpuBankMemory[i], &sVulkan.gpuBankMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuFieldUiBuffer[i], &sVulkan.gpuFieldUiMemory[i], &sVulkan.gpuFieldUiMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuFieldSecBuffer[i], &sVulkan.gpuFieldSecMemory[i], &sVulkan.gpuFieldSecMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuOamHandleBuffer[i], &sVulkan.gpuOamHandleMemory[i], &sVulkan.gpuOamHandleMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuOamMatrixBuffer[i], &sVulkan.gpuOamMatrixMemory[i], &sVulkan.gpuOamMatrixMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuGlowBuffer[i], &sVulkan.gpuGlowMemory[i], &sVulkan.gpuGlowMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuPpuStaticBuffer[i], &sVulkan.gpuPpuStaticMemory[i], &sVulkan.gpuPpuStaticMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuPpuPaletteBuffer[i], &sVulkan.gpuPpuPaletteMemory[i], &sVulkan.gpuPpuPaletteMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuPpuPaletteBlendBuffer[i], &sVulkan.gpuPpuPaletteBlendMemory[i], &sVulkan.gpuPpuPaletteBlendMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuPpuBgDynTilesBuffer[i], &sVulkan.gpuPpuBgDynTilesMemory[i], &sVulkan.gpuPpuBgDynTilesMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuPpuBgTilemapsBuffer[i], &sVulkan.gpuPpuBgTilemapsMemory[i], &sVulkan.gpuPpuBgTilemapsMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuPpuBgMetaBuffer[i], &sVulkan.gpuPpuBgMetaMemory[i], &sVulkan.gpuPpuBgMetaMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuPpuOamDynTilesBuffer[i], &sVulkan.gpuPpuOamDynTilesMemory[i], &sVulkan.gpuPpuOamDynTilesMapping[i]);
        DestroyMappedBuffer(&sVulkan.gpuPpuOamEntriesBuffer[i], &sVulkan.gpuPpuOamEntriesMemory[i], &sVulkan.gpuPpuOamEntriesMapping[i]);
    }
#ifdef PERF_PROFILE_LOG
    if (sVulkan.device != VK_NULL_HANDLE && sVulkan.timestampPool != VK_NULL_HANDLE)
        vkDestroyQueryPool(sVulkan.device, sVulkan.timestampPool, NULL);
#endif
    if (sVulkan.device != VK_NULL_HANDLE && sVulkan.commandPool != VK_NULL_HANDLE)
        vkDestroyCommandPool(sVulkan.device, sVulkan.commandPool, NULL);
    if (sVulkan.device != VK_NULL_HANDLE && sVulkan.computePipeline != VK_NULL_HANDLE)
        vkDestroyPipeline(sVulkan.device, sVulkan.computePipeline, NULL);
    if (sVulkan.device != VK_NULL_HANDLE && sVulkan.computePipelineLayout != VK_NULL_HANDLE)
        vkDestroyPipelineLayout(sVulkan.device, sVulkan.computePipelineLayout, NULL);
    if (sVulkan.device != VK_NULL_HANDLE && sVulkan.computeDescPool != VK_NULL_HANDLE)
        vkDestroyDescriptorPool(sVulkan.device, sVulkan.computeDescPool, NULL);
    if (sVulkan.device != VK_NULL_HANDLE && sVulkan.computeDescLayout != VK_NULL_HANDLE)
        vkDestroyDescriptorSetLayout(sVulkan.device, sVulkan.computeDescLayout, NULL);
    if (sVulkan.device != VK_NULL_HANDLE && sVulkan.frameStorageView != VK_NULL_HANDLE)
        vkDestroyImageView(sVulkan.device, sVulkan.frameStorageView, NULL);
    if (sVulkan.device != VK_NULL_HANDLE && sVulkan.frameImage != VK_NULL_HANDLE)
        vkDestroyImage(sVulkan.device, sVulkan.frameImage, NULL);
    if (sVulkan.device != VK_NULL_HANDLE && sVulkan.frameImageMemory != VK_NULL_HANDLE)
        vkFreeMemory(sVulkan.device, sVulkan.frameImageMemory, NULL);
    if (sVulkan.device != VK_NULL_HANDLE)
        vkDestroyDevice(sVulkan.device, NULL);
    if (sVulkan.instance != VK_NULL_HANDLE && sVulkan.surface != VK_NULL_HANDLE)
        vkDestroySurfaceKHR(sVulkan.instance, sVulkan.surface, NULL);
    if (sVulkan.instance != VK_NULL_HANDLE)
        vkDestroyInstance(sVulkan.instance, NULL);
    memset(&sVulkan, 0, sizeof(sVulkan));
}

#ifdef PERF_PROFILE_LOG
const char *PlatformVulkan_GetPresentModeLog(void)
{
    return sPresentModeLog;
}

void PlatformVulkan_GetGpuPerfMs(double *outDrawMs, double *outTotalMs)
{
    if (outDrawMs != NULL)
        *outDrawMs = sVulkan.lastGpuDrawMs;
    if (outTotalMs != NULL)
        *outTotalMs = sVulkan.lastGpuTotalMs;
}
#endif

#ifdef BOTIS_DEBUG_TOOLS
bool VulkanVideo_ReadbackFrameRGBA8(void *dst320x180)
{
    const VkDeviceSize size = 320u * 180u * 4u;
    VkBuffer stagingBuf = VK_NULL_HANDLE;
    VkDeviceMemory stagingMem = VK_NULL_HANDLE;
    void *mapped = NULL;
    VkCommandBuffer cmd = VK_NULL_HANDLE;

    if (!sVulkan.initialized || sVulkan.device == VK_NULL_HANDLE || sVulkan.frameImage == VK_NULL_HANDLE || dst320x180 == NULL)
        return false;
    if (!CreateMappedBuffer(size, VK_BUFFER_USAGE_TRANSFER_DST_BIT, &stagingBuf, &stagingMem, &mapped))
        return false;

    vkDeviceWaitIdle(sVulkan.device);

    VkCommandBufferAllocateInfo allocInfo = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = sVulkan.commandPool,
        .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = 1,
    };
    if (vkAllocateCommandBuffers(sVulkan.device, &allocInfo, &cmd) != VK_SUCCESS)
    {
        DestroyMappedBuffer(&stagingBuf, &stagingMem, &mapped);
        return false;
    }

    VkCommandBufferBeginInfo beginInfo = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
    };
    vkBeginCommandBuffer(cmd, &beginInfo);

    VkImageMemoryBarrier toSrc = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
        .srcAccessMask = VK_ACCESS_SHADER_READ_BIT,
        .dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT,
        .oldLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
        .newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image = sVulkan.frameImage,
        .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
    };
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                         0, 0, NULL, 0, NULL, 1, &toSrc);

    VkBufferImageCopy region = {
        .bufferOffset = 0,
        .bufferRowLength = 0,
        .bufferImageHeight = 0,
        .imageSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 },
        .imageOffset = { 0, 0, 0 },
        .imageExtent = { 320, 180, 1 },
    };
    vkCmdCopyImageToBuffer(cmd, sVulkan.frameImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, stagingBuf, 1, &region);

    VkImageMemoryBarrier toRead = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
        .srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT,
        .dstAccessMask = VK_ACCESS_SHADER_READ_BIT,
        .oldLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
        .newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image = sVulkan.frameImage,
        .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
    };
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                         0, 0, NULL, 0, NULL, 1, &toRead);

    vkEndCommandBuffer(cmd);

    VkSubmitInfo submitInfo = {
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .commandBufferCount = 1,
        .pCommandBuffers = &cmd,
    };
    vkQueueSubmit(sVulkan.queue, 1, &submitInfo, VK_NULL_HANDLE);
    vkQueueWaitIdle(sVulkan.queue);
    vkFreeCommandBuffers(sVulkan.device, sVulkan.commandPool, 1, &cmd);

    memcpy(dst320x180, mapped, (size_t)size);
    DestroyMappedBuffer(&stagingBuf, &stagingMem, &mapped);
    return true;
}
#endif


#ifdef PERF_PROFILE_LOG
extern uint64_t SDL_GetPerformanceCounter(void);
struct PerfDrawStats {
    uint64_t dmaTicks;
    uint32_t weatherIdFrames;
};
struct PerfDrawStats gPerfDrawStats;
#endif

#define mosaicBGEffectX (REG_MOSAIC & 0xF)
#define mosaicBGEffectY ((REG_MOSAIC >> 4) & 0xF)
#define mosaicSpriteEffectX ((REG_MOSAIC >> 8) & 0xF)
#define mosaicSpriteEffectY ((REG_MOSAIC >> 12) & 0xF)
#define applyBGHorizontalMosaicEffect(x) (x - (x % (mosaicBGEffectX+1)))
#define applyBGVerticalMosaicEffect(y) (y - (y % (mosaicBGEffectY+1)))
#define applySpriteHorizontalMosaicEffect(x) (x - (x % (mosaicSpriteEffectX+1)))
#define applySpriteVerticalMosaicEffect(y) (y - (y % (mosaicSpriteEffectY+1)))

#define getAlphaBit(x) ((x >> 15) & 1)
#define getRedChannel(x) ((x >>  0) & 0x1F)
#define getGreenChannel(x) ((x >>  5) & 0x1F)
#define getBlueChannel(x) ((x >>  10) & 0x1F)
#define isbgEnabled(x) ((REG_DISPCNT >> 8) & 0xF) & (1 << x)

#define WINMASK_BG0    (1 << 0)
#define WINMASK_BG1    (1 << 1)
#define WINMASK_BG2    (1 << 2)
#define WINMASK_BG3    (1 << 3)
#define WINMASK_OBJ    (1 << 4)
#define WINMASK_CLR    (1 << 5)
#define WINMASK_WINOUT  (1 << 6)

struct scanlineData {
    uint16_t layers[4][DISPLAY_WIDTH];
    uint16_t spriteLayers[4][DISPLAY_WIDTH];
    uint16_t bgcnts[4];
    uint16_t winMask[DISPLAY_WIDTH];
    //priority bookkeeping
    char bgtoprio[4]; //background to priority
    char prioritySortedBgs[4][4];
    char prioritySortedBgsCount[4];
};

struct bgPriority {
    char priority;
    char subPriority;
};

#define BG_ROW_CACHE_MAX_TILES ((DISPLAY_WIDTH / 8) + 2)

struct BgRowTileEntry {
    const uint8_t *tileData;
    const uint16_t *tilePal;
    uint8_t span;
    uint8_t tileXStart;
    uint8_t flags; // bit 0: hFlip, bit 1: vFlip
};

struct BgRowTileCache {
    uint32_t frameId;
    uint16_t control;
    uint16_t hoffs;
    uint32_t rowBase;
    uint8_t count;
    bool hasNonEmpty;
    struct BgRowTileEntry tiles[BG_ROW_CACHE_MAX_TILES];
    uint16_t weatherPal[16][16];
};

static bool sFrameWeatherIdentity;

static inline bool HasMidFrameGraphicsIntr(void)
{
    if ((REG_DISPSTAT & DISPSTAT_HBLANK_INTR) && gMain.hblankCallback != NULL)
        return true;
    return (REG_DISPSTAT & DISPSTAT_VCOUNT_INTR) && gMain.vcountCallback != NULL;
}


static inline void Draw4bppTileSpan(uint16_t *dst, const uint8_t *rowData, const uint16_t *tilePal,
                                    unsigned int tileXStart, unsigned int span, bool hFlip, uint32_t packed,
                                    bool fillBackdrop, uint16_t backdropColor)
{
    if (span == 8)
    {
        if (!hFlip)
        {
            uint32_t p0 = packed & 0x0Fu, p1 = (packed >> 4) & 0x0Fu;
            uint32_t p2 = (packed >> 8) & 0x0Fu, p3 = (packed >> 12) & 0x0Fu;
            uint32_t p4 = (packed >> 16) & 0x0Fu, p5 = (packed >> 20) & 0x0Fu;
            uint32_t p6 = (packed >> 24) & 0x0Fu, p7 = (packed >> 28) & 0x0Fu;
            if (((packed - 0x11111111u) & ~packed & 0x88888888u) == 0)
            {
                uint64_t out0 = ((uint64_t)tilePal[p0]
                                | ((uint64_t)tilePal[p1] << 16)
                                | ((uint64_t)tilePal[p2] << 32)
                                | ((uint64_t)tilePal[p3] << 48))
                                | 0x8000800080008000ULL;
                uint64_t out1 = ((uint64_t)tilePal[p4]
                                | ((uint64_t)tilePal[p5] << 16)
                                | ((uint64_t)tilePal[p6] << 32)
                                | ((uint64_t)tilePal[p7] << 48))
                                | 0x8000800080008000ULL;
                memcpy(dst, &out0, sizeof(out0));
                memcpy(dst + 4, &out1, sizeof(out1));
            }
            else if (fillBackdrop)
            {
                uint64_t out0 = (uint64_t)(p0 ? (tilePal[p0] | 0x8000) : backdropColor)
                              | ((uint64_t)(p1 ? (tilePal[p1] | 0x8000) : backdropColor) << 16)
                              | ((uint64_t)(p2 ? (tilePal[p2] | 0x8000) : backdropColor) << 32)
                              | ((uint64_t)(p3 ? (tilePal[p3] | 0x8000) : backdropColor) << 48);
                uint64_t out1 = (uint64_t)(p4 ? (tilePal[p4] | 0x8000) : backdropColor)
                              | ((uint64_t)(p5 ? (tilePal[p5] | 0x8000) : backdropColor) << 16)
                              | ((uint64_t)(p6 ? (tilePal[p6] | 0x8000) : backdropColor) << 32)
                              | ((uint64_t)(p7 ? (tilePal[p7] | 0x8000) : backdropColor) << 48);
                memcpy(dst, &out0, sizeof(out0));
                memcpy(dst + 4, &out1, sizeof(out1));
            }
            else
            {
                if (p0) dst[0] = tilePal[p0] | 0x8000;
                if (p1) dst[1] = tilePal[p1] | 0x8000;
                if (p2) dst[2] = tilePal[p2] | 0x8000;
                if (p3) dst[3] = tilePal[p3] | 0x8000;
                if (p4) dst[4] = tilePal[p4] | 0x8000;
                if (p5) dst[5] = tilePal[p5] | 0x8000;
                if (p6) dst[6] = tilePal[p6] | 0x8000;
                if (p7) dst[7] = tilePal[p7] | 0x8000;
            }
        }
        else
        {
            uint32_t p0 = (packed >> 28) & 0x0Fu, p1 = (packed >> 24) & 0x0Fu;
            uint32_t p2 = (packed >> 20) & 0x0Fu, p3 = (packed >> 16) & 0x0Fu;
            uint32_t p4 = (packed >> 12) & 0x0Fu, p5 = (packed >> 8) & 0x0Fu;
            uint32_t p6 = (packed >> 4) & 0x0Fu, p7 = packed & 0x0Fu;
            if (((packed - 0x11111111u) & ~packed & 0x88888888u) == 0)
            {
                uint64_t out0 = ((uint64_t)tilePal[p0]
                                | ((uint64_t)tilePal[p1] << 16)
                                | ((uint64_t)tilePal[p2] << 32)
                                | ((uint64_t)tilePal[p3] << 48))
                                | 0x8000800080008000ULL;
                uint64_t out1 = ((uint64_t)tilePal[p4]
                                | ((uint64_t)tilePal[p5] << 16)
                                | ((uint64_t)tilePal[p6] << 32)
                                | ((uint64_t)tilePal[p7] << 48))
                                | 0x8000800080008000ULL;
                memcpy(dst, &out0, sizeof(out0));
                memcpy(dst + 4, &out1, sizeof(out1));
            }
            else if (fillBackdrop)
            {
                uint64_t out0 = (uint64_t)(p0 ? (tilePal[p0] | 0x8000) : backdropColor)
                              | ((uint64_t)(p1 ? (tilePal[p1] | 0x8000) : backdropColor) << 16)
                              | ((uint64_t)(p2 ? (tilePal[p2] | 0x8000) : backdropColor) << 32)
                              | ((uint64_t)(p3 ? (tilePal[p3] | 0x8000) : backdropColor) << 48);
                uint64_t out1 = (uint64_t)(p4 ? (tilePal[p4] | 0x8000) : backdropColor)
                              | ((uint64_t)(p5 ? (tilePal[p5] | 0x8000) : backdropColor) << 16)
                              | ((uint64_t)(p6 ? (tilePal[p6] | 0x8000) : backdropColor) << 32)
                              | ((uint64_t)(p7 ? (tilePal[p7] | 0x8000) : backdropColor) << 48);
                memcpy(dst, &out0, sizeof(out0));
                memcpy(dst + 4, &out1, sizeof(out1));
            }
            else
            {
                if (p0) dst[0] = tilePal[p0] | 0x8000;
                if (p1) dst[1] = tilePal[p1] | 0x8000;
                if (p2) dst[2] = tilePal[p2] | 0x8000;
                if (p3) dst[3] = tilePal[p3] | 0x8000;
                if (p4) dst[4] = tilePal[p4] | 0x8000;
                if (p5) dst[5] = tilePal[p5] | 0x8000;
                if (p6) dst[6] = tilePal[p6] | 0x8000;
                if (p7) dst[7] = tilePal[p7] | 0x8000;
            }
        }
    }
    else
    {
        for (unsigned int i = 0; i < span; i++)
        {
            unsigned int tileX = hFlip ? (7 - (tileXStart + i)) : (tileXStart + i);
            uint8_t pixel = rowData[tileX >> 1];
            pixel = (tileX & 1) ? (pixel >> 4) : (pixel & 0xF);
            if (pixel != 0)
                dst[i] = tilePal[pixel] | 0x8000;
            else if (fillBackdrop)
                dst[i] = backdropColor;
        }
    }
}


static inline uint32_t getBgX(int bgNumber)
{
    if (bgNumber == 2)
        return REG_BG2X;
    if (bgNumber == 3)
        return REG_BG3X;
    return 0;
}

static inline uint32_t getBgY(int bgNumber)
{
    if (bgNumber == 2)
        return REG_BG2Y;
    if (bgNumber == 3)
        return REG_BG3Y;
    return 0;
}

static inline uint16_t getBgPA(int bgNumber)
{
    if (bgNumber == 2)
        return REG_BG2PA;
    if (bgNumber == 3)
        return REG_BG3PA;
    return 0;
}

static inline uint16_t getBgPB(int bgNumber)
{
    if (bgNumber == 2)
        return REG_BG2PB;
    if (bgNumber == 3)
        return REG_BG3PB;
    return 0;
}

static inline uint16_t getBgPC(int bgNumber)
{
    if (bgNumber == 2)
        return REG_BG2PC;
    if (bgNumber == 3)
        return REG_BG3PC;
    return 0;
}

static inline uint16_t getBgPD(int bgNumber)
{
    if (bgNumber == 2)
        return REG_BG2PD;
    if (bgNumber == 3)
        return REG_BG3PD;
    return 0;
}


const u8 spriteSizes[][2] =
{
    {8, 16},
    {8, 32},
    {16, 32},
    {32, 64},
};

static uint16_t alphaBlendColor(uint16_t targetA, uint16_t targetB)
{
    unsigned int eva = REG_BLDALPHA & 0x1F;
    unsigned int evb = (REG_BLDALPHA >> 8) & 0x1F;
    // shift right by 4 = division by 16
    unsigned int r = ((getRedChannel(targetA) * eva) + (getRedChannel(targetB) * evb)) >> 4;
    unsigned int g = ((getGreenChannel(targetA) * eva) + (getGreenChannel(targetB) * evb)) >> 4;
    unsigned int b = ((getBlueChannel(targetA) * eva) + (getBlueChannel(targetB) * evb)) >> 4;

    if (r > 31)
        r = 31;
    if (g > 31)
        g = 31;
    if (b > 31)
        b = 31;

     return r | (g << 5) | (b << 10) | (1 << 15);
}

static uint16_t alphaBrightnessIncrease(uint16_t targetA)
{
    unsigned int evy = (REG_BLDY & 0x1F);
    unsigned int r = getRedChannel(targetA) + (31 - getRedChannel(targetA)) * evy / 16;
    unsigned int g = getGreenChannel(targetA) + (31 - getGreenChannel(targetA)) * evy / 16;
    unsigned int b = getBlueChannel(targetA) + (31 - getBlueChannel(targetA)) * evy / 16;

    if (r > 31)
        r = 31;
    if (g > 31)
        g = 31;
    if (b > 31)
        b = 31;

     return r | (g << 5) | (b << 10) | (1 << 15);
}

static uint16_t alphaBrightnessDecrease(uint16_t targetA)
{
    unsigned int evy = (REG_BLDY & 0x1F);
    unsigned int r = getRedChannel(targetA) - getRedChannel(targetA) * evy / 16;
    unsigned int g = getGreenChannel(targetA) - getGreenChannel(targetA) * evy / 16;
    unsigned int b = getBlueChannel(targetA) - getBlueChannel(targetA) * evy / 16;

    if (r > 31)
        r = 31;
    if (g > 31)
        g = 31;
    if (b > 31)
        b = 31;

     return r | (g << 5) | (b << 10) | (1 << 15);
}

static uint16_t sSpriteSpanMinX[4];
static uint16_t sSpriteSpanMaxX[4];
static uint16_t sRowSpriteMinX[DISPLAY_HEIGHT][4];
static uint16_t sRowSpriteMaxX[DISPLAY_HEIGHT][4];
static bool sUseActiveOamList;

static inline void GetSpriteRowSpan(uint16_t vcount, unsigned int prio, uint16_t *minXOut, uint16_t *maxXOut)
{
    if (sUseActiveOamList)
    {
        *minXOut = sRowSpriteMinX[vcount][prio];
        *maxXOut = sRowSpriteMaxX[vcount][prio];
    }
    else
    {
        *minXOut = sSpriteSpanMinX[prio];
        *maxXOut = sSpriteSpanMaxX[prio];
    }
}

//outputs the blended pixel in colorOutput, the prxxx are the bg priority and subpriority, pixelpos is pixel offset in scanline

//checks if window horizontal is in bounds and takes account WIN wraparound

// Parts of this code heavily borrowed from NanoboyAdvance.
static bool8 sGbaSizedFrameView;
static bool8 sGbaZoomedFrameView;

void SetFrameViewToGbaSize(bool8 enabled)
{
    sGbaSizedFrameView = enabled;
    if (!enabled)
        sGbaZoomedFrameView = FALSE;
}

void SetFrameViewGbaZoom(bool8 enabled)
{
    sGbaZoomedFrameView = enabled;
}

bool8 IsFrameViewGbaSize(void)
{
    return sGbaSizedFrameView;
}

#define OAM_FLAG_AFFINE      (1u << 0)
#define OAM_FLAG_DOUBLE_SIZE (1u << 1)
#define OAM_FLAG_SEMI_TRANS  (1u << 2)
#define OAM_FLAG_FLIP_X      (1u << 3)
#define OAM_FLAG_FLIP_Y      (1u << 4)
#define OAM_FLAG_8BPP        (1u << 5)
#define OAM_FLAG_MOSAIC      (1u << 6)
#define OAM_FLAG_HAS_HANDLES (1u << 7)

struct ActiveOamEntry {
    const uint16_t *palette;
    int16_t yStart;
    int16_t yEnd;
    int16_t xCenter;
    int16_t yCenter;
    int16_t minLocalX;
    int16_t maxLocalX;
    uint16_t width;
    uint16_t height;
    uint16_t halfWidth;
    uint16_t halfHeight;
    uint16_t tileNum;
    uint16_t tileLimit;
    uint8_t index;
    uint8_t priority;
    uint8_t tilesPerRow;
    uint8_t matrixNum;
    uint8_t flags;
};



static inline void Draw4bppDirectSpriteRow(uint16_t *pixels, const uint8_t *tiledata, const uint16_t *palette,
                                           int xCenter, int minLocalX, int maxLocalX,
                                           unsigned int halfWidth, unsigned int width,
                                           unsigned int tileNum, unsigned int rowBlockOffset,
                                           unsigned int tileY, unsigned int tileLimit,
                                           bool flipX, bool hasHandles, bool semiTransBlend)
{
    const uint8_t *rowOffsetData = tiledata + tileY * 4;
    for (int local_x = minLocalX; local_x <= maxLocalX; )
    {
        unsigned int tex_x = (unsigned int)(local_x + (int)halfWidth);
        unsigned int span = 8 - (tex_x & 7);
        int rem = maxLocalX - local_x + 1;
        if ((int)span > rem)
            span = (unsigned int)rem;

        unsigned int src_tex_x = flipX ? (width - 1 - tex_x) : tex_x;
        unsigned int block_x = src_tex_x >> 3;
        unsigned int pixelTile = tileNum + rowBlockOffset + block_x;
        if (!hasHandles)
            pixelTile %= LEGACY_OBJ_TILE_COUNT;
        if (pixelTile >= tileLimit)
        {
            local_x += (int)span;
            continue;
        }
        const uint8_t *rowData = rowOffsetData + pixelTile * TILE_SIZE_4BPP;
        uint32_t packed;
        memcpy(&packed, rowData, sizeof(packed));
        if (packed == 0)
        {
            local_x += (int)span;
            continue;
        }

        uint16_t *dst = &pixels[local_x + xCenter];
        unsigned int startTileX = src_tex_x & 7;
        if (semiTransBlend)
        {
            if (!flipX)
            {
                for (unsigned int k = 0; k < span; k++)
                {
                    unsigned int tx = startTileX + k;
                    uint8_t pixel = rowData[tx >> 1];
                    pixel = (tx & 1) ? (pixel >> 4) : (pixel & 0xF);
                    if (pixel != 0)
                        dst[k] = alphaBlendColor(palette[pixel], dst[k]) | (1 << 15);
                }
            }
            else
            {
                for (unsigned int k = 0; k < span; k++)
                {
                    unsigned int tx = startTileX - k;
                    uint8_t pixel = rowData[tx >> 1];
                    pixel = (tx & 1) ? (pixel >> 4) : (pixel & 0xF);
                    if (pixel != 0)
                        dst[k] = alphaBlendColor(palette[pixel], dst[k]) | (1 << 15);
                }
            }
        }
        else if (span == 8)
        {
            if (!flipX)
            {
                uint32_t p0 = packed & 0x0Fu, p1 = (packed >> 4) & 0x0Fu;
                uint32_t p2 = (packed >> 8) & 0x0Fu, p3 = (packed >> 12) & 0x0Fu;
                uint32_t p4 = (packed >> 16) & 0x0Fu, p5 = (packed >> 20) & 0x0Fu;
                uint32_t p6 = (packed >> 24) & 0x0Fu, p7 = (packed >> 28) & 0x0Fu;
                if (((packed - 0x11111111u) & ~packed & 0x88888888u) == 0)
                {
                    uint64_t out0 = ((uint64_t)palette[p0]
                                    | ((uint64_t)palette[p1] << 16)
                                    | ((uint64_t)palette[p2] << 32)
                                    | ((uint64_t)palette[p3] << 48))
                                    | 0x8000800080008000ULL;
                    uint64_t out1 = ((uint64_t)palette[p4]
                                    | ((uint64_t)palette[p5] << 16)
                                    | ((uint64_t)palette[p6] << 32)
                                    | ((uint64_t)palette[p7] << 48))
                                    | 0x8000800080008000ULL;
                    memcpy(dst, &out0, sizeof(out0));
                    memcpy(dst + 4, &out1, sizeof(out1));
                }
                else
                {
                    if (p0) dst[0] = palette[p0] | (1 << 15);
                    if (p1) dst[1] = palette[p1] | (1 << 15);
                    if (p2) dst[2] = palette[p2] | (1 << 15);
                    if (p3) dst[3] = palette[p3] | (1 << 15);
                    if (p4) dst[4] = palette[p4] | (1 << 15);
                    if (p5) dst[5] = palette[p5] | (1 << 15);
                    if (p6) dst[6] = palette[p6] | (1 << 15);
                    if (p7) dst[7] = palette[p7] | (1 << 15);
                }
            }
            else
            {
                uint32_t p0 = (packed >> 28) & 0x0Fu, p1 = (packed >> 24) & 0x0Fu;
                uint32_t p2 = (packed >> 20) & 0x0Fu, p3 = (packed >> 16) & 0x0Fu;
                uint32_t p4 = (packed >> 12) & 0x0Fu, p5 = (packed >> 8) & 0x0Fu;
                uint32_t p6 = (packed >> 4) & 0x0Fu, p7 = packed & 0x0Fu;
                if (((packed - 0x11111111u) & ~packed & 0x88888888u) == 0)
                {
                    uint64_t out0 = ((uint64_t)palette[p0]
                                    | ((uint64_t)palette[p1] << 16)
                                    | ((uint64_t)palette[p2] << 32)
                                    | ((uint64_t)palette[p3] << 48))
                                    | 0x8000800080008000ULL;
                    uint64_t out1 = ((uint64_t)palette[p4]
                                    | ((uint64_t)palette[p5] << 16)
                                    | ((uint64_t)palette[p6] << 32)
                                    | ((uint64_t)palette[p7] << 48))
                                    | 0x8000800080008000ULL;
                    memcpy(dst, &out0, sizeof(out0));
                    memcpy(dst + 4, &out1, sizeof(out1));
                }
                else
                {
                    if (p0) dst[0] = palette[p0] | (1 << 15);
                    if (p1) dst[1] = palette[p1] | (1 << 15);
                    if (p2) dst[2] = palette[p2] | (1 << 15);
                    if (p3) dst[3] = palette[p3] | (1 << 15);
                    if (p4) dst[4] = palette[p4] | (1 << 15);
                    if (p5) dst[5] = palette[p5] | (1 << 15);
                    if (p6) dst[6] = palette[p6] | (1 << 15);
                    if (p7) dst[7] = palette[p7] | (1 << 15);
                }
            }
        }
        else if (!flipX)
        {
            for (unsigned int k = 0; k < span; k++)
            {
                unsigned int tx = startTileX + k;
                uint8_t pixel = rowData[tx >> 1];
                pixel = (tx & 1) ? (pixel >> 4) : (pixel & 0xF);
                if (pixel != 0)
                    dst[k] = palette[pixel] | (1 << 15);
            }
        }
        else
        {
            for (unsigned int k = 0; k < span; k++)
            {
                unsigned int tx = startTileX - k;
                uint8_t pixel = rowData[tx >> 1];
                pixel = (tx & 1) ? (pixel >> 4) : (pixel & 0xF);
                if (pixel != 0)
                    dst[k] = palette[pixel] | (1 << 15);
            }
        }
        local_x += (int)span;
    }
}

static inline void Draw8bppDirectSpriteRow(uint16_t *pixels, const uint8_t *tiledata, const uint16_t *palette,
                                           int xCenter, int minLocalX, int maxLocalX,
                                           unsigned int halfWidth, unsigned int width,
                                           unsigned int tileNum, unsigned int rowBlockOffset,
                                           unsigned int tileY, unsigned int tileLimit,
                                           bool flipX, bool hasHandles, bool semiTransBlend)
{
    const uint8_t *rowOffsetData = tiledata + tileY * 8;

    for (int local_x = minLocalX; local_x <= maxLocalX; )
    {
        unsigned int tex_x = (unsigned int)(local_x + (int)halfWidth);
        unsigned int span = 8 - (tex_x & 7);
        int rem = maxLocalX - local_x + 1;
        if ((int)span > rem)
            span = (unsigned int)rem;

        unsigned int src_tex_x = flipX ? (width - 1 - tex_x) : tex_x;
        unsigned int block_x = src_tex_x >> 3;
        unsigned int pixelTile = tileNum + (rowBlockOffset + block_x) * 2;
        if (!hasHandles)
            pixelTile %= LEGACY_OBJ_TILE_COUNT;
        if (pixelTile + 1 >= tileLimit)
        {
            local_x += (int)span;
            continue;
        }
        const uint8_t *rowData = rowOffsetData + pixelTile * TILE_SIZE_4BPP;
        uint64_t packed;
        memcpy(&packed, rowData, sizeof(packed));
        if (packed == 0)
        {
            local_x += (int)span;
            continue;
        }

        uint16_t *dst = &pixels[local_x + xCenter];
        unsigned int startTileX = src_tex_x & 7;
        if (semiTransBlend)
        {
            if (!flipX)
            {
                for (unsigned int k = 0; k < span; k++)
                {
                    uint8_t pixel = rowData[startTileX + k];
                    if (pixel != 0)
                        dst[k] = alphaBlendColor(palette[pixel], dst[k]) | (1 << 15);
                }
            }
            else
            {
                for (unsigned int k = 0; k < span; k++)
                {
                    uint8_t pixel = rowData[startTileX - k];
                    if (pixel != 0)
                        dst[k] = alphaBlendColor(palette[pixel], dst[k]) | (1 << 15);
                }
            }
        }
        else if (span == 8)
        {
            if (!flipX)
            {
                if (rowData[0]) dst[0] = palette[rowData[0]] | (1 << 15);
                if (rowData[1]) dst[1] = palette[rowData[1]] | (1 << 15);
                if (rowData[2]) dst[2] = palette[rowData[2]] | (1 << 15);
                if (rowData[3]) dst[3] = palette[rowData[3]] | (1 << 15);
                if (rowData[4]) dst[4] = palette[rowData[4]] | (1 << 15);
                if (rowData[5]) dst[5] = palette[rowData[5]] | (1 << 15);
                if (rowData[6]) dst[6] = palette[rowData[6]] | (1 << 15);
                if (rowData[7]) dst[7] = palette[rowData[7]] | (1 << 15);
            }
            else
            {
                if (rowData[7]) dst[0] = palette[rowData[7]] | (1 << 15);
                if (rowData[6]) dst[1] = palette[rowData[6]] | (1 << 15);
                if (rowData[5]) dst[2] = palette[rowData[5]] | (1 << 15);
                if (rowData[4]) dst[3] = palette[rowData[4]] | (1 << 15);
                if (rowData[3]) dst[4] = palette[rowData[3]] | (1 << 15);
                if (rowData[2]) dst[5] = palette[rowData[2]] | (1 << 15);
                if (rowData[1]) dst[6] = palette[rowData[1]] | (1 << 15);
                if (rowData[0]) dst[7] = palette[rowData[0]] | (1 << 15);
            }
        }
        else if (!flipX)
        {
            for (unsigned int k = 0; k < span; k++)
            {
                uint8_t pixel = rowData[startTileX + k];
                if (pixel != 0)
                    dst[k] = palette[pixel] | (1 << 15);
            }
        }
        else
        {
            for (unsigned int k = 0; k < span; k++)
            {
                uint8_t pixel = rowData[startTileX - k];
                if (pixel != 0)
                    dst[k] = palette[pixel] | (1 << 15);
            }
        }
        local_x += (int)span;
    }
}



static struct scanlineData sScanlineData;

struct FrameRenderState {
    unsigned int mode;
    unsigned char numOfBgs;
    unsigned int blendMode;
    uint16_t backdropColor;
    bool hasWindows;
    bool win0On;
    bool win1On;
    bool objWinOn;
    uint16_t win0Left, win0Right, win0Top, win0Bottom;
    uint16_t win1Left, win1Right, win1Top, win1Bottom;
};

static unsigned int ComputeEffectiveBlendMode(void)
{
    unsigned int blendMode = (REG_BLDCNT >> 6) & 3;
    if (blendMode == 1)
    {
        if ((REG_BLDCNT & 0x3F) == 0 || ((REG_BLDALPHA & 0x1F) >= 16 && ((REG_BLDALPHA >> 8) & 0x1F) == 0))
            blendMode = 0;
    }
    else if ((blendMode == 2 || blendMode == 3) && (REG_BLDY & 0x1F) == 0)
    {
        blendMode = 0;
    }
    return blendMode;
}

static uint16_t ComputeBackdropColor(void)
{
    unsigned int blendMode = (REG_BLDCNT >> 6) & 3;
    uint16_t backdropColor = *(uint16_t *)PLTT;
    if (REG_BLDCNT & BLDCNT_TGT1_BD)
    {
        switch (blendMode)
        {
        case 2:
            backdropColor = alphaBrightnessIncrease(backdropColor);
            break;
        case 3:
            backdropColor = alphaBrightnessDecrease(backdropColor);
            break;
        }
    }
    return backdropColor;
}

static void InitFrameRenderState(struct FrameRenderState *state, struct scanlineData *scanline)
{
    int bgnum;

    state->mode = REG_DISPCNT & 3;
    state->numOfBgs = (state->mode == 0 ? 4 : 3);
    state->blendMode = ComputeEffectiveBlendMode();
    state->backdropColor = ComputeBackdropColor();

    state->win0On = (REG_DISPCNT & DISPCNT_WIN0_ON) != 0;
    state->win1On = (REG_DISPCNT & DISPCNT_WIN1_ON) != 0;
    state->objWinOn = ((REG_DISPCNT & DISPCNT_OBJWIN_ON) && (REG_DISPCNT & DISPCNT_OBJ_ON));
    state->hasWindows = state->win0On || state->win1On || state->objWinOn;

    if (state->win0On)
    {
        u32 horizontalBounds = GetGpuWindowHorizontalBounds(GPU_WINDOW_0);
        state->win0Left = horizontalBounds >> 16;
        state->win0Right = horizontalBounds & 0xFFFF;
        state->win0Bottom = REG_WIN0V & 0xFF;
        state->win0Top = (REG_WIN0V & 0xFF00) >> 8;
    }
    if (state->win1On)
    {
        u32 horizontalBounds = GetGpuWindowHorizontalBounds(GPU_WINDOW_1);
        state->win1Left = horizontalBounds >> 16;
        state->win1Right = horizontalBounds & 0xFFFF;
        state->win1Bottom = REG_WIN1V & 0xFF;
        state->win1Top = (REG_WIN1V & 0xFF00) >> 8;
    }

    memset(scanline->prioritySortedBgsCount, 0, sizeof(scanline->prioritySortedBgsCount));
    for (bgnum = 0; bgnum < state->numOfBgs; bgnum++)
    {
        uint16_t bgcnt = *(uint16_t *)(REG_ADDR_BG0CNT + bgnum * 2);
        uint16_t priority = bgcnt & 3;
        char priorityCount = scanline->prioritySortedBgsCount[priority];

        scanline->bgcnts[bgnum] = bgcnt;
        scanline->bgtoprio[bgnum] = priority;
        scanline->prioritySortedBgs[priority][priorityCount] = bgnum;
        scanline->prioritySortedBgsCount[priority]++;
    }
}


struct GpuScanlineState gGpuScanlineStates[DISPLAY_HEIGHT];
uint8_t gGpuSnapshotVram[VRAM_SIZE];
uint8_t gGpuSnapshotPltt[PLTT_SIZE];
uint8_t gGpuSnapshotOam[OAM_SIZE];
uint32_t gGpuSnapshotOamHandles[256];
uint8_t gGpuSnapshotOamMatrices[512];
bool gGpuSnapshotValid = false;

struct GpuFieldSecCache
{
    const struct FieldTileSource *slots[4];
    bool litWindow;
};

static struct GpuFieldSecCache sGpuFieldSecCache[4];

void FillGpuFieldSecBuffer(void *dst, uint32_t frameIdx)
{
    uint8_t *out = (uint8_t *)dst;
    uint8_t *tileMap = out;
    uint16_t *secPals = (uint16_t *)(out + 2048);
    uint8_t *secTiles = out + 4096;
    const struct FieldTileSource *slots[4] = { NULL, NULL, NULL, NULL };
    struct GpuFieldSecCache *cache = &sGpuFieldSecCache[frameIdx & 3u];
    bool litWindow = DayNight_IsLitWindowActive();
    int slotCount = 0;

    memset(tileMap, 0, 2048);
    const struct FieldTileSource *const *fieldSources = NULL;
    for (int bg = 1; bg <= 3 && fieldSources == NULL; bg++)
    {
        uint16_t cnt = *(uint16_t *)(REG_ADDR_BG0CNT + bg * 2);
        if (((cnt >> 14) & 3) == 1 && ((cnt >> 7) & 1) == 0)
            fieldSources = GetDisplayedFieldTileSources((u8)bg, (u8)((cnt >> 8) & 0x1F));
    }
    if (fieldSources == NULL)
        return;

    for (unsigned int idx = 0; idx < 2048; idx++)
    {
        const struct FieldTileSource *src = GetDisplayedFieldTileSource(fieldSources, idx);
        if (src == NULL || src->tiles == NULL || src->tileset == NULL)
            continue;
        int found = -1;
        for (int s = 0; s < slotCount; s++)
        {
            if (slots[s] == src)
            {
                found = s;
                break;
            }
        }
        if (found < 0 && slotCount < 4)
        {
            found = slotCount++;
            slots[found] = src;
            if (cache->slots[found] != src || cache->litWindow != litWindow)
            {
                memcpy(secTiles + found * 16384, src->tiles, 16384);
                DayNight_PatchTilesetData(src->tileset, secTiles + found * 16384);
                cache->slots[found] = src;
            }
            for (unsigned int p = 0; p < 16; p++)
            {
                for (unsigned int c = 0; c < 16; c++)
                {
                    uint16_t col = GetTilesetPalettesForSeason(src->tileset)[p][c];
                    if (DayNight_IsLitWindowActive() && (DayNight_GetLitWindowMask((u8)p) & (1u << c)) != 0)
                        col = DayNight_GetWindowColor((u8)c, col);
                    else if (!sFrameWeatherIdentity && p >= NUM_PALS_IN_PRIMARY && p < NUM_PALS_TOTAL && c > 0)
                        col = GetDisplayedFieldPaletteWeatherColor(p, col);
                    secPals[found * 256 + p * 16 + c] = col;
                }
            }
        }
        if (found >= 0)
            tileMap[idx] = (uint8_t)(found + 1);
    }
    cache->litWindow = litWindow;
}

void FillGpuOamHandles(uint32_t *dst)
{
    for (int i = 0; i < OAM_ENTRY_COUNT; i++)
    {
        uint32_t flags = 0;
        const struct OamResourceHandles *h = &gOamResourceHandles[i];
        if (h->hasHandles)
        {
            flags |= 1u;
            if (h->palette >= 16)
                flags |= 2u;
            flags |= ((uint32_t)(h->palette & 0x1Fu) << 2);
            flags |= ((uint32_t)h->tile << 16);
        }
        dst[i] = flags;
    }
}

static void CaptureGpuScanlineState(uint16_t vcount, struct GpuScanlineState *out,
                                    uint16_t backdropColor, bool gbaView, bool gbaZoom)
{
    out->dispcnt = REG_DISPCNT;
    out->bgcnt[0] = REG_BG0CNT;
    out->bgcnt[1] = REG_BG1CNT;
    out->bgcnt[2] = REG_BG2CNT;
    out->bgcnt[3] = REG_BG3CNT;
    out->bghofs[0] = REG_BG0HOFS;
    out->bghofs[1] = REG_BG1HOFS;
    out->bghofs[2] = REG_BG2HOFS;
    out->bghofs[3] = REG_BG3HOFS;
    out->bgvoffs[0] = REG_BG0VOFS;
    out->bgvoffs[1] = REG_BG1VOFS;
    out->bgvoffs[2] = REG_BG2VOFS;
    out->bgvoffs[3] = REG_BG3VOFS;
    out->bg2x = (int32_t)REG_BG2X;
    out->bg2y = (int32_t)REG_BG2Y;
    out->bg2pa = (int16_t)REG_BG2PA;
    out->bg2pb = (int16_t)REG_BG2PB;
    out->bg2pc = (int16_t)REG_BG2PC;
    out->bg2pd = (int16_t)REG_BG2PD;
    out->bg3x = (int32_t)REG_BG3X;
    out->bg3y = (int32_t)REG_BG3Y;
    out->bg3pa = (int16_t)REG_BG3PA;
    out->bg3pb = (int16_t)REG_BG3PB;
    out->bg3pc = (int16_t)REG_BG3PC;
    out->bg3pd = (int16_t)REG_BG3PD;
    out->win0h = REG_WIN0H;
    out->win0v = REG_WIN0V;
    out->win1h = REG_WIN1H;
    out->win1v = REG_WIN1V;
    out->winin = REG_WININ;
    out->winout = REG_WINOUT;
    out->bldcnt = REG_BLDCNT;
    out->bldalpha = REG_BLDALPHA;
    out->bldy = REG_BLDY;
    out->mosaic = REG_MOSAIC;
    out->backdropColor = backdropColor;
    out->viewFlags = (gbaView ? GPU_VIEW_FLAG_GBA_VIEW : 0u)
                   | (gbaZoom ? GPU_VIEW_FLAG_GBA_ZOOM : 0u)
                   | (IsWideFieldUi() ? GPU_VIEW_FLAG_WIDE_FIELD_UI : 0u)
                   | (sFrameWeatherIdentity ? GPU_VIEW_FLAG_WEATHER_IDENTITY : 0u);
    out->glowEnabled = gbaView ? 0u : 1u;
    out->pad[0] = GetGpuWindowHorizontalBounds(GPU_WINDOW_0);
    out->pad[1] = GetGpuWindowHorizontalBounds(GPU_WINDOW_1);
    (void)vcount;
}


void DrawFrame(uint16_t *pixels)
{
    int i;
    int scanlineCount = DISPLAY_HEIGHT;
    (void)pixels;
    sFrameWeatherIdentity = IsDisplayedFieldPaletteWeatherIdentity();
#ifdef PERF_PROFILE_LOG
    if (sFrameWeatherIdentity)
        gPerfDrawStats.weatherIdFrames++;
#endif
    const bool8 gbaView = sGbaSizedFrameView;
    const bool8 gbaZoom = gbaView && sGbaZoomedFrameView;

    if (gbaView)
        scanlineCount = GBA_DISPLAY_HEIGHT;

    bool midFrameIntr = HasMidFrameGraphicsIntr();
    struct FrameRenderState frameState;
    bool runHblankDma = true;
    if (!midFrameIntr)
    {
        InitFrameRenderState(&frameState, &sScanlineData);
        runHblankDma = HasEnabledDma(DMA_HBLANK);
    }

    for (i = 0; i < scanlineCount; i++)
    {
        REG_VCOUNT = i;
        if ((REG_DISPSTAT & DISPSTAT_VCOUNT_INTR) && ((REG_DISPSTAT >> 8) & 0xFF) == REG_VCOUNT)
        {
            REG_DISPSTAT |= INTR_FLAG_VCOUNT;
            gIntrTable[0]();
        }

        uint16_t backdropColor = midFrameIntr ? ComputeBackdropColor() : frameState.backdropColor;

        CaptureGpuScanlineState((uint16_t)i, &gGpuScanlineStates[i], backdropColor, gbaView, gbaZoom);

        if (midFrameIntr || runHblankDma || (REG_DISPSTAT & DISPSTAT_HBLANK_INTR))
        {
#ifdef PERF_PROFILE_LOG
            uint64_t tDma0 = SDL_GetPerformanceCounter();
#endif
            REG_DISPSTAT |= INTR_FLAG_HBLANK;

            if (midFrameIntr || runHblankDma)
                RunDMAs(DMA_HBLANK);

            if (REG_DISPSTAT & DISPSTAT_HBLANK_INTR)
                gIntrTable[3]();

            REG_DISPSTAT &= ~INTR_FLAG_HBLANK;
#ifdef PERF_PROFILE_LOG
            gPerfDrawStats.dmaTicks += SDL_GetPerformanceCounter() - tDma0;
#endif
        }
        REG_DISPSTAT &= ~INTR_FLAG_VCOUNT;
    }

    memcpy(gGpuSnapshotVram, (const void *)VRAM_, VRAM_SIZE);
    memcpy(gGpuSnapshotPltt, (const void *)PLTT, PLTT_SIZE);
    memcpy(gGpuSnapshotOam, (const void *)OAM, OAM_SIZE);
    FillGpuOamHandles(gGpuSnapshotOamHandles);
    memcpy(gGpuSnapshotOamMatrices, gPublishedOamMatrices, 512);
    gGpuSnapshotValid = true;
}

#endif // PLATFORM_VULKAN
