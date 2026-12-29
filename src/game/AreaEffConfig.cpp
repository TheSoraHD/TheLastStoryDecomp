#include "game/AreaEffConfig.h"
#include "atn/Csv.h"
#include "atn/Memory.h"
#include "std/vector.h"
#include "std/string.h"
#include "std/string_members.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" float fn_800DC288(const char* s);         // inferred: string to float
extern "C" unsigned int fn_800DC6B4(const char* s);  // inferred: string hash

// inferred: the constructor (0x80042740) and destructor (0x80041C0C) are emitted here as weak
// copies (other files call these copies)
template <>
inline atn::static_string<32>::static_string() {
    mStr[0] = '\0';
}
template <>
inline atn::static_string<32>::~static_string() {}

// inferred: not called: the allocation of the names is asked for before the one of the rows, so its "Memory allocation
// failure" (0x8077733C) comes behind (0x80777320)
inline void ReserveNames_unk(std::vector<atn::static_string<32> >& names, unsigned int n) {
    names.reserve(n);
}

AreaEffConfig* AreaEffConfig::fn_80041A80(atn::Task* parent, const char* path) {
    if (parent != 0) {
        return new ((MemoryTag)12, "", "", 0) AreaEffConfig(parent, path);
    }
    return 0;
}

// inferred: here, behind the constructor: the weak copy 0x80041B90 comes after the constructor of the colors
inline AreaEffEntry_unk::~AreaEffEntry_unk() {}

AreaEffConfig::~AreaEffConfig() {}

int AreaEffConfig::vf0C() {
    if (mBinary.fn_80473F50() == 0) {
        fn_80041D44();
        mBinary.fn_80473F88();
        mFlags |= 4;
        return 1;
    }
    return 0;
}

// inferred: characters of a name of the array (name invented): the copies below do not ask for the weak copies of
// operator[] and of the assignment of the names, which come out later (0x8004274C, 0x8004276C)
static inline const char* NameOf_unk(const atn::SimpleArray<atn::static_string<32> >& names, unsigned int i) {
    return names.mData[i].mStr;
}

// inferred: the copy of the names goes through the Resize_unk with the name argument (one pair of "" in
// .sdata, weak copy 0x80042EEC); the other SimpleArray copies (CharaFaceControl) use Resize_unk(n, heap)
template <>
inline atn::SimpleArray<atn::static_string<32> >& atn::SimpleArray<atn::static_string<32> >::operator=(
    const atn::SimpleArray<atn::static_string<32> >& o) {
    unsigned int n = o.size();
    Resize_unk(n, 0, 0);
    for (unsigned int i = 0; i < mSize; i++) {
        mData[i] = NameOf_unk(o, i);
    }
    return *this;
}

// inferred: the same steps as the assignment above (Resize_unk with the name argument, "" of 0x80042EEC)
template <>
inline atn::SimpleArray<atn::static_string<32> >::SimpleArray(const atn::SimpleArray<atn::static_string<32> >& o) : mData(0) {
    unsigned int n = o.size();
    Resize_unk(n, 0, 0);
    for (unsigned int i = 0; i < mSize; i++) {
        mData[i] = NameOf_unk(o, i);
    }
}

// inferred: push_back of the rows (weak copy 0x800427C8). The same steps as the generic one of std/vector.h, but the
// number of inline levels of each step decides the order of the registers: the ones of the element built in place (r27,
// r26, r25 at 0x800427FC-0x800428B8), of the appended one, of the moved ones and of the destruction of the buffer
// (r25-r27 at 0x80042D18-0x80042DFC). Names invented.
namespace std {
typedef __vec_split_unk<AreaEffEntry_unk> __row_buf_unk;

inline AreaEffEntry_unk* __row_advance_unk(AreaEffEntry_unk* p, unsigned int n) {
    p += n;
    return p;
}
inline void __append_rows_unk(__row_buf_unk& buf, AreaEffEntry_unk* p, unsigned int n, const AreaEffEntry_unk& x) {
    for (; n != 0; n--, p++) {
        new (p) AreaEffEntry_unk(x);
        buf.mSize++;
    }
}
inline void __push_front_rows_unk(__row_buf_unk& buf, AreaEffEntry_unk* p, AreaEffEntry_unk* first,
                                  AreaEffEntry_unk* last) {
    while (first < last) {
        --p;
        --last;
        new (p) AreaEffEntry_unk(*last);
        buf.mStart--;
        buf.mSize++;
    }
}
template <>
inline void __vec_split_unk<AreaEffEntry_unk>::__destroy_front_unk() {
    AreaEffEntry_unk* first = __row_advance_unk(this->mData, mStart);
    AreaEffEntry_unk* last = first + this->mSize;
    while (last > first) {
        --last;
        last->~AreaEffEntry_unk();
    }
    this->mSize = 0;
}
template <>
inline __vec_split_gbase_unk<AreaEffEntry_unk>::~__vec_split_gbase_unk() {
    if (mData != 0) {
        unsigned int n = mSize;
        mSize = 0;
        AreaEffEntry_unk* p = __row_advance_unk(mData, n);
        for (; n != 0; n--) {
            --p;
            p->~AreaEffEntry_unk();
        }
        ::operator delete(mData);
    }
}
template <>
inline void vector<AreaEffEntry_unk>::__insert_realloc_unk(size_type n, const AreaEffEntry_unk& x) {
    __row_buf_unk buf(&this->mCap);
    size_type cap = __grow_cap_unk(this->mSize + n - this->mCap);
    buf.mData = __vec_alloc_sel_unk<AreaEffEntry_unk>::alloc(cap);
    buf.mCap = cap;
    buf.mStart = this->mSize;
    __append_rows_unk(buf, buf.mStart + buf.mData + buf.mSize, n, x);
    __push_front_rows_unk(buf, buf.mStart + buf.mData, this->mData, this->mData + this->mSize);
    __vec_swap_unk(this->mCap, buf.mCap);
    __vec_swap_unk(this->mData, buf.mData);
    __vec_swap_unk(this->mSize, buf.mSize);
}
inline void __push_row_unk(vector<AreaEffEntry_unk>& v, unsigned int n, const AreaEffEntry_unk& x) {
    unsigned int c = v.mCap;
    if (n < c) {
        v.__push_fast_unk(n, x);
        return;
    }
    v.__expand_by_cap_unk(1, c);
    v.__insert_realloc_unk(1, x);
}
template <>
inline void vector<AreaEffEntry_unk>::__push_unk(size_type n, const AreaEffEntry_unk& x) {
    __push_row_unk(*this, n, x);
}
} // namespace std

// inferred: the new size of the buffer is a value kept from before the swaps, in a struct of one field: the original
// loads the 0 into r4 before the three swaps (0x80042624) and stores it once, at the end (0x80042648)
template <>
inline void std::vector<atn::static_string<32> >::__swap_out_unk(std::__vec_split_unk<atn::static_string<32> >& buf) {
    buf.__push_front_unk(this->mData, this->mData + this->mSize);
    struct {
        size_type n;
    } cleared = {0};
    __vec_swap_unk(this->mCap, buf.mCap);
    __vec_swap_unk(this->mData, buf.mData);
    this->mSize = buf.mSize;
    buf.mSize = cleared.n;
}

// inferred: not called (the linker drops it): the original has the weak copies of the assignment of the color
// (0x80042108) and of c_str() (0x8004212C) in front of the ones of the vectors, so an inline function in front of
// fn_80041D44 already used them
inline void SetRow_unk(AreaEffEntry_unk& row, const std::string& kind, int type, const atn::D2A_DrawColor& color) {
    row.mHash = fn_800DC6B4(kind.c_str());
    row.mType = type;
    row.mColor = color;
}

void AreaEffConfig::fn_80041D44() {
    int size = mBinary.fn_8047059C();
    atn::Csv csv((const char*)mBinary.fn_80470580(), size);
    std::vector<AreaEffEntry_unk> entries;
    do {
        std::string kind(csv.fn_8005B9CC());
        if (kind.empty() || kind[0] == ';') {
            continue;
        }
        const char* group = csv.fn_8005B9CC();
        int type = 0;
        if (strcmp(group, "ATTR") == 0) {
            type = 1;
        } else if (strcmp(group, "MAGIC") == 0) {
            type = 2;
        } else if (strcmp(group, "MAGIC_CIRCLE") == 0) {
            type = 3;
        }
        atn::D2A_DrawColor color;
        color.r = fn_800DC288(csv.fn_8005B9CC());
        color.g = fn_800DC288(csv.fn_8005B9CC());
        color.b = fn_800DC288(csv.fn_8005B9CC());
        color.a = fn_800DC288(csv.fn_8005B9CC());
        if (kind == "DEFAULT") {
            mDefault[type] = color;
        } else {
            std::vector<atn::static_string<32> > names;
            while (*csv.fn_8005B9CC() != '\0') {
                names.push_back(atn::static_string<32>(csv.GetField_unk()));
            }
            AreaEffEntry_unk entry;
            entry.mHash = fn_800DC6B4(kind.c_str());
            entry.mType = type;
            entry.mColor = color;
            entry.mNames.Alloc0_unk(names.size());
            for (unsigned int i = 0; i < names.size(); i++) {
                entry.mNames[i] = names[i];
            }
            entries.push_back(entry);
        }
    } while (csv.fn_8005BBF8() != 0);
    mEntries.Alloc0_unk(entries.size());
    for (unsigned int i = 0; i < entries.size(); i++) {
        mEntries[i] = entries[i];
    }
}


// inferred: name at a byte offset of the array (name invented)
static inline const atn::static_string<32>& NameAt_unk(const atn::SimpleArray<atn::static_string<32> >& names,
                                                       unsigned int offset) {
    return *(const atn::static_string<32>*)((const char*)names.mData + offset);
}

// inferred: the inner loop steps a byte offset of its own, declared between the two counts: it takes r27, between
// count (r28, 0x80043038) and n (r26, 0x8004305C); an indexed loop puts it in front of count
const atn::D2A_DrawColor* AreaEffConfig::fn_80043014(int type, const char* name) {
    if (name != 0) {
        unsigned int count = mEntries.mSize;
        unsigned int offset;
        unsigned int n;
        for (unsigned int i = 0; i < count; i++) {
            AreaEffEntry_unk& entry = mEntries[i];
            if (entry.mType == type) {
                n = entry.mNames.mSize;
                unsigned int j;
                for (j = 0, offset = 0; j < n; offset += sizeof(atn::static_string<32>), j++) {
                    if (NameAt_unk(entry.mNames, offset) == name) {
                        return &entry.mColor;
                    }
                }
            }
        }
    }
    return &mDefault[type];
}

// inferred: behind its use: the weak copy 0x80043130 is the last function of the file
#include "atn/static_string_ctor.h"
