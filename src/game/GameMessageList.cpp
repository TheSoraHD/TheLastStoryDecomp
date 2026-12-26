// game/GameMessageList.cpp (0x803B35FC-0x803B42E8): the message table of a scene and the tags of its texts
// inferred: its own file: its wide string pool (0x8087DD80, L"") is not the one of game/GameChoiceWindow.cpp
// (0x8087DD88), and sAliases_unk goes before the strings of the layouts of that file in .rodata
#include "game/GameMessageList.h"
#include "atn/Csv.h"
#include "atn/Font_unk.h"
#include "game/GameTask.h"
#include "game/CharaTask.h"
#include "std/string_replace_unk.h"
extern "C" wchar_t* wcscpy(wchar_t* dst, const wchar_t* src);
extern "C" int fn_800DC1DC(const wchar_t* s);                 // inferred: wide string to int
extern "C" unsigned int fn_80209120(const char* name);        // inferred: id of a character name

// inferred: parses the message CSV: a first pass counts the messages and the text length, the second
// one fills them (the texts lose the "\r" that are not followed by a line feed)
void GameMessageList::fn_803B35FC(const wchar_t* data, unsigned int size) {
    if (data == 0) {
        return;
    }
    atn::CsvU csv(data, (int)(size / 2) - 1);
    int chars;
    unsigned int count = 0;
    unsigned int length = 0;
    for (unsigned int i = 0; i < 4; i++) {
        csv.fn_8005BBF8();
    }
    do {
        if (fn_800DC1DC(csv.fn_8005B9CC()) != 1) {
            count++;
            csv.fn_8005B9CC();
            csv.fn_8005B9CC();
            csv.fn_8005B9CC();
            length += wcslen(csv.fn_8005B9CC()) + 1;
        }
    } while (csv.fn_8005BBF8() != 0);
    mTexts.Resize_unk(length, 1);
    mMessages.Resize_unk(count, 1);
    // inferred: the second reading skips the byte order mark by hand (the original computes the length
    // again as size / 2 - 2, 0x803B37F8, instead of reusing the one without the mark)
    chars = (int)(size / 2) - 1;
    int half;
    if (chars != 0) {
        half = size / 2;
        data++;
    }
    csv.m04 = data;
    if (chars != 0) {
        chars = half - 2;
    }
    csv.m08 = chars;
    csv.m0C = 0;
    GameMessage* msg;
    unsigned int pos = 0;
    unsigned int index = 0;
    for (unsigned int i = 0; i < 4; i++) {
        csv.fn_8005BBF8();
    }
    char name[0x10];
    do {
        if (fn_800DC1DC(csv.fn_8005B9CC()) != 1) {
            msg = &mMessages.mData[(int)index];
            csv.fn_8005B9CC();
            msg->mId = fn_800DC1DC(csv.fn_8005B9CC());
            msg->m04 = fn_800DC1DC(csv.fn_8005B9CC());
            msg->mText = &mTexts.mData[pos];
            wcscpy(msg->mText, csv.fn_8005B9CC());
            unsigned int n = wcslen(msg->mText);
            for (unsigned int j = 0; j < n; j++) {
                if (msg->mText[j] == L'\r' && msg->mText[j + 1] != L'\n') {
                    for (unsigned int k = j; k < n; k++) {
                        msg->mText[k] = msg->mText[k + 1];
                    }
                    if (--n == 0) {
                        break;
                    }
                }
            }
            atn::Font_unk* font = lbl_8087EEC8;
            font->fn_8006F420(name, csv.fn_8005B9CC(), 0x10);
            msg->mTalker = fn_80209120(name);
            atn::Font_unk* font2 = lbl_8087EEC8;
            font2->fn_8006F420(name, csv.fn_8005B9CC(), 0x10);
            msg->mName = name;
            msg->m30 = fn_800DC1DC(csv.fn_8005B9CC());
            msg->m34 = fn_800DC1DC(csv.fn_8005B9CC());
            index++;
            pos += wcslen(msg->mText) + 1;
        }
    } while (csv.fn_8005BBF8() != 0);
}

void GameMessageList::fn_803B3AC4() {
    mMessages.Free_unk();
    mTexts.Free_unk();
    mFile.fn_80473F88();
}

// inferred: messages replaced while an event counter is set (id, replacement, counter)
struct GameMessageAlias_unk {
    int mId;
    int mAlias;
    int mCounter;
};
static const GameMessageAlias_unk sAliases_unk[6] = {
    {0x3B10, 0x3B13, 0xC8}, {0x3B11, 0x3B14, 0xC9}, {0x3B12, 0x3B15, 0xCA},
    {0x3B06, 0x3B09, 0xC8}, {0x3B07, 0x3B0A, 0xC9}, {0x3B08, 0x3B0B, 0xCA},
};

extern "C" GameTask* lbl_8087F430;

GameMessage* GameMessageList::fn_803B3B38(int id) const {
    if (lbl_8087F430 != 0) {
        const GameMessageAlias_unk* alias = sAliases_unk;
        for (unsigned int i = 0; i < 6; i++, alias++) {
            if (alias->mId == id && lbl_8087F430->fn_80370174(alias->mCounter) == 1) {
                id = alias->mAlias;
                break;
            }
        }
    }
    for (unsigned int i = 0; i < (unsigned int)mMessages.mSize; i++) {
        if (id == mMessages.mData[i].mId) {
            return &mMessages.mData[i];
        }
    }
    return 0;
}

void GameMessageList::fn_803B3C10(const char* path) {
    fn_803B3AC4();
    mFile.vf0C(path);
}

int GameMessageList::fn_803B3CA8() {
    if (mFile.fn_80473F50() != 0) {
        return 1;
    }
    if (mMessages.mSize == 0) {
        int size = mFile.fn_8047059C();
        fn_803B35FC((const wchar_t*)mFile.fn_80470580(), size);
        mFile.fn_80473F88();
    }
    return 0;
}

// inferred: item tables of fn_8021E444 (names invented; game/TreasureBox reads the same entries)
extern "C" void itow(int value, wchar_t* buf, int radix);
#include "db/TreasureBoxTable_unk.h"
#include "db/ItemParam_unk.h"
extern "C" int fn_80444CF8(wchar_t* buf, int id, int count, int arg); // inferred: text of an item

// inferred: converts the tags of a message text (LogMessageTask calls it): "$X[n]" becomes the value
// `n` (X = V), the name of the item `n` (I) or the text of the first item of the table `n` (T); "[Ln]"
// and "[Gn]" read `n` from the counters of the field
// inferred: the tag kind read with operator[] (text + 2 is set up before `text` is saved, as in the original)
extern "C" int fn_803B3D2C(std::basic_string<wchar_t>* text) {
    unsigned long pos = 0;
    for (;;) {
        unsigned long start = text->find(L'$', pos);
        if (start == std::basic_string<wchar_t>::npos) {
            break;
        }
        unsigned long open = text->find(L'[', start + 1);
        if (open == std::basic_string<wchar_t>::npos) {
            continue;
        }
        unsigned long close = text->find(L']', open + 1);
        if (close == std::basic_string<wchar_t>::npos) {
            continue;
        }
        int value;
        wchar_t kind = (*text)[open + 1];
        if (kind == L'L') {
            value = fn_800DC1DC(text->substr(open + 2, close).c_str());
            if (lbl_8087F430 != 0) {
                value = lbl_8087F430->fn_80370A78(value);
            }
        } else if (kind == L'G') {
            value = fn_800DC1DC(text->substr(open + 2, close).c_str());
            if (lbl_8087F430 != 0) {
                value = lbl_8087F430->fn_80370174(value);
            }
        } else {
            value = fn_800DC1DC(text->substr(open + 1, close).c_str());
        }
        std::basic_string<wchar_t> repl(L"");
        switch (text->data()[start + 1]) {
        case L'V': {
            wchar_t buf[0x20];
            itow(value, buf, 10);
            repl += buf;
            break;
        }
        case L'I': {
            ItemParamEntry_unk* item = fn_80211480(value);
            if (item != 0) {
                repl += item->mName;
            }
            break;
        }
        case L'T': {
            TreasureBox_unk* table = fn_8021E444(value);
            if (table != 0 && table->mCount != 0) {
                TreasureItem_unk* entry = table->mItems;
                wchar_t buf[0x100];
                memset(buf, 0, sizeof(buf));
                int count = 1;
                if (entry->mId == 0x2714 || entry->mId == 0x2719) {
                    count = entry->mNum;
                }
                if (fn_80444CF8(buf, entry->mId, count, 1) != 0) {
                    repl += buf;
                }
            }
            break;
        }
        }
        text->replace(start, close + 1 - start, repl);
        pos = start + repl.size() + 1;
    }
    return 1;
}
