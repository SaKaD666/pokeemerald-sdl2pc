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

void *Alloc(u32 size);
void *AllocZeroed(u32 size);
void Free(void *pointer);
u32 GetAllocatedBlockSize(const void *pointer);
void InitHeap(void *heapStart, u32 heapSize);

#ifdef BOTIS_DEBUG_TOOLS
void HeapDebug_Dump(void *filePtr);
#endif

#endif // GUARD_ALLOC_H
