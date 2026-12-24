#include "atn/Csv.h"
#include "atn/LoadManager.h"
#include "MP/Manager2.h"
#include "atn/Memory.h"
#include "db/ItemParam_unk.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" int atoi(const char* s);
extern "C" int rand();
extern "C" float fn_800DC288(const char* s); // inferred: string to float

extern "C" ItemParamEntry_unk* fn_80211480(int id); // inferred: item data by id
extern "C" bool fn_80206B9C(int id);                  // inferred: item test (db/WeaponParam_unk)
extern "C" int fn_8020EF04(int id);                   // inferred: item test (db/EquipParam_unk)

extern "C" MP::Manager2* lbl_8087F610; // inferred: the session manager (MP/Manager2.h)

// inferred: resource manager (lbl_8087F518): loads a whole file / releases it
namespace atn {
class Loader;
}
extern "C" atn::Loader* lbl_8087F518;

#include "db/TreasureBoxTable_unk.h"

static const char sFileNameStr[] = "/boot/treasure_box_table.csv";
static const char* const sFileName = sFileNameStr; // inferred: .rodata array + .sdata2 pointer

static TreasureBox_unk* sBoxes;
static TreasureItem_unk* sItems;
static int sBoxCount;
static int sItemCount;

// inferred: loads /boot/treasure_box_table.csv (two header lines)
extern "C" void fn_8021E0B0() {
    atn::Csv csv;
    if (sBoxes == 0) {
        unsigned long size;
        void* data = lbl_8087F518->fn_8046DC5C(sFileName, &size, 0x20);
        sBoxCount = 0;
        sItemCount = 0;
        csv.SetData((const char*)data, size);
        csv.fn_8005BBF8();
        csv.fn_8005BBF8();
        do {
            const char* field = csv.fn_8005B9CC();
            if (*field == ';' || *field == '#') {
                continue;
            }
            if (strcmp(field, "begin") != 0) {
                continue;
            }
            sBoxCount++;
            int n = 0;
            while (csv.fn_8005BBF8() != 0) {
                field = csv.fn_8005B9CC();
                if (*field == ';' || *field == '#') {
                    continue;
                }
                if (strcmp(field, "end") == 0) {
                    break;
                }
                sItemCount++;
                if (++n >= 16) {
                    break;
                }
            }
        } while (csv.fn_8005BBF8() != 0);
        sBoxes = new ((MemoryTag)3, "", "", 0) TreasureBox_unk[sBoxCount];
        sItems = new ((MemoryTag)3, "", "", 0) TreasureItem_unk[sItemCount];
        csv.SetData((const char*)data, size);
        csv.fn_8005BBF8();
        csv.fn_8005BBF8();
        int i = 0;
        int k = 0;
        do {
            const char* field = csv.fn_8005B9CC();
            if (*field == ';' || *field == '#') {
                continue;
            }
            if (strcmp(field, "begin") != 0) {
                continue;
            }
            TreasureBox_unk* box = &sBoxes[i];
            box->mId = atoi(csv.fn_8005B9CC());
            csv.fn_8005B9CC(); // inferred: a column that is not used
            box->mItems = &sItems[k];
            box->mCount = 0;
            int n = 0;
            while (csv.fn_8005BBF8() != 0) {
                field = csv.fn_8005B9CC();
                if (*field == ';' || *field == '#') {
                    continue;
                }
                if (strcmp(field, "end") == 0) {
                    break;
                }
                TreasureItem_unk* item = &sItems[k];
                box->mCount++;
                item->mRate = fn_800DC288(field);
                csv.fn_8005B9CC(); // inferred: a column that is not used
                item->mId = atoi(csv.fn_8005B9CC());
                item->mNum = atoi(csv.fn_8005B9CC());
                k++;
                if (++n >= 16) {
                    break;
                }
            }
            i++;
        } while (csv.fn_8005BBF8() != 0);
        lbl_8087F518->fn_8046DD20(data);
    }
}

// inferred: box by id (0 if there is none)
extern "C" TreasureBox_unk* fn_8021E444(int id) {
    for (int i = 0; i < sBoxCount; i++) {
        if (id == sBoxes[i].mId) {
            return &sBoxes[i];
        }
    }
    return 0;
}


// inferred: index of a random item of a box (-1 if none)
extern "C" int fn_8021E48C(int id, unsigned int flags) {
    TreasureBox_unk* box = fn_8021E444(id);
    if (box != 0) {
        return box->fn_8021E5A4(flags);
    }
    return -1;
}

// inferred: random item of a box (id and number), 0 if none
extern "C" int fn_8021E4E4(int* itemId, int* num, int id, unsigned int flags) {
    TreasureBox_unk* box = fn_8021E444(id);
    if (box != 0) {
        int index = box->fn_8021E5A4(flags);
        if (index >= 0) {
            TreasureItem_unk* item = &box->mItems[index];
            *itemId = item->mId;
            *num = item->mNum;
            return 1;
        }
    }
    return 0;
}

static inline bool IsSpecial_unk(int id) {
    if ((id >= 0x2714 && id <= 0x2716) || (id >= 0x2718 && id <= 0x271A) || (id >= 0x2711 && id <= 0x2712)) {
        return false;
    }
    if (fn_80206B9C(id) || fn_8020EF04(id)) {
        return false;
    }
    return true;
}

static inline bool IsGil_unk(int id) {
    if (id == 0x2714 || id == 0x2719) {
        return true;
    }
    return false;
}

static inline ItemParamEntry_unk* GetItemData_unk(int id) {
    return id > 0 ? fn_80211480(id) : 0;
}

static inline bool IsKind_unk(int id, int kind) {
    ItemParamEntry_unk* data = GetItemData_unk(id);
    if (data != 0 && data->mBC == kind) {
        return true;
    }
    return false;
}

// inferred: network manager, by reference (read again after the null test); name invented
static inline MP::Manager2* const& NetManager_unk() {
    return lbl_8087F610;
}

// inferred: chance factor of an item with the given flags
static inline void GetRate_unk(TreasureItem_unk* item, unsigned int flags, float& rate) {
    rate = 1.0f;
    if ((flags & 0x2) == 0x2 && IsSpecial_unk(item->mId)) {
        rate *= 1.5f;
    }
    if ((flags & 0x4) == 0x4 && IsGil_unk(item->mId)) {
        rate *= 2.0f;
    }
    if ((flags & 0x8) == 0x8 && IsGil_unk(item->mId)) {
        rate = 0.0f;
    }
    if ((flags & 0x10) == 0x10 && IsKind_unk(item->mId, 0)) {
        rate = 0.0f;
    }
    if ((flags & 0x20) == 0x20 && fn_80206B9C(item->mId)) {
        rate = 0.0f;
    }
    if ((flags & 0x40) == 0x40 && IsKind_unk(item->mId, 6)) {
        rate = 0.0f;
    }
    if (NetManager_unk() != 0 && NetManager_unk()->mMode == 2 && item->mId >= 0x44D && item->mId <= 0x450) {
        rate = 0.0f;
    }
}

static inline TreasureItem_unk* ItemAt_unk(TreasureBox_unk* box, int i) {
    return &box->mItems[i];
}

// inferred: picks a random item of a box by its chances (-1 if none)
// The flags are read through a reference: the masks of each loop keep the register order of the original
int TreasureBox_unk::fn_8021E5A4(unsigned int flags) {
    unsigned int value = flags;
    unsigned int& bits = value;
    float total = 0.0f;
    int result = -1;
    for (unsigned int i = 0; i < this->mCount; i++) {
        TreasureItem_unk* item = ItemAt_unk(this, i);
        float rate;
        GetRate_unk(item, bits, rate);
        total += item->mRate * rate;
    }
    if (total > 0.0f) {
        if ((flags & 1) != 1 && total < 100.0f) {
            total = 100.0f;
        }
        float r = (float)(int)(100.0f * (total * ((float)(rand() % 1001) / 1000.0f))) / 100.0f;
        for (unsigned int i = 0; i < this->mCount; i++) {
            TreasureItem_unk* item = ItemAt_unk(this, i);
            float rate;
            GetRate_unk(item, bits, rate);
            r -= item->mRate * rate;
            if (r < 0.01f) {
                result = i;
                break;
            }
        }
    }
    return result;
}
