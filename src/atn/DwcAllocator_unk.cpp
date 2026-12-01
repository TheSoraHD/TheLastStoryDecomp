// inferred: heap of the DWC (Nintendo Wi-Fi Connection) library: a 1 MB atn::DLAllocator taken from
// the engine memory manager, with the alloc/free callbacks given to the SDK. Name invented.
#include "IAllocator.h"
#include "atn/net/Manager.h"
#include "atn/DLAllocator.h"
#include "atn/MemoryManager.h"
#include "atn/Memory.h"




// inferred: network manager (its mutex: lock 0x80509A88, unlock 0x80509A90)
extern "C" atn::net::Manager* lbl_8087F628;

IAllocator* lbl_8087F878;

extern "C" void fn_8050D3E8() {
    atn::MemoryManager* mgr = atn::MemoryManager::Instance();
    mgr->mUseMutex = 1;
    lbl_8087F878 = (IAllocator*)new ((MemoryTag)5, "", "", 0) atn::DLAllocator;
    void* base = atn::MemoryManager::Instance()->AllocFromMem2(0x100000, 0x20, (MemoryTag)5, "", "", 0, 0);
    ((atn::DLAllocator*)lbl_8087F878)->fn_80084EE8(base, 0x100000, "DwcAllocator");
}

extern "C" void fn_8050D484() {
    atn::MemoryManager* mgr = atn::MemoryManager::Instance();
    mgr->mUseMutex = 0;
    void* base = lbl_8087F878->vf18();
    atn::MemoryManager::Instance()->Free(base);
    delete lbl_8087F878;
    lbl_8087F878 = 0;
}

// inferred: DWCAllocEx(name, size, align)
extern "C" void* fn_8050D500(int name, unsigned long size, int align) {
    lbl_8087F628->fn_80509A88();
    void* p = lbl_8087F878->vf0C(size, align, 5, "DWCAlloc");
    lbl_8087F628->fn_80509A90();
    if (p == 0) {
        p = atn::MemoryManager::Instance()->AllocFromMem2(size, align, (MemoryTag)5, "", "", 0, 0);
    }
    return p;
}

// inferred: DWCFreeEx(name, ptr, size)
extern "C" void fn_8050D5B8(int name, void* p, unsigned long size) {
    if (p != 0) {
        if (lbl_8087F878->Contains_unk(p)) {
            lbl_8087F628->fn_80509A88();
            lbl_8087F878->vf10(p);
            lbl_8087F628->fn_80509A90();
        } else {
            atn::MemoryManager::Instance()->Free(p);
        }
    }
}

// inferred: alloc callback of another library (32-byte aligned)
extern "C" void* fn_8050D67C(int arg, unsigned long size) {
    lbl_8087F628->fn_80509A88();
    void* p = lbl_8087F878->vf0C(size, 0x20, 5, "DWCAlloc");
    lbl_8087F628->fn_80509A90();
    if (p == 0) {
        p = atn::MemoryManager::Instance()->AllocFromMem2(size, 0x20, (MemoryTag)5, "", "", 0, 0);
    }
    return p;
}

// inferred: free callback of the same library
extern "C" void fn_8050D728(int arg, void* p, long) {
    if (p != 0) {
        if (lbl_8087F878->Contains_unk(p)) {
            lbl_8087F628->fn_80509A88();
            lbl_8087F878->vf10(p);
            lbl_8087F628->fn_80509A90();
        } else {
            atn::MemoryManager::Instance()->Free(p);
        }
    }
}
