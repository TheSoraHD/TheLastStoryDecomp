#ifndef ATN_MEMORYMANAGER_H
#define ATN_MEMORYMANAGER_H

// atn::MemoryManager: engine memory manager (atn::SmallAllocator<N> pools and five atn::DLAllocator
// heaps; code in atn/SmallAllocator_8.cpp). Names from the RSO: Instance, Free, AllocFromMem2; the rest invented.
#include "atn/Memory.h"
#include "atn/DLAllocator.h"
#include "atn/SmallAllocator.h"

// inferred: OSMutex of the SDK (0x18 bytes)
struct OSMutex_unk {
    unsigned int m00[6];
};

// inferred: allocator callbacks of the SDK (MEMAllocator)
struct MEMAllocatorFunc_unk {
    void* (*mAlloc)(void* allocator, unsigned long size);
    void (*mFree)(void* allocator, void* p);
};
struct MEMAllocator_unk {
    const MEMAllocatorFunc_unk* mFunc;
    void* mHeap;
    unsigned long mParam1;
    unsigned long mParam2;
};

namespace atn {

class MemoryManager {
public:
    void fn_80082CAC();
    void* fn_800832AC(unsigned long, unsigned long, int);
    void* fn_800838AC(unsigned long, MemoryTag, const char*, const char*, int);

    MemoryManager();
    ~MemoryManager();                 // 0x80082BE0
    static MemoryManager* Instance(); // 0x800827E0
    void Free(void* p);               // 0x80083AD4
    // inferred: aligned allocation from a heap (atn::ModelBase::fn_8008C950 allocates the skinning matrices)
    void* fn_800838B8(unsigned long size, unsigned long align, MemoryTag tag, const char* name, const char* file, int line);
    // RSO: AllocFromMem2__Q23atn13MemoryManagerFUlUl9MemoryTagPCcPCcii (0x800839EC)
    void* AllocFromMem2(unsigned long size, unsigned long align, MemoryTag tag, const char* name, const char* file,
                        int line, int mayFail);

    // inferred: weak copies 0x803C5FC4/0x803C5FD0 of game/GameScene.cpp (names invented)
    void SetMode_unk(int mode, unsigned long align) {
        mMode = mode;
        mAlign = align;
    }
    void ResetMode_unk() {
        mMode = 0;
        mAlign = 0x20;
    }

    int mMode;                              // 0x000: inferred: 1 = small blocks only from SMA2
    unsigned long mAlign;                   // 0x004
    MEMAllocator_unk mSdk[3];               // 0x008
    atn::SmallAllocator<8> mSmall8;         // 0x038
    atn::SmallAllocator<6> mSmall6;         // 0x0C8
    atn::DLAllocator mMem1;                 // 0x138
    atn::DLAllocator mMem2;                 // 0x150
    atn::DLAllocator mOverflow;             // 0x168
    atn::DLAllocator mMindows;              // 0x180
    atn::DLAllocator mMatrix;               // 0x198
    int mUseMutex;                          // 0x1B0
    OSMutex_unk mMutex;                     // 0x1B4
};

} // namespace atn

#endif
