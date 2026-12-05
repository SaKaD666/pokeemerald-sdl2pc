#ifndef GUARD_GPU_RENDERER_H
#define GUARD_GPU_RENDERER_H

#include <stdbool.h>
#include <stdint.h>

#define GPU_VIEW_FLAG_GBA_VIEW         (1u << 0)
#define GPU_VIEW_FLAG_GBA_ZOOM         (1u << 1)
#define GPU_VIEW_FLAG_WIDE_FIELD_UI    (1u << 2)
#define GPU_VIEW_FLAG_WEATHER_IDENTITY (1u << 3)

/*
 * Per-scanline GBA hardware state for the Vulkan compute renderer.
 * All fields are 32-bit integers (40 u32s = 160 bytes) for exact std430 layout.
 */
struct GpuScanlineState
{
    uint32_t dispcnt;
    uint32_t bgcnt[4];
    uint32_t bghofs[4];
    uint32_t bgvoffs[4];
    int32_t bg2x;
    int32_t bg2y;
    int32_t bg2pa;
    int32_t bg2pb;
    int32_t bg2pc;
    int32_t bg2pd;
    int32_t bg3x;
    int32_t bg3y;
    int32_t bg3pa;
    int32_t bg3pb;
    int32_t bg3pc;
    int32_t bg3pd;
    uint32_t win0h;
    uint32_t win0v;
    uint32_t win1h;
    uint32_t win1v;
    uint32_t winin;
    uint32_t winout;
    uint32_t bldcnt;
    uint32_t bldalpha;
    uint32_t bldy;
    uint32_t mosaic;
    uint32_t backdropColor;
    uint32_t viewFlags;
    uint32_t glowEnabled;
    uint32_t pad[2];
};

extern struct GpuScanlineState gGpuScanlineStates[180];
extern bool gUseGpuComputeRenderer;
extern uint8_t gGpuSnapshotVram[];
extern uint8_t gGpuSnapshotPltt[];
extern uint8_t gGpuSnapshotOam[];
extern uint32_t gGpuSnapshotOamHandles[];
extern uint8_t gGpuSnapshotOamMatrices[];
extern bool gGpuSnapshotValid;

#endif /* GUARD_GPU_RENDERER_H */
