#ifndef GAME_MENUCOMMONTASK_H
#define GAME_MENUCOMMONTASK_H

#include "atn/D2A_Common.h"
#include "atn/Task.h"
#include "atn/SoundRef.h"
#include "math/Color4f_unk.h"
#include "math/Vec.h"
#include "game/ResHandle.h"
#include "string.h"

extern "C" const wchar_t* fn_80116FC0(int a, int id); // inferred: system text

// inferred: reference of a system text (the arguments of fn_80116FC0)
struct MenuTextRef_unk {
    int mKind;
    int mId;
};
extern "C" const wchar_t* fn_80116EB8(const MenuTextRef_unk* ref); // inferred: text of a reference

namespace atn {
class D2A_Common;
struct Color;
} // namespace atn

// inferred: fixed text buffer (name invented)
struct MenuText_unk {
    MenuText_unk() {}
    char mText[0x40];
};

// inferred: 0x48-byte entry of the array at 0xA0 (class unknown)
struct MenuCommonEntry_unk {
    MenuCommonEntry_unk() {} // inferred: cleared by MenuCommonEntries_unk and MenuCommonNewEntry_unk
    int m00;
    int m04;
    MenuText_unk m08;
};

// inferred: the entries, cleared by the constructor (inlined in the one of MenuCommonTask; name invented)
struct MenuCommonEntries_unk {
    MenuCommonEntries_unk();
    MenuCommonEntry_unk mData[4];
};

// inferred: d2anime task (made by fn_801F3FF8); the units that use its members include atn/D2A_Task.h
namespace atn {
class D2A_Task;
}
typedef atn::D2A_Task MenuD2A_unk;

// inferred: layout anime task of the menus (made by D2A_TaskInstanceBase<32, 8>::Create; full class in
// atn/D2A_TaskInstanceC.h)
namespace atn {
template <int N, int M>
class D2A_TaskInstanceBase;
}
typedef atn::D2A_TaskInstanceBase<32, 8> MenuLayout_unk;

// inferred: cursor task (made by fn_80202A6C); only the members used here
struct MenuCursor_unk : public atn::Task {
    unsigned char m48[0x104 - 0x48];
    unsigned int m104_hi : 8;
    unsigned int mActive : 1; // inferred: 0x800000 of the flags at 0x104
    unsigned int m104_lo : 23;
};

// inferred from __vt__14MenuCommonTask (0x807907DC): shared parts of the camp menus (info windows, cursors)
class MenuCommonTask : public atn::Task {
public:
    void fn_804A53D4(const void*, const char*, const atn::D2A_DrawRect*, int);
    void fn_804A55FC(const void*, const char*, const atn::D2A_DrawRect*, int);
    void fn_804A5E40(int, atn::Vector3, int);
    static MenuCommonTask* fn_804A29C4(atn::Task* parent); // inferred: creates the instance
    MenuCommonTask(atn::Task* parent); // 0x804A2A34
    virtual ~MenuCommonTask();         // 0x804A2C98
    virtual int vf0C();                // 0x804A2D2C
    virtual void vf10();               // 0x804A3228
    virtual void vf14();               // 0x804A3438
    void fn_804A2F98(); // inferred: hides everything
    void fn_804A2FBC(); // inferred: resets everything
    void fn_804A313C(); // inferred: resets the info windows
    // inferred: info bar helpers (were extern "C" with the menu as first argument)
    float fn_804A4264();
    float fn_804A4280();
    void fn_804A5B9C(int, const char*);
    void fn_804A5CD8(float);
    void fn_804A5D34(int, const wchar_t*, const wchar_t*, const wchar_t*);
    void fn_804A65A0(const wchar_t*);
    void fn_804A4300(const wchar_t*);
    void fn_804A62C8(int, int);
    void fn_804A7DD4(int);
    void fn_804A3C24(const wchar_t*, int);
    void fn_804A5824(atn::D2A_Task*, const char*, int);
    void ResetInfo_unk(); // inferred: inline body of fn_804A313C (name invented)
    void fn_804A660C(void* anime, atn::D2A_Common* a, atn::Color* b, void* c); // inferred: event of a d2anime
    void fn_804A71F0(void* layout, atn::D2A_Common* a, atn::Color* b, void* c); // inferred: event of a layout anime
    // inferred: places the next 3D cursor at `mtx` and adds an entry with `id` (in m00; fn_804A5160: in m04)
    void fn_804A4EEC(atn::Task* id, const char* name, const atn::Matrix3x4& mtx, int end, float x, float y, float w,
                     float h, float z);
    void fn_804A5160(atn::Task* id, const char* name, const atn::Matrix3x4& mtx, int end, float x, float y, float w,
                     float h, float z);

    void fn_804A4294(const wchar_t* text); // inferred: shows a warning in the info window (camp_info.d2a)
    // inferred: shows a system text as a warning (inlined in game/CosEditPalette_unk.cpp, which reads
    // sInstance before the text)
    void ShowWarning_unk(int id) { fn_804A4294(fn_80116FC0(1, id)); }

    static MenuCommonTask* sInstance;

    int m48;
    int m4C;
    MenuD2A_unk* m50; // inferred: camp_info.d2a
    int m54;
    MenuD2A_unk* m58; // inferred: camp_info6.d2a
    int m5C;
    MenuD2A_unk* m60; // inferred: camp_info.d2a
    int m64;
    int m68;
    MenuD2A_unk* m6C; // inferred: camp_info2.d2a
    MenuD2A_unk* m70; // inferred: camp_cursor.d2a
    int m74;
    MenuCursor_unk* m78[4]; // inferred: cursors
    int m88;
    MenuLayout_unk* m8C[4]; // inferred: cursors
    int m9C;                       // inferred: number of entries
    MenuCommonEntries_unk mA0;
    int m1C0;
    int m1C4;
    MenuD2A_unk* m1C8; // inferred: camp_info_bar.d2a
    int m1CC;
    int m1D0[2];
    MenuD2A_unk* m1D8[2]; // inferred: ui_abtn_reaction_opcl.d2a
    MenuD2A_unk* m1E0[2]; // inferred: ui_abtn_reaction_loop.d2a
    ResHandle m1E8;     // inferred: debug menu group
    atn::Vector2_unk m1EC; // inferred: "EquipFace Ofs" (copied as a pair by CostumeEditChara::vf10)
    atn::Vector2_unk m1F4; // inferred: "EquipFace Scl"
    float m1FC;         // inferred: "4:3 Desc Ofs"
};

extern "C" atn::SoundRef fn_80117228(int id); // inferred: plays a system sound

// inferred: helpers of the menus (game/MenuCommonTask.cpp): play an anime with the menu callback, move the cursor
// of a list, place its scroll bar
extern "C" void fn_804A39EC(MenuD2A_unk* anime, int arg1, int repeat, float frame, float speed);
extern "C" void fn_804A3A68(MenuLayout_unk* layout, int arg1, int repeat, float frame, float speed);
extern "C" void fn_804A3AF0(MenuD2A_unk* anime, int arg1, int repeat, float frame, float speed);
extern "C" void fn_804A3B60(MenuLayout_unk* layout, int arg1, int repeat, float frame, float speed);
extern "C" void fn_804A3BD4(atn::D2A_Common* element, atn::D2A_DrawColor* color, void* outlineColor);
extern "C" void fn_804A436C(int* cursor, int count, int arg2, int wrap, int sound);
extern "C" void fn_804A4494(int* cursor, int* top, int count, int page, int arg4, int sound);
extern "C" void fn_804A4738(MenuD2A_unk* anime, int pos, int count, int page);
extern "C" void fn_804A473C(MenuD2A_unk* anime, int pos, int count, int page);
extern "C" void fn_804A4930(MenuLayout_unk* layout, int pos, int count, int page);
extern "C" void fn_804A4934(MenuLayout_unk* layout, int pos, int count, int page);

// inferred: colours of the menu texts, 0 to 255 (game/MenuCommon_unk.cpp; names keep the address)
extern "C" Color4f_unk lbl_807C7898;
extern "C" Color4f_unk lbl_807C78A8;
extern "C" Color4f_unk lbl_807C78B8;
extern "C" Color4f_unk lbl_807C78C8;

struct ItemParamEntry_unk;
struct CharaIdEntry_unk;
extern "C" int fn_80117214(int index); // inferred: palette slot of a colour index
extern "C" int fn_8011728C(int category, ItemParamEntry_unk* item); // inferred: the category `category` takes the item
extern "C" const char* fn_80117200(int stat);
extern "C" const wchar_t* fn_8011745C(int category); // inferred: name of a sort category
extern "C" const wchar_t* fn_801170C8(int kind, int id, const wchar_t* arg); // inferred: formatted message text
extern "C" void fn_804A4AEC(MenuD2A_unk* menuAnime, CharaIdEntry_unk* item, int cols, int rows); // inferred: name pane size
extern "C" void fn_804A4CE4(MenuLayout_unk* layout, int id, int cols, int rows); // inferred: sets the face of a member

#endif
