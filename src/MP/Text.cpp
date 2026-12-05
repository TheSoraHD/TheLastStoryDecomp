// MP::Text (RTTI "MP::Text", vtable 0x80792DC0): texts of the online mode read from
// "/database/online/message_table_xx.u16". The tables of the online mode that follow it in the DOL
// are in MP/MpRewardTable_unk.cpp.
#include "atn/Array_unk.h"
#include "atn/Font_unk.h"
#include "atn/AudioDevice.h"
#include "atn/Csv.h"
#include "atn/FixedArray.h"
#include "atn/LH_Binary.h"
#include "atn/Memory.h"
#include "atn/Task.h"
#include "MP/Text.h"
#include "MP/MpReward_unk.h"
#include "game/GameSaveData.h"

extern "C" int atoi(const char* s);
extern "C" int strcmp(const char* a, const char* b);
extern "C" unsigned long wcslen(const wchar_t* s);
extern "C" int rand();
extern "C" int fn_800DD3FC(wchar_t* s, const wchar_t* format, ...); // inferred: wide sprintf

extern "C" const wchar_t lbl_808813D0[2]; // inferred: empty text (shared by the text tables)


namespace MP {


} // namespace MP

// inferred: .sbss of this unit
extern "C" {
wchar_t* lbl_8087F868; // inferred: buffer of all the texts
MP::Text* lbl_8087F86C;
}

static const char* const sPath = "/database/online/message_table_xx.u16";

namespace MP {

inline Text::Text(atn::Task* parent) : atn::Task(parent) {
    mLoader.vf0C(sPath);
}

Text* Text::fn_80505DD0(atn::Task* parent) {
    if (lbl_8087F86C == 0) {
        lbl_8087F86C = new ((MemoryTag)1, "", "", 0) Text(parent);
    }
    return lbl_8087F86C;
}

Text::~Text() {
    lbl_8087F86C = 0;
    if (lbl_8087F868 != 0) {
        delete[] lbl_8087F868;
        lbl_8087F868 = 0;
    }
}

int Text::vf0C() {
    if (!mLoader.fn_80473F50()) {
        fn_80505FC4((const wchar_t*)mLoader.fn_80470580(), mLoader.fn_8047059C());
        return 1;
    }
    return 0;
}

// NONMATCHING: 92.6% - the original keeps the half size in r30 and reuses the size register for the
// total (one saved register less), and tests the size with bne/b; same empty-name object as above
void Text::fn_80505FC4(const wchar_t* data, unsigned long size) {
    if (data == 0) {
        return;
    } else if (size == 0) {
        return;
    }
    atn::CsvU csv;
    csv.SetData(data, size / 2);
    unsigned long total = 0;
    while (csv.fn_8005BBF8()) {
        const wchar_t* f = csv.fn_8005B9CC();
        if (f[0] == 0 || f[0] == L';' || f[0] == L'#') {
            continue;
        }
        total += wcslen(csv.fn_8005B9CC()) + 1;
    }
    lbl_8087F868 = new ((MemoryTag)1, "", "", 0) wchar_t[total];
    unsigned long pos = 0;
    int i = 0;
    csv.SetData(data, size / 2);
    while (csv.fn_8005BBF8()) {
        const wchar_t* f = csv.fn_8005B9CC();
        if (f[0] == 0 || f[0] == L';' || f[0] == L'#') {
            continue;
        }
        const wchar_t* s = csv.fn_8005B9CC();
        fn_800DD3FC(lbl_8087F868 + pos, L"%s", s);
        mTexts[i].mPtr = lbl_8087F868 + pos;
        i++;
        pos += wcslen(s) + 1;
        if (i >= 0x139) {
            break;
        }
    }
}

} // namespace MP
