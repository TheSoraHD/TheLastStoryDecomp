#ifndef MP_D2AMPMENURESULT_H
#define MP_D2AMPMENURESULT_H

#include "atn/Task.h"
#include "atn/FixedArray.h"
#include "MP/D2AMpMenu_unk.h"

namespace MP {

// inferred from __vt__Q22MP15D2AMpMenuResult (0x80790EB0): result screen of the multiplayer
class D2AMpMenuResult : public atn::Task {
public:
    static D2AMpMenuResult* fn_804C566C(atn::Task* parent); // inferred: creates the instance
    D2AMpMenuResult(atn::Task* parent);
    virtual ~D2AMpMenuResult();
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf1C();
    virtual void vf20();

    void fn_804C5E1C();          // inferred: opens the result
    void fn_804C5E9C(int state); // inferred: changes the state
    void fn_804C66D0();          // inferred: leaves the previous state
    void fn_804C6888(int); // inferred: the callers pass the time (unused)
    void fn_804C7408();          // inferred: places the rank icon
    void fn_804C76EC();          // inferred: sets the own results
    void fn_804C7C34(int, int, int); // inferred: the callers pass three values (the last two unused)
    void fn_804C7D7C();          // inferred: sets the ranking list
    bool fn_804C8204();
    void fn_804C822C();          // inferred: sets the item list
    static void fn_804C8740();   // inferred: closes the task

    void Add_unk(MpD2A_unk* task) {
        if (mTasks.size() < 0x24) {
            mTasks.push_back(task);
        }
    }
    void SetAll_unk(int arg) {
        for (MpD2A_unk** it = &mTasks[0]; it != &mTasks[mTasks.size()]; it++) {
            if (*it != 0) {
                (*it)->fn_800D246C(arg);
            }
        }
    }

    MpD2A_unk* m48;     // inferred: online_raid_result_base.d2a
    MpD2A_unk* m4C;     // inferred: online_friend_result_base.d2a
    MpD2A_unk* m50;     // inferred: online_battlerank_base.d2a
    MpD2A_unk* m54;     // inferred: online_battlerank2_base.d2a
    MpD2A_unk* m58;     // inferred: online_connect_base.d2a
    MpD2A_unk* m5C[3];  // inferred: online_result.d2a
    MpD2A_unk* m68;     // inferred: arena_timeup_xx.d2a
    MpD2A_unk* m6C[5];  // inferred: arena_win/lose/draw/clear/failed_xx.d2a
    MpD2A_unk* m80[8];  // inferred: online_battlerank_list.d2a
    MpD2A_unk* mA0[8];  // inferred: online_battlerank2_list.d2a
    MpD2A_unk* mC0;     // inferred: online_info_check.d2a
    MpD2A_unk* mC4;     // inferred: online_item_mark.d2a
    MpD2A_unk* mC8;     // inferred: online_rankup_info.d2a
    int mCC[3];
    float mD8[3];
    int mE4; // inferred: state
    int mE8; // inferred: previous state
    int mEC;
    int mF0; // inferred: result
    int mF4;
    int mF8[3];
    unsigned char m104;
    atn::FixedArray_unk<MpD2A_unk*, 0x24> mTasks; // 0x108
    int m19C;
    int m1A0; // inferred: timer
    int m1A4; // inferred: timer

    static D2AMpMenuResult* sInstance;
};

} // namespace MP

#endif
