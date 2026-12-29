#include "atn/EffectLoader_unk.h"
#include "atn/EffectDesc_unk.h"
#include "atn/EffectFileEntry_unk.h"
#include "atn/EffectRes_unk.h"
#include "atn/SwapDesc_unk.h"
#include "atn/Memory.h"
#include "atn/DebugMessages_unk.h"
#include <string.h>

// Loader of the effect resources (.eff files, big endian with offsets relative to the file):
// byte swap, relocation, unit conversion and the default flags of old versions. Name of the file
// invented (its pool has "old eff version!").



// inferred: byte reverse of a 32-bit value (the stores of it are compiled as stwbrx)
#define SWAPB_UNK(v) (((v) >> 24) | (((v) >> 8) & 0xFF00) | (((v) << 8) & 0xFF0000) | (((v) << 24) & 0xFF000000))

// inferred: swap descriptions of the parts of the file
static SwapDesc_unk sHeaderDesc[] = {{0, 4, 0}, {2, 8, 0}, {0, 4, 0}, {2, 2, 0}, {2, 2, 0}, {2, 2, 0}, {-1, 0, 0}};
static SwapDesc_unk sEmitterSubDesc[] = {{2, 4, 0}, {2, 4, 0}, {2, 4, 0}, {2, 4, 0}, {2, 4, 0}, {-1, 0, 0}};
static SwapDesc_unk sEmitterDesc[] = {{0, 0x40, 0}, {2, 1, 0},  {2, 10, 0}, {2, 14, 0}, {2, 15, 0},
                                      {2, 15, 0},   {2, 15, 0}, {2, 15, 0}, {4, 1, sEmitterSubDesc},
                                      {2, 5, 0},    {2, 15, 0}, {2, 3, 0},  {2, 7, 0},  {2, 4, 0},
                                      {-1, 0, 0}};
static SwapDesc_unk sTextureSubDesc[] = {{0, 0x100, 0}, {2, 1, 0}, {2, 1, 0}, {-1, 0, 0}};
static SwapDesc_unk sTextureDesc[] = {{4, 1, sTextureSubDesc}, {2, 12, 0}, {-1, 0, 0}};
static SwapDesc_unk sDefSubDesc[] = {{2, 1, 0}, {2, 3, 0}, {2, 2, 0}, {2, 4, 0}, {2, 4, 0}, {-1, 0, 0}};
static SwapDesc_unk sDefDesc[] = {{2, 1, 0}, {0, 0x20, 0}, {2, 1, 0}, {2, 1, 0}, {4, 4, sDefSubDesc}, {-1, 0, 0}};
static SwapDesc_unk sWordDesc[] = {{2, 1, 0}, {-1, 0, 0}};
static SwapDesc_unk sKeyDesc[] = {{2, 2, 0}, {-1, 0, 0}};

// inferred: header of the file (offsets relative to the start)
struct EffectFileHeader_unk {
    unsigned char m00[4];
    unsigned int mVersion;   // 0x04
    unsigned char m08[4];
    unsigned int mCount;     // 0x0C: emitters
    unsigned int mTextureCount; // 0x10
    unsigned int mTextures;  // 0x14
    unsigned int mEmitters;  // 0x18
    unsigned int mDefCount;  // 0x1C
    unsigned int mDefs;      // 0x20
    unsigned char m24[4];
    unsigned int mEmitterFlags;  // 0x28
    unsigned int mEmitterCurves; // 0x2C
    unsigned int mEmitterEnabled; // 0x30
    unsigned int mDefEnabled;    // 0x34
    unsigned int mDefFlags;      // 0x38
    unsigned int mDefCurves;     // 0x3C
    unsigned int m40;            // 0x40: version > 0x23
    unsigned int m44;
};

// inferred: degrees to radians and colors to 0..1 (curves included)
extern "C" void fn_80238808(EffectAnimData_unk* res) {
    for (unsigned int i = 0; i < res->mCount; i++) {
        EffectParam_unk* em = &res->mParams[i];
        em->mE0.x = 0.017453292f * em->mE0.x;
        em->mE0.y = 0.017453292f * em->mE0.y;
        em->mE0.z = 0.017453292f * em->mE0.z;
        em->m110 = 0.017453292f * em->m110;
        em->m114 = 0.017453292f * em->m114;
        em->m118 = 0.017453292f * em->m118;
        em->mF8 = 0.017453292f * em->mF8;
        em->mFC = 0.017453292f * em->mFC;
        em->m100 = 0.017453292f * em->m100;
        for (unsigned int c = 15; c <= 17; c++) {
            EffectKey_unk* keys = res->mEmitters[i].mCurves[c].mKeys;
            unsigned int n = res->mEmitters[i].mCurves[c].mCount;
            for (unsigned int k = 0; k < n; k++) {
                keys[k].mValue = 0.017453292f * keys[k].mValue;
            }
        }
        em->m1F8.x = 0.017453292f * em->m1F8.x;
        em->m1F8.y = 0.017453292f * em->m1F8.y;
        em->m1F8.z = 0.017453292f * em->m1F8.z;
        em->m228 = 0.017453292f * em->m228;
        em->m22C = 0.017453292f * em->m22C;
        em->m230 = 0.017453292f * em->m230;
        em->m210 = 0.017453292f * em->m210;
        em->m214 = 0.017453292f * em->m214;
        em->m218 = 0.017453292f * em->m218;
        for (unsigned int c = 19; c <= 21; c++) {
            EffectKey_unk* keys = res->mEmitters[i].mCurves[c].mKeys;
            unsigned int n = res->mEmitters[i].mCurves[c].mCount;
            for (unsigned int k = 0; k < n; k++) {
                keys[k].mValue = 0.017453292f * keys[k].mValue;
            }
        }
        em->m194.a /= 255.0f;
        em->m194.r /= 255.0f;
        em->m194.g /= 255.0f;
        em->m194.b /= 255.0f;
        em->m1E0 /= 255.0f;
        em->m1D4 /= 255.0f;
        em->m1D8 /= 255.0f;
        em->m1DC /= 255.0f;
        em->m1C0 /= 255.0f;
        em->m1B4 /= 255.0f;
        em->m1B8 /= 255.0f;
        em->m1BC /= 255.0f;
        for (unsigned int c = 3; c <= 6; c++) {
            EffectKey_unk* keys = res->mEmitters[i].mCurves[c].mKeys;
            unsigned int n = res->mEmitters[i].mCurves[c].mCount;
            for (unsigned int k = 0; k < n; k++) {
                keys[k].mValue /= 255.0f;
            }
        }
    }
}

// inferred: the channels of the emitters left at their default values (old versions compute them)
extern "C" void fn_80238CA0(EffectFileHeader_unk* header, EffectAnimData_unk* res) {
    if (header->mVersion <= 0x23) {
        res->mLocked = new ((MemoryTag)7, "", "", 0) unsigned int[res->mCount];
        for (unsigned int i = 0; i < res->mCount; i++) {
            EffectParam_unk* em = &res->mParams[i];
            res->mLocked[i] = 0;
            if ((res->mAnimFlags[i] & 1) != 1 && 0.0f == em->mBC.x && 0.0f == em->mBC.y && 0.0f == em->mBC.z &&
                1.0f == em->mC8.x && 1.0f == em->mC8.y && 1.0f == em->mC8.z) {
                res->mLocked[i] |= 1;
            }
            if ((res->mAnimFlags[i] & 2) != 2 && 0.0f == em->mF8 && 0.0f == em->mFC && 0.0f == em->m100 &&
                1.0f == em->m104.x && 1.0f == em->m104.y && 1.0f == em->m104.z) {
                res->mLocked[i] |= 2;
            }
            if ((res->mAnimFlags[i] & 4) != 4 && 0.0f == em->m134 && 0.0f == em->m138 &&
                0.0f == em->m13C && 1.0f == em->m140 && 1.0f == em->m144 && 1.0f == em->m148) {
                res->mLocked[i] |= 4;
            }
            if ((res->mAnimFlags[i] & 8) != 8 && em->m240 == 0 && 0.0f == em->m170 && 0.0f == em->m174 &&
                0.0f == em->m178 && 1.0f == em->m17C && 1.0f == em->m180 && 1.0f == em->m184) {
                res->mLocked[i] |= 8;
            }
            if ((res->mAnimFlags[i] & 0x10) != 0x10 && 0.0f == em->m1B4 && 0.0f == em->m1B8 &&
                0.0f == em->m1BC && 0.0f == em->m1C0 && 1.0f == em->m1C4 && 1.0f == em->m1C8 &&
                1.0f == em->m1CC && 1.0f == em->m1D0) {
                res->mLocked[i] |= 0x10;
            }
            if ((res->mAnimFlags[i] & 0x40) != 0x40 && 0.0f == em->m1EC && 1.0f == em->m1F0) {
                res->mLocked[i] |= 0x20;
            }
            if ((res->mAnimFlags[i] & 0x80) != 0x80 && 0.0f == em->m210 && 0.0f == em->m214 &&
                0.0f == em->m218 && 1.0f == em->m21C && 1.0f == em->m220 && 1.0f == em->m224) {
                res->mLocked[i] |= 0x40;
            }
        }
    } else {
        res->mLocked = (unsigned int*)header->m40;
    }
}

// codegen: byte swap of a word (written on the parameter: registers of the original)
static inline unsigned int Swap32_unk(unsigned int v) {
    v = (v << 24) | ((v >> 8) & 0xFF00) | (v >> 24) | ((v << 8) & 0xFF0000);
    return v;
}

static inline void Sp_unk(unsigned int* p) {
    *p = Swap32_unk(*p);
}

// codegen: byte swap in place (the expression in the store: MWCC emits stwbrx)
static inline void SwapStore_unk(unsigned int* p) {
    unsigned int v = *p;
    *p = (v << 24) | ((v >> 8) & 0xFF00) | (v >> 24) | ((v << 8) & 0xFF0000);
}

// inferred: two offsets of the header with the other byte order, turned into addresses
static inline void Relocate2_unk(unsigned int& a, unsigned int& b, void* base) {
    unsigned int v = Swap32_unk(a);
    unsigned int w = Swap32_unk(b);
    a = v + (unsigned int)base;
    b = w + (unsigned int)base;
}

// inferred: builds the resource from the loaded file; 0 for unsupported versions
extern "C" int fn_80239030(EffectFileHeader_unk* header, EffectAnimData_unk* res) {
    fn_802371BC((unsigned char*)header, sHeaderDesc);
    if (header->mVersion < 0x22) {
        return 0;
    }
    if (header->mVersion < 0x24 && lbl_8087EEB8 != 0) {
        lbl_8087EEB8->fn_800697D8("old eff version!");
    }
    res->mVersion = header->mVersion;
    EffectFileEntry_unk* textures = (EffectFileEntry_unk*)(header->mTextures + (unsigned int)header);
    EffectParam_unk* emitters = (EffectParam_unk*)(header->mEmitters + (unsigned int)header);
    EffectDef_unk* defs = (EffectDef_unk*)(header->mDefs + (unsigned int)header);
    header->mEmitterFlags += (unsigned int)header;
    header->mEmitterCurves += (unsigned int)header;
    header->mEmitterEnabled += (unsigned int)header;
    header->mDefEnabled += (unsigned int)header;
    header->mDefFlags += (unsigned int)header;
    header->mDefCurves += (unsigned int)header;
    if (res->mVersion > 0x23) {
        Relocate2_unk(header->m40, header->m44, header);
    }
    res->mParams = emitters;
    for (unsigned int i = 0; i < header->mCount; i++) {
        fn_802371BC((unsigned char*)&res->mParams[i], sEmitterDesc);
    }
    res->mCount = header->mCount;
    res->mEntries = textures;
    for (unsigned int i = 0; i < header->mTextureCount; i++) {
        fn_802371BC((unsigned char*)&res->mEntries[i], sTextureDesc);
        if (header->mVersion <= 0x22) {
            res->mEntries[i].mTexture[0] = 0;
        }
    }
    res->mNumEntries = header->mTextureCount;
    res->mDefs = defs;
    for (unsigned int i = 0; i < header->mDefCount; i++) {
        fn_802371BC((unsigned char*)&res->mDefs[i], sDefDesc);
    }
    res->mParticleDefCount = header->mDefCount;
    res->mAnimFlags = (unsigned int*)header->mEmitterFlags;
    for (unsigned int i = 0; i < res->mCount; i++) {
        fn_802371BC((unsigned char*)&res->mAnimFlags[i], sWordDesc);
    }
    if (res->mVersion <= 0x23) {
        EffectCurve_unk* curve;
        unsigned int* src = (unsigned int*)header->mEmitterCurves;
        res->mEmitters = new ((MemoryTag)7, "", "", 0) EffectEmitterCurves_unk[res->mCount];
        for (unsigned int i = 0; i < res->mCount; i++) {
            for (int c = 0; c < 22; c++) {
                unsigned int n = *src;
                curve = &res->mEmitters[i].mCurves[c];
                curve->mCount = SWAPB_UNK(n);
                src++;
                curve->mKeys = new ((MemoryTag)7, "", "", 0) EffectKey_unk[curve->mCount];
                memcpy(curve->mKeys, src, curve->mCount * sizeof(EffectKey_unk));
                for (unsigned int k = 0; k < curve->mCount; k++) {
                    fn_802371BC((unsigned char*)&curve->mKeys[k], sKeyDesc);
                }
                src += curve->mCount * 2;
            }
        }
    } else {
        EffectCurve_unk* curve;
        res->mEmitters = (EffectEmitterCurves_unk*)header->mEmitterCurves;
        for (unsigned int i = 0; i < res->mCount; i++) {
            for (int c = 0; c < 22; c++) {
                curve = &res->mEmitters[i].mCurves[c];
                SwapStore_unk(&curve->mCount);
                Sp_unk((unsigned int*)&curve->mKeys);
                curve->mKeys = (EffectKey_unk*)((unsigned int)curve->mKeys + (unsigned int)header);
                for (unsigned int k = 0; k < curve->mCount; k++) {
                    fn_802371BC((unsigned char*)&curve->mKeys[k], sKeyDesc);
                }
            }
        }
    }
    res->mDefFlags = (unsigned int*)header->mDefFlags;
    for (unsigned int i = 0; i < res->mParticleDefCount; i++) {
        fn_802371BC((unsigned char*)&res->mDefFlags[i], sWordDesc);
    }
    if (res->mVersion <= 0x23) {
        EffectCurve_unk* curve;
        unsigned int* src = (unsigned int*)header->mDefCurves;
        res->mCurves = new ((MemoryTag)7, "", "", 0) EffectCurves_unk[res->mParticleDefCount];
        for (unsigned int i = 0; i < res->mParticleDefCount; i++) {
            for (int c = 0; c < 13; c++) {
                unsigned int n = *src;
                curve = &res->mCurves[i].mChannels[c];
                curve->mCount = SWAPB_UNK(n);
                src++;
                curve->mKeys = new ((MemoryTag)7, "", "", 0) EffectKey_unk[curve->mCount];
                memcpy(curve->mKeys, src, curve->mCount * sizeof(EffectKey_unk));
                for (unsigned int k = 0; k < curve->mCount; k++) {
                    fn_802371BC((unsigned char*)&curve->mKeys[k], sKeyDesc);
                }
                src += curve->mCount * 2;
            }
        }
    } else {
        EffectCurve_unk* curve;
        res->mCurves = (EffectCurves_unk*)header->mDefCurves;
        for (unsigned int i = 0; i < res->mParticleDefCount; i++) {
            for (int c = 0; c < 13; c++) {
                curve = &res->mCurves[i].mChannels[c];
                SwapStore_unk(&curve->mCount);
                Sp_unk((unsigned int*)&curve->mKeys);
                curve->mKeys = (EffectKey_unk*)((unsigned int)curve->mKeys + (unsigned int)header);
                for (unsigned int k = 0; k < curve->mCount; k++) {
                    fn_802371BC((unsigned char*)&curve->mKeys[k], sKeyDesc);
                }
            }
        }
    }
    res->mEmitterOn = (int*)header->mEmitterEnabled;
    res->mParticleOn = (int*)header->mDefEnabled;
    for (unsigned int i = 0; i < res->mCount; i++) {
        res->mEmitterOn[i] = ((int*)header->mEmitterEnabled)[i] != 0;
    }
    for (unsigned int i = 0; i < res->mParticleDefCount; i++) {
        res->mParticleOn[i] = ((int*)header->mDefEnabled)[i] != 0;
    }
    if (res->mVersion <= 0x23) {
        res->mResources = new ((MemoryTag)7, "", "", 0) void*[res->mNumEntries];
    } else {
        res->mResources = (void**)header->m44;
    }
    res->mLength = fn_802386FC(res, 0);
    fn_80238808(res);
    fn_80238CA0(header, res);
    return 1;
}

// inferred: releases what fn_80239030 allocated for old versions
extern "C" void fn_802396A0(EffectAnimData_unk* res) {
    if (res->mVersion <= 0x23) {
        for (unsigned int i = 0; i < res->mCount; i++) {
            for (unsigned int c = 0; c < 22; c++) {
                delete[] res->mEmitters[i].mCurves[c].mKeys;
            }
        }
        delete[] res->mEmitters;
        for (unsigned int i = 0; i < res->mParticleDefCount; i++) {
            for (unsigned int c = 0; c < 13; c++) {
                delete[] res->mCurves[i].mChannels[c].mKeys;
            }
        }
        delete[] res->mCurves;
        if (res->mLocked != 0) {
            delete[] res->mLocked;
        }
        delete[] res->mResources;
    }
}

// codegen: a tail call that passes the four sizes of main through r3-r6 unchanged
extern "C" void fn_80239794(int strips, int models, int buf, int verts) {
    fn_80234A8C(strips, models, buf, verts);
}
