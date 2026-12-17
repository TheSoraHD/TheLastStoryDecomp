#include "atn/D2A_Data.h"
#include "atn/D2A_Common.h"
#include "atn/D2A_MessageTable_unk.h"
#include "atn/Memory.h"
#include "std/vector.h"
#include "std/string_members.h"
#include "std/ios_init.h"

// Loader of the d2anime files (.d2b): header, tables of keys and names, expression byte code,
// tracks and the elements (textures, messages, frames, lines, references and windows). Names
// invented (file between D2A_Window and D3Anime; called by D2A_Task::vf0C).

struct D2A_MessageTable_unk;
// inferred: text of an id from the table of texts (atn/D2A_MessageTable_unk.cpp)
// inferred: functions of the layout and the elements (automatic names)
// inferred: resolves the variables of the expression byte code (atn/ParseTree.cpp)
extern "C" void fn_800A6E8C(atn::D2A_Buffer_unk<unsigned char>* code, std::vector<float*>* vars);

namespace atn {

// inferred: table of names of an element (as D2A_ParamTable)
struct D2A_NameTable_unk {
    D2A_Name_unk* mEntries; // 0x00
    int mCount;             // 0x04
};
// inferred: texts of a message: id of the text and one table (as D2A_Anim_unk)
struct D2A_TextGroup_unk {
    unsigned int mName;           // 0x00
    D2A_NameTable_unk mTables[1]; // 0x04
};
// inferred: message element
struct D2A_MessageData_unk : public D2A_Common {
    unsigned short mFont;  // 0x12C
    unsigned short mAlign; // 0x12E
    float m130;
    D2A_TextGroup_unk mTexts; // 0x134
};

// inferred: reference and window elements
struct D2A_ParamsData_unk : public D2A_Common {
    int m12C;
    int m130;
    int m134;
    int m138;
    int m13C;
};
struct D2A_GroupData_unk : public D2A_Common {
    D2A_Buffer_unk<unsigned int> mChildren; // 0x12C: ids, then elements
};

// inferred: state of the loader
struct D2A_LoadContext_unk {
    D2A_Data* mData;
    D2A_MessageTable_unk* mTable;
    int mVersion;
    int mArg;
};

// inferred: points a key table to the keys of the file
template <class T>
inline void SetTable_unk(D2A_ParamTable* table, T* entries, int count) {
    table->mEntries = (D2A_ParamTable::Entry*)entries;
    table->mCount = count;
}
inline void SetTable_unk(D2A_NameTable_unk* table, D2A_Name_unk* names, int count) {
    table->mEntries = names;
    table->mCount = count;
}
template <class T>
inline void SetTable_unk(D2A_IntParamTable* table, T* entries, int count) {
    table->mEntries = (D2A_IntParamTable::Entry*)entries;
    table->mCount = count;
}

// inferred: reader of the file
struct D2A_Reader_unk {
    template <class T>
    void Read(T* dst) {
        memcpy(dst, mData + mPos, sizeof(T));
        mPos += sizeof(T);
    }
    template <class T>
    void ReadArray(T* dst, int count) {
        memcpy(dst, mData + mPos, count * sizeof(T));
        mPos += count * sizeof(T);
    }
    void ReadBytes(void* dst, int size) {
        if (size > 0) {
            memcpy(dst, mData + mPos, size);
            mPos += size;
        }
    }
    void ReadString(std::string& s) {
        char buf[256];
        int len;
        Read(&len);
        ReadBytes(buf, len);
        buf[len] = 0;
        s = buf;
    }
    // inferred: N tables of D2A_Anim_unk<N> (or D2A_TexAnim_unk); the array of keys in a reference (its
    // address folds into the accesses and its base is a plain temporary: registers of 0x80200ED0)
    template <class G>
    void ReadTracks(G* group) {
        unsigned int i;
        D2A_Buffer_unk<D2A_Entry8b_unk>& keys = mCtx->mData->m70;
        int count = 0;
        Read(&count);
        group->mName = count;
        for (i = 0; i < sizeof(group->mTables) / sizeof(group->mTables[0]); i++) {
            int value = 0;
            int index = 0;
            Read(&value);
            Read(&index);
            if (index >= 0 && keys.mCount != 0) {
                SetTable_unk(&group->mTables[i], &keys.mData[index], value);
            }
        }
    }
    // inferred: the same for the integer table (m68) and for the texts (m78)
    void ReadTracksA(D2A_IntAnim_unk* group) {
        unsigned int i;
        D2A_Buffer_unk<D2A_Entry8a_unk>& keys = mCtx->mData->m68;
        int count = 0;
        Read(&count);
        group->mName = count;
        for (i = 0; i < 1; i++) {
            int value = 0;
            int index = 0;
            Read(&value);
            Read(&index);
            if (index >= 0 && keys.mCount != 0) {
                SetTable_unk(&group->mTables[i], &keys.mData[index], value);
            }
        }
    }
    void ReadTexts(D2A_TextGroup_unk* group) {
        unsigned int i;
        D2A_Buffer_unk<D2A_Name_unk>& names = mCtx->mData->m78;
        int count = 0;
        Read(&count);
        group->mName = count;
        for (i = 0; i < 1; i++) {
            int value = 0;
            int index = 0;
            Read(&value);
            Read(&index);
            if (index >= 0 && names.mCount != 0) {
                SetTable_unk(&group->mTables[i], &names.mData[index], value);
            }
        }
    }

    const char* mData;          // 0x00
    int mSize;                  // 0x04
    int mPos;                   // 0x08
    D2A_LoadContext_unk* mCtx;  // 0x0C
};

} // namespace atn

using namespace atn;

extern "C" void fn_80200ED0(D2A_Reader_unk* reader, const char* name, D2A_Common* element);
extern "C" void fn_80201794(D2A_Reader_unk* reader, const char* name, D2A_Common* element);
// inferred: the readers are called through inline functions (order of the arguments, 0x802006A0)
static inline void ReadElement_unk(D2A_Reader_unk* reader, const char* name, D2A_Common* element) {
    fn_80200ED0(reader, name, element);
}
static inline void ReadTexture_unk(D2A_Reader_unk* reader, const char* name, D2A_Common* element) {
    fn_80201794(reader, name, element);
}

// inferred: growth of vector<float*>::resize (0x802002A4): as __append_unk of std/vector.h, with the capacity
// passed by value to the checks and the buffer allocated by an inline level of its own (it stays in memory).
// Kept here so that std/vector.h does not change for the other units.
typedef unsigned long Size_unk;
static inline void LengthError_unk() {
    __msl_error("vector length error");
}
static inline unsigned long GrowCap_unk(unsigned long cap, unsigned long n) {
    if (n > 0x3FFFFFFFUL - cap) {
        LengthError_unk();
    }
    if (cap < 0x3FFFFFFFUL / 3) {
        cap += std::__vec_max_unk(Size_unk((cap + 1) * 3 / 5), n);
    } else if (cap < 0x3FFFFFFFUL / 3 * 2) {
        cap += std::__vec_max_unk(Size_unk((cap + 1) / 2), n);
    } else {
        cap = 0x3FFFFFFFUL;
    }
    if (cap > 0x3FFFFFFFUL) {
        LengthError_unk();
    }
    return cap;
}
static inline void AllocSplit_unk(std::vector<float*>* v, std::__vec_split_unk<float*>& buf, unsigned long n) {
    unsigned long old = v->mCap;
    unsigned long cap = GrowCap_unk(old, v->mSize + n - old);
    buf.mData = std::__vec_alloc_sel_unk<float*>::alloc(cap);
    buf.mCap = cap;
    buf.mStart = v->mSize;
}
static inline void GrowCheck_unk(unsigned long cap, unsigned long need, unsigned long n) {
    if (need > 0x3FFFFFFFUL - cap) {
        LengthError_unk();
    }
    if (cap < 0x3FFFFFFFUL / 3) {
        cap += std::__vec_max_unk(Size_unk((cap + 1) * 3 / 5), n);
    } else if (cap < 0x3FFFFFFFUL / 3 * 2) {
        cap += std::__vec_max_unk(Size_unk((cap + 1) / 2), n);
    } else {
        cap = 0x3FFFFFFFUL;
    }
}
template <>
inline void std::vector<float*>::__append_unk(size_type n) {
    if (n > this->mCap || this->mSize > this->mCap - n) {
        GrowCheck_unk(capacity(), __vec_sum_unk(this, n) - this->mCap, __vec_sum_unk(this, n));
    } else {
        this->__append_n_unk(n);
        return;
    }
    __vec_split_unk<float*> buf(&this->mCap);
    AllocSplit_unk(this, buf, n);
    buf.__append_n_unk(n, (float*)0);
    __swap_out_resize_unk(buf);
}

// inferred: readers of each kind of element (names invented)
static inline void ReadMessage_unk(D2A_Reader_unk* reader, D2A_MessageData_unk* e) {
    ReadElement_unk(reader, "Common", e);
    reader->Read(&e->mFont);
    reader->Read(&e->mAlign);
    reader->ReadTexts(&e->mTexts);
}
static inline void ReadReference_unk(D2A_Reader_unk* reader, D2A_ParamsData_unk* e) {
    ReadElement_unk(reader, "Common", e);
    reader->Read(&e->m12C);
    reader->Read(&e->m130);
    reader->Read(&e->m134);
    reader->Read(&e->m138);
    reader->Read(&e->m13C);
}
static inline void ReadWindow_unk(D2A_Reader_unk* reader, D2A_GroupData_unk* e) {
    ReadElement_unk(reader, "Common", e);
    unsigned int children = 0;
    reader->Read(&children);
    e->mChildren.Alloc(children);
    for (unsigned int i = 0; i < e->mChildren.mCount; i++) {
        unsigned short child = 0;
        reader->Read(&child);
        e->mChildren.mData[i] = child;
    }
}

// inferred: readers of the table of names
static inline void SetName_unk(D2A_Name_unk& name, const wchar_t* text) {
    name.mEntry.mName = text;
}
static inline void ReadNames_unk(D2A_Reader_unk* reader, D2A_Buffer_unk<D2A_Name_unk>& names) {
    int i = 0;
    int count = names.mCount;
    D2A_Name_unk* name = names.mData;
    if (count > 0) {
        for (; i < count; i++) {
            wchar_t buf[256];
            reader->Read(&name[i].mEntry.mKey);
            int len;
            reader->Read(&len);
            reader->ReadArray(buf, len);
            buf[len] = 0;
            SetName_unk(name[i], buf);
        }
    }
}

// inferred: count kept in an object (registers of 0x801FFA04). Name invented.
struct Count_unk {
    unsigned int mCount;
};

// inferred: loads a d2anime file into `d2a`; the texts of the messages are taken from `table`
extern "C" int fn_801FFA04(const char* file, int size, D2A_Data* d2a, D2A_MessageTable_unk* table, int arg) {
    D2A_Reader_unk reader;
    D2A_LoadContext_unk ctx;
    reader.mData = file;
    reader.mSize = size;
    reader.mPos = 0;
    ctx.mData = d2a;
    ctx.mVersion = 0;
    ctx.mTable = table;
    ctx.mArg = arg;
    reader.mCtx = &ctx;
    reader.Read(&ctx.mVersion);

    unsigned int textures = 0;
    unsigned int messages = 0;
    unsigned int frames = 0;
    unsigned int lines = 0;
    unsigned int references = 0;
    unsigned int windows = 0;
    reader.Read(&textures);
    reader.Read(&messages);
    reader.Read(&frames);
    reader.Read(&lines);
    reader.Read(&references);
    if (ctx.mVersion >= 0x514) {
        reader.Read(&windows);
    }
    d2a->fn_801EF15C(textures, messages, frames, lines, references, windows);
    if (ctx.mVersion >= 0x578) {
        float f = 0.0f;
        reader.Read(&f);
        d2a->m60 = f;
        reader.Read(&f);
        d2a->m64 = f;
    }

    unsigned int codeSize = 0;
    unsigned int keyCountA = 0;
    unsigned int keyCount = 0;
    unsigned int nameCount = 0;
    unsigned int trackCount = 0;
    unsigned int varCount = 0;
    unsigned int skip;
    reader.Read(&codeSize);
    d2a->m80.Alloc(codeSize);
    reader.Read(&keyCountA);
    d2a->m68.Alloc(keyCountA);
    reader.Read(&keyCount);
    d2a->m70.Alloc(keyCount);
    reader.Read(&nameCount);
    d2a->m78.Alloc(nameCount);
    reader.Read(&trackCount);
    d2a->mTracks.Alloc(trackCount);

    D2A_LayoutHeader_unk header;
    reader.Read(&header.m00);
    reader.Read(&header.m04);
    reader.Read(&header.m08);
    reader.Read(&header.m0C);
    reader.Read(&header.m10);
    reader.Read(&header.m14);
    d2a->m10.fn_801FE090(&header);

    reader.Read(&varCount);
    Count_unk code;
    code.mCount = codeSize;
    reader.ReadBytes(d2a->m80.mData, code.mCount);

    D2A_Entry8a_unk* keyA;
    int countA = d2a->m68.mCount;
    keyA = d2a->m68.mData;
    for (int i = 0; i < countA; keyA++, i++) {
        reader.Read(&keyA->m00);
        reader.Read(&keyA->m04);
    }
    D2A_Entry8b_unk* key;
    int countB = d2a->m70.mCount;
    key = d2a->m70.mData;
    for (int i = 0; i < countB; key++, i++) {
        reader.Read(&key->m00);
        reader.Read(&key->m04);
    }
    ReadNames_unk(&reader, d2a->m78);

    skip = 0;
    reader.Read(&skip);
    reader.mPos += skip;
    reader.mPos += varCount * 8;

    D2A_Track_unk* track;
    int t;
    int countT = d2a->mTracks.mCount;
    track = d2a->mTracks.mData;
    for (t = 0; t < countT; track++, t++) {
        reader.ReadTracks(track);
    }

    std::vector<float*> vars;
    Count_unk trackTotal;
    trackTotal.mCount = d2a->mTracks.mCount;
    vars.resize(trackTotal.mCount);
    for (unsigned int i = 0; i < d2a->mTracks.mCount; i++) {
        vars[i] = &d2a->mTracks.mData[i].mValues[0];
    }
    fn_800A6E8C(&d2a->m80, &vars);

    int count = textures + messages + frames + lines + references + windows;
    D2A_MessageData_unk* message;
    D2A_ParamsData_unk* reference;
    D2A_GroupData_unk* window;
    for (int i = 0; i < count; i++) {
        unsigned short type = 0;
        unsigned short id = 0;
        reader.Read(&type);
        reader.Read(&id);
        switch (type) {
        case 0:
            ReadTexture_unk(&reader, "Texture", d2a->fn_801EF36C(type, id));
            break;
        case 1:
            message = (D2A_MessageData_unk*)d2a->fn_801EF36C(type, id);
            ReadMessage_unk(&reader, message);
            break;
        case 2:
            ReadElement_unk(&reader, "Common", d2a->fn_801EF36C(type, id));
            break;
        case 4:
            ReadElement_unk(&reader, "Common", d2a->fn_801EF36C(type, id));
            break;
        case 3:
            reference = (D2A_ParamsData_unk*)d2a->fn_801EF36C(type, id);
            ReadReference_unk(&reader, reference);
            break;
        case 5:
            window = (D2A_GroupData_unk*)d2a->fn_801EF36C(type, id);
            ReadWindow_unk(&reader, window);
            break;
        }
    }

    for (unsigned int i = 0; i < d2a->mTracks.mCount; i++) {
        d2a->m10.mAnims1.PushBack(&d2a->mTracks.mData[i]);
    }

    for (unsigned int i = 0; i < d2a->mElements.mSize; i++) {
        D2A_GroupData_unk* e = (D2A_GroupData_unk*)d2a->mElements.mData[(int)i];
        if ((int)e->mType == 5) {
            for (unsigned int j = 0; j < e->mChildren.mCount; j++) {
                D2A_Common* child = d2a->fn_801EFA38(e->mChildren.mData[j]);
                e->mChildren.mData[j] = (unsigned int)child;
                child->fn_801ED910((D2A_Common*)e);
            }
        }
    }

    if (table != 0) {
        // inferred: the element through a reference (registers of 0x80200D5C)
        D2A_MessageData_unk* element;
        D2A_MessageData_unk*& e = element;
        for (unsigned int i = 0; i < d2a->mElements.mSize; i++) {
            e = (D2A_MessageData_unk*)d2a->mElements.mData[(int)i];
            if ((int)e->mType == 1) {
                D2A_NameTable_unk& texts = e->mTexts.mTables[0];
                for (int j = 0; j < texts.mCount; j++) {
                    std::basic_string<wchar_t>* text = &texts.mEntries[j].mEntry.mName;
                    if (texts.mEntries[j].mEntry.mName.size() != 0 && (*text)[0] == 0xFFFF) {
                        unsigned int textId;
                        if (ctx.mVersion >= 0x581) {
                            textId = (*text)[1] << 20;
                            textId += ((*text)[2] & 0xFFF) << 8;
                            textId += (*text)[3] & 0xFF;
                        } else {
                            textId = (*text)[1];
                        }
                        table->fn_801F3E20(text, textId);
                    }
                }
            }
        }
    }
    return 1;
}

// inferred: reads the fields common to all the elements
extern "C" void fn_80200ED0(D2A_Reader_unk* reader, const char* name, D2A_Common* element) {
    D2A_Data* data = reader->mCtx->mData;
    D2A_Common* e = element;
    int id = 0;
    unsigned short unused = 0;
    reader->Read(&id);
    reader->Read(&unused);
    e->m04 = id;
    reader->Read(&e->m10);
    reader->Read(&e->m14);
    reader->Read(&e->m18);
    reader->ReadTracks(&e->mRect);
    reader->ReadTracks(&e->mColor);
    reader->ReadTracks(&e->mRot);
    reader->ReadTracksA(&e->mBlend);
    reader->Read(&e->mB0);
    reader->Read(&e->mB4);
    reader->Read(&e->m0E);
    reader->ReadTracks(&e->mShadowColor);
    reader->ReadTracks(&e->mShadowOffset);
    int index = 0;
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mRectCode[0].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mRectCode[1].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mRectCode[2].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mRectCode[3].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mRectCode[4].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mColorCode[0].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mColorCode[1].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mColorCode[2].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mColorCode[3].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mRotCode.mCode = data->m80.mData + index;
    }
}

#include "atn/D2A_Texture.h" // inferred: after the main loader (the texture header changes its registers)

// inferred: reads a texture element
extern "C" void fn_80201794(D2A_Reader_unk* reader, const char* name, D2A_Common* element) {
    D2A_Data* data = reader->mCtx->mData;
    fn_80200ED0(reader, "Common", element);
    D2A_Texture* e = (D2A_Texture*)element;
    std::string path;
    std::string path2;
    reader->ReadString(path);
    reader->ReadString(path2);
    reader->ReadTracks(&e->mTexRect);
    reader->ReadTracks(&e->mTexScale);
    int index = 0;
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mRectCode[0].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mRectCode[1].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mRectCode[2].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mRectCode[3].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mScaleCode[0].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mScaleCode[1].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mScaleCode[2].mCode = data->m80.mData + index;
    }
    reader->Read(&index);
    if (index >= 0 && data->m80.mCount != 0) {
        e->mScaleCode[3].mCode = data->m80.mData + index;
    }
    D2A_LoadContext_unk* ctx = reader->mCtx;
    (static_cast<atn::D2A_Texture*>(element))->fn_801FD5A0(path.c_str(), ctx->mArg);
    if ((e->m10 & 8) == 8) {
        D2A_LoadContext_unk* ctx2 = reader->mCtx;
        (static_cast<atn::D2A_Texture*>(element))->fn_801FDA20(path2.c_str(), ctx2->mArg);
    }
}

D2A_Entry8a_unk::D2A_Entry8a_unk() : m00(0), m04(0) {}

D2A_Entry8b_unk::D2A_Entry8b_unk() : m00(0), m04(0.0f) {}

// note: MWCC leaves the dead long-string branch of clear() after the blr (0x80201E10, which dtk
// took for a function of its own)
D2A_Name_unk::D2A_Name_unk() {
    mEntry.mKey = 0;
    mEntry.mName.clear();
}
