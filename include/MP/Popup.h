#ifndef MP_POPUP_H
#define MP_POPUP_H

#include "atn/Task.h"
#include "atn/FixedArray.h"
#include "atn/D2A_Task.h"

class GimmickCommon;

namespace MP {


// inferred: one popup slot (0xC bytes); names invented
struct PopupSlot_unk {
    PopupSlot_unk() : mTarget(0), mDist(1.0e16f), mDot(0.0f) {}
    GimmickCommon* mTarget; // inferred: item shown in the slot (a gimmick of type 0x12)
    float mDist;
    float mDot;
};

// inferred: item popups of the multiplayer mode (vtable 0x80792A70); singleton (0x8087F840)
class Popup : public atn::Task {
public:
    static Popup* fn_805012C4(atn::Task* parent); // inferred: creates the instance

    Popup(atn::Task* parent);
    virtual ~Popup();
    virtual int vf0C();
    virtual void vf10();

    atn::FixedArray_unk<atn::D2A_Task*, 4> m48;
    PopupSlot_unk m5C[4];
    int m8C;

    static Popup* sInstance;
};

} // namespace MP

#endif
