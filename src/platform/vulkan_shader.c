#include "platform/vulkan_shader.h"

#include <stdio.h>
#include <string.h>

#include <SDL2/SDL.h>

#ifdef __SWITCH__
#include <errno.h>
#include <pwd.h>
#include <switch.h>
#include <unistd.h>
#endif

#ifdef USE_LIBRASHADER
#define LIBRA_RUNTIME_VULKAN
#include "librashader.h"

#ifdef __SWITCH__
uint32_t __getrandom_v03_custom(void *dest, size_t len)
{
    randomGet(dest, len);
    return 0;
}

ssize_t getrandom(void *buf, size_t buflen, unsigned int flags)
{
    (void)flags;
    randomGet(buf, buflen);
    return (ssize_t)buflen;
}

long sysconf(int name)
{
    (void)name;
    return 4096;
}

uid_t getuid(void)
{
    return 0;
}

int getpwuid_r(uid_t uid, struct passwd *pwd, char *buf, size_t buflen, struct passwd **result)
{
    (void)uid;
    (void)pwd;
    (void)buf;
    (void)buflen;
    if (result != NULL)
        *result = NULL;
    return ENOENT;
}

ssize_t pread(int fd, void *buf, size_t count, off_t offset)
{
    off_t saved = lseek(fd, 0, SEEK_CUR);
    if (saved == (off_t)-1)
        return -1;
    if (lseek(fd, offset, SEEK_SET) == (off_t)-1)
        return -1;
    ssize_t n = read(fd, buf, count);
    int err = errno;
    lseek(fd, saved, SEEK_SET);
    errno = err;
    return n;
}

ssize_t pwrite(int fd, const void *buf, size_t count, off_t offset)
{
    off_t saved = lseek(fd, 0, SEEK_CUR);
    if (saved == (off_t)-1)
        return -1;
    if (lseek(fd, offset, SEEK_SET) == (off_t)-1)
        return -1;
    ssize_t n = write(fd, buf, count);
    int err = errno;
    lseek(fd, saved, SEEK_SET);
    errno = err;
    return n;
}
#endif

static struct
{
    char presetPath[1024];
    libra_vk_filter_chain_t chain;
    size_t frameCount;
    bool active;
} sShader;

static void BuildPresetPathFromArgv0(const char *argv0, char *out, size_t outSize)
{
    if (argv0 != NULL && argv0[0] != '\0')
    {
#ifdef __SWITCH__
        if (strncmp(argv0, "sdmc:/", 6) == 0)
            argv0 += 5;
#endif
        const char *slash = strrchr(argv0, '/');
        const char *backslash = strrchr(argv0, '\\');
        const char *sep = slash;
        if (backslash != NULL && (sep == NULL || backslash > sep))
            sep = backslash;

        if (sep != NULL)
        {
            size_t dirLen = (size_t)(sep - argv0 + 1);
            if (dirLen + strlen("shader.slangp") + 1 <= outSize)
            {
                memcpy(out, argv0, dirLen);
                strcpy(out + dirLen, "shader.slangp");
                return;
            }
        }
    }
    snprintf(out, outSize, "shader.slangp");
}

void VulkanShader_SetExecutablePath(const char *argv0)
{
#ifdef __SWITCH__
    BuildPresetPathFromArgv0(argv0, sShader.presetPath, sizeof(sShader.presetPath));
#else
    char *basePath = SDL_GetBasePath();
    if (basePath != NULL)
    {
        snprintf(sShader.presetPath, sizeof(sShader.presetPath), "%sshader.slangp", basePath);
        SDL_free(basePath);
        return;
    }
    BuildPresetPathFromArgv0(argv0, sShader.presetPath, sizeof(sShader.presetPath));
#endif
}

static void ReportLibraError(const char *context, libra_error_t err)
{
    fprintf(stderr, "librashader: %s failed: ", context);
    libra_error_print(err);
    libra_error_free(&err);
}

bool VulkanShader_Init(VkInstance instance, VkPhysicalDevice physicalDevice,
                       VkDevice device, VkQueue queue)
{
    VulkanShader_Shutdown();

    if (sShader.presetPath[0] == '\0')
        VulkanShader_SetExecutablePath(NULL);

    FILE *probe = fopen(sShader.presetPath, "rb");
    if (probe == NULL)
        return false;
    fclose(probe);

    libra_shader_preset_t preset = NULL;
    libra_error_t err = libra_preset_create_with_options(sShader.presetPath, NULL, NULL, &preset);
    if (err != NULL)
    {
        ReportLibraError("libra_preset_create_with_options", err);
        return false;
    }

    struct libra_device_vk_t vkDev = {
        .physical_device = physicalDevice,
        .instance = instance,
        .device = device,
        .queue = queue,
        .entry = vkGetInstanceProcAddr,
    };
    struct filter_chain_vk_opt_t opt = {
        .version = LIBRASHADER_CURRENT_VERSION,
        .frames_in_flight = 2,
        .force_no_mipmaps = false,
        .use_dynamic_rendering = false,
#ifdef __SWITCH__
        .disable_cache = true,
#else
        .disable_cache = false,
#endif
    };

    err = libra_vk_filter_chain_create(&preset, vkDev, &opt, &sShader.chain);
    if (err != NULL)
    {
        ReportLibraError("libra_vk_filter_chain_create", err);
        if (preset != NULL)
            libra_preset_free(&preset);
        sShader.chain = NULL;
        return false;
    }

    sShader.frameCount = 0;
    sShader.active = true;
    fprintf(stderr, "librashader: loaded %s\n", sShader.presetPath);
    return true;
}

void VulkanShader_Shutdown(void)
{
    if (sShader.chain != NULL)
        libra_vk_filter_chain_free(&sShader.chain);
    sShader.chain = NULL;
    sShader.frameCount = 0;
    sShader.active = false;
}

bool VulkanShader_IsActive(void)
{
    return sShader.active;
}

bool VulkanShader_RenderFrame(VkCommandBuffer commandBuffer,
                              VkImage srcImage, VkFormat srcFormat,
                              uint32_t srcWidth, uint32_t srcHeight,
                              VkImage dstImage, VkFormat dstFormat,
                              uint32_t dstWidth, uint32_t dstHeight,
                              float vpX, float vpY,
                              uint32_t vpWidth, uint32_t vpHeight)
{
    if (!sShader.active || sShader.chain == NULL)
        return false;

    struct libra_image_vk_t src = {
        .handle = srcImage,
        .format = srcFormat,
        .width = srcWidth,
        .height = srcHeight,
    };
    struct libra_image_vk_t dst = {
        .handle = dstImage,
        .format = dstFormat,
        .width = dstWidth,
        .height = dstHeight,
    };
    struct libra_viewport_t viewport = {
        .x = vpX,
        .y = vpY,
        .width = vpWidth,
        .height = vpHeight,
    };
    struct frame_vk_opt_t opt = {
        .version = LIBRASHADER_CURRENT_VERSION,
        .clear_history = false,
        .frame_direction = 1,
        .rotation = 0,
        .total_subframes = 1,
        .current_subframe = 1,
        .aspect_ratio = 0.0f,
        .frames_per_second = 60.0f,
        .frametime_delta = 0,
        .color_space = 0,
        .brightness_nits = 200.0f,
        .expand_gamut = 0,
    };

    libra_error_t err = libra_vk_filter_chain_frame(&sShader.chain, commandBuffer,
                                                    sShader.frameCount++,
                                                    src, dst, &viewport, NULL, &opt);
    if (err != NULL)
    {
        ReportLibraError("libra_vk_filter_chain_frame", err);
        return false;
    }
    return true;
}

#else

void VulkanShader_SetExecutablePath(const char *argv0)
{
    (void)argv0;
}

bool VulkanShader_Init(VkInstance instance, VkPhysicalDevice physicalDevice,
                       VkDevice device, VkQueue queue)
{
    (void)instance;
    (void)physicalDevice;
    (void)device;
    (void)queue;
    return false;
}

void VulkanShader_Shutdown(void)
{
}

bool VulkanShader_IsActive(void)
{
    return false;
}

bool VulkanShader_RenderFrame(VkCommandBuffer commandBuffer,
                              VkImage srcImage, VkFormat srcFormat,
                              uint32_t srcWidth, uint32_t srcHeight,
                              VkImage dstImage, VkFormat dstFormat,
                              uint32_t dstWidth, uint32_t dstHeight,
                              float vpX, float vpY,
                              uint32_t vpWidth, uint32_t vpHeight)
{
    (void)commandBuffer;
    (void)srcImage;
    (void)srcFormat;
    (void)srcWidth;
    (void)srcHeight;
    (void)dstImage;
    (void)dstFormat;
    (void)dstWidth;
    (void)dstHeight;
    (void)vpX;
    (void)vpY;
    (void)vpWidth;
    (void)vpHeight;
    return false;
}

#endif
