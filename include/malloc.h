#ifndef GUARD_ALLOC_H
#define GUARD_ALLOC_H

#define FREE_AND_SET_NULL(ptr)          \
{                                       \
    Free(ptr);                          \
    ptr = NULL;                         \
}

#define TRY_FREE_AND_SET_NULL(ptr) if (ptr != NULL) FREE_AND_SET_NULL(ptr)

#define HEAP_SIZE 0x40000
extern u8 gHeap[HEAP_SIZE];

enum AllocArena
{
    ALLOC_ARENA_SCENE = 0,
    ALLOC_ARENA_PERSISTENT = 1,
};

extern enum AllocArena gCurrentAllocArena;

#ifdef BOTIS_DEBUG_TOOLS
void *AllocDebug(u32 size, const char *file, u16 line);
void *AllocZeroedDebug(u32 size, const char *file, u16 line);
#define Alloc(size) AllocDebug((size), __FILE__, __LINE__)
#define AllocZeroed(size) AllocZeroedDebug((size), __FILE__, __LINE__)
void HeapDebug_Dump(void *filePtr);
void HeapDebug_ReportSceneLeaks(const char *tag);
#else
void *Alloc(u32 size);
void *AllocZeroed(u32 size);
#endif

void Free(void *pointer);
u32 GetAllocatedBlockSize(const void *pointer);
void InitHeap(void *heapStart, u32 heapSize);

#endif // GUARD_ALLOC_H
