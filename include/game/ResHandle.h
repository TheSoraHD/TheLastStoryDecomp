#ifndef GAME_RESHANDLE_H
#define GAME_RESHANDLE_H

#include "atn/Mindows_unk.h"

// inferred: the debug menu (atn::Mindows_unk, lbl_8087EF10): fn_8008937C adds a folder to its root
// (atn/MindowsCommon.h), fn_800897D8 removes it again

#define RESHANDLE_ASSERT_UNK(x) ((void)0)
#define RESHANDLE_ASSERT10_UNK(x) RESHANDLE_ASSERT_UNK(x); RESHANDLE_ASSERT_UNK(x); RESHANDLE_ASSERT_UNK(x); RESHANDLE_ASSERT_UNK(x); RESHANDLE_ASSERT_UNK(x); RESHANDLE_ASSERT_UNK(x); RESHANDLE_ASSERT_UNK(x); RESHANDLE_ASSERT_UNK(x); RESHANDLE_ASSERT_UNK(x); RESHANDLE_ASSERT_UNK(x)

// inferred: owning handle to a debug menu folder (atn::Model::m210, debug menu group)
struct ResHandle {
    // inferred: 38 empty asserts: the LastCocoonChrysalis constructor (0x80452710) calls this
    // constructor out of line and is over the inline budget (docs/inlining.md, R3) with 38 or more;
    // NewTitleTask's constructor (0x80531F44) is over it with 39
    ResHandle() : mRes(0) {
        RESHANDLE_ASSERT10_UNK(mRes == 0);
        RESHANDLE_ASSERT10_UNK(mRes == 0);
        RESHANDLE_ASSERT10_UNK(mRes == 0);
        RESHANDLE_ASSERT_UNK(mRes == 0);
        RESHANDLE_ASSERT_UNK(mRes == 0);
        RESHANDLE_ASSERT_UNK(mRes == 0);
        RESHANDLE_ASSERT_UNK(mRes == 0);
        RESHANDLE_ASSERT_UNK(mRes == 0);
        RESHANDLE_ASSERT_UNK(mRes == 0);
        RESHANDLE_ASSERT_UNK(mRes == 0);
        RESHANDLE_ASSERT_UNK(mRes == 0);
    }
    ~ResHandle() {
        if (mRes != 0 && lbl_8087EF10 != 0) {
            lbl_8087EF10->fn_800897D8(mRes);
        }
    }
    atn::MindowsFolder* Load(const char* name) {
        if (mRes == 0 && lbl_8087EF10 != 0) {
            mRes = lbl_8087EF10->mRoot.fn_8008937C(name);
            return mRes;
        }
        return 0;
    }
    atn::MindowsFolder* mRes;
};

#endif
