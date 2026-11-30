#include "atn/EfpData_unk.h"
#include "atn/Memory.h"
#include "std/string_members.h"
#include "std/ios_init.h"
#include "math/DegToRad_unk.h"

// Effect sequences (.efp text files: "EffectSequencer", "EffectLine", "Effect" blocks with
// Frame/Pos/Rot/Scl/Color/Parent and "Throw" sub-blocks). Name of the file invented (its pool
// starts with "EffectSequencer").

extern "C" int sprintf(char* buf, const char* format, ...);
extern "C" int fn_800DC12C(const char* s);          // inferred: string to int (atn/Util_unk.cpp)
extern "C" float fn_800DC288(const char* s);        // inferred: string to float (atn/Util_unk.cpp)
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: CRC-32 of a string (atn/Util_unk.cpp)
extern "C" int fn_80237784(atn::EffFile* loader, int frames); // inferred: (atn/EfpHandle_unk.cpp)

#include "atn/TextParser_unk.h"

EfpData_unk::EfpData_unk() : mCount(0), mElems(0), mState(0), mLength(0), mEnd(0) {}

EfpElem_unk::~EfpElem_unk() {}

void EfpData_unk::fn_802437B4(const char* path) {
    mState = 1;
}

void EfpData_unk::fn_802437C0() {
    if (mElems != 0) {
        delete[] mElems;
    }
    mElems = 0;
    mCount = 0;
    mState = 0;
}

int EfpData_unk::fn_80243814(void* data, void* size) {
    switch (mState) {
    case 1:
        fn_802438D4(data, size);
        mState = 2;
    case 2:
        for (unsigned int i = 0; i < mCount; i++) {
            if (mElems[i].mLoader.IsLoading()) {
                return 1;
            }
        }
        fn_802440F0();
        mState = 3;
        break;
    }
    return 0;
}

EfpElem_unk* EfpData_unk::fn_802438C4(int index) {
    return &mElems[index];
}

void EfpData_unk::fn_802438D4(void* data, void* size) {
    TextParser_unk parser(data, size);
    int index = 0;
    int state = 0;
    int version = 1;
    mEnd = 0;
    while (parser.fn_800E0D54()) {
        int type = parser.GetType_unk();
        if (type == 1) {
            std::string name = *parser.fn_800E0F84();
            switch (state) {
            case 0:
                if (name == "EffectSequencer") {
                    version = fn_800DC12C(parser.fn_800E114C(0)->c_str());
                } else if (name == "EffectLine") {
                    fn_80243FAC(fn_800DC12C(parser.fn_800E114C(0)->c_str()), 7, "EffectLine");
                } else if (name == "Effect") {
                    char path[0x100];
                    sprintf(path, "%s", parser.fn_800E114C(0)->c_str());
                    fn_802438C4(index)->mLoader.LoadRequest(path);
                    fn_802438C4(index)->m00 = fn_800DC12C(parser.fn_800E114C(1)->c_str());
                    state = 1;
                }
                break;
            case 1:
                if (name == "Frame") {
                    fn_802438C4(index)->mStart = fn_800DC12C(parser.fn_800E114C(0)->c_str());
                    fn_802438C4(index)->mEnd = fn_800DC12C(parser.fn_800E114C(1)->c_str());
                    mEnd = mEnd > fn_802438C4(index)->mEnd ? mEnd : fn_802438C4(index)->mEnd;
                } else if (name == "Pos") {
                    fn_802438C4(index)->mPos.x = fn_800DC288(parser.fn_800E114C(0)->c_str());
                    fn_802438C4(index)->mPos.y = fn_800DC288(parser.fn_800E114C(1)->c_str());
                    fn_802438C4(index)->mPos.z = fn_800DC288(parser.fn_800E114C(2)->c_str());
                } else if (name == "Rot") {
                    fn_802438C4(index)->mRot.x = fn_800DC288(parser.fn_800E114C(0)->c_str());
                    fn_802438C4(index)->mRot.y = fn_800DC288(parser.fn_800E114C(1)->c_str());
                    fn_802438C4(index)->mRot.z = fn_800DC288(parser.fn_800E114C(2)->c_str());
                    fn_DegToRad_unk(&fn_802438C4(index)->mRot.x);
                } else if (name == "Scl") {
                    fn_802438C4(index)->mScale = fn_800DC288(parser.fn_800E114C(0)->c_str());
                } else if (name == "Color") {
                    fn_802438C4(index)->mColor0 = fn_800DC288(parser.fn_800E114C(0)->c_str());
                    fn_802438C4(index)->mColor1 = fn_800DC288(parser.fn_800E114C(1)->c_str());
                    fn_802438C4(index)->mColor2 = fn_800DC288(parser.fn_800E114C(2)->c_str());
                    fn_802438C4(index)->mColor3 = fn_800DC288(parser.fn_800E114C(3)->c_str());
                } else if (name == "Parent") {
                    fn_802438C4(index)->mParent = fn_800DC12C(parser.fn_800E114C(0)->c_str());
                    std::string node = *parser.fn_800E114C(1);
                    fn_802438C4(index)->mNode = fn_800DC6B4(node.c_str());
                    fn_802438C4(index)->m40 = fn_800DC12C(parser.fn_800E114C(3)->c_str());
                    fn_802438C4(index)->m44 = fn_800DC12C(parser.fn_800E114C(4)->c_str());
                    if (version < 2 && fn_802438C4(index)->m44 == 0) {
                        fn_802438C4(index)->m44 = -1;
                    }
                } else if (name == "Throw") {
                    state = 2;
                } else if (name == "Erase") {
                }
                break;
            }
        } else if (type == 2) {
            std::string name = *parser.fn_800E0F84();
            switch (state) {
            case 1:
                if (name == "Effect") {
                    state = 0;
                    index++;
                }
                break;
            case 2:
                if (name == "Throw") {
                    state = 1;
                }
                break;
            }
        }
        parser.fn_800E0D70();
    }
}

inline void EfpData_unk::fn_80243FAC(int count, int heap, const char* name) {
    if (mElems != 0) {
        delete[] mElems;
    }
    mCount = count;
    if (count != 0) {
        mElems = new ((MemoryTag)heap, "", "", 0) EfpElem_unk[count];
    } else {
        mElems = 0;
    }
}

void EfpData_unk::fn_802440F0() {
    mLength = 1;
    for (int i = 0; i < mCount; i++) {
        EfpElem_unk* elem = fn_802438C4(i);
        if (elem->m00 != 0) {
            int frames = elem->mEnd - elem->mStart;
            int length = fn_80237784(&elem->mLoader, frames < 0 ? 0 : frames);
            if (length == 0) {
                mLength = 0;
                break;
            }
            length += elem->mStart;
            mLength = mLength > length ? mLength : length;
        }
    }
    if (mLength < mEnd) {
        mEnd = mLength;
    }
}
