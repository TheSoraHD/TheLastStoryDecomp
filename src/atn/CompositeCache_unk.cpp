// inferred: cache of composed textures (used by atn::CompositeIntensityTintMulti and atn::Model): an MSL
// std::list of reference counted entries kept in a function-level static. File and class names invented;
// the entry types are in atn/CompositeCache_unk.h.
#include "atn/CompositeCache_unk.h"
#include "atn/Memory.h"
#include "std/list.h"

extern "C" unsigned int fn_800DC6B4(const char* str); // inferred: hash of a string (atn/Util_unk)

namespace atn {



CompositeKey_unk::CompositeKey_unk(const char* base, const CompositeLayerDesc_unk* layers, int count) {
    mHash = fn_800DC6B4(base);
    mCount = count;
    for (int i = 0; i < count; i++) {
        mLayers[i].mHash = fn_800DC6B4(layers->mPath);
        mLayers[i].mColor[0].r = layers->mColor[0].r;
        mLayers[i].mColor[0].g = layers->mColor[0].g;
        mLayers[i].mColor[0].b = layers->mColor[0].b;
        mLayers[i].mColor[0].a = layers->mColor[0].a;
        mLayers[i].mUse[0] = layers->mUse[0];
        mLayers[i].mColor[1].r = layers->mColor[1].r;
        mLayers[i].mColor[1].g = layers->mColor[1].g;
        mLayers[i].mColor[1].b = layers->mColor[1].b;
        mLayers[i].mColor[1].a = layers->mColor[1].a;
        mLayers[i].mUse[1] = layers->mUse[1];
        mLayers[i].mColor[2].r = layers->mColor[2].r;
        mLayers[i].mColor[2].g = layers->mColor[2].g;
        mLayers[i].mColor[2].b = layers->mColor[2].b;
        mLayers[i].mColor[2].a = layers->mColor[2].a;
        mLayers[i].mUse[2] = layers->mUse[2];
        layers++;
    }
}

bool CompositeKey_unk::fn_800D82BC(const CompositeKey_unk& other) const {
    if (mHash == other.mHash && mCount == other.mCount) {
        bool eq = true;
        for (int i = 0; i < mCount; i++) {
            eq = eq && mLayers[i].mHash == other.mLayers[i].mHash;
            for (int j = 0; j < 3; j++) {
                eq = eq && mLayers[i].mUse[j] == other.mLayers[i].mUse[j];
                if (other.mLayers[i].mUse[j] != 0) {
                    bool t = eq && (float)__fabs(mLayers[i].mColor[j].r - other.mLayers[i].mColor[j].r) < 1.1920929e-7f;
                    t = t && (float)__fabs(mLayers[i].mColor[j].g - other.mLayers[i].mColor[j].g) < 1.1920929e-7f;
                    t = t && (float)__fabs(mLayers[i].mColor[j].b - other.mLayers[i].mColor[j].b) < 1.1920929e-7f;
                    eq = t && (float)__fabs(mLayers[i].mColor[j].a - other.mLayers[i].mColor[j].a) < 1.1920929e-7f;
                }
            }
        }
        return eq;
    }
    return false;
}

void CompositeCacheEntry_unk::fn_800D8448() {
    mRefCount++;
}

// inferred: comparison of two iterators taken by value (0x800D8540)
template <class A, class B>
static inline bool IterNe_unk(A a, B b) {
    return a.mNode != b.mNode;
}

// inferred: deletes the entries without references (inlined in 0x800D8458; the member Purge_unk of the
// header stays as it was: changing it renumbers game/GameTask and db/OptionParts_unk)
static inline void PurgeEntries_unk(std::list<CompositeCacheEntry_unk*>& list) {
    std::list<CompositeCacheEntry_unk*>::iterator it(list.begin());
    std::list<CompositeCacheEntry_unk*>::iterator cur;
    while (cur = it, IterNe_unk(it, list.end())) {
        CompositeCacheEntry_unk* entry = *it;
        if (entry->mRefCount == 0) {
            delete entry;
            it = list.erase(cur);
        } else {
            ++it;
        }
    }
}

void CompositeCacheEntry_unk::fn_800D8458() {
    if (--mRefCount == 0) {
        PurgeEntries_unk(CompositeCache_unk::Get_unk().mList);
    }
}

CompositeCache_unk::~CompositeCache_unk() {}

CompositeCacheEntry_unk* CompositeCache_unk::fn_800D8624(const char* base, const CompositeLayerDesc_unk* layers,
                                                         int count) {
    CompositeKey_unk key(base, layers, count);
    for (std::list<CompositeCacheEntry_unk*>::iterator it = mList.begin(); it != mList.end(); ++it) {
        if ((*it)->mKey.fn_800D82BC(key)) {
            return *it;
        }
    }
    return 0;
}

CompositeCacheEntry_unk* CompositeCache_unk::fn_800D8698(const char* base, const CompositeLayerDesc_unk* layers,
                                                         int count) {
    CompositeCacheEntry_unk* entry = new ((MemoryTag)6, "", "", 0) CompositeCacheEntry_unk(base, layers, count);
    mList.push_back(entry);
    return entry;
}

} // namespace atn

// 0x800D87A4-0x800D8894 (handle helpers, color ctor, texture accessors) is not part of this file: they call
// fn_800D8448/fn_800D8458 out of line, so they come from another file (probably atn/CompositeIntensityTintMulti).
