#ifndef ATN_FRAMECALLBACKS_UNK_H
#define ATN_FRAMECALLBACKS_UNK_H

#include "atn/Array_unk.h"
#include <boost/function.hpp>

// codegen: list of per-frame callbacks (global at 0x8087EE94, created and filled by game/main, also run by
// atn::LoadHandle and atn::AudioDevice while they wait). Add_unk is the weak copy 0x8047AEBC: the body of
// SimpleVector::push_back one inline level down, with the callback by value (game/main fn_8047A4C8 calls it with bl
// and expands everything else; a by-value parameter with a destructor is never inlined). Names invented.
struct FrameCallbacks_unk : public atn::SimpleVector<boost::function<void()> > {
    void Add_unk(boost::function<void()> callback) { push_back(callback); }
};

extern "C" FrameCallbacks_unk* lbl_8087EE94;

// inferred: calls every per-frame callback (name invented)
static inline void CallAll_unk(FrameCallbacks_unk* callbacks) {
    for (unsigned int i = 0; i < callbacks->size(); i++) {
        (*callbacks)[i]();
    }
}

#endif
