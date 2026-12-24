#include "atn/LH_MotionSet.h"
#include "atn/Array_unk.h"
#include "atn/MotionSlot_unk.h"
#include "atn/LoadManager.h"
#include "atn/LoaderFind_unk.h"
#include "atn/Csv.h"
#include "gmk/SeTable.h"
#include "std/vector.h"
#include "atn/ResRef_unk.h"
#include "atn/Model_unk.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" char lbl_8087D710[2]; // inferred: " " (field separators of the tab CSV)

// inferred: one "MOTION" line of the set file: id given by the callback and motion path
struct MotionSetLine_unk {
    int mId;
    atn::FixedString_unk<0x100> mPath; // 0x04
};

typedef int (*MotionSetCallback_unk)(const char* name); // inferred: motion name to id


#include "std/vector_object_unk.h"

namespace std {
// inferred: push_back of the lines (as __vec_object_unk of std/vector_object_unk.h) with the size read once: the
// growth uses the one of push_back (0x80477094). Names invented.
static inline void LineAlloc_unk(vector<MotionSetLine_unk>& v, __vec_object_buf_unk<MotionSetLine_unk>& buf, unsigned int size, unsigned int n) {
    unsigned int cap = v.__grow_cap_unk(size + n - v.mCap);
    buf.mData = __vec_alloc_sel_unk<MotionSetLine_unk>::alloc(cap);
    buf.mCap = cap;
    buf.mStart = v.mSize;
}
static inline void LineAlloc2_unk(vector<MotionSetLine_unk>& v, __vec_object_buf_unk<MotionSetLine_unk>& buf, unsigned int size, unsigned int n) { LineAlloc_unk(v, buf, size, n); }
template <>
inline void vector<MotionSetLine_unk>::__push_unk(size_type n, const MotionSetLine_unk& x) {
    if (n < this->mCap) {
        this->__push_fast_unk(n, x);
        return;
    }
    __expand_by_unk(1);
    __vec_object_buf_unk<MotionSetLine_unk> buf(__vec_object_unk<MotionSetLine_unk>::__alloc_ref_unk(*this));
    LineAlloc2_unk(*this, buf, n, 1);
    __vec_object_unk<MotionSetLine_unk>::__append_copies_unk(buf, 1, x);
    __vec_object_unk<MotionSetLine_unk>::__swap_out_unk(*this, buf);
}
} // namespace std

// inferred: motion of the set (0x10 bytes)
struct MotionSetEntry_unk {
    ~MotionSetEntry_unk();

    int mId;                // inferred: motion id given by the callback
    atn::MotionSlot_unk mSlot; // 0x04
};

// inferred: defined at the top of the file (the copy at 0x80476D00 comes first)
MotionSetEntry_unk::~MotionSetEntry_unk() {}

namespace atn {

// inferred from __vt__Q23atn13LoadMotionSet (0x8078FEC8)
class LoadMotionSet : public LoadCore {
public:
    LoadMotionSet(const char* path) : LoadCore(path), mCallback(0), mParsed(0), m70(0) {}
    virtual ~LoadMotionSet();
    virtual void vf0C();
    void fn_80476ED4();

    SimpleArray<MotionSetEntry_unk> mEntries; // 0x5C
    MotionSetCallback_unk mCallback;         // 0x64
    int mParsed;                             // 0x68
    ResRef_unk m6C;
    int m70; // inferred: set by fn_80476ED4 (was ResRef_unk::m04)
};

LoadMotionSet::~LoadMotionSet() {}

void LoadMotionSet::vf0C() {
    if (mState == 2) {
        if (mParsed != 0) {
            if (mRefCount == 0) {
                fn_80473104(5);
            } else {
                int done = 1;
                for (unsigned int i = 0; i < mEntries.mSize; i++) {
                    if (mEntries.mData[i].mSlot.mMotion.fn_800A0448() != 0) {
                        done = 0;
                    }
                }
                if (done) {
                    m6C.fn_80470528();
                    fn_80473104(3);
                }
            }
        } else {
            fn_80476ED4();
            mParsed = 1;
        }
    }
}

// inferred: reads the CSV of the set ("MOTION <path> <name>" and "PACK <name>" lines).
void LoadMotionSet::fn_80476ED4() {
    std::vector<MotionSetLine_unk> lines;
    int size = (int)m50;
    const char* text = (const char*)m54;
    CsvTab csv(text, size);
    csv.fn_8005BCE8(lbl_8087D710);
    do {
        const char* field = csv.fn_8005B9CC();
        if (field[0] == ';') {
            continue;
        }
        if (strcmp(field, "MOTION") == 0) {
            MotionSetLine_unk line;
            line.mPath = csv.fn_8005B9CC();
            line.mId = mCallback(csv.fn_8005B9CC());
            if (line.mId >= 0) {
                std::vector<MotionSetLine_unk>& list = lines;
                list.push_back(line);
            }
        } else if (strcmp(field, "PACK") == 0) {
            if (m70 == 0) {
                m6C.fn_80470364(csv.fn_8005B9CC(), 0, 0, 1);
            }
        }
    } while (csv.fn_8005BBF8() != 0);
    mEntries.Resize_unk(lines.mSize, 6);
    for (unsigned int i = 0; i < mEntries.mSize; i++) {
        mEntries.mData[i].mId = lines.begin()[i].mId;
        mEntries.mData[i].mSlot.mMotion.fn_800A03E4(lines.begin()[i].mPath.c_str());
    }
    fn_80473130();
}

void LH_MotionSet::vf0C(const char* path) {
    fn_80473F88();
    LoadMotionSet* core = lbl_8087F518->Get_unk<LoadMotionSet>(path, 1);
    mCore = core;
    core->mCallback = (MotionSetCallback_unk)mCallback;
}
} // namespace atn

// inferred: as LH_MotionSet::vf0C but always loads a new copy (not shared) and marks it
void atn::LH_MotionSet::fn_80477694(const char* path) {
    this->fn_80473F88();
    this->mCore = lbl_8087F518->Get_unk<atn::LoadMotionSet>(path, 0);
    ((atn::LoadMotionSet*)this->mCore)->mCallback = (MotionSetCallback_unk)this->mCallback;
    ((atn::LoadMotionSet*)this->mCore)->m70 = 1;
}

// inferred: loop over the entries in an inline (gives the counter/offset registers of the original);
// name invented
inline void ApplyMotions_unk(atn::LoadMotionSet* core, atn::Model* model) {
    for (unsigned int i = 0; i < core->mEntries.size(); i++) {
        model->fn_80097A9C(core->mEntries[i].mId, &core->mEntries[i].mSlot.mMotion);
    }
}

// inferred: gives every motion of the set to `model`
void atn::LH_MotionSet::fn_804776F4(atn::Model* model) {
    atn::LoadMotionSet* core = (atn::LoadMotionSet*)this->mCore;
    if (core != 0) {
        ApplyMotions_unk(core, model);
    }
}
