// inferred: engine memory manager (atn::SmallAllocator<N> pools, five atn::DLAllocator heaps and
// the global operators new/delete). The file starts at 0x80081E54 (the MEMAllocator callbacks,
// atn::MemoryManager::Instance and the constructor are outside the split); names invented except
// atn::MemoryManager::Instance/Free (RSO).
#include "IAllocator.h"
#include "atn/DLAllocator.h"
#include "atn/MemoryManager.h"

// inferred: explicit instantiation; without it ~SmallAllocator<6> inlines the manager constructor
template atn::SmallAllocator<6>::SmallAllocator(const SmallPoolConfig_unk*);

extern "C" void OSLockMutex(OSMutex_unk* mutex);
extern "C" void OSUnlockMutex(OSMutex_unk* mutex);
extern "C" void* OSGetMEM1ArenaHi();
extern "C" void* OSGetMEM1ArenaLo();
extern "C" void* OSGetMEM2ArenaHi();
extern "C" void* OSGetMEM2ArenaLo();



// inferred: locks the manager mutex while in scope
struct MemoryLock_unk {
    MemoryLock_unk(atn::MemoryManager* mgr) {
        mMutex = mgr->mUseMutex != 0 ? &mgr->mMutex : 0;
        if (mMutex != 0) {
            OSLockMutex(mMutex);
        }
    }
    ~MemoryLock_unk() {
        if (mMutex != 0) {
            OSUnlockMutex(mMutex);
        }
    }
    OSMutex_unk* mMutex;
};

extern "C" void* fn_80081E54(void* allocator, unsigned long size);
extern "C" void fn_800820BC(void* allocator, void* p);
extern "C" void* fn_80082260(void* allocator, unsigned long size);

static const atn::SmallPoolConfig_unk sSmall8Config[8] = {
    {4, 0x100}, {8, 0x80}, {0x10, 0x200}, {0x20, 0x400}, {0x30, 0x100}, {0x40, 0x80}, {0x50, 0x40}, {0x60, 0x80},
};
static const atn::SmallPoolConfig_unk sSmall6Config[6] = {
    {4, 1}, {8, 1}, {0x10, 1}, {0x20, 1}, {0x30, 1}, {0x40, 1},
};

// inferred: MEMAllocator callbacks (MEM1, free, MEM2)
extern "C" void* fn_80081E54(void* allocator, unsigned long size) {
    return (atn::MemoryManager::Instance())->fn_800838B8(size, 0x20, (MemoryTag)0, "", "", 0);
}

extern "C" void fn_800820BC(void* allocator, void* p) {
    atn::MemoryManager::Instance()->Free(p);
}

extern "C" void* fn_80082260(void* allocator, unsigned long size) {
    return atn::MemoryManager::Instance()->AllocFromMem2(size, 0x20, (MemoryTag)0, "", "", 0, 0);
}

// inferred: allocation hooks of the C library
extern "C" void* __sys_alloc(unsigned long size) {
    atn::MemoryManager* mgr = atn::MemoryManager::Instance();
    return mgr->fn_800832AC(size, mgr->mAlign, 0);
}

extern "C" void __sys_free(void* p) {
    atn::MemoryManager::Instance()->Free(p);
}

atn::MemoryManager* atn::MemoryManager::Instance() {
    static atn::MemoryManager sInstance;
    return &sInstance;
}

atn::MemoryManager::MemoryManager()
    : mMode(0), mAlign(0x20), mSmall8(sSmall8Config), mSmall6(sSmall6Config), mUseMutex(0) {
    fn_80082CAC();
}



static MEMAllocatorFunc_unk sMem1Func = {fn_80081E54, fn_800820BC};
static MEMAllocatorFunc_unk sMem2Func = {fn_80082260, fn_800820BC};

// NONMATCHING: 85.6% (logica comparada con audit/emu.py 2026-12-23) - register allocation (the original uses r25-r31 and shares r31 between the
// arena end and the buffer pointer)
// inferred: lays out the heaps in the arenas and the small allocators
void atn::MemoryManager::fn_80082CAC() {
    unsigned char* hi = (unsigned char*)OSGetMEM1ArenaHi();
    unsigned char* lo = (unsigned char*)OSGetMEM1ArenaLo();
    unsigned long size = hi - lo;
    this->mMatrix.fn_80084EE8(lo, 0x100000, "MatrixBuffers");
    this->mMem1.fn_80084EE8(lo + 0x100000, size - 0x100000, "MEM1");
    hi = (unsigned char*)OSGetMEM2ArenaHi();
    lo = (unsigned char*)OSGetMEM2ArenaLo();
    size = hi - lo;
    if (size > 0x4000000) {
        unsigned long mem2 = size - 0x4100000;
        this->mMem2.fn_80084EE8(lo, mem2, "MEM2");
        lo += mem2;
        this->mOverflow.fn_80084EE8(lo + 0x200000, size - mem2 - 0x200000, "Overflow");
        this->mMindows.fn_80084EE8(lo, 0x200000, "Mindows");
    } else {
        this->mMem2.fn_80084EE8(lo, size, "MEM2");
    }
    this->mSdk[0].mFunc = &sMem1Func;
    this->mSdk[0].mHeap = 0;
    this->mSdk[0].mParam1 = 0;
    this->mSdk[0].mParam2 = 0;
    this->mSdk[1].mFunc = &sMem1Func;
    this->mSdk[1].mHeap = 0;
    this->mSdk[1].mParam1 = 0;
    this->mSdk[1].mParam2 = 0;
    this->mSdk[2].mFunc = &sMem2Func;
    this->mSdk[2].mHeap = 0;
    this->mSdk[2].mParam1 = 0;
    this->mSdk[2].mParam2 = 0;

    this->mSmall8.Setup_unk(((IAllocator*)&this->mMem1)->vf0C(this->mSmall8.GetSize_unk(), 0x20, 0, "SMA1"));
    this->mSmall6.Setup_unk(((IAllocator*)&this->mMem2)->vf0C(this->mSmall6.GetSize_unk(), 0x20, 0, "SMA2"));
}

// inferred: allocates size bytes; heap 0xD/0xE/9 select a heap, small blocks go to the pools
void* atn::MemoryManager::fn_800832AC(unsigned long size, unsigned long align, int heap) {
    MemoryLock_unk lock(this);
    if (heap == 0xD) {
        return ((IAllocator*)&this->mOverflow)->vf0C(size, align, heap, "");
    }
    if (heap == 0xE) {
        void* mindows = ((IAllocator*)&this->mMindows)->vf0C(size, align, heap, "");
        return mindows;
    }
    void* p;
    if (this->mMode == 0 && size <= 0x60 && this->mSmall8.m04 != 0) {
        p = ((IAllocator*)&this->mSmall8)->vf0C(size, align, heap, "");
        if (p != 0) {
            return p;
        }
        if (size <= 0x40 && this->mSmall6.m04 != 0) {
            p = ((IAllocator*)&this->mSmall6)->vf0C(size, align, heap, "");
            if (p != 0) {
                return p;
            }
        }
    } else if (this->mMode == 1 && size <= 0x40 && this->mSmall6.m04 != 0) {
        p = ((IAllocator*)&this->mSmall6)->vf0C(size, align, heap, "");
        if (p != 0) {
            return p;
        }
    }
    if (heap == 9) {
        p = ((IAllocator*)&this->mMatrix)->vf0C(size, align, heap, "");
    } else if (this->mMode == 0) {
        p = ((IAllocator*)&this->mMem1)->vf0C(size, align, heap, "");
        if (p == 0) {
            p = ((IAllocator*)&this->mMem2)->vf0C(size, align, heap, "");
            if (p == 0) {
                p = ((IAllocator*)&this->mOverflow)->vf0C(size, align, heap, "");
            }
        }
    } else {
        p = ((IAllocator*)&this->mMem2)->vf0C(size, align, heap, "");
        if (p == 0) {
            p = ((IAllocator*)&this->mOverflow)->vf0C(size, align, heap, "");
        }
    }
    return p;
}

namespace atn {

// inferred: takes the block `bit` of the word: the pool of the word, its address and the counts of the pool. An
// inline function: its locals get their registers (r5-r8, 0x800836A8) before those of vf0C. Name invented.
template <int N>
static inline void* TakeBlock_unk(SmallAllocator<N>* self, const SmallPoolConfig_unk* const& config, unsigned int* word,
                                  int bit) {
    unsigned long group = word - self->mPools[0].mBitmap;
    int pool = 0;
    for (; group >= config[pool].mCount; pool++) {
        group -= config[pool].mCount;
    }
    SmallPool_unk& p = self->mPools[pool];
    unsigned long blockSize = config[pool].mSize;
    void* ret = p.mBase + bit * blockSize + group * (blockSize << 5);
    p.mUsed++;
    p.mPeak = p.mPeak > p.mUsed ? p.mPeak : p.mUsed;
    return ret;
}

template <int N>
void* SmallAllocator<N>::vf0C(unsigned long size, unsigned long align, int heap, const char* name) {
    const SmallPoolConfig_unk* config = mConfig;
    while (config->mSize < size) {
        config++;
    }
    int index = config - mConfig;
    unsigned int* word = mPools[index].mBitmap;
    unsigned int* end = mPools[mCount - 1].mBitmap + mConfig[mCount - 1].mCount;
    for (; word != end; word++) {
        unsigned int bits = *word;
        if (bits != 0xFFFFFFFF) {
            for (int bit = 0; bit < 32; bit++) {
                unsigned int mask = 1 << bit;
                if ((mask & bits) != mask) {
                    *word |= mask;
                    // inferred: written through a reference: a variable of vf0C behind `bit` (mConfig in r10
                    // and bit in r9: 0x8008368C, 0x800836BC)
                    const SmallPoolConfig_unk* first;
                    const SmallPoolConfig_unk*& configs = first;
                    configs = mConfig;
                    return TakeBlock_unk(this, configs, word, bit);
                }
            }
        }
    }
    return 0;
}

} // namespace atn

// inferred: allocation with the default alignment
void* atn::MemoryManager::fn_800838AC(unsigned long size, MemoryTag heap, const char* name, const char* file, int line) {
    return fn_800832AC(size, this->mAlign, heap);
}

// inferred: allocation from MEM1 (heap 9: matrix buffers), then Overflow or MEM2
void* atn::MemoryManager::fn_800838B8(unsigned long size, unsigned long align, MemoryTag heap, const char* name, const char* file, int line) {
    MemoryLock_unk lock(this);
    void* p;
    if (heap == 9) {
        p = ((IAllocator*)&this->mMatrix)->vf0C(size, align, heap, name);
    } else {
        p = ((IAllocator*)&this->mMem1)->vf0C(size, align, heap, name);
    }
    if (p == 0) {
        if (this->mOverflow.fn_80084FA0() != 0) {
            p = ((IAllocator*)&this->mOverflow)->vf0C(size, align, heap, name);
        } else {
            p = ((IAllocator*)&this->mMem2)->vf0C(size, align, heap, name);
        }
    }
    return p;
}

// inferred: allocation from MEM2, then Overflow
void* atn::MemoryManager::AllocFromMem2(unsigned long size, unsigned long align, MemoryTag heap, const char* name,
                                        const char* file, int line, int mayFail) {
    void* p;
    {
        MemoryLock_unk lock(this);
        p = ((IAllocator*)&mMem2)->vf0C(size, align, heap, name);
        if (p == 0) {
            p = ((IAllocator*)&mOverflow)->vf0C(size, align, heap, name);
        }
    }
    if (mayFail != 0 && p == 0) {
        return 0;
    }
    return p;
}

// inferred: true when p is inside the area of the allocator
static inline bool MemoryContains_unk(IAllocator* allocator, void* p) {
    bool ret = false;
    if (p >= allocator->vf18() && p <= allocator->vf14()) {
        ret = true;
    }
    return ret;
}

// inferred: frees p in the allocator that owns it
void atn::MemoryManager::Free(void* p) {
    if (p == 0) {
        return;
    }
    MemoryLock_unk lock(this);
    if (MemoryContains_unk(&mSmall8, p)) {
        mSmall8.vf10(p);
    } else if (MemoryContains_unk(&mSmall6, p)) {
        mSmall6.vf10(p);
    } else if (MemoryContains_unk(&mMem1, p)) {
        mMem1.vf10(p);
    } else if (MemoryContains_unk(&mMatrix, p)) {
        mMatrix.vf10(p);
    } else if (MemoryContains_unk(&mMem2, p)) {
        mMem2.vf10(p);
    } else if (MemoryContains_unk(&mOverflow, p)) {
        mOverflow.vf10(p);
    } else if (MemoryContains_unk(&mMindows, p)) {
        mMindows.vf10(p);
    }
}

namespace atn {

template <int N>
void SmallAllocator<N>::vf10(void* p) {
    for (int i = mCount - 1; i >= 0; i--) {
        if (mPools[i].mBase <= p) {
            SmallPool_unk& pool = mPools[i];
            int block = ((unsigned char*)p - pool.mBase) / mConfig[i].mSize;
            pool.mBitmap[block / 32] &= ~(1 << (block % 32));
            pool.mUsed--;
            return;
        }
    }
}

} // namespace atn

#include "atn/MemoryMode_unk.h"

MemoryMode_unk::MemoryMode_unk(int mode, unsigned long align) {
    atn::MemoryManager* mgr = atn::MemoryManager::Instance();
    mgr->mMode = mode;
    mgr->mAlign = align;
}

// NONMATCHING: 42.5% - the operator delete part inlines the manager constructor (see __dl__FPv)
MemoryMode_unk::~MemoryMode_unk() {
    atn::MemoryManager* mgr = atn::MemoryManager::Instance();
    mgr->mMode = 0;
    mgr->mAlign = 0x20;
}

void* operator new(__msl_size_t size, MemoryTag heap, const char* name, const char* file, int line) {
    atn::MemoryManager* mgr = atn::MemoryManager::Instance();
    return mgr->fn_800832AC(size, mgr->mAlign, heap);
}

void* operator new(__msl_size_t size) {
    atn::MemoryManager* mgr = atn::MemoryManager::Instance();
    return mgr->fn_800832AC(size, mgr->mAlign, 0);
}

// NONMATCHING: 0% (structure) - the original calls the manager constructor fn_80082970 out of
// line inside the inlined MemoryManager::Instance; ours inlines it like operator new does. The constructor,
// MemoryManager::Instance, the destructors and operator delete call each other (a cycle), and the order in
// which MWCC resolves it decides which copies get the constructor inlined.
void operator delete(void* p) {
    atn::MemoryManager::Instance()->Free(p);
}

void* operator new[](__msl_size_t size, MemoryTag heap, const char* name, const char* file, int line) {
    atn::MemoryManager* mgr = atn::MemoryManager::Instance();
    return mgr->fn_800832AC(size, mgr->mAlign, heap);
}

// inferred: array allocation with an explicit alignment
extern "C" void* fn_800848B4(unsigned long size, unsigned long align, int heap, const char* name, const char* file,
                             int line) {
    return (atn::MemoryManager::Instance())->fn_800832AC(size, align, heap);
}

void* operator new[](__msl_size_t size) {
    atn::MemoryManager* mgr = atn::MemoryManager::Instance();
    return mgr->fn_800832AC(size, mgr->mAlign, 0);
}

void operator delete[](void* p) {
    atn::MemoryManager::Instance()->Free(p);
}

