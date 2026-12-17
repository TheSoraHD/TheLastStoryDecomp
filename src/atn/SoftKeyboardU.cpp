// MP::SoftKeyboard (RTTI/vtable 0x80792D38): name entry of the multiplayer mode, an on-screen
// keyboard of 4 x 11 keys (atn::SoftKeyboardU at 0xF8) drawn with the online_name_*.d2a animes.
// The boost::bind type names in .rodata give the class and the callback signatures (the callbacks
// take `const Key&` in the original; here Key*, as in include/atn/SoftKeyboardBase.h).
#include "atn/SoftKeyboardU.h"
#include "atn/D2A_Task.h"
#include "MP/SoftKeyboard.h"
#include "game/MenuCommonTask.h"
#include "MP/D2AMpMenu_unk.h"
#include "MP/D2ACommonDialog.h"
#include <boost/bind.hpp>
#include "atn/DrawHelper.h"

extern "C" unsigned long wcslen(const wchar_t* s);
extern "C" wchar_t* wmemcpy(wchar_t* dst, const wchar_t* src, unsigned long n);
extern "C" int rand();
extern "C" int fn_8006BA30(); // inferred: language
extern "C" int fn_800A58D0(void* pad, int port);
extern "C" int fn_804F7F18();


#include "atn/net/Manager.h" // inferred: lbl_8087F628; the name of the local player is mFriendList.mName

#include "atn/TextTable_unk.h"

// inferred: debug drawing (lbl_8087EEB0, see game/CharaTask.cpp)

#include "atn/ptr_string_base.h"


// inferred: characters of the keys for each keyboard layout (QWERTY, AZERTY, QWERTZ); 0x2190
// deletes, 0x2193 confirms, '+' picks a random name, 0 is no key (rows 2 and 3, column 9). Three arrays, not one [3][4][11]: fn_805028D8
// adds 0x58/0xB0 to the common base register before the row and the column (separate objects)
static const wchar_t sKeyChars_unk[4][11] = {
    {L'1', L'2', L'3', L'4', L'5', L'6', L'7', L'8', L'9', L'0', 0x2190},
    {L'Q', L'W', L'E', L'R', L'T', L'Y', L'U', L'I', L'O', L'P', L' '},
    {L'A', L'S', L'D', L'F', L'G', L'H', L'J', L'K', L'L', 0, L'+'},
    {L'Z', L'X', L'C', L'V', L'B', L'N', L'M', L'!', L'?', 0, 0x2193},
};
static const wchar_t sKeyCharsFr_unk[4][11] = {
    {L'1', L'2', L'3', L'4', L'5', L'6', L'7', L'8', L'9', L'0', 0x2190},
    {L'A', L'Z', L'E', L'R', L'T', L'Y', L'U', L'I', L'O', L'P', L' '},
    {L'Q', L'S', L'D', L'F', L'G', L'H', L'J', L'K', L'L', 0, L'+'},
    {L'W', L'X', L'C', L'V', L'B', L'N', L'M', L'!', L'?', 0, 0x2193},
};
static const wchar_t sKeyCharsDe_unk[4][11] = {
    {L'1', L'2', L'3', L'4', L'5', L'6', L'7', L'8', L'9', L'0', 0x2190},
    {L'Q', L'W', L'E', L'R', L'T', L'Z', L'U', L'I', L'O', L'P', L' '},
    {L'A', L'S', L'D', L'F', L'G', L'H', L'J', L'K', L'L', 0, L'+'},
    {L'Y', L'X', L'C', L'V', L'B', L'N', L'M', L'!', L'?', 0, 0x2193},
};

// NOTE: in the original the constructor of MP::SoftKeyboard goes over the inline budget and calls
// out of line this function, the Vector2_unk and key constructors, SoftKeyboardU's constructor,
// fn_80503AB8/fn_80503B04, the seven boost::bind and the seven boost::function constructors (all
// weak copies of this file, 0x805028D8-0x80503B04). The empty asserts (debug build only) of this
// function put it over the budget.
// The original builds the key corners in place (Vector2 constructor on the key) without an
// operator=: not reproduced (tried temporaries, named locals, a corner type with implicit copy).
// inferred: character of a key for the current language
// inferred: sets a 2D vector (weak copy at 0x805030FC, called by the constructor of SoftKeyboard). A free
// function here: a new member in math/Vec.h would renumber the labels of every unit.
namespace atn {
inline void SetVector2_unk(Vector2_unk& v, float x, float y) {
    v.x = x;
    v.y = y;
}
} // namespace atn
#define SOFTKB_ASSERT_UNK(x) ((void)0)
inline wchar_t fn_805028D8(int row, int col) {
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0); SOFTKB_ASSERT_UNK(row >= 0);
    wchar_t c;
    int lang = fn_8006BA30();
    if (lang == 3) {
        c = sKeyCharsFr_unk[row][col];
    } else if (lang == 2) {
        c = sKeyCharsDe_unk[row][col];
    } else {
        c = sKeyChars_unk[row][col];
    }
    return c;
}

MP::SoftKeyboard* lbl_8087F860; // inferred: instance

// inferred: labels of the keys for each keyboard layout (QWERTY, AZERTY, QWERTZ)
static const wchar_t* sKeyLabels_unk[0x26] = {
    L"1", L"2", L"3", L"4", L"5", L"6", L"7", L"8", L"9", L"0", L"Q", L"W", L"E",
    L"R", L"T", L"Y", L"U", L"I", L"O", L"P", L"A", L"S", L"D", L"F", L"G", L"H",
    L"J", L"K", L"L", L"Z", L"X", L"C", L"V", L"B", L"N", L"M", L"!", L"?"};
static const wchar_t* sKeyLabelsFr_unk[0x26] = {
    L"1", L"2", L"3", L"4", L"5", L"6", L"7", L"8", L"9", L"0", L"A", L"Z", L"E",
    L"R", L"T", L"Y", L"U", L"I", L"O", L"P", L"Q", L"S", L"D", L"F", L"G", L"H",
    L"J", L"K", L"L", L"W", L"X", L"C", L"V", L"B", L"N", L"M", L"!", L"?"};
static const wchar_t* sKeyLabelsDe_unk[0x26] = {
    L"1", L"2", L"3", L"4", L"5", L"6", L"7", L"8", L"9", L"0", L"Q", L"W", L"E",
    L"R", L"T", L"Z", L"U", L"I", L"O", L"P", L"A", L"S", L"D", L"F", L"G", L"H",
    L"J", L"K", L"L", L"Y", L"X", L"C", L"V", L"B", L"N", L"M", L"!", L"?"};

// inferred: texts of the special keys (camp message ids)
static const int sSpecialText_unk[4] = {0x1A5, 0x1A6, 0x1A7, 0x1A8};

namespace MP {

SoftKeyboard* SoftKeyboard::fn_80502974(atn::Task* parent) {
    if (lbl_8087F860 == 0) {
        lbl_8087F860 = new ((MemoryTag)1, "", "", 0) SoftKeyboard(parent);
    }
    return lbl_8087F860;
}

SoftKeyboard::SoftKeyboard(atn::Task* parent) : atn::Task(parent), m25AC(0), m25B0(0), m25B4(0), m25B8(1) {
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 11; col++) {
            Key key;
            key.m04 = fn_805028D8(row, col);
            atn::SetVector2_unk(key.mMin, 40.0f * col + 100.0f + 40.0f * row / 3.0f, 40.0f * row + 200.0f);
            atn::SetVector2_unk(key.mMax, 40.0f * (col + 1) + 100.0f + 40.0f * row / 3.0f, 40.0f * (row + 1) + 200.0f);
            mKeyboard.fn_80503AB8(row, col, key);
        }
    }
    mKeyboard.fn_80503B04(0x10);
    mKeyboard.fn_80503B0C(boost::bind(&SoftKeyboard::fn_805058E8, this, _1, _2, _3, _4, _5, _6));
    mKeyboard.fn_80503D38(boost::bind(&SoftKeyboard::fn_80505510, this, _1, _2, _3));
    mKeyboard.fn_80503F64(boost::bind(&SoftKeyboard::fn_805058E4, this, _1, _2, _3));
    mKeyboard.fn_80504190(boost::bind(&SoftKeyboard::fn_80505970, this));
    mKeyboard.fn_805043BC(boost::bind(&SoftKeyboard::fn_80505AB4, this));
    mKeyboard.fn_805045E8(boost::bind(&SoftKeyboard::fn_80505BB8, this));
    mKeyboard.fn_80504814(boost::bind(&SoftKeyboard::fn_80505C1C, this, _1, _2, _3, _4));
    m48 = fn_801F3FF8(this, "/data/d2anime/online_name_logo.d2a", 0);
    m48->fn_800D246C(1);
    m4C = fn_801F3FF8(this, "/data/d2anime/online_name_base.d2a", 0);
    m4C->fn_800D246C(1);
    for (int i = 0; i < 0x26; i++) {
        m50[i] = fn_801F3FF8(this, "/data/d2anime/online_name_key1.d2a", 0);
        m50[i]->fn_800D246C(1);
    }
    for (int i = 0; i < 4; i++) {
        if (i == 0 || i == 3) {
            mE8[i] = fn_801F3FF8(this, "/data/d2anime/online_name_key2.d2a", 0);
        } else {
            mE8[i] = fn_801F3FF8(this, "/data/d2anime/online_name_key3.d2a", 0);
        }
        mE8[i]->fn_800D246C(1);
    }
}

SoftKeyboard::~SoftKeyboard() {
    lbl_8087F860 = 0;
}

// inferred: starts an anime from its first frame (see MP/D2AMpMenu_unk.h)
inline void Start_unk(MpD2A_unk* task, float speed) {
    if (task != 0) {
        task->fn_800D246C(0);
        task->mSpeed = speed;
        task->mRepeat = 0;
    }
}

int SoftKeyboard::vf0C() {
    if (fn_800D3FA4() != 0 && fn_804F7F18() == 0) {
        Start_unk(m48, 0.0f);
        Start_unk(m4C, 0.0f);
        for (int i = 0; i < 0x26; i++) {
            m50[i]->fn_800D246C(0);
            m50[i]->mSpeed = 0.0f;
            m50[i]->mRepeat = 0;
        }
        for (int i = 0; i < 4; i++) {
            mE8[i]->fn_800D246C(0);
            mE8[i]->mSpeed = 0.0f;
            mE8[i]->mRepeat = 0;
        }
        fn_80504C00();
        return 1;
    }
    return 0;
}

// inferred: layout of a task (name invented)
static inline atn::D2A_Layout_unk* TaskLayout_unk(atn::D2A_Task* task) {
    return &task->mData.m10;
}
// inferred: text kept in an object (registers of 0x80505510). Name invented.
struct TextRef_unk {
    const wchar_t* m;
};
// inferred: text or the empty string (name invented)
static inline const wchar_t* StrOrEmpty_unk(const wchar_t* text) {
    return text != 0 ? text : lbl_808813D0;
}
void SoftKeyboard::fn_80504C00() {
    char name[0x40] = {0};
    atn::Text_unk<wchar_t, 0x400> text = mKeyboard.mText;
    for (int i = 0; i < 8; i++) {
        sprintf(name, "string00%d", i + 1);
        if (i < wcslen(text.m)) {
            wchar_t c[8] = {0};
            c[0] = text.m[(unsigned int)i];
            c[1] = 0;
            SetPaneText_unk(TaskLayout_unk(m4C), name, c);
            m25B4++;
        } else {
            SetPaneText_unk(TaskLayout_unk(m4C), name, L"_");
        }
    }
}

void SoftKeyboard::vf10() {
    switch (m25AC) {
    case 0:
        m48->mFlags |= 4;
        m4C->mFlags |= 4;
        for (int i = 0; i < 0x26; i++) {
            m50[i]->mFlags |= 4;
        }
        for (int i = 0; i < 4; i++) {
            mE8[i]->mFlags |= 4;
        }
        break;
    case 1:
        m25AC = 2;
        m25B8 = 1;
        mKeyboard.fn_800C73B0();
        Start_unk(m48, 1.0f);
        Start_unk(m4C, 1.0f);
        m48->mFlags &= ~4;
        m4C->mFlags &= ~4;
        for (int i = 0; i < 0x26; i++) {
            Start_unk(m50[i], 1.0f);
            m50[i]->mFlags &= ~4;
        }
        for (int i = 0; i < 4; i++) {
            Start_unk(mE8[i], 1.0f);
            mE8[i]->mFlags &= ~4;
        }
        break;
    case 2:
        mKeyboard.vf0C();
        break;
    case 3: {
        float frame = m4C->mFrame;
        if (0.0f == frame) {
            m25AC = 0;
        }
        break;
    }
    case 4:
        if (D2ACommonDialog::sInstance->m4C != 0 && D2ACommonDialog::sInstance->fn_804AC734() != 0) {
            m25AC = 2;
        }
        break;
    }
}

// inferred: label of a key in the language of the system (name invented)
static inline const wchar_t* KeyLabel_unk(int i) {
    int lang = fn_8006BA30();
    if (lang == 3) {
        return sKeyLabelsFr_unk[i];
    }
    if (lang == 2) {
        return sKeyLabelsDe_unk[i];
    }
    return sKeyLabels_unk[i];
}
void SoftKeyboard::vf14() {
    if (m25AC == 0) {
        return;
    }
    char name[0x40];
    for (int i = 0; i < 0x26; i++) {
        sprintf(name, "null_%04d", i + 1);
        MpRect_unk rect = GetPaneRect_unk(m4C, name);
        (m50[i])->fn_801F4728("pos0003(1)", &rect);
        const wchar_t* label = KeyLabel_unk(i);
        SetPaneText_unk(TaskLayout_unk(m50[i]), "num", label);
    }
    for (int i = 0; i < 4; i++) {
        sprintf(name, "null_020%d", i + 1);
        MpRect_unk rect = GetPaneRect_unk(m4C, name);
        (mE8[i])->fn_801F4728("pos0068(1)", &rect);
        const wchar_t* text = lbl_8087F1E4->GetPair_unk(sSpecialText_unk[i]);
        SetPaneText_unk(TaskLayout_unk(mE8[i]), "string0066(1)", text);
    }
    if (fn_800A58D0(lbl_8087EF70, 0) != 0) {
        SetPaneText_unk(TaskLayout_unk(mE8[0]), "string0001(1)", L"$B+");
        SetPaneText_unk(TaskLayout_unk(mE8[3]), "string0001(1)", L"$B-");
    } else {
        SetPaneText_unk(TaskLayout_unk(mE8[0]), "string0001(1)", L"$B-");
        SetPaneText_unk(TaskLayout_unk(mE8[3]), "string0001(1)", L"$B+");
    }
    sprintf(name, "cursor_%04d", m25B0 + 1);
    MpRect_unk rect = GetPaneRect_unk(m4C, name);
    (MenuCommonTask::sInstance)->fn_804A53D4(0, 0, &rect, 0);
    if (wcslen(lbl_8087F628->mFriendList.mName) == 0) {
        SetPaneValue_unk(TaskLayout_unk(m4C), "pos0017", 0, 1000.0f);
        SetPaneValue_unk(TaskLayout_unk(m4C), "pos0007", 0, 1000.0f);
    } else {
        SetPaneValue_unk(TaskLayout_unk(m4C), "pos0017", 0, 475.0f);
        SetPaneValue_unk(TaskLayout_unk(m4C), "pos0007", 0, 496.0f);
    }
}

void SoftKeyboard::fn_805053F8() {
    if (m25AC == 0 || m25AC == 3) {
        m25AC = 1;
    }
}

void SoftKeyboard::fn_80505418() {
    if (!(m25AC != 2 && m25AC != 1)) {
        m25AC = 3;
        mKeyboard.fn_800C755C();
        m48->mSpeed = -1.0f;
        m4C->mSpeed = -1.0f;
        for (int i = 0; i < 0x26; i++) {
            m50[i]->mSpeed = -1.0f;
        }
        for (int i = 0; i < 4; i++) {
            mE8[i]->mSpeed = -1.0f;
        }
    }
}

void SoftKeyboard::fn_80505510(int row, int col, const Key& key) {
    char name[0x40] = {0};
    wchar_t c[8] = {0};
    if (key.m04 == 0x2193) {
        fn_80505970();
    } else if (key.m04 == 0x2190) {
        fn_80505AB4();
    } else if (key.m04 == L'+') {
        int id = rand() % 50 + 0x59;
        MP::Text* texts = lbl_8087F86C;
        TextRef_unk label;
        if (texts->mTexts[id].mPtr != 0) {
            label.m = texts->mTexts[id].mPtr;
        } else {
            label.m = lbl_808813D0;
        }
        const atn::ptr_string_base<wchar_t, 0> random(label.m);
        if (wcslen(StrOrEmpty_unk(label.m)) != 0) {
            const wchar_t* src = StrOrEmpty_unk(label.m);
            if (src != mKeyboard.mText.m) {
                wmemcpy(mKeyboard.mText.m, src, wcslen(src) + 1);
            }
            m25B4 = wcslen(random.c_str());
            unsigned int i = 0;
            for (; i < wcslen(random.c_str()); i++) {
                sprintf(name, "string00%d", i + 1);
                c[0] = random.mPtr[i];
                c[1] = 0;
                SetPaneText_unk(TaskLayout_unk(m4C), name, c);
            }
            for (; i < 8; i++) {
                sprintf(name, "string00%d", i + 1);
                c[0] = L'_';
                c[1] = 0;
                SetPaneText_unk(TaskLayout_unk(m4C), name, c);
            }
        }
        fn_80117228(1);
    } else {
        if (m25B4 < 8) {
            mKeyboard.fn_800C6E60(key.m04);
            sprintf(name, "string00%d", m25B4 + 1);
            c[0] = key.m04;
            c[1] = 0;
            SetPaneText_unk(TaskLayout_unk(m4C), name, c);
            if (++m25B4 >= 8) {
                mKeyboard.fn_800C7568(3, 10);
            }
        }
        fn_80117228(1);
    }
}

void SoftKeyboard::fn_805058E4(int row, int col, const Key& key) {}

void SoftKeyboard::fn_805058E8(int row, int col, const Key& key, int newRow, int newCol, const Key& newKey) {
    if ((unsigned int)newRow <= 1) {
        if (newCol == 10) {
            m25B0 = newRow + 200;
        } else {
            m25B0 = newCol + newRow * 10;
        }
    } else if (newCol >= 9) {
        m25B0 = newRow + 200;
    } else {
        m25B0 = newCol + newRow * 9 + 2;
    }
    fn_80117228(3);
}

void SoftKeyboard::fn_80505970() {
    atn::Text_unk<wchar_t, 0x400> text = mKeyboard.mText;
    int blank;
    if (wcslen(text.m) == 0) {
        blank = 1;
    } else {
        unsigned int i;
        unsigned int spaces;
        const wchar_t* p;
        p = text.m;
        spaces = 0;
        for (i = 0; i < wcslen(text.m); p++, i++) {
            if (*p == L' ') {
                spaces++;
            }
        }
        blank = spaces >= wcslen(text.m);
    }
    if (!blank) {
        fn_80117228(1);
        fn_80505418();
    } else {
        D2ACommonDialog::sInstance->fn_804AC83C(0, 1.0f, 0);
        const wchar_t* msg = lbl_8087F1E4->mStrings[0x1CC].mPtr;
        D2ACommonDialog::sInstance->fn_804AD000(msg != 0 ? msg : lbl_808813D0, 0);
        D2ACommonDialog::sInstance->fn_804ACD10();
        m25AC = 4;
    }
}

void SoftKeyboard::fn_80505AB4() {
    mKeyboard.fn_800C6ED8();
    char name[0x40] = {0};
    wchar_t c[8] = {0};
    if (m25B4 > 0) {
        fn_80117228(8);
        sprintf(name, "string00%d", m25B4);
        SetPaneText_unk(TaskLayout_unk(m4C), name, L"_");
        m25B4--;
    }
}

void SoftKeyboard::fn_80505BB8() {
    if (wcslen(lbl_8087F628->mFriendList.mName) != 0) {
        m25B8 = 0;
        fn_80117228(2);
        fn_80505418();
    }
}

void SoftKeyboard::fn_80505C1C(int row, int col, const Key& key, int cursor) {
    if (cursor == 0 && mKeyboard.m2424 != 0 && key.m04 == mKeyboard.m2424->m04) {
        cursor = 1;
    }
    float scale = 1.0f;
    if (cursor != 0) {
        scale = 1.2f;
    }
    float z = -100.0f;
    if (cursor != 0) {
        z = -101.0f;
    }
    float x = key.mMin.x - 40.0f * (scale - 1.0f) / 2.0f;
    float y = key.mMin.y - 40.0f * (scale - 1.0f) / 2.0f;
    float w = scale * (key.mMax.x - key.mMin.x);
    float h = scale * (key.mMax.y - key.mMin.y);
    wchar_t c[2];
    unsigned int color = 0xFFFFFFFF;
    if (cursor != 0) {
        color = 0xFFCCCCFF;
    }
    c[0] = key.m04;
    c[1] = 0;
    lbl_8087EEB0->fn_80060D58(x, y, z, w, h, color);
    lbl_8087EEB0->fn_800610A4(0xFF000000, x, y, z, w, h);
    float s = 40.0f * scale;
    lbl_8087EEB0->fn_80061824(x + s / 4.0f, y + s / 4.0f, z, s / 2.0f, s / 2.0f, 0.0f, 0.0f, 0.0f, c, 0xFF000000, 1, 1, 0, 0, 0xFF000000);
}

} // namespace MP
