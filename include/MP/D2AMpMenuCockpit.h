#ifndef MP_D2AMPMENUCOCKPIT_H
#define MP_D2AMPMENUCOCKPIT_H

#include "atn/Task.h"
#include "atn/FixedArray.h"
#include "MP/D2AMpMenu_unk.h"

namespace MP {

// inferred from __vt__Q22MP16D2AMpMenuCockpit (0x80790B78): in-game display of the multiplayer
// mode (start, points, crowns and names over the characters, time)
class D2AMpMenuCockpit : public atn::Task {
public:
    static D2AMpMenuCockpit* fn_804B4C50(atn::Task* parent); // inferred: creates the instance
    D2AMpMenuCockpit(atn::Task* parent);
    virtual ~D2AMpMenuCockpit();
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf1C();
    virtual void vf20();

    void fn_804B50C0(int state);           // inferred: changes the state
    void fn_804B5360();                    // inferred: start animation
    void UpdatePointPos_unk();             // inferred: not inline (its literals are in @stringBase0)
    void fn_804B5B10();                    // inferred: marks over the characters
    void fn_804B6204(int time);            // inferred: shows the remaining time
    void fn_804B671C(int value, int which); // inferred: shows a number
    void fn_804B67E4(int message);         // inferred: shows a message
    void fn_804B691C();                    // inferred: ends the info animes
    void fn_804B6944();                    // inferred: hides everything

    void Add_unk(MpD2A_unk* task) {
        if (m10C_tasks.size() < 0x18) {
            m10C_tasks.push_back(task);
        }
    }
    void SetAll_unk(int arg) {
        for (MpD2A_unk** it = &m10C_tasks[0]; it != &m10C_tasks[m10C_tasks.size()]; it++) {
            if (*it != 0) {
                (*it)->fn_800D246C(arg);
            }
        }
    }

    MpD2A_unk* m48;    // inferred: arena_ready_go_xx.d2a
    MpD2A_unk* m4C;    // inferred: online_point.d2a
    MpD2A_unk* m50[8]; // inferred: icon_crown.d2a
    MpD2A_unk* m70[8]; // inferred: ui_player_name.d2a
    MpD2A_unk* m90;    // inferred: ui_healer_att.d2a
    MpD2A_unk* m94;    // inferred: ui_magician_att.d2a
    MpD2A_unk* m98;    // inferred: ui_mp_info_popup.d2a
    int m9C;           // inferred: state
    int mA0;           // inferred: previous state
    int mA4;
    atn::FixedArray_unk<MpD2A_unk*, 0x18> m10C_tasks; // 0xA8
    int m10C;

    static D2AMpMenuCockpit* sInstance;
    static const int sMessages[8];
};

} // namespace MP

#endif
