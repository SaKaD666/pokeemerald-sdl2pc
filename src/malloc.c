#include <stdlib.h>
#include <string.h>
#include "global.h"
#include "malloc.h"
#ifdef BOTIS_DEBUG_TOOLS
#include <stdio.h>
#include "platform/debug_tools.h"
#endif

#define MALLOC_SYSTEM_ID 0xA3A3A3A3u

enum AllocArena gCurrentAllocArena = ALLOC_ARENA_SCENE;

struct MemBlock
{
    u32 magic;
    u32 size;
    u8 arena;
    u16 line;
    const char *file;
    struct MemBlock *prev;
    struct MemBlock *next;
};

static struct MemBlock *sArenaHeads[2] = { NULL, NULL };

#ifdef BOTIS_DEBUG_TOOLS
static u32 sHeapUsed = 0;
static u32 sHeapPeak = 0;
static u32 sHeapBlocks = 0;
static u32 sHeapPeakBlocks = 0;
static u32 sHeapFailCount = 0;
#endif

static void LinkBlock(struct MemBlock *block)
{
    u8 arena = block->arena;
    block->prev = NULL;
    block->next = sArenaHeads[arena];
    if (sArenaHeads[arena] != NULL)
        sArenaHeads[arena]->prev = block;
    sArenaHeads[arena] = block;
}

static void UnlinkBlock(struct MemBlock *block)
{
    u8 arena = block->arena;
    if (block->prev != NULL)
        block->prev->next = block->next;
    else
        sArenaHeads[arena] = block->next;

    if (block->next != NULL)
        block->next->prev = block->prev;

    block->prev = NULL;
    block->next = NULL;
}

static void *AllocImpl(u32 size, bool8 zeroed, const char *file, u16 line)
{
    u32 alignedSize = (size + 3u) & ~3u;
    struct MemBlock *block = (struct MemBlock *)malloc(sizeof(struct MemBlock) + alignedSize);

    if (block == NULL)
    {
#ifdef BOTIS_DEBUG_TOOLS
        sHeapFailCount++;
        DebugLog("Alloc FAILED size=%u (%s:%u)", size, file != NULL ? file : "?", line);
#endif
        return NULL;
    }

    block->magic = MALLOC_SYSTEM_ID;
    block->size = alignedSize;
    block->arena = (u8)gCurrentAllocArena;
    block->file = file;
    block->line = line;
    LinkBlock(block);

    if (zeroed && alignedSize > 0)
        memset(block + 1, 0, alignedSize);

#ifdef BOTIS_DEBUG_TOOLS
    sHeapUsed += alignedSize;
    if (sHeapUsed > sHeapPeak)
        sHeapPeak = sHeapUsed;
    sHeapBlocks++;
    if (sHeapBlocks > sHeapPeakBlocks)
        sHeapPeakBlocks = sHeapBlocks;
#endif

    return (void *)(block + 1);
}

void InitHeap(void *heapStart, u32 heapSize)
{
    u32 arena;
    (void)heapStart;
    (void)heapSize;

    for (arena = 0; arena < 2; arena++)
    {
        struct MemBlock *pos = sArenaHeads[arena];
        while (pos != NULL)
        {
            struct MemBlock *next = pos->next;
            pos->magic = 0;
            free(pos);
            pos = next;
        }
        sArenaHeads[arena] = NULL;
    }

#ifdef BOTIS_DEBUG_TOOLS
    sHeapUsed = 0;
    sHeapPeak = 0;
    sHeapBlocks = 0;
    sHeapPeakBlocks = 0;
    sHeapFailCount = 0;
#endif
}

#ifdef BOTIS_DEBUG_TOOLS
void *AllocDebug(u32 size, const char *file, u16 line)
{
    return AllocImpl(size, FALSE, file, line);
}

void *AllocZeroedDebug(u32 size, const char *file, u16 line)
{
    return AllocImpl(size, TRUE, file, line);
}
#else
void *Alloc(u32 size)
{
    return AllocImpl(size, FALSE, NULL, 0);
}

void *AllocZeroed(u32 size)
{
    return AllocImpl(size, TRUE, NULL, 0);
}
#endif

void Free(void *pointer)
{
    struct MemBlock *block;

    if (pointer == NULL)
        return;

    block = ((struct MemBlock *)pointer) - 1;
    if (block->magic != MALLOC_SYSTEM_ID)
    {
#ifdef BOTIS_DEBUG_TOOLS
        DebugLog("Free: invalid magic 0x%08X for %p", block->magic, pointer);
#endif
        return;
    }

#ifdef BOTIS_DEBUG_TOOLS
    if (sHeapUsed >= block->size)
        sHeapUsed -= block->size;
    if (sHeapBlocks > 0)
        sHeapBlocks--;
#endif

    UnlinkBlock(block);
    block->magic = 0;
    free(block);
}

u32 GetAllocatedBlockSize(const void *pointer)
{
    const struct MemBlock *block;

    if (pointer == NULL)
        return 0;

    block = ((const struct MemBlock *)pointer) - 1;
    return block->size;
}

bool32 CheckMemBlock(void *pointer)
{
    const struct MemBlock *block;

    if (pointer == NULL)
        return FALSE;

    block = ((const struct MemBlock *)pointer) - 1;
    return block->magic == MALLOC_SYSTEM_ID;
}

bool32 CheckHeap(void)
{
    u32 arena;

    for (arena = 0; arena < 2; arena++)
    {
        struct MemBlock *pos = sArenaHeads[arena];
        while (pos != NULL)
        {
            if (pos->magic != MALLOC_SYSTEM_ID)
                return FALSE;
            pos = pos->next;
        }
    }

    return TRUE;
}

#ifdef BOTIS_DEBUG_TOOLS
void HeapDebug_Dump(void *filePtr)
{
    FILE *f = (FILE *)filePtr;
    struct MemBlock *pos;
    u32 sceneCount = 0, sceneBytes = 0;
    u32 persistCount = 0, persistBytes = 0;

    if (f == NULL)
        return;

    for (pos = sArenaHeads[ALLOC_ARENA_SCENE]; pos != NULL; pos = pos->next)
    {
        sceneCount++;
        sceneBytes += pos->size;
    }
    for (pos = sArenaHeads[ALLOC_ARENA_PERSISTENT]; pos != NULL; pos = pos->next)
    {
        persistCount++;
        persistBytes += pos->size;
    }

    fprintf(f, "Heap(malloc): used=%u peak=%u blocks=%u (peak=%u) scene=%u(%uB) persist=%u(%uB) fails=%u\n",
            sHeapUsed, sHeapPeak, sHeapBlocks, sHeapPeakBlocks,
            sceneCount, sceneBytes, persistCount, persistBytes, sHeapFailCount);
}

void HeapDebug_ReportSceneLeaks(const char *tag)
{
    struct MemBlock *pos = sArenaHeads[ALLOC_ARENA_SCENE];
    u32 count = 0;
    u32 bytes = 0;

    while (pos != NULL)
    {
        count++;
        bytes += pos->size;
        if (count <= 10)
            DebugLog("SceneLeak[%s]: %uB @ %s:%u", tag ? tag : "?", pos->size, pos->file ? pos->file : "?", pos->line);
        pos = pos->next;
    }
    if (count > 0)
        DebugLog("SceneLeak[%s]: total %u blocks (%u bytes)", tag ? tag : "?", count, bytes);
}
#endif
