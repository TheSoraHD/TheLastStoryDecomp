#ifndef ATN_D2A_DATA_H
#define ATN_D2A_DATA_H

#include "atn/D2A_Common.h"
#include "atn/Memory.h"
#include "std/string.h"
#include "std/vector.h"

namespace atn {

// inferred: memory pool where the elements are constructed (name invented). A template: its two "" are emitted
// before the ones of D2A_PtrArray_unk::Reserve, first used in the same function (the literals of a unit come out in
// the reverse order; 0x8087DAD8 and 0x8087DAE0, atn/D2A_Data)
template <class T>
class D2A_Pool_unk {
public:
    D2A_Pool_unk() : mSize(0), mData(0), mUsed(0) {}
    ~D2A_Pool_unk() {
        if (mData != 0) {
            delete[] mData;
        }
        mData = 0;
        mSize = 0;
    }

    void Init(unsigned int size) {
        if (mData != 0) {
            delete[] mData;
        }
        mSize = size;
        if (size != 0) {
            mData = new ((MemoryTag)8, "", "", 0) T[size];
        } else {
            mData = 0;
        }
        mUsed = 0;
    }

    unsigned int mSize;   // 0x00
    T* mData;             // 0x04
    unsigned int mUsed;   // 0x08
};

// inferred: growable array of pointers {size, capacity, data} (name invented)
template <class T>
class D2A_PtrArray_unk {
public:
    D2A_PtrArray_unk() : mSize(0), mCapacity(0), mData(0) {}
    ~D2A_PtrArray_unk() {
        if (mData != 0) {
            delete[] mData;
        }
    }

    void Reserve(unsigned int n, int heap = 0) {
        if (mCapacity > n) {
            return;
        }
        T* data = new ((MemoryTag)heap, "", "", 0) T[n];
        if (mData != 0) {
            unsigned int count = (n > mSize) ? mSize : n;
            for (unsigned int i = 0; i < count; i++) {
                data[i] = mData[i];
            }
            delete[] mData;
        }
        mData = data;
        mCapacity = n;
    }

    void PushBack(const T& value) {
        if (mData == 0 || mCapacity == 0) {
            Reserve(8);
        } else if (mSize >= mCapacity) {
            Reserve(mSize * 2);
        }
        mData[mSize] = value;
        mSize++;
    }

    // inferred: stores the address of `obj` (computed after the growth; D2A_Message::vf0C)
    template <class U>
    void PushBackRef_unk(U& obj) {
        if (mData == 0 || mCapacity == 0) {
            Reserve(8);
        } else if (mSize >= mCapacity) {
            Reserve(mSize * 2);
        }
        mData[mSize] = &obj;
        mSize++;
    }

    // codegen: removes the first entry equal to value (D2A_Layout_unk, 0x801FE89C-0x801FEB1C);
    // a find followed by an erase that reloads mData on every move
    void Remove(const T& value) {
        T* it;
        T* end;
        T* data = mData;
        end = data + mSize;
        it = data;
        while (it != end) {
            if (*it == value) {
                if (it == end) {
                    return;
                }
                unsigned int offset;
                unsigned int index = it - data;
                offset = index * sizeof(T);
                while (index < mSize - 1) {
                    data = mData;
                    T* entry = (T*)((char*)data + offset);
                    index++;
                    offset += sizeof(T);
                    entry[0] = entry[1];
                }
                mSize = mSize - 1;
                return;
            }
            it++;
        }
    }

    unsigned int Size() const { return mSize; }
    T& operator[](unsigned int i) { return mData[i]; }

    unsigned int mSize;     // 0x00
    unsigned int mCapacity; // 0x04
    T* mData;               // 0x08
};

// inferred: array allocated by the loader {count, data} (name invented)
template <class T>
class D2A_Buffer_unk {
public:
    D2A_Buffer_unk() : mCount(0), mData(0) {}
    ~D2A_Buffer_unk() { Clear(); }

    void Clear() {
        if (mData != 0) {
            delete[] mData;
        }
        mData = 0;
        mCount = 0;
    }
    // inferred: used by the loader 0x801FFA04 (name invented)
    void Alloc(unsigned int count) {
        if (mData != 0) {
            delete[] mData;
        }
        mCount = count;
        if (count != 0) {
            mData = new ((MemoryTag)8, "", "", 0) T[count];
        } else {
            mData = 0;
        }
    }

    unsigned int mCount; // 0x00
    T* mData;            // 0x04
};

// inferred: layout of the elements (functions 0x801FDE94-0x801FF8EC; name invented)
struct D2A_TextParam_unk;
struct D2A_TexAnim_unk;

// inferred: header of the layout of a d2anime file: sizes of the six arrays (D2A_Layout_unk::fn_801FE090)
struct D2A_LayoutHeader_unk {
    int m00;
    int m04;
    int m08;
    int m0C;
    int m10;
    int m14;
};

class D2A_Layout_unk {
public:
    void fn_801FE090(D2A_LayoutHeader_unk*);
    void fn_801FE89C(atn::D2A_Anim_unk<1>*);
    void fn_801FE91C(atn::D2A_Anim_unk<5>*);
    void fn_801FE99C(atn::D2A_TexAnim_unk*);
    void fn_801FEA1C(atn::D2A_Anim_unk<4>*);
    void fn_801FEA9C(atn::D2A_TextParam_unk*);
    void fn_801FEB1C(atn::D2A_IntAnim_unk*);
    atn::D2A_Anim_unk<1>* fn_801FEB9C(const char*);
    atn::D2A_Anim_unk<5>* fn_801FEC08(const char*);
    atn::D2A_TextParam_unk* fn_801FEC74(const char*);
    void fn_801FECE0(unsigned int, float);
    void fn_801FED24(unsigned int, int, float);
    void fn_801FED70(unsigned int, int, float);
    void fn_801FEDBC(unsigned int, int, float);
    void fn_801FEE08(unsigned int, const wchar_t*);
    void fn_801FEEFC(unsigned int, int);
    void fn_801FEF40(int);
    D2A_Layout_unk();  // 0x801FDE94
    ~D2A_Layout_unk(); // 0x801FDEE4

    D2A_PtrArray_unk<D2A_Anim_unk<1>*> mAnims1; // 0x00: inferred: animated values registered by the elements
    D2A_PtrArray_unk<D2A_Anim_unk<5>*> mAnims5; // 0x0C
    D2A_PtrArray_unk<D2A_TexAnim_unk*> mTextureAnims; // 0x18: inferred: texture UV animations
    D2A_PtrArray_unk<D2A_Anim_unk<4>*> mAnims4; // 0x24
    D2A_PtrArray_unk<D2A_TextParam_unk*> mTexts; // 0x30: inferred: text parameters of the messages
    D2A_PtrArray_unk<D2A_IntAnim_unk*> mIntAnims; // 0x3C
};

// inferred: entries of the loader tables (sizes from the loader 0x801FFA04)
struct D2A_Entry8a_unk {
    D2A_Entry8a_unk(); // 0x80201DC4
    int m00;
    int m04;
};
struct D2A_Entry8b_unk {
    D2A_Entry8b_unk(); // 0x80201DD4
    int m00;
    float m04; // inferred: cleared with 0.0f (same layout as D2A_ParamTable::Entry)
};
struct D2A_NameEntry_unk {
    unsigned int mKey;
    std::basic_string<wchar_t> mName; // 0x04: inferred: wide (assigned from UTF-16 by the loader)
};
struct D2A_Name_unk {
    D2A_Name_unk(); // 0x80201DE8
    ~D2A_Name_unk();
    D2A_NameEntry_unk mEntry;
};
// inferred: {key, value} pair
// inferred: a track of the layout is an animated value with one table (D2A_Anim_unk<1>, as the values of the
// elements); its table is a D2A_ParamTable
struct D2A_TrackKey_unk { // inferred: {key, value} as words (the text keys clear them as integers)
    int mKey;
    int mValue;
};
typedef D2A_ParamTable D2A_TrackTable_unk;
struct D2A_Track_unk : public D2A_Anim_unk<1> {
    D2A_Track_unk(); // 0x801EFAB8
};

// inferred: animation data of a d2anime file (0xA8 bytes)
class D2A_Data {
public:
    D2A_Data();          // 0x801EEE54
    virtual ~D2A_Data(); // 0x801EEF74
    virtual void vf0C(); // 0x801EF894: inferred: update
    virtual void vf10(); // 0x801EF944: inferred: draw
    virtual void vf14(); // 0x801EF7E0: inferred: clear

    void fn_801EF15C(unsigned int textures, unsigned int messages, unsigned int frames, unsigned int lines,
                     unsigned int references, unsigned int windows); // inferred: reserves the elements
    void AllocTracks_unk(unsigned int count); // inferred: no address (see the .cpp)
    D2A_Common* fn_801EF36C(int type, unsigned short id);            // inferred: creates an element
    int fn_801EF9B4();                        // inferred: nonzero while textures are loading
    D2A_Common* fn_801EFA38(unsigned int id); // inferred: element by id
    D2A_Common* fn_801EFA78(unsigned int id); // inferred: element by name hash
    void fn_801EFB00();                       // inferred: computes the end frame

    D2A_PtrArray_unk<D2A_Common*> mElements; // 0x04
    D2A_Layout_unk m10;
    float mEndFrame; // 0x58
    float mFrame;    // 0x5C
    float m60;
    float m64;
    D2A_Buffer_unk<D2A_Entry8a_unk> m68;
    D2A_Buffer_unk<D2A_Entry8b_unk> m70;
    D2A_Buffer_unk<D2A_Name_unk> m78;
    D2A_Buffer_unk<unsigned char> m80; // inferred: byte code of the expressions (see fn_800A6E8C)
    D2A_Buffer_unk<D2A_Track_unk> mTracks; // 0x88
    D2A_Pool_unk<unsigned char> mPool;     // 0x90
    void (*m9C)(D2A_Common* element, D2A_DrawColor* color, void* outlineColor); // inferred: message draw callback
    void* mA0; // inferred: draw callback (see D2A_Window)
    int mA4;
};

} // namespace atn

// inferred: resolves the variable references of byte code (1-based indices into vars; atn/ParseTree.cpp)
extern "C" void fn_800A6E8C(atn::D2A_Buffer_unk<unsigned char>* code, std::vector<float*>* vars);

#endif
