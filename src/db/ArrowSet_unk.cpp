#include "atn/Csv.h"
#include "atn/LoadManager.h"
#include "atn/Memory.h"
#include "atn/Array_unk.h"
#include "std/vector.h"

extern "C" int atoi(const char* s);
extern "C" int fn_800DC12C(const char* s); // inferred: string to int

// inferred: resource manager (lbl_8087F518): loads a whole file / releases it
namespace atn {
class Loader;
}
extern "C" atn::Loader* lbl_8087F518;

#include "db/ArrowSet_unk.h"

// inferred: reallocation of vector<int> (inlined in fn_80207310): the capacity read before the growth travels in a
// one-field struct (r22 in the original, 0x80207544, ahead of the constants of the loop: with a plain local or a
// reference it goes behind them). Same steps as the generic __insert_realloc_unk of std/vector.h
namespace std {
struct __int_cap_unk {
    unsigned int mCap;
};
static inline unsigned int __int_max_unk() { return (unsigned int)-1 / sizeof(int); }
static inline unsigned int __int_grow_unk(__int_cap_unk old, unsigned int n) {
    if (n > __int_max_unk() - old.mCap) {
        __msl_error("vector length error");
    }
    unsigned int cap;
    if (old.mCap < __int_max_unk() / 3) {
        cap = old.mCap + __vec_max_unk((unsigned int)((old.mCap + 1) * 3 / 5), n);
    } else if (old.mCap < __int_max_unk() / 3 * 2) {
        cap = old.mCap + __vec_max_unk((unsigned int)((old.mCap + 1) / 2), n);
    } else {
        cap = __int_max_unk();
    }
    if (cap > __int_max_unk()) {
        __msl_error("vector length error");
    }
    return cap;
}
template <>
inline void vector<int>::__insert_realloc_unk(size_type n, const int& x) {
    __vec_split_unk<int> buf(&this->mCap);
    __int_cap_unk old;
    old.mCap = this->mCap;
    size_type cap = __int_grow_unk(old, this->mSize + n - old.mCap);
    buf.mData = __vec_alloc_sel_unk<int>::alloc(cap);
    buf.mCap = cap;
    buf.mStart = this->mSize;
    buf.__append_copies_unk(n, x);
    __swap_out_unk(buf);
}
} // namespace std

// inferred: the destructor of the local list tests `this` three times (one level more than a
// plain std::vector)
struct IntList_unk : public std::vector<int> {};

static const char sFileNameStr[] = "/boot/arrow_set.csv";
static const char* const sFileName = sFileNameStr; // inferred: .rodata array + .sdata2 pointer

static ArrowSetEntry_unk* sEntries;
static int sCount;

// inferred: loads /boot/arrow_set.csv
extern "C" void fn_80207310() {
    if (sEntries == 0) {
        unsigned long size;
        void* data = lbl_8087F518->fn_8046DC5C(sFileName, &size, 0x20);
        atn::Csv csv((const char*)data, size);
        while (csv.fn_8005BBF8() != 0) {
            const char* field = csv.fn_8005B9CC();
            if (*field == '\0' || *field == ';') {
                continue;
            }
            sCount++;
        }
        sEntries = new ((MemoryTag)3, "", "", 0) ArrowSetEntry_unk[sCount];
        csv.SetData((const char*)data, size);
        int i = 0;
        while (csv.fn_8005BBF8() != 0) {
            const char* field = csv.fn_8005B9CC();
            if (*field == '\0' || *field == ';') {
                continue;
            }
            ArrowSetEntry_unk* entry = &sEntries[i];
            entry->mId = fn_800DC12C(field);
            csv.fn_8005B9CC(); // inferred: a column that is not used
            IntList_unk values;
            for (;;) {
                const char* value = csv.fn_8005B9CC();
                if (*value == '\0') {
                    break;
                }
                values.push_back(atoi(value));
            }
            entry->mValues.Resize_unk(values.size(), 1, 0);
            for (unsigned int j = 0; j < values.size(); j++) {
                entry->mValues.mData[j] = values[j];
            }
            i++;
        }
        lbl_8087F518->fn_8046DD20(data);
    }
}

extern "C" ArrowSetEntry_unk* fn_8020787C(int id) {
    for (int i = 0; i < sCount; i++) {
        if (id == sEntries[i].mId) {
            return &sEntries[i];
        }
    }
    return 0;
}
