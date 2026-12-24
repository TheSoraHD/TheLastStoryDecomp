// inferred file name (splits-auto): run-length table of u16 values (route links between points,
// read by ChaserNpc, CrowdSimulation, Augur, MeetingSpot and built by GameScene).
#include "atn/Memory.h"
#include "atn/Csv.h"
#include "std/vector.h"

extern "C" int atoi(const char* s);

#include "game/U16Table_unk.h"

// inferred: the same pair with a constructor, collected in a std::vector while building (the two words in a base: the
// copies of the vector move them as one word); names invented
struct U16Pair0_unk {
    unsigned short mCount;
    unsigned short mValue;
};
struct U16RunPair_unk : U16Pair0_unk {
    U16RunPair_unk(unsigned short count, unsigned short value) { mCount = count; mValue = value; }
};

namespace std {

// inferred: the runs are stored like int elements (size incremented first, element assigned) but
// moved with copy construction when the vector grows
template <>
struct __vec_imp_unk<U16RunPair_unk> : public __vec_storage_unk<U16RunPair_unk> {
    ~__vec_imp_unk() {}
    void __push_fast_unk(unsigned int n, const U16RunPair_unk& x) {
        this->mSize = n + 1;
        this->mData[this->mSize - 1] = x;
    }
};

template <>
struct __vec_split_unk<U16RunPair_unk> : public __vec_split_base_unk<U16RunPair_unk> {
    enum { __clear_src_unk = 1 }; // inferred: see std/vector.h
    __vec_split_unk(void* alloc) : __vec_split_base_unk<U16RunPair_unk>(alloc), mStart(0) {}
    U16RunPair_unk* begin() { return this->mData + mStart; }
    void push_back(const U16RunPair_unk& x) {
        begin()[this->mSize] = x;
        this->mSize++;
    }
    void __append_copies_unk(unsigned int n, const U16RunPair_unk& x) {
        for (; n != 0; n--) {
            push_back(x);
        }
    }
    void __push_front_unk(U16RunPair_unk* first, U16RunPair_unk* last) {
        U16RunPair_unk* p = begin();
        while (last > first) {
            --last;
            new (--p) U16RunPair_unk(*last);
            mStart--;
            this->mSize++;
        }
    }
    unsigned int mStart;
};

// inferred: reallocation of push_back inlined in fn_803CCF68/fn_803CD598: the capacity read before the growth travels
// in a one-field struct (r27 in the original, 0x803CD67C, ahead of the constants of the loop: with a plain local or a
// reference it goes behind them; same form as vector<int> in db/ArrowSet_unk). Same steps as __alloc_split_unk of
// std/vector.h
struct __run_cap_unk {
    unsigned int mCap;
};
static inline unsigned int __run_max_unk() { return (unsigned int)-1 / sizeof(U16RunPair_unk); }
static inline unsigned int __run_grow_unk(__run_cap_unk old, unsigned int n) {
    if (n > __run_max_unk() - old.mCap) {
        __msl_error("vector length error");
    }
    unsigned int cap = old.mCap;
    if (cap < __run_max_unk() / 3) {
        cap += __vec_max_unk((unsigned int)((cap + 1) * 3 / 5), n);
    } else if (cap < __run_max_unk() / 3 * 2) {
        cap += __vec_max_unk((unsigned int)((cap + 1) / 2), n);
    } else {
        cap = __run_max_unk();
    }
    if (cap > __run_max_unk()) {
        __msl_error("vector length error");
    }
    return cap;
}

static inline void __run_alloc_unk(vector<U16RunPair_unk>& v, __vec_split_unk<U16RunPair_unk>& buf, unsigned int n) {
    __run_cap_unk old;
    old.mCap = v.mCap;
    unsigned int cap = __run_grow_unk(old, v.mSize + n - old.mCap);
    buf.mData = __vec_alloc_sel_unk<U16RunPair_unk>::alloc(cap);
    buf.mCap = cap;
    buf.mStart = v.mSize;
}

template <>
struct __vec_grow_sel_unk<U16RunPair_unk> {
    static void __alloc_split_unk(vector<U16RunPair_unk>& v, __vec_split_unk<U16RunPair_unk>& buf, unsigned int n) {
        __run_alloc_unk(v, buf, n);
    }
};

} // namespace std



// inferred: builds the table from `count` values
void U16Table_unk::fn_803CCF64(const unsigned short* values, unsigned int count) {
    fn_803CCF68(values, count);
}

// inferred: copies a run of the vector to the table; name invented
static inline void CopyRun_unk(U16Run_unk& dst, const U16RunPair_unk& src) {
    dst.mCount = src.mCount;
    dst.mValue = src.mValue;
}

// inferred: appends a run (the pair is built before the vector is loaded)
static inline void PushRun_unk(const U16RunPair_unk& run, std::vector<U16RunPair_unk>* runs) {
    runs->push_back(run);
}

void U16Table_unk::fn_803CCF68(const unsigned short* values, unsigned int count) {
    if (count == 0) {
        return;
    }
    this->mCount = count;
    std::vector<U16RunPair_unk> runs;
    unsigned short run;
    unsigned short value;
    const unsigned short* p = values;
    for (unsigned int i = 0; i < count; p++, i++) {
        if (i == 0) {
            value = *p;
            run = 1;
        } else if (value != *p) {
            PushRun_unk(U16RunPair_unk(run, value), &runs);
            value = *p;
            run = 1;
        } else {
            run++;
        }
    }
    PushRun_unk(U16RunPair_unk(run, value), &runs);
    this->mRuns = runs.size();
    this->mData = new ((MemoryTag)3, "", "", 0) U16Run_unk[this->mRuns];
    for (unsigned short i = 0; i < this->mRuns; i++) {
        CopyRun_unk(this->mData[i], runs[i]);
    }
}

// inferred: builds the table from "value,count" pairs of a CSV
void U16Table_unk::fn_803CD598(atn::Csv* csv, unsigned int count) {
    if (count == 0) {
        return;
    }
    this->mCount = count;
    std::vector<U16RunPair_unk> runs;
    for (;;) {
        const char* field = csv->fn_8005B9CC();
        if (*field == 0) {
            break;
        }
        unsigned short value = atoi(field);
        unsigned short run = atoi(csv->fn_8005B9CC());
        PushRun_unk(U16RunPair_unk(run, value), &runs);
    }
    this->mRuns = runs.size();
    this->mData = new ((MemoryTag)3, "", "", 0) U16Run_unk[this->mRuns];
    for (unsigned short i = 0; i < this->mRuns; i++) {
        CopyRun_unk(this->mData[i], runs[i]);
    }
}

void U16Table_unk::fn_803CD918() {
    ::operator delete[](this->mData);
    this->mData = 0;
    this->mCount = 0;
    this->mRuns = 0;
}

// inferred: value at `index`
unsigned short U16Table_unk::fn_803CD958(unsigned int index) const {
    unsigned short end = 0;
    for (unsigned short i = 0; i < this->mRuns; i++) {
        end += this->mData[i].mCount;
        if (index < end) {
            return this->mData[i].mValue;
        }
    }
    return 0;
}
