// Tables of the online mode read by the packet code (atn/PacketPack): rewards per rank
// ("begin"/"PVP"/"RAID"/"end"), the message table of the lobby and titles/points ("title"/"point").
// inferred: a file of its own (0x805061C8-0x80507790): the split of MP/Text has two string pools,
// "" for MP::Text::fn_80505DD0 (0x8075B034) and "begin"/"PVP"/... (0x8075B038) used from offset 0 by
// fn_805061C8. Names of the table structs invented.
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
#include "MP/MpMessage_unk.h"
#include "game/GameSaveData.h"

extern "C" int atoi(const char* s);
extern "C" int strcmp(const char* a, const char* b);
extern "C" unsigned long wcslen(const wchar_t* s);
extern "C" int rand();
extern "C" int fn_800DD3FC(wchar_t* s, const wchar_t* format, ...); // inferred: wide sprintf

extern "C" const wchar_t lbl_808813D0; // inferred: empty text (shared by the text tables)

// ---------------------------------------------------------------------------------------------
// inferred: rewards of the online mode ("begin" <id> ... "end" rows, "PVP"/"RAID" lists)

// inferred: row built empty (the rows of the table are cleared by the constructor of the array)
struct NewMpRewardRow_unk : public MpRewardRow_unk {
    NewMpRewardRow_unk() { Clear_unk(); }
};

void MpRewardTable_unk::fn_805061C8(const char* data, int size) {
    atn::Csv csv(data, size);
    while (csv.fn_8005BBF8()) {
        const char* f = csv.fn_8005B9CC();
        if (f[0] == ';') {
            continue;
        }
        if (strcmp(f, "begin") != 0) {
            continue;
        }
        const char* name = csv.fn_8005B9CC();
        if (strcmp(name, "PVP") == 0) {
            int k = 0;
            while (csv.fn_8005BBF8()) {
                const char* f = csv.fn_8005B9CC();
                if (f[0] == ';') {
                    continue;
                }
                if (strcmp(f, "end") == 0 || k >= 6) {
                    break;
                }
                for (;;) {
                    int v = atoi(csv.fn_8005B9CC());
                    if (v <= 0 || this->mPvp[k].size() >= 16) {
                        break;
                    }
                    this->mPvp[k].push_back(v);
                }
                k++;
            }
        } else if (strcmp(name, "RAID") == 0) {
            int k = 0;
            while (csv.fn_8005BBF8()) {
                const char* f = csv.fn_8005B9CC();
                if (f[0] == ';') {
                    continue;
                }
                if (strcmp(f, "end") == 0 || k >= 6) {
                    break;
                }
                for (;;) {
                    int v = atoi(csv.fn_8005B9CC());
                    if (v <= 0 || this->mRaid[k].size() >= 16) {
                        break;
                    }
                    this->mRaid[k].push_back(v);
                }
                k++;
            }
        } else {
            NewMpRewardRow_unk row;
            row.mId = atoi(name);
            int k = 0;
            while (csv.fn_8005BBF8()) {
                const char* f = csv.fn_8005B9CC();
                if (f[0] == ';') {
                    continue;
                }
                if (strcmp(f, "end") == 0 || k >= 32) {
                    break;
                }
                row.mIds.m[k] = atoi(csv.fn_8005B9CC());
                row.mWeights.m[k] = atoi(csv.fn_8005B9CC());
                if (row.mWeights.m[k] <= 0) {
                    row.mWeights.m[k] = 10;
                }
                k++;
            }
            this->mRows.push_back(row);
        }
    }
}

// inferred: row of the reward table by id
MpRewardRow_unk* MpRewardTable_unk::fn_8050652C(int id) {
    for (unsigned int i = 0; i < this->mRows.mSize; i++) {
        MpRewardRow_unk* row = &this->mRows.mData[i];
        if (row->mId == id) {
            return row;
        }
    }
    return 0;
}

// inferred: pair of values of a reward row (both > 0 when set)
struct MpRewardPair_unk {
    int m00;
    int m04;
    int m08;
};

extern "C" int fn_80506C10(atn::FixedArray_unk<int, 16>* out, MpRewardPair_unk* pairs);
extern "C" bool fn_80206B9C(int id); // inferred: the item is a weapon (its upgrades follow its code)

#include "MP/Manager2.h"
extern "C" MP::Manager2* lbl_8087F610; // inferred: the session manager (MP/Manager2.h)

// inferred: number of items `code` the player has (a weapon counts with its `n` upgrades)
inline int CountItem_unk(GameSaveData_unk* save, int code, int n) {
    int count = save->mInventory.fn_803BD49C(code);
    if (fn_80206B9C(code)) {
        for (int c = code + 1; c <= code + n; c++) {
            count += save->mInventory.fn_803BD49C(c);
        }
    }
    return count;
}

// inferred: picks the reward of a match: the first item of the rank rows (shuffled) that the player does
// not have yet, else a random one of the last row (PVP, mode 0/1); in the raids (mode 2+) a random item of
// the last row the player does not have, once every item of the step rows is owned
// inferred: save data of the session
static inline GameSaveData_unk* SaveOf_unk(MP::Manager2* m) {
    return m->mSaveLoad->m48;
}
// inferred: number of items of a reward row that the player does not have
static inline int Missing_unk(GameSaveData_unk* save, MpRewardRow_unk* r, int up) {
    int missing = 0;
    for (int k = 0; k < 32; k++) {
        int v = r->mIds.m[k];
        if (v > 0 && CountItem_unk(save, v, up) <= 0) {
            missing++;
        }
    }
    return missing;
}
int MpRewardTable_unk::fn_8050655C(unsigned int mode, int raid, int pvp) {
    GameSaveData_unk* save = SaveOf_unk(lbl_8087F610);
    if (mode <= 1) {
        unsigned int i = 0;
        MpRewardRow_unk* row = fn_8050652C(this->mPvp[pvp].mData[0]);
        while (row != 0) {
            atn::FixedArray_unk<int, 16> out;
            fn_80506C10(&out, (MpRewardPair_unk*)row);
            for (unsigned int j = 0; j < out.size(); j++) {
                if (save != 0 && CountItem_unk(save, out.mData[j], 4) <= 0) {
                    return out.mData[j];
                }
            }
            if (++i >= this->mPvp[pvp].size()) {
                break;
            }
            row = fn_8050652C(this->mPvp[pvp][i]);
        }
        atn::FixedArray_unk<int, 16>& list = this->mPvp[pvp];
        MpRewardRow_unk* last = fn_8050652C(list[list.size() - 1]);
        int n = 0;
        for (int k = 0; k < 32; k++) {
            if (last->mIds.m[k] > 0) {
                n++;
            }
        }
        if (n > 0) {
            return last->mIds.m[rand() % n];
        }
    } else if (pvp == 0) {
        unsigned int i = 0;
        MpRewardRow_unk* row = fn_8050652C(this->mRaid[raid].mData[0]);
        while (row != 0) {
            atn::FixedArray_unk<int, 16> out;
            fn_80506C10(&out, (MpRewardPair_unk*)row);
            for (unsigned int j = 0; j < out.size(); j++) {
                if (save != 0 && CountItem_unk(save, out.mData[j], 4) <= 0) {
                    return out.mData[j];
                }
            }
            if (++i >= this->mRaid[raid].size() - 1) {
                break;
            }
            row = fn_8050652C(this->mRaid[raid][i]);
        }
        atn::FixedArray_unk<int, 16>& list = this->mRaid[raid];
        atn::FixedArray_unk<int, 64> items;
        MpRewardRow_unk* last = fn_8050652C(list[list.size() - 1]);
        for (int k = 0; k < 32; k++) {
            int v = last->mIds.m[k];
            if (v > 0) {
                for (int c = 0; c < 9; c++) {
                    items.push_back(v);
                }
            }
        }
        int all = 1;
        for (int t = 0; t < 5; t++) {
            MpRewardRow_unk* r = fn_8050652C(this->mRaid[t][0]);
            int missing = Missing_unk(save, r, 6);
            if (missing > 0) {
                all = 0;
                break;
            }
        }
        if (all) {
            MpRewardRow_unk* r = fn_8050652C(this->mRaid[5][0]);
            for (int k = 0; k < 32; k++) {
                int v = r->mIds.m[k];
                if (v > 0 && CountItem_unk(save, v, 4) <= 0) {
                    items.push_back(v);
                }
            }
        }
        if (items.size() != 0) {
            return items[rand() % items.size()];
        }
    }
    return 0;
}

// inferred: shuffles the values of the 16 rows of `pairs` (fields +4/+8, stopping at the first one
// that is not positive) into `out`; returns 0 if there were none.
extern "C" int fn_80506C10(atn::FixedArray_unk<int, 16>* out, MpRewardPair_unk* pairs) {
    atn::FixedArray_unk<int, 16> values;
    // inferred: nobody reads `last` (name invented): the original keeps a counter that it never reads (r7: li at
    // 0x80506C1C, addi at 0x80506CB4) in a loop that runs on the count register and is not unrolled
    int last[2] = {0};
    for (int i = 0; i < 16; ++i) {
        const int& first = pairs->m04;
        if (first <= 0) {
            break;
        }
        if (values.size() < 16) {
            values.push_back(first);
        }
        const int& second = pairs->m08;
        if (second <= 0) {
            break;
        }
        if (values.size() < 16) {
            values.push_back(second);
        }
        pairs = (MpRewardPair_unk*)((char*)pairs + 8);
        last[0] = i;
        last[0]++;
    }
    if (values.size() == 0) {
        return 0;
    }
    out->clear();
    unsigned int n = values.size();
    for (unsigned int i = 0; i < n; i++) {
        unsigned int k = rand() % values.size();
        if (out->size() < 16) {
            out->push_back(values[k]);
        }
        values.erase(&values[k]);
    }
    return 1;
}

// ---------------------------------------------------------------------------------------------
namespace atn {
class Font_unk;
}
extern "C" atn::Font_unk* lbl_8087EEC8; // inferred: font used to convert the names
extern "C" int fn_800DC1DC(const wchar_t* s); // inferred: wide string to int
extern "C" int fn_80209184(const wchar_t* id); // inferred: character id
extern "C" int fn_8021F3E8(const char* name);

// inferred: the list of a category by its offset in bytes. An enum local is not propagated by the optimizer: with one per
// access the address is computed at every access and not shared in the loop of fn_80506D94, as in the original (add r27 at
// 0x80507064, add r28 at 0x80507080, lwzx/stwx of the size at 0x805070CC, 0x80507248 and behind). Names invented.
enum ListOffset_unk { LIST_OFFSET_ZERO };
static inline MpMessageCategory_unk& ListAt_unk(MpMessageTable_unk* table, ListOffset_unk offset) {
    return *(MpMessageCategory_unk*)((char*)table + offset);
}
// inferred: SimpleVector::reserve with its fields by reference (a template, as the original: its two empty strings are weak
// objects, 0x8087E460 and 0x8087E464); `cur` is the capacity already read
template <class T>
inline void ListReserve_unk(T*& data, unsigned int& size, unsigned int cur, unsigned int& cap, unsigned int n) {
    if (cur > n) {
        return;
    }
    T* copy = new ((MemoryTag)0, "", "", 0) T[n];
    if (data != 0) {
        unsigned int count = (n > size) ? size : n;
        for (unsigned int i = 0; i < count; i++) {
            copy[i] = data[i];
        }
        delete[] data;
    }
    data = copy;
    cap = n;
}

template <class T>
inline void ListGrow_unk(atn::SimpleVector<T>& l, unsigned int n) { ListReserve_unk(l.mData, l.mSize, l.mCapacity, l.mCapacity, n); }

// inferred: reads the message table of the lobby (message_table_xx.u16: an empty first field, the
// sound name, the category (1-21), the text, 20 list flags, a value and the speaker)
extern "C" void fn_80506D94(MpMessageTable_unk* table, const wchar_t* data, unsigned long size) {
    atn::CsvU csv(data, size / 2);
    unsigned long total = 0;
    while (csv.fn_8005BBF8()) {
        if (*csv.fn_8005B9CC() != 0) {
            continue;
        }
        csv.fn_8005B9CC();
        int category = fn_800DC1DC(csv.fn_8005B9CC());
        if (--category < 0 || category >= 21) {
            continue;
        }
        total += wcslen(csv.fn_8005B9CC()) + 1;
    }
    table->mFC = new ((MemoryTag)1, "", "", 0) wchar_t[total];
    csv.SetData(data, size / 2);
    unsigned long pos = 0;
    while (csv.fn_8005BBF8()) {
        if (*csv.fn_8005B9CC() != 0) {
            continue;
        }
        MpMessage_unk e;
        char name[0x100];
        atn::Font_unk* font = lbl_8087EEC8;
        font->fn_8006F420(name, csv.fn_8005B9CC(), 0x100);
        e.mVoice = lbl_8087EE90->fn_80049B74(name);
        int category = fn_800DC1DC(csv.fn_8005B9CC()) - 1;
        e.mBits.mCategory = category;
        if (category < 0 || 21 <= category) {
            continue;
        }
        const wchar_t* text = csv.fn_8005B9CC();
        fn_800DD3FC(table->mFC + pos, L"%s", text);
        e.mText.mPtr = table->mFC + pos;
        pos += wcslen(text) + 1;
        e.mBits.mLists = 0;
        for (int i = 0; i < 20; i++) {
            if (*csv.fn_8005B9CC() != 0) {
                e.mBits.mLists |= 1 << i;
            }
        }
        e.mBits.m04 = fn_800DC1DC(csv.fn_8005B9CC());
        e.m10 = fn_80209184(csv.fn_8005B9CC());
        e.m0C = fn_8021F3E8(name);
        // inferred: table->mCategories[category].push_back(e) written out, with one offset per access (see ListAt_unk). `first`
        // and `cur` are enum locals too: their loads come before the addresses that the rest of the function keeps (r27, r28)
        ListOffset_unk o1 = (ListOffset_unk)(category * sizeof(MpMessageCategory_unk));
        ListOffset_unk o2 = (ListOffset_unk)(category * sizeof(MpMessageCategory_unk));
        ListOffset_unk o3 = (ListOffset_unk)(category * sizeof(MpMessageCategory_unk));
        ListOffset_unk o4 = (ListOffset_unk)(category * sizeof(MpMessageCategory_unk));
        ListOffset_unk o5 = (ListOffset_unk)(category * sizeof(MpMessageCategory_unk));
        ListOffset_unk o6 = (ListOffset_unk)(category * sizeof(MpMessageCategory_unk));
        ListOffset_unk o7 = (ListOffset_unk)(category * sizeof(MpMessageCategory_unk));
        ListOffset_unk o8 = (ListOffset_unk)(category * sizeof(MpMessageCategory_unk));
        ListOffset_unk first = (ListOffset_unk)(unsigned long)ListAt_unk(table, o1).mData;
        ListOffset_unk dataPtr = (ListOffset_unk)(unsigned long)&ListAt_unk(table, o2).mData;
        MpMessage_unk*& messages = *(MpMessage_unk**)dataPtr;
        if (first == 0 || ListAt_unk(table, o3).mCapacity == 0) {
            ListOffset_unk cur = (ListOffset_unk)ListAt_unk(table, o4).mCapacity;
            ListOffset_unk capPtr = (ListOffset_unk)(unsigned long)&ListAt_unk(table, o5).mCapacity;
            ListReserve_unk(messages, ((MpMessageCategory_unk*)((char*)table + o6))->mSize, cur, *(unsigned int*)capPtr, 8);
        } else if (ListAt_unk(table, o3).mSize >= ListAt_unk(table, o3).mCapacity) {
            ListGrow_unk(ListAt_unk(table, o3), ListAt_unk(table, o3).mSize * 2);
        }
        messages[ListAt_unk(table, o7).mSize] = e;
        ListAt_unk(table, o8).mSize++;
    }
}

MpMessage_unk::MpMessage_unk() {
    memset(this, 0, sizeof(*this));
}

// ---------------------------------------------------------------------------------------------
#include "MP/MpLevel_unk.h"

void MpLevelTable_unk::fn_80507310(const char* data, int size) {
    atn::Csv csv(data, size);
    while (csv.fn_8005BBF8()) {
        const char* f = csv.fn_8005B9CC();
        if (f[0] == ';') {
            continue;
        }
        if (strcmp(f, "begin") != 0) {
            continue;
        }
        const char* name = csv.fn_8005B9CC();
        if (strcmp(name, "title") == 0) {
            int n = atoi(csv.fn_8005B9CC());
            this->mLevels.Resize_unk(n, 0);
            int last;
            while (csv.fn_8005BBF8()) {
                const char* f2 = csv.fn_8005B9CC();
                if (f2[0] == ';') {
                    continue;
                }
                if (strcmp(f2, "end") == 0) {
                    break;
                }
                last = atoi(csv.fn_8005B9CC()) - 1;
                if (last >= n) {
                    break;
                }
                MpLevel_unk* e = &this->mLevels.mData[last];
                e->mRank = last;
                e->mExp = atoi(csv.fn_8005B9CC());
                e->m0C = atoi(csv.fn_8005B9CC());
                e->m10 = atoi(csv.fn_8005B9CC());
            }
            for (unsigned int i = 0; i < (unsigned int)this->mLevels.mSize; i++) {
                MpLevel_unk* e = &this->mLevels.mData[i];
                if (i + 1 < (unsigned int)this->mLevels.mSize) {
                    e->mNext = e[1].mExp - e->mExp;
                } else {
                    e->mNext = 0;
                }
            }
        } else if (strcmp(name, "point") == 0) {
            int row = 0;
            while (csv.fn_8005BBF8()) {
                const char* f2 = csv.fn_8005B9CC();
                if (f2[0] == ';') {
                    continue;
                }
                if (strcmp(f2, "end") == 0) {
                    break;
                }
                csv.fn_8005B9CC();
                for (int k = 2; k >= 0; k--) {
                    this->mPoints[row][k] = atoi(csv.fn_8005B9CC());
                }
                row++;
            }
        }
    }
}

// inferred: level reached with `exp` (the first one above it, else the last)
MpLevel_unk* MpLevelTable_unk::fn_805075C4(int exp) {
    MpLevel_unk* e;
    unsigned int n;
    n = this->mLevels.mSize - 1;
    for (unsigned int i = 0; i < n; i++) {
        // inferred: the data pointer is reloaded every iteration (volatile read; visible where the
        // function is inlined twice in fn_80507654)
        e = &(*(MpLevel_unk* volatile*)&this->mLevels.mData)[i];
        if (exp < e->mExp) {
            return e;
        }
    }
    return &this->mLevels.mData[n];
}

// inferred: last level whose experience is not above `exp`
MpLevel_unk* MpLevelTable_unk::fn_80507610(int exp) {
    MpLevel_unk* found = 0;
    unsigned int n = this->mLevels.mSize - 1;
    for (unsigned int i = 0; i < n; i++) {
        MpLevel_unk* e = &this->mLevels.mData[i];
        if (exp < e->mExp) {
            break;
        }
        found = e;
    }
    return found;
}

// inferred: the two experiences are in different levels
int MpLevelTable_unk::fn_80507654(int a, int b) {
    MpLevel_unk* la = fn_805075C4(a);
    MpLevel_unk* lb = fn_805075C4(b);
    return la != 0 && lb != 0 && la != lb;
}

// inferred: points of a result (kind 0/1: first row, kind 2: row 5 + rank; index clamped to 0..2)
int MpLevelTable_unk::fn_805076F8(int kind, int rank, int index) {
    int i = (index > 0 ? index : 0) < 2 ? (index > 0 ? index : 0) : 2;
    if ((unsigned int)kind <= 1) {
        return this->mPoints[0][i];
    }
    if (kind == 2) {
        return this->mPoints[rank + 5][i];
    }
    return 0;
}

// inferred: experience clamped to 0..99999
int MpLevelTable_unk::fn_80507764(int exp) {
    int max = 99999;
    if ((exp > 0 ? exp : 0) >= max) {
        return max;
    }
    return exp > 0 ? exp : 0;
}
