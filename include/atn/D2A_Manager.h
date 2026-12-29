#ifndef ATN_D2A_MANAGER_H
#define ATN_D2A_MANAGER_H

#include "atn/Task.h"
#include "atn/Texture_unk.h"
#include "atn/D2A_MessageTable_unk.h"

struct D2A_IconRect_unk;

namespace atn {

class D2A_Task;
class ID2A_TaskInstance;

// inferred from __vt__Q23atn11D2A_Manager (0x80782B10); allocated with 0x1B0 bytes; singleton lbl_8087F138
class D2A_Manager : public Task {
public:
    atn::Texture_unk* fn_801F1098(int, int);
    void fn_801F10E0(int, const D2A_IconRect_unk*, float);
    D2A_Manager(Task* parent);
    virtual ~D2A_Manager();
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();

    Texture_unk mTextures[3][2];   // 0x48: inferred: window textures
    D2A_MessageTable_unk mTexts;   // 0x168
    D2A_Task* mIcons[10];          // 0x180: icon layouts
    D2A_Task* mCurrent;            // 0x1A8: inferred: d2anime task being updated (atn/D2A_Task.cpp)
    ID2A_TaskInstance* mInstance;  // 0x1AC: inferred: layout task being updated (D2A_TaskInstanceBase)
};

} // namespace atn

extern "C" atn::D2A_Manager* lbl_8087F138; // inferred: the instance

extern "C" atn::D2A_Manager* fn_801F0D80(atn::Task* parent); // inferred: creates the instance

// inferred: text with icon tags ("$x"): width of the tag that starts after the '$' `c` (it is skipped; -1 without one), of a
// text and of an icon
extern "C" float fn_801F1418(wchar_t c, const wchar_t** text, float size);
extern "C" float fn_801F14FC(const wchar_t* text, float size, int arg, int font, float spacing);
extern "C" float fn_801F1E7C(int icon, float size);

#endif
