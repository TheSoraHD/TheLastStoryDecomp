#include "atn/Csv.h"
#include "db/BulletParam_unk.h"
#include "atn/FileList.h"
#include "atn/MemoryManager.h"
#include "atn/Memory.h"
#include "db/EquipParam_unk.h"
#include "db/ParseUtil_unk.h"
#include "db/WeaponParam_unk.h"
#include "db/ItemParam_unk.h"
#include "gmk/SeTable.h"
#include "game/GameTask.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" int wcscmp(const wchar_t* a, const wchar_t* b);
extern "C" int atoi(const char* s);
extern "C" unsigned long wcslen(const wchar_t* s);
extern "C" wchar_t* wcscpy(wchar_t* dst, const wchar_t* src);
extern "C" wchar_t* wcschr(const wchar_t* s, wchar_t c);
extern "C" float fn_800DC288(const char* s);                       // inferred: string to float
extern "C" int fn_800DD3FC(wchar_t* s, const wchar_t* format, ...); // inferred: wide sprintf

extern "C" void* fn_8006BA8C(const char* path, unsigned long* size, int flag); // inferred: loads a file

// inferred: field (lbl_8087F430) and its flags
extern "C" GameTask* lbl_8087F430;

// inferred: text sizes of a row of the UTF-16 text file (db/SkillParam_unk.cpp)
extern "C" void fn_80219F1C(atn::CsvU* csv, int* a, int* b);


static const char* const sKinds[6] = {"menu", "batt", "bowg", "inst", "scri", "trap"};
static const char* const sUsers[2] = {"all", "elza"};
static const char sTextFileNameStr[] = "/boot/item_param_text_xx.u16";
static const char* const sTextFileName = sTextFileNameStr; // inferred: .rodata array + .sdata2 pointer

typedef wchar_t ItemName_unk[0x20];

#define IP_MAX(a, b) ((a) < (b) ? (b) : (a))
#define IP_MIN(a, b) ((a) < (b) ? (a) : (b))

static ItemParamEntry_unk* sEntries;
static int sCount;
static char* sBuf;
static wchar_t* sTexts;
static ItemName_unk* sNames;

extern "C" void fn_80211244();

// inferred: index of a name in a table, 0 if not found
static inline int FindName_unk(const char* name, const char* const* table, int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(name, table[i]) == 0) {
            return i;
        }
    }
    return 0;
}

// inferred: std::equal
static inline bool Equal_unk(const char* first, const char* last, const char* first2) {
    for (; first != last; ++first, ++first2) {
        if (!(*first == *first2)) {
            return false;
        }
    }
    return true;
}

// inferred: whether a fixed string is equal to a name
template <int N>
static inline bool IsKey_unk(const atn::FixedString_unk<N>& key, const char* name) {
    unsigned long n = strlen(key.c_str());
    return name[n] == 0 && Equal_unk(key.c_str(), key.c_str() + n, name);
}

// inferred: loads /boot/item_param.csv (the first line may hold the "Version" of the format)
extern "C" void fn_80210ACC() {
    unsigned long size = 0;
    void* data = fn_8006BA8C("/boot/item_param.csv", &size, 0);
    atn::Csv csv((const char*)data, size);
    int version = 0;
    if (strcmp(csv.fn_8005B9CC(), "Version") == 0) {
        version = atoi(csv.fn_8005B9CC());
    }
    csv.fn_8005BBF8();
    sCount = 0;
    int a = 0;
    int b = 0;
    while (csv.fn_8005BBF8() != 0) {
        if (strcmp(csv.fn_8005B9CC(), "") != 0) {
            sCount++;
        }
    }
    sCount += 0x100;
    sEntries = (ItemParamEntry_unk*)atn::MemoryManager::Instance()->AllocFromMem2(sCount * sizeof(ItemParamEntry_unk), 0x20, (MemoryTag)1, "", "",
                                                 0, 0);
    sBuf = new ((MemoryTag)1, "", "", 0) char[a];
    csv.SetData((const char*)data, size);
    int i = 0;
    csv.fn_8005BBF8();
    a = 0;
    b = 0;
    while (csv.fn_8005BBF8() != 0) {
        ItemParamEntry_unk* entry = &sEntries[i];
        entry->m00 = 1;
        entry->fn_80219F84(&csv, version, sBuf, sTexts, &a, &b);
        entry->m03 = 100;
        entry->mBC = atoi(csv.fn_8005B9CC());
        csv.fn_8005B9CC();
        csv.fn_8005B9CC();
        entry->mC4 = atoi(csv.fn_8005B9CC());
        entry->mC8 = atoi(csv.fn_8005B9CC());
        atoi(csv.fn_8005B9CC());
        atoi(csv.fn_8005B9CC());
        atoi(csv.fn_8005B9CC());
        atoi(csv.fn_8005B9CC());
        atoi(csv.fn_8005B9CC());
        atoi(csv.fn_8005B9CC());
        atoi(csv.fn_8005B9CC());
        atoi(csv.fn_8005B9CC());
        atoi(csv.fn_8005B9CC());
        atoi(csv.fn_8005B9CC());
        atoi(csv.fn_8005B9CC());
        atoi(csv.fn_8005B9CC());
        atoi(csv.fn_8005B9CC());
        atoi(csv.fn_8005B9CC());
        entry->mItemKind = FindName_unk(csv.fn_8005B9CC(), sKinds, 6);
        entry->mUser = FindName_unk(csv.fn_8005B9CC(), sUsers, 2);
        entry->mC2 = atoi(csv.fn_8005B9CC());
        entry->mC3 = atoi(csv.fn_8005B9CC());
        entry->mCC = csv.fn_8005B9CC();
        if (IsKey_unk(entry->mCC, "0") || IsKey_unk(entry->mCC, "-1")) {
            entry->mCC.mStr[0] = 0;
        }
        entry->mDC = csv.fn_8005B9CC();
        if (IsKey_unk(entry->mDC, "0") || IsKey_unk(entry->mDC, "-1")) {
            entry->mDC.mStr[0] = 0;
        }
        for (int j = 0; j < 2; j++) {
            entry->mEC[j].mId = atoi(csv.fn_8005B9CC());
            entry->mEC[j].mValue = atoi(csv.fn_8005B9CC());
            entry->mEC[j].mSub = atoi(csv.fn_8005B9CC());
            entry->mEC[j].m0C = atoi(csv.fn_8005B9CC());
            entry->mEC[j].m10 = atoi(csv.fn_8005B9CC());
        }
        entry->mB4 = atoi(csv.fn_8005B9CC());
        entry->mB8 = fn_800DC288(csv.fn_8005B9CC());
        entry->m114 = csv.fn_8005B9CC();
        entry->m130 = atoi(csv.fn_8005B9CC());
        for (int j = 0; j < 4; j++) {
            entry->m11C[j] = atoi(csv.fn_8005B9CC());
            entry->m12C[j] = atoi(csv.fn_8005B9CC());
        }
        entry->m134 = atoi(csv.fn_8005B9CC());
        entry->mBE = atoi(csv.fn_8005B9CC());
        i++;
    }
    for (; i < sCount; i++) {
        ItemParamEntry_unk* entry = &sEntries[i];
        entry->m00 = 1;
        entry->mId = -1;
        entry->mBC = 10;
        entry->mCC.mStr[0] = 0;
        entry->mDC.mStr[0] = 0;
    }
    atn::FileFreeBuffer((char*)data, false);
    fn_80211244();
}

// inferred: loads the texts of the items (/boot/item_param_text_xx.u16)
extern "C" void fn_80211244() {
    if (sEntries != 0) {
        if (sTexts != 0) {
            delete[] sTexts;
            sTexts = 0;
        }
        unsigned long size = 0;
        void* data = fn_8006BA8C(sTextFileName, &size, 0);
        atn::CsvU csv((const wchar_t*)data, size / 2);
        csv.fn_8005BBF8();
        int a = 0;
        int b = 0;
        while (csv.fn_8005BBF8() != 0) {
            if (wcscmp(csv.fn_8005B9CC(), L"") != 0) {
                fn_80219F1C(&csv, &a, &b);
            }
        }
        sTexts = new ((MemoryTag)1, "", "", 0) wchar_t[b];
        csv.SetData((const wchar_t*)data, size / 2);
        csv.fn_8005BBF8();
        a = 0;
        int i = 0;
        b = 0;
        while (csv.fn_8005BBF8() != 0) {
            const wchar_t* field = csv.fn_8005B9CC();
            if (*field == 0 || *field == L'#') {
                continue;
            }
            sEntries[i].fn_8021A5F8(&csv, 0, sBuf, sTexts, &a, &b);
            i++;
        }
        atn::FileFreeBuffer((char*)data, false);
    }
}

extern "C" int fn_8021150C(int id);

// inferred: entry of an item id, 0 if none
extern "C" ItemParamEntry_unk* fn_80211480(int id) {
    int index = fn_8021150C(id);
    if (index >= 0) {
        return &sEntries[index];
    }
    return 0;
}

extern "C" int fn_802114D8() {
    return sCount;
}

extern "C" ItemParamEntry_unk* fn_802114E0(int index) {
    if (0 > index || sCount <= index) {
        return 0;
    }
    return &sEntries[index];
}

// inferred: index of an item id, -1 if none
extern "C" int fn_8021150C(int id) {
    for (int i = 0; i < sCount; i++) {
        if (id == sEntries[i].mId) {
            return i;
        }
    }
    return -1;
}

ItemParamEntry_unk::ItemParamEntry_unk()
    : mBC(1), mBE(0), mItemKind(0), mUser(0), mC2(0), mC3(1), mC4(0), mC8(0), m130(0), m134(0) {
    m00 = 1;
    mKind = 2;
    m64 = 0;
    memset(m11C, 0, sizeof(m11C));
    memset(m12C, 0, sizeof(m12C));
}

// inferred: whether the item can be sold
bool ItemParamEntry_unk::fn_80211648() const {
    const ItemParamEntry_unk* entry = this;
    if (entry->mBC == 0 || entry->mBC == 8) {
        return false;
    }
    if (entry->mId == 101) {
        return false;
    }
    if (fn_80206B9C(entry->mId)) {
        if (((unsigned int)fn_80206C50(entry->mId)->m12C & 2) == 2) {
            return false;
        }
        if (entry->mId == 100621 && lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(0x11B) == 0) {
            return false;
        }
    }
    if (fn_8020EF04(entry->mId) && (unsigned int)(fn_8020EFEC(entry->mId)->mA8 - 8) <= 2) {
        return false;
    }
    return true;
}

int ItemParamEntry_unk::fn_80211734() {
    ItemParamEntry_unk* entry = this;
    if (entry->mBC == 0) {
        return true;
    }
    return entry->mId == 101;
}

bool ItemParamEntry_unk::fn_8021175C() {
    ItemParamEntry_unk* entry = this;
    return entry->mId == 101;
}

// inferred: name of an upgraded item ("<name>+<level>") in the name buffer of a slot
// NONMATCHING: 97.28% - register numbering (slot, entry and level)
extern "C" const wchar_t* fn_80211770(int id, int slot) {
    ItemParamEntry_unk* entry = fn_80211480(id % 1000000);
    if (entry == 0) {
        return 0;
    }
    int level = id / 1000000;
    if (slot < 0) {
        slot = 0x100;
    }
    if (sNames == 0) {
        sNames = new ((MemoryTag)1, "", "", 0) ItemName_unk[0x101];
    }
    wchar_t* name = sNames[slot];
    wcscpy(name, entry->mName);
    int plus = 0;
    wchar_t* p = wcschr(name, L'+');
    if (p != 0) {
        plus = p[1] - L'0';
        if (p[2] >= L'0' && p[2] <= L'9') {
            plus = plus * 10 + p[2] - L'0';
        }
        *p = 0;
    }
    wchar_t buf[0x20];
    if (plus != 0) {
        fn_800DD3FC(buf, L"%s+%d", name, plus + level);
    } else {
        fn_800DD3FC(buf, L"%s +%d", name, plus + level);
    }
    wcscpy(name, buf);
    return name;
}


// inferred: creates the upgraded item of a level in a free slot; returns its id (0 if none)
// NONMATCHING: 90.59% - the original copies the BulletParam_unk part with blocks (0x14-0x74 in a
// loop, pairs at 0x90 and 0xB4: sub-aggregates not in include/db/ParseUtil_unk.h) and the inlined
// fn_80212840/fn_80212C34 differ as below
int ItemParamEntry_unk::fn_80211940(int level) {
    int add = level * 1000000;
    for (int i = 0; i < 0x100; i++) {
        ItemParamEntry_unk* entry = fn_802114E0(sCount - 0x100 + i);
        if (entry->mId == this->mId + add) {
            return entry->mId;
        }
    }
    for (int i = 0; i < 0x100; i++) {
        ItemParamEntry_unk* entry = fn_802114E0(sCount - 0x100 + i);
        if (entry->mId < 0) {
            *entry = *this;
            entry->mId += add;
            entry->mName = fn_80211770(entry->mId, i);
            entry->mC8 += level * 5000;
            if (fn_80206B9C(entry->mId)) {
                for (unsigned int j = 0; j < 0x80; j++) {
                    int count = fn_80206B68();
                    WeaponParamEntry_unk* weapon = fn_80206B70(count + j - 0x80);
                    WeaponParamEntry_unk* base = fn_80206C50(this->mId);
                    if (weapon->mId < 0 && base != 0) {
                        weapon->fn_80212840(base, level);
                        return entry->mId;
                    }
                }
            } else if (fn_8020EF04(entry->mId)) {
                for (unsigned int j = 0; j < 0x80; j++) {
                    int count = fn_8020EE58();
                    EquipParamEntry_unk* equip = fn_8020EE60(count + j - 0x80);
                    EquipParamEntry_unk* base = fn_8020EFEC(this->mId);
                    if (equip->mId < 0 && base != 0) {
                        equip->fn_80212C34(base, level);
                        return entry->mId;
                    }
                }
            }
            entry->mId = -1;
            return 0;
        }
    }
    return 0;
}

// inferred: whether the upgraded item of a level exists or can be created
bool ItemParamEntry_unk::fn_802124B4(int level) {
    for (int i = 0; i < 0x100; i++) {
        ItemParamEntry_unk* entry = fn_802114E0(sCount - 0x100 + i);
        if (entry->mId == this->mId + level * 1000000) {
            return true;
        }
    }
    for (int i = 0; i < 0x100; i++) {
        ItemParamEntry_unk* entry = fn_802114E0(sCount - 0x100 + i);
        if (entry->mId < 0) {
            if (fn_80206B9C(this->mId)) {
                for (unsigned int j = 0; j < 0x80; j++) {
                    int count = fn_80206B68();
                    WeaponParamEntry_unk* weapon = fn_80206B70(count + j - 0x80);
                    WeaponParamEntry_unk* base = fn_80206C50(this->mId);
                    if (weapon->mId < 0 && base != 0) {
                        return true;
                    }
                }
            } else if (fn_8020EF04(this->mId)) {
                for (unsigned int j = 0; j < 0x80; j++) {
                    int count = fn_8020EE58();
                    EquipParamEntry_unk* equip = fn_8020EE60(count + j - 0x80);
                    EquipParamEntry_unk* base = fn_8020EFEC(this->mId);
                    if (equip->mId < 0 && base != 0) {
                        return true;
                    }
                }
            }
            return false;
        }
    }
    return false;
}

// inferred: removes an upgraded item (and its weapon or equipment)
void ItemParamEntry_unk::fn_80212714() {
    if (this != 0) {
        if (fn_80206B9C(this->mId)) {
            WeaponParamEntry_unk* weapon = fn_80206C50(this->mId);
            weapon->mId = -1;
        } else if (fn_8020EF04(this->mId)) {
            EquipParamEntry_unk* equip = fn_8020EFEC(this->mId);
            equip->mId = -1;
        }
        this->mId = -1;
    }
}

// inferred: removes all the upgraded items
extern "C" void fn_80212790() {
    ItemParamEntry_unk* item;
    for (unsigned int i = 0; i < 0x100; i++) {
        item = &sEntries[sCount - 0x100 + i];
        if (item->mId > 0) {
            item->fn_80212714();
        }
    }
}

// inferred: builds the upgraded weapon of a level from its base weapon
// inferred: `base` is const (the original loads base->mId before saving r31)
void WeaponParamEntry_unk::fn_80212840(const WeaponParamEntry_unk* base, int level) {
    WeaponParamEntry_unk* orig = fn_80206B14(base->mKind, base->mId % 1000);
    level += base->mId / 1000;
    *this = *orig;
    this->mId = orig->mId + level * 1000;
    int bonus = IP_MIN(level, 15) * 200 + IP_MIN(IP_MAX(level - 15, 0), 15) * 100 +
                IP_MIN(IP_MAX(level - 30, 0), 20) * 50 + IP_MAX(level - 50, 0) * 20;
    float sum = orig->m00 + orig->m04;
    if (sum > 0.001f) {
        float ratio = orig->m00 / sum;
        this->m00 += bonus * ratio;
        this->m04 += bonus * (1.0f - ratio);
    }
}

// inferred: builds the upgraded equipment of a level from its base equipment
// inferred: `base` is const (as fn_80212840)
void EquipParamEntry_unk::fn_80212C34(const EquipParamEntry_unk* base, int level) {
    EquipParamEntry_unk* orig = fn_8020ED84(base->mKind, base->mId % 1000);
    level += base->mId / 1000;
    *this = *orig;
    int bonus = level * 30;
    this->mId = orig->mId + level * 1000;
    if (orig->fn_8020EF4C()) {
        bonus += level * 30;
    }
    float sum = orig->m08 + orig->m0C;
    if (sum > 0.001f) {
        float ratio = orig->m08 / sum;
        this->m08 += bonus * ratio;
        this->m0C += bonus * (1.0f - ratio);
    }
}
