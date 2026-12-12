#include "global.h"
#include "malloc.h"
#ifdef BOTIS_DEBUG_TOOLS
#include <stdio.h>
#include "platform/debug_tools.h"
#endif

static void *sHeapStart;
static u32 sHeapSize;

#ifdef BOTIS_DEBUG_TOOLS
static u32 sHeapUsed;
static u32 sHeapPeak;
static u32 sHeapBlocks;
static u32 sHeapPeakBlocks;
static u32 sHeapFailCount;
#endif


#define MALLOC_SYSTEM_ID 0xA3A3

struct MemBlock {
    // Whether this block is currently allocated.
    bool16 flag;

    // Magic number used for error checking. Should equal MALLOC_SYSTEM_ID.
    u16 magic;

    // Size of the block (not including this header struct).
    u32 size;

    // Previous block pointer. Equals sHeapStart if this is the first block.
    struct MemBlock *prev;

    // Next block pointer. Equals sHeapStart if this is the last block.
    struct MemBlock *next;

    // Data in the memory block. (Arrays of length 0 are a GNU extension.)
    u8 data[0];
};

void PutMemBlockHeader(void *block, struct MemBlock *prev, struct MemBlock *next, u32 size)
{
    struct MemBlock *header = (struct MemBlock *)block;

    header->flag = FALSE;
    header->magic = MALLOC_SYSTEM_ID;
    header->size = size;
    header->prev = prev;
    header->next = next;
}

void PutFirstMemBlockHeader(void *block, u32 size)
{
    PutMemBlockHeader(block, (struct MemBlock *)block, (struct MemBlock *)block, size - sizeof(struct MemBlock));
}

void *AllocInternal(void *heapStart, u32 size)
{
    struct MemBlock *pos = (struct MemBlock *)heapStart;
    struct MemBlock *head = pos;
    struct MemBlock *splitBlock;
    u32 foundBlockSize;

    // Alignment
    if (size & 3)
        size = 4 * ((size / 4) + 1);

    for (;;)
    {
        // Loop through the blocks looking for unused block that's big enough.

        if (!pos->flag)
        {
            foundBlockSize = pos->size;

            if (foundBlockSize >= size)
            {
                if (foundBlockSize - size < 2 * sizeof(struct MemBlock))
                {
                    // The block isn't much bigger than the requested size,
                    // so just use it.
                    pos->flag = TRUE;
                }
                else
                {
                    // The block is significantly bigger than the requested
                    // size, so split the rest into a separate block.
                    foundBlockSize -= sizeof(struct MemBlock);
                    foundBlockSize -= size;

                    splitBlock = (struct MemBlock *)(pos->data + size);

                    pos->flag = TRUE;
                    pos->size = size;

                    PutMemBlockHeader(splitBlock, pos, pos->next, foundBlockSize);

                    pos->next = splitBlock;

                    if (splitBlock->next != head)
                        splitBlock->next->prev = splitBlock;
                }

                #ifdef BOTIS_DEBUG_TOOLS
                sHeapUsed += pos->size;
                if (sHeapUsed > sHeapPeak)
                    sHeapPeak = sHeapUsed;
                sHeapBlocks++;
                if (sHeapBlocks > sHeapPeakBlocks)
                    sHeapPeakBlocks = sHeapBlocks;
                #endif

                return pos->data;
            }
        }

        if (pos->next == head)
        {
            #ifdef BOTIS_DEBUG_TOOLS
            sHeapFailCount++;
            #endif
            return NULL;
        }

        pos = pos->next;
    }
}

void FreeInternal(void *heapStart, void *pointer)
{
    if (pointer)
    {
        struct MemBlock *head = (struct MemBlock *)heapStart;
        struct MemBlock *block = (struct MemBlock *)((u8 *)pointer - sizeof(struct MemBlock));
        #ifdef BOTIS_DEBUG_TOOLS
        if (block->flag)
        {
            sHeapUsed -= block->size;
            sHeapBlocks--;
        }
        #endif
        block->flag = FALSE;

        // If the freed block isn't the last one, merge with the next block
        // if it's not in use.
        if (block->next != head)
        {
            if (!block->next->flag)
            {
                block->size += sizeof(struct MemBlock) + block->next->size;
                block->next->magic = 0;
                block->next = block->next->next;
                if (block->next != head)
                    block->next->prev = block;
            }
        }

        // If the freed block isn't the first one, merge with the previous block
        // if it's not in use.
        if (block != head)
        {
            if (!block->prev->flag)
            {
                block->prev->next = block->next;

                if (block->next != head)
                    block->next->prev = block->prev;

                block->magic = 0;
                block->prev->size += sizeof(struct MemBlock) + block->size;
            }
        }
    }
}

void *AllocZeroedInternal(void *heapStart, u32 size)
{
    void *mem = AllocInternal(heapStart, size);

    if (mem != NULL)
    {
        if (size & 3)
            size = 4 * ((size / 4) + 1);

        CpuFill32(0, mem, size);
    }

    return mem;
}

bool32 CheckMemBlockInternal(void *heapStart, void *pointer)
{
    struct MemBlock *head = (struct MemBlock *)heapStart;
    struct MemBlock *block = (struct MemBlock *)((u8 *)pointer - sizeof(struct MemBlock));

    if (block->magic != MALLOC_SYSTEM_ID)
        return FALSE;

    if (block->next->magic != MALLOC_SYSTEM_ID)
        return FALSE;

    if (block->next != head && block->next->prev != block)
        return FALSE;

    if (block->prev->magic != MALLOC_SYSTEM_ID)
        return FALSE;

    if (block->prev != head && block->prev->next != block)
        return FALSE;

    if (block->next != head && block->next != (struct MemBlock *)(block->data + block->size))
        return FALSE;

    return TRUE;
}

void InitHeap(void *heapStart, u32 heapSize)
{
    sHeapStart = heapStart;
    sHeapSize = heapSize;
    #ifdef BOTIS_DEBUG_TOOLS
    sHeapUsed = 0;
    sHeapPeak = 0;
    sHeapBlocks = 0;
    sHeapPeakBlocks = 0;
    sHeapFailCount = 0;
    #endif
    PutFirstMemBlockHeader(heapStart, heapSize);
}

void *Alloc(u32 size)
{
    void *p = AllocInternal(sHeapStart, size);
    #ifdef BOTIS_DEBUG_TOOLS
    if (p == NULL)
        DebugLog("Alloc FAILED size=%u (used=%u/%u)", size, sHeapUsed, sHeapSize);
    #endif
    return p;
}

void *AllocZeroed(u32 size)
{
    void *p = AllocZeroedInternal(sHeapStart, size);
    #ifdef BOTIS_DEBUG_TOOLS
    if (p == NULL)
        DebugLog("AllocZeroed FAILED size=%u (used=%u/%u)", size, sHeapUsed, sHeapSize);
    #endif
    return p;
}

void Free(void *pointer)
{
    FreeInternal(sHeapStart, pointer);
}

u32 GetAllocatedBlockSize(const void *pointer)
{
    const struct MemBlock *block = (const struct MemBlock *)((const u8 *)pointer - sizeof(*block));

    return block->size;
}

bool32 CheckMemBlock(void *pointer)
{
    return CheckMemBlockInternal(sHeapStart, pointer);
}

bool32 CheckHeap()
{
    struct MemBlock *pos = (struct MemBlock *)sHeapStart;

    do {
        if (!CheckMemBlockInternal(sHeapStart, pos->data))
            return FALSE;
        pos = pos->next;
    } while (pos != (struct MemBlock *)sHeapStart);

    return TRUE;
}

#ifdef BOTIS_DEBUG_TOOLS
void HeapDebug_Dump(void *filePtr)
{
    FILE *f = (FILE *)filePtr;
    struct MemBlock *head = (struct MemBlock *)sHeapStart;
    struct MemBlock *pos = head;
    u32 largestFree = 0;
    u32 freeBlocks = 0;
    u32 usedBlocks = 0;

    if (f == NULL || sHeapStart == NULL)
        return;

    do {
        if (pos->flag)
            usedBlocks++;
        else
        {
            freeBlocks++;
            if (pos->size > largestFree)
                largestFree = pos->size;
        }
        pos = pos->next;
    } while (pos != head);

    fprintf(f, "Heap: used=%u/%u peak=%u blocks=%u (peak=%u, freeBlocks=%u) largestFree=%u fails=%u\n",
            sHeapUsed, sHeapSize, sHeapPeak, usedBlocks, sHeapPeakBlocks, freeBlocks, largestFree, sHeapFailCount);
}
#endif
