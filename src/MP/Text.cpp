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

// inferred: characters of a wide text of `size` bytes (name invented)
inline unsigned long CharCount_unk(unsigned long size) {
    return size / sizeof(wchar_t);
}
// inferred: CsvU::SetData with the byte order mark skipped by two conditional expressions, as in the constructors of
// CsvU (in atn/Csv.h this form lowers GameChoiceWindow fn_803B35FC; name invented)
inline void SetCsvText_unk(atn::CsvU& csv, const wchar_t* text, unsigned long length) {
    csv.m04 = length != 0 ? text + 1 : text;
    csv.m08 = length != 0 ? length - 1 : length;
    csv.m0C = 0;
}

// The register of `size` is reused for the total
void Text::fn_80505FC4(const wchar_t* data, unsigned long size) {
    if (data == 0 || size == 0) {
        return;
    }
    atn::CsvU csv;
    unsigned long len = CharCount_unk(size);
    size = 0;
    SetCsvText_unk(csv, data, len);
    while (csv.fn_8005BBF8()) {
        const wchar_t* f = csv.fn_8005B9CC();
        if (f[0] == 0 || f[0] == L';' || f[0] == L'#') {
            continue;
        }
        size += wcslen(csv.fn_8005B9CC()) + 1;
    }
    lbl_8087F868 = new ((MemoryTag)1, "", "", 0) wchar_t[size];
    unsigned long pos = 0;
    int i = 0;
    SetCsvText_unk(csv, data, len);
    while (csv.fn_8005BBF8()) {
        const wchar_t* f = csv.fn_8005B9CC();
        if (f[0] == 0 || f[0] == L';' || f[0] == L'#') {
            continue;
        }
        f = csv.fn_8005B9CC();
        fn_800DD3FC(lbl_8087F868 + pos, L"%s", f);
        mTexts[i].mPtr = lbl_8087F868 + pos;
        pos += wcslen(f) + 1;
        i++;
        if (i >= 0x139) {
            break;
        }
    }
}

} // namespace MP
