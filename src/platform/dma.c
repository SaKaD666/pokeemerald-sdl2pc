#ifdef PORTABLE
#include "global.h"
#include "platform/dma.h"
#ifdef PLATFORM_SDL2
#include "bg.h"
#include "sprite.h"
#endif

struct DMATransfer {
    union {
        const void *src;
        const u16 *src16;
        const u32 *src32;
    };
    union {
        volatile void *dst;
        vu16 *dst16;
        vu32 *dst32;
    };
    u32 size;
    u16 control;
} DMAList[DMA_COUNT];

struct DMATransfer DMASet[DMA_COUNT];

#ifdef PLATFORM_SDL2
static void InvalidateDmaDestination(const struct DMATransfer *dma)
{
    uintptr_t start = (uintptr_t)dma->dst;
    u32 unit = (dma->control & DMA_32BIT) ? 4 : 2;
    u32 units = dma->size;

    if (units == 0)
        return;

    switch (dma->control & DMA_DEST_MASK)
    {
    case DMA_DEST_DEC:
        start -= (units - 1) * unit;
        break;
    case DMA_DEST_FIXED:
        units = 1;
        break;
    }

    InvalidateBgTilemapRamRange((void *)start, units * unit);
    InvalidateBgTilemapVramRange((void *)start, units * unit);
    InvalidateOamResourceHandles((void *)start, units * unit);
}
#endif

bool8 HasEnabledDma(u32 type)
{
    for (int dmaNum = 0; dmaNum < DMA_COUNT; dmaNum++)
    {
        const struct DMATransfer *dma = &DMAList[dmaNum];
        u32 dmaCntReg = (&REG_DMA0CNT)[dmaNum * 3];
        if (((dmaCntReg >> 16) & DMA_ENABLE) && (dma->control & DMA_ENABLE)
         && (((dma->control & DMA_START_MASK) >> 12) == type))
            return TRUE;
    }
    return FALSE;
}

void RunDMAs(u32 type)
{
    for (int dmaNum = 0; dmaNum < DMA_COUNT; dmaNum++)
    {
        struct DMATransfer *dma = &DMAList[dmaNum];
        u32 dmaCntReg = (&REG_DMA0CNT)[dmaNum * 3];
        if (!((dmaCntReg >> 16) & DMA_ENABLE))
        {
            dma->control &= ~DMA_ENABLE;
        }
        
        if ( (dma->control & DMA_ENABLE) &&
           (((dma->control & DMA_START_MASK) >> 12) == type))
        {
#ifdef PLATFORM_SDL2
            InvalidateDmaDestination(dma);
#endif
            //printf("DMA%d src=%p, dest=%p, control=%d\n", dmaNum, dma->src, dma->dst, dma->control);
            u16 destMode = dma->control & DMA_DEST_MASK;
            u16 srcMode = dma->control & DMA_SRC_MASK;
            if (srcMode == DMA_SRC_INC && (destMode == DMA_DEST_INC || destMode == DMA_DEST_RELOAD))
            {
                u32 unit = (dma->control & DMA_32BIT) ? 4 : 2;
                size_t bytes = (size_t)dma->size * unit;
                memcpy((void *)dma->dst, dma->src, bytes);
                dma->src = (const u8 *)dma->src + bytes;
                dma->dst = (volatile u8 *)dma->dst + bytes;
            }
            else
            for (int i = 0; i < (dma->size); i++)
            {
                if ((dma->control) & DMA_32BIT)
                     *dma->dst32 = *dma->src32;
                else *dma->dst16 = *dma->src16;

                // process destination pointer changes
                if (((dma->control) & DMA_DEST_MASK) == DMA_DEST_INC)
                {
                    if ((dma->control) & DMA_32BIT)
                            dma->dst32++;
                    else    dma->dst16++;
                }
                else if (((dma->control) & DMA_DEST_MASK) == DMA_DEST_DEC)
                {
                    if ((dma->control) & DMA_32BIT)
                            dma->dst32--;
                    else    dma->dst16--;
                }
                else if (((dma->control) & DMA_DEST_MASK) == DMA_DEST_RELOAD) // TODO
                {
                    if ((dma->control) & DMA_32BIT)
                            dma->dst32++;
                    else    dma->dst16++;
                }

                // process source pointer changes
                if (((dma->control) & DMA_SRC_MASK) == DMA_SRC_INC)
                {
                    if ((dma->control) & DMA_32BIT)
                            dma->src32++;
                    else    dma->src16++;
                }
                else if (((dma->control) & DMA_SRC_MASK) == DMA_SRC_DEC)
                {
                    if ((dma->control) & DMA_32BIT)
                            dma->src32--;
                    else    dma->src16--;
                }
            }

            if (dma->control & DMA_REPEAT)
            {
                dma->size = ((&REG_DMA0CNT)[dmaNum * 3] & 0x1FFFF);
                if (((dma->control) & DMA_DEST_MASK) == DMA_DEST_RELOAD)
                {
                    dma->dst = DMASet[dmaNum].dst;
                }
            }
            else
            {
                dma->control &= ~DMA_ENABLE;
            }
        }
    }
}

void DmaSet(int dmaNum, const void *src, volatile void *dest, u32 control)
{
    if (dmaNum < 0 || dmaNum >= DMA_COUNT)
    {
        fprintf(stderr, "DmaSet with invalid DMA number: dmaNum=%d, src=%p, dest=%p, control=%d\n", dmaNum, src, (void *)dest, control);
        return;
    }

    struct DMATransfer *dma = &DMASet[dmaNum];
    dma->src = src;
    dma->dst = dest;
    dma->size = control & 0x1ffff;
    dma->control = control >> 16;
    
    (&REG_DMA0CNT)[dmaNum * 3] = control;

    dma = &DMAList[dmaNum];
    dma->src = src;
    dma->dst = dest;
    dma->size = control & 0x1ffff;
    dma->control = control >> 16;

    RunDMAs(DMA_NOW);
}
#endif //PORTABLE
