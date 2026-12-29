#include "atn/EfpHandle_unk.h"
#include "atn/ResLoader_unk.h"
#include "atn/SwapDesc_unk.h"

// Loaders of the effect resources (atn::EffFile: LH_Effect, EfpFile: LH_Efp) and the byte
// swapper of the effect files. Name of the file invented.

extern "C" int fn_802386FC(void* res, int frames); // inferred: (EffectRes_unk.cpp)

#include "atn/EffectManager.h"

#include "std/ios_init.h"


// The 16-bit values are read and written as short (with unsigned short MWCC uses lhzu) and the 64-bit result is a double
// (codegen: its two words stay on the stack, 0x802373B4 and 0x8023740C, although nobody reads them).
// inferred: swaps `data` in place following `desc`; returns the size processed
extern "C" int fn_802371BC(unsigned char* data, const SwapDesc_unk* desc) {
    int size = 0;
    if (desc != 0) {
        for (; desc->mType != -1; desc++) {
            int count = desc->mCount;
            switch (desc->mType) {
            case 0:
                data += count;
                size += count;
                break;
            case 1:
                while (count-- > 0) {
                    unsigned short v = *(short*)data;
                    *(short*)data = ((v & 0xFF) << 8) | ((v & 0xFF00) >> 8);
                    size += 2;
                    data += 2;
                }
                break;
            case 2:
                while (count-- > 0) {
                    int v = *(int*)data;
                    *(int*)data = ((v & 0xFF) << 24) | ((v & 0xFF00) << 8) | ((v & 0xFF0000) >> 8) | ((v & 0xFF000000) >> 24);
                    size += 4;
                    data += 4;
                }
                break;
            case 3:
                while (count-- > 0) {
                    unsigned long long v = *(unsigned long long*)data;
                    double r;
                    *(unsigned long long*)&r = (v >> 56) | (v << 56) |
                        ((v >> 8) & 0x00000000FF000000ULL) | ((v << 8) & 0x000000FF00000000ULL) |
                        ((v >> 24) & 0x0000000000FF0000ULL) | ((v << 24) & 0x0000FF0000000000ULL) |
                        ((v >> 40) & 0x000000000000FF00ULL) | ((v << 40) & 0x00FF000000000000ULL);
                    *(unsigned long long*)data = *(unsigned long long*)&r;
                    size += 8;
                    data += 8;
                }
                break;
            case 4:
                for (int i = 0; i < count; i++) {
                    int n = fn_802371BC(data, desc->mSub);
                    data += n;
                    size += n;
                }
                break;
            }
        }
    }
    return size;
}

atn::EffFile::EffFile() : mResource(0) {}

atn::EffFile::~EffFile() {
    Destroy();
}

void atn::EffFile::LoadRequest(const char* path) {
    Destroy();
    mLoader.vf0C(path);
}

int atn::EffFile::IsLoading() {
    if (mLoader.fn_80473F50()) {
        return 1;
    }
    if (mResource == 0) {
        mResource = mLoader.fn_804738C4();
    }
    return 0;
}

void atn::EffFile::Destroy() {
    if (mResource != 0) {
        if (lbl_8087F3C0 != 0) {
            lbl_8087F3C0->fn_8023A2A8(this);
        }
        mLoader.fn_80473F88();
        mResource = 0;
    }
}

// inferred: (atn::EffFile) length of the effect played for `frames` frames, 0 without resource
int atn::EffFile::fn_80237784(int frames) {
    if (this->mResource != 0) {
        return fn_802386FC(this->mResource, frames);
    }
    return 0;
}

// inferred: (atn::EffFile) field 0x38 of the effect resource
int atn::EffFile::fn_8023779C() {
    if (this->mResource != 0) {
        return ((int*)this->mResource)[0x38 / 4];
    }
    return 0;
}

namespace atn {

EfpFile::EfpFile() : mResource(0) {}

void EfpFile::LoadRequest(const char* path) {
    mLoader.vf0C(path);
}

void EfpFile::Destroy() {
    if (mResource != 0) {
        if (lbl_8087F3C0 != 0) {
            lbl_8087F3C0->fn_8023A340(this);
        }
        mLoader.fn_80473F88();
        mResource = 0;
    }
}

int EfpFile::IsLoading() {
    if (mLoader.fn_80473F50() == 0) {
        mResource = (EfpData_unk*)mLoader.fn_80473C20();
        return 0;
    }
    return 1;
}

} // namespace atn

// inferred: number of loops of the effect (field 0x0C of the efp resource), 0 without resource
int atn::EfpFile::fn_802378C4() {
    if (this->mResource != 0) {
        return ((int*)this->mResource)[0x0C / 4];
    }
    return 0;
}
