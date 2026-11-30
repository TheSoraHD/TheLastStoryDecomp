#ifndef GAME_RESHANDLE_H
#define GAME_RESHANDLE_H

#include "atn/Mindows_unk.h"

// inferred: the debug menu (atn::Mindows_unk, lbl_8087EF10): fn_8008937C adds a folder to its root
// (atn/MindowsCommon.h), fn_800897D8 removes it again
extern "C" void* fn_8008937C(void* folder, const char* name);
extern "C" void fn_800897D8(atn::Mindows_unk* menu, void* item);

// inferred: owning handle to a debug menu folder (atn::Model::m210, debug menu group)
struct ResHandle {
    ResHandle() : mRes(0) {}
    ~ResHandle() {
        if (mRes != 0 && lbl_8087EF10 != 0) {
            fn_800897D8(lbl_8087EF10, mRes);
        }
    }
    void* Load(const char* name) {
        if (mRes == 0 && lbl_8087EF10 != 0) {
            mRes = fn_8008937C(&lbl_8087EF10->mRoot, name);
            return mRes;
        }
        return 0;
    }
    void* mRes;
};

#endif
