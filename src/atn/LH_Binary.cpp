#include "atn/LH_Binary.h"
#include "atn/LoadManager.h"
#include "atn/LoaderFind_unk.h"
#include "atn/Loader_unk.h"
#include "atn/SceneTrack_unk.h"

// inferred: common header of the chunks of a binary resource file (16 bytes). The data of every
// chunk follows its header and holds offsets from the start of the file, turned into pointers by
// fn_804716B8 the first time the file is read (the file tag then becomes 'fixd').
struct BinChunk_unk {
    unsigned int mTag;     // 0x00: four-character code
    unsigned int mVersion; // 0x04
    unsigned int m08;
    unsigned int mSize;    // 0x0C: size of the chunk, header included
};

// inferred: animation track (12 bytes)
typedef SceneTrack_unk BinTrack_unk;

// inferred: chunk 'anmn': animation node, up to three groups of three tracks
struct BinAnmNode_unk : BinChunk_unk {
    void* m10;
    unsigned int m14;
    unsigned int mFlags;     // 0x18: one bit per group of tracks
    BinTrack_unk* mTracks;   // 0x1C: points to m20
    BinTrack_unk m20[9];
};

// inferred: chunk 'scen'
struct BinScene_unk : BinChunk_unk {
    int m10;
    void** m14;
    int m18;
    void** m1C;
    int m20;
    void** m24;
};

// inferred: entry of a 'locs' chunk (0x3C bytes); 'loct' entries are 0x30 bytes
struct BinLocEntry_unk {
    void* m00;
    unsigned char m04[0x28 - 0x04];
    int m28;
    void** m2C; // 0x2C: one pointer every 0x10 bytes
    unsigned char m30[0x3C - 0x30];
};

struct BinLocItem_unk {
    void* m00;
    unsigned char m04[0xC];
};

// inferred: chunks 'locs'/'loct'
struct BinLocs_unk : BinChunk_unk {
    // inferred: entry of either kind
    BinLocEntry_unk* GetEntry_unk(int i) {
        return mTag == 'locs' ? &((BinLocEntry_unk*)mEntries)[i] : (BinLocEntry_unk*)((char*)mEntries + i * 0x30);
    }

    void* m10;
    int mNumEntries;  // 0x14
    void* mEntries;   // 0x18: points to m1C
    unsigned char m1C[4];
};

// inferred: chunk 'occt'
struct BinOcct_unk : BinChunk_unk {
    unsigned char m10[4];
    void* m14;
    unsigned char m18[4];
    void* m1C;
    unsigned char m20[8];
    void* m28;
};

// inferred: chunk 'modl'
struct BinModel_unk : BinChunk_unk {
    unsigned char m10[0x28 - 0x10];
    int m28;
    void** m2C;
    int m30;
    void** m34;
    void* m38;
    int m3C;
    void** m40;
    int m44;
    void** m48;
    void* m4C;
    void* m50[1];
};

// inferred: chunk 'mtrx'
struct BinMtrx_unk : BinChunk_unk {
    unsigned char m10[8];
    void* m18;
    unsigned char m1C[4];
    void* m20;
    unsigned char m24[4];
    void* m28;
    unsigned char m2C[4];
    void* m30;
};

// inferred: chunk 'mesh'
struct BinMesh_unk : BinChunk_unk {
    void* m10;
    unsigned char m14[4];
    void* m18;
    unsigned char m1C[0x4C - 0x1C];
    int m4C;
    void** m50;
    void* m54; // 0x54: from version 2
};

// inferred: entry of a 'data' chunk (0x14 bytes)
struct BinDataEntry_unk {
    unsigned char m00[4];
    void* m04;
    unsigned char m08[8];
    void* m10;
};

// inferred: chunk 'data'
struct BinData_unk : BinChunk_unk {
    int mNumEntries; // 0x10
    BinDataEntry_unk mEntries[1];
};

// inferred: chunk 'matr'
struct BinMaterial_unk : BinChunk_unk {
    void* m10;
    unsigned char m14[0xE4 - 0x14];
    int mE4;
    void** mE8;
    int mEC;
    void** mF0;
    int mF4;
    void** mF8;
    unsigned char mFC[0xA48 - 0xFC];
    int mA48;
    void** mA4C;
};

// inferred: the other chunks, fixed in place by fn_804716B8
struct BinGeneric_unk : BinChunk_unk {
    void* m10;
    void* m14;
    void* m18;
    void* m1C;
    void* m20;
    void* m24;
    unsigned char m28[4];
    void* m2C;
    unsigned char m30[8];
    void* m38;
    unsigned char m3C[8];
    void* m44;
    unsigned char m48[0x74 - 0x48];
    void* m74;
    void* m78;
};

// inferred: chunk 'camr' (camera of a scene, 15 tracks, see atn/LH_Scene.cpp)
struct BinCamera_unk : BinChunk_unk {
    void* m10;
    unsigned char m14[0xC];
    BinTrack_unk mTracks[15]; // 0x20
};

// inferred: chunk 'lite' (light of a scene, 17 tracks, LightData_unk of include/atn/Light_unk.h)
struct BinLight_unk : BinChunk_unk {
    void* m10;
    unsigned char m14[0x14];
    BinTrack_unk mTracks[17]; // 0x28
};

// inferred: chunk 'lita' (4 tracks)
struct BinLightAnim_unk : BinChunk_unk {
    void* m10;
    unsigned char m14[4];
    BinTrack_unk mTracks[4]; // 0x18
};

// inferred: chunks 'anim'/'omdl': an array of offsets
struct BinArray_unk : BinChunk_unk {
    int mCount;
    void** mItems;
};

struct BinArray2_unk : BinChunk_unk {
    unsigned char m10[4];
    int mCount;
    void** mItems;
};

// inferred: offset from the start of the file to pointer, rounded up so that the pointer is
// 4-byte aligned
template <class T>
inline T* __Fix_unk(const Loader_unk* loader, T* p) {
    if (p == 0) {
        return 0;
    }
    unsigned int offset = (unsigned int)p;
    unsigned int pad = (loader->m00 + offset) & 3;
    if (pad != 0) {
        offset += 4 - pad;
    }
    return (T*)(loader->m00 + offset);
}

// inferred: offset from the start of the file to pointer, unaligned
template <class T>
inline T* __FixRaw_unk(const Loader_unk* loader, T* p) {
    if (p == 0) {
        return 0;
    }
    return (T*)(loader->m00 + (unsigned int)p);
}

namespace atn {

void* LH_Binary::fn_80470580() {
    if (mCore != 0) {
        return ((LoadCore*)mCore)->m54;
    }
    return 0;
}

int LH_Binary::fn_8047059C() {
    if (mCore != 0) {
        return (int)((LoadCore*)mCore)->m50;
    }
    return 0;
}

void LH_Binary::vf0C(const char* path) {
    fn_80473F88();
    mCore = lbl_8087F518->Get_unk<LoadCore>(path, 1);
}

} // namespace atn

// NONMATCHING: 99.07% - only registers in the track loop: the original keeps the byte offset in r4
// and the offset read from the track in r6 (here the other way round). Tried a track pointer or
// reference local, a keys local, the counter declared once for both loops.
// inferred: chunk 'anmn'
void Loader_unk::fn_804707D4(const BinChunk_unk* header, BinAnmNode_unk* data) {
    int i;
    data->m10 = __Fix_unk(this, data->m10);
    unsigned int flags = data->mFlags;
    data->mTracks = data->m20;
    int count = 0;
    for (i = 0; i < 3; i++) {
        if (flags & (1 << i)) {
            count += 3;
        }
    }
    for (i = 0; i < count; i++) {
        data->mTracks[i].mKeys = __Fix_unk(this, data->mTracks[i].mKeys);
    }
}

// inferred: chunk 'scen'
void Loader_unk::fn_804708AC(const BinChunk_unk* header, BinScene_unk* data) {
    data->m14 = __Fix_unk(this, data->m14);
    for (int i = 0; i < data->m10; i++) {
        data->m14[i] = __Fix_unk(this, data->m14[i]);
    }
    data->m1C = __Fix_unk(this, data->m1C);
    for (int i = 0; i < data->m18; i++) {
        data->m1C[i] = __Fix_unk(this, data->m1C[i]);
    }
    data->m24 = __Fix_unk(this, data->m24);
    for (int i = 0; i < data->m20; i++) {
        data->m24[i] = __Fix_unk(this, data->m24[i]);
    }
}

// inferred: fixes one entry of a 'locs' chunk
static inline void __FixLocEntry_unk(const Loader_unk* loader, BinLocs_unk* data, int i) {
    BinLocEntry_unk* entry = &((BinLocEntry_unk*)data->mEntries)[i];
    int j;
    entry->m00 = __FixRaw_unk(loader, entry->m00);
    entry->m2C = __FixRaw_unk(loader, entry->m2C);
    for (j = 0; j < entry->m28; j++) {
        ((BinLocItem_unk*)entry->m2C)[j].m00 = __FixRaw_unk(loader, ((BinLocItem_unk*)entry->m2C)[j].m00);
    }
}
// inferred: the same for a 'loct' chunk (entries of 0x30 bytes)
static inline void __FixLoctEntry_unk(const Loader_unk* loader, BinLocs_unk* data, int i) {
    BinLocEntry_unk* entry = data->GetEntry_unk(i);
    int j;
    entry->m00 = __FixRaw_unk(loader, entry->m00);
    entry->m2C = __FixRaw_unk(loader, entry->m2C);
    for (j = 0; j < entry->m28; j++) {
        ((BinLocItem_unk*)entry->m2C)[j].m00 = __FixRaw_unk(loader, ((BinLocItem_unk*)entry->m2C)[j].m00);
    }
}

// inferred: chunks 'locs'/'loct'
void Loader_unk::fn_80470A54(const BinChunk_unk* header, BinLocs_unk* data) {
    bool isLocs = header->mTag == 'locs';
    data->mEntries = data->m1C;
    data->m10 = __FixRaw_unk(this, data->m10);
    if (isLocs) {
        for (int i = 0; i < data->mNumEntries; i++) {
            __FixLocEntry_unk(this, data, i);
        }
    } else {
        for (int i = 0; i < data->mNumEntries; i++) {
            __FixLoctEntry_unk(this, data, i);
        }
    }
}

// The ((void)0) lines below stand for release asserts: without them these short functions are
// autoinlined into fn_804716B8, which the original calls out of line (counts found by testing).
// inferred: chunk 'occt'
void Loader_unk::fn_80470C20(const BinChunk_unk* header, BinOcct_unk* data) {
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    data->m14 = __Fix_unk(this, data->m14);
    data->m1C = __Fix_unk(this, data->m1C);
    data->m28 = __Fix_unk(this, data->m28);
}

// inferred: chunk 'modl'
void Loader_unk::fn_80470CC0(const BinChunk_unk* header, BinModel_unk* data) {
    data->m2C = __Fix_unk(this, data->m2C);
    for (int i = 0; i < data->m28; i++) {
        data->m2C[i] = __Fix_unk(this, data->m2C[i]);
    }
    data->m34 = __Fix_unk(this, data->m34);
    if (data->m34 != 0) {
        for (int i = 0; i < data->m30; i++) {
            data->m34[i] = __Fix_unk(this, data->m34[i]);
        }
    }
    for (int i = 0; i < data->m30; i++) {
        data->m50[i] = __FixRaw_unk(this, data->m50[i]);
    }
    data->m38 = __Fix_unk(this, data->m38);
    data->m40 = __Fix_unk(this, data->m40);
    for (int i = 0; i < data->m3C; i++) {
        data->m40[i] = __Fix_unk(this, data->m40[i]);
    }
    data->m48 = __Fix_unk(this, data->m48);
    data->m4C = __Fix_unk(this, data->m4C);
    for (int i = 0; i < data->m44; i++) {
        data->m48[i] = __Fix_unk(this, data->m48[i]);
    }
}

// inferred: chunk 'mtrx'
void Loader_unk::fn_80470FA4(const BinChunk_unk* header, BinMtrx_unk* data) {
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    data->m18 = __Fix_unk(this, data->m18);
    data->m20 = __Fix_unk(this, data->m20);
    data->m28 = __Fix_unk(this, data->m28);
    data->m30 = __Fix_unk(this, data->m30);
}

// inferred: chunk 'mesh'
void Loader_unk::fn_80471078(const BinChunk_unk* header, BinMesh_unk* data) {
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    data->m10 = __Fix_unk(this, data->m10);
    data->m18 = __Fix_unk(this, data->m18);
    data->m50 = __Fix_unk(this, data->m50);
    for (int i = 0; i < data->m4C; i++) {
        data->m50[i] = __Fix_unk(this, data->m50[i]);
    }
    if (data->mVersion >= 2) {
        data->m54 = __Fix_unk(this, data->m54);
    }
}

// inferred: chunk 'data'
void Loader_unk::fn_804711B0(const BinChunk_unk* header, BinData_unk* data) {
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    BinDataEntry_unk* entries = data->mEntries;
    for (int i = 0; i < data->mNumEntries; i++) {
        entries[i].m04 = __Fix_unk(this, entries[i].m04);
        entries[i].m10 = __Fix_unk(this, entries[i].m10);
    }
}

// inferred: chunk 'matr'
void Loader_unk::fn_8047123C(const BinChunk_unk* header, BinMaterial_unk* data) {
    data->m10 = __Fix_unk(this, data->m10);
    data->mE8 = __Fix_unk(this, data->mE8);
    for (int i = 0; i < data->mE4; i++) {
        data->mE8[i] = __Fix_unk(this, data->mE8[i]);
    }
    data->mF0 = __Fix_unk(this, data->mF0);
    for (int i = 0; i < data->mEC; i++) {
        data->mF0[i] = __Fix_unk(this, data->mF0[i]);
    }
    data->mF8 = __Fix_unk(this, data->mF8);
    for (int i = 0; i < data->mF4; i++) {
        data->mF8[i] = __Fix_unk(this, data->mF8[i]);
    }
    data->mA4C = __Fix_unk(this, data->mA4C);
    for (int i = 0; i < data->mA48; i++) {
        data->mA4C[i] = __Fix_unk(this, data->mA4C[i]);
    }
}


// inferred: fixes an array of offsets and its items
template <class T>
inline void __FixArray_unk(const Loader_unk* loader, T* a) {
    a->mItems = __Fix_unk(loader, a->mItems);
    for (int i = 0; i < a->mCount; i++) {
        a->mItems[i] = __Fix_unk(loader, a->mItems[i]);
    }
}

void Loader_unk::fn_804714A4() {
    this->m00 = 0;
}

void Loader_unk::fn_804714B0(void* data, void* size, LoaderCallback_unk callback, void* user) {
    this->m00 = (int)data;
    if (*(unsigned int*)data == 'fixd') {
        return;
    }
    char* end = (char*)data + (int)size;
    char* p = (char*)data + 0x10;
    while (p < end) {
        if ((unsigned int)p & 0xF) {
            p += (0x10 - (unsigned int)p) & 0xF;
        }
        char* next = (char*)fn_804716B8((BinChunk_unk*)p, p);
        if (callback) {
            callback(user, (const atn::ChunkHeader*)p, p);
        }
        p = next;
    }
    *(unsigned int*)data = 'fixd';
}

// inferred: fixes the key pointers of the tracks of a camera
inline void FixTracks_unk(Loader_unk* loader, BinTrack_unk* t, int n) {
    for (int i = 0; i < n; i++) {
        BinTrack_unk& k = t[i];
        k.mKeys = __Fix_unk(loader, k.mKeys);
    }
}
// inferred: fixes the offsets of one chunk and returns the next one
void* Loader_unk::fn_804716B8(const BinChunk_unk* header, void* data) {
    BinGeneric_unk* d = (BinGeneric_unk*)data;
    switch (header->mTag) {
    case 'modl':
        fn_80470CC0(header, (BinModel_unk*)data);
        break;
    case 'strm':
        d->m10 = __Fix_unk(this, d->m10);
        d->m14 = __Fix_unk(this, d->m14);
        d->m1C = __Fix_unk(this, d->m1C);
        break;
    case 'sdsc':
        d->m1C = __Fix_unk(this, d->m1C);
        break;
    case 'mtrx':
        fn_80470FA4(header, (BinMtrx_unk*)data);
        break;
    case 'mesh':
        fn_80471078(header, (BinMesh_unk*)data);
        break;
    case 'subm':
        d->m38 = __Fix_unk(this, d->m38);
        break;
    case 'prim':
        d->m18 = __Fix_unk(this, d->m18);
        break;
    case 'node':
        d->m10 = __Fix_unk(this, d->m10);
        d->m74 = __Fix_unk(this, d->m74);
        d->m78 = __Fix_unk(this, d->m78);
        break;
    case 'data':
        fn_804711B0(header, (BinData_unk*)data);
        break;
    case 'matr':
        fn_8047123C(header, (BinMaterial_unk*)data);
        break;
    case 'tmap':
        d->m14 = __Fix_unk(this, d->m14);
        break;
    case 'dlst':
        d->m14 = __Fix_unk(this, d->m14);
        break;
    case 'anim': {
        __FixArray_unk(this, (BinArray2_unk*)data);
        break;
    }
    case 'anmn':
        fn_804707D4(header, (BinAnmNode_unk*)data);
        break;
    case 'camr': {
        BinCamera_unk* c = (BinCamera_unk*)data;
        c->m10 = __Fix_unk(this, c->m10);
        FixTracks_unk(this, c->mTracks, 15);
        break;
    }
    case 'lita':
    {
        BinLightAnim_unk* l = (BinLightAnim_unk*)data;
        l->m10 = __Fix_unk(this, l->m10);
        for (int i = 0; i < 4; i++) {
            l->mTracks[i].mKeys = __Fix_unk(this, l->mTracks[i].mKeys);
        }
        break;
    }
    case 'lite': {
        BinLight_unk* l = (BinLight_unk*)data;
        l->m10 = __Fix_unk(this, l->m10);
        BinTrack_unk* tracks = l->mTracks;
        for (int i = 0; i < 17; i++) {
            tracks[i].mKeys = __Fix_unk(this, tracks[i].mKeys);
        }
        break;
    }
    case 'scen':
        fn_804708AC(header, (BinScene_unk*)data);
        break;
    case 'text':
        d->m20 = __Fix_unk(this, d->m20);
        d->m24 = __Fix_unk(this, d->m24);
        break;
    case 'locs':
    case 'loct':
        fn_80470A54(header, (BinLocs_unk*)data);
        break;
    case 'omdl': {
        __FixArray_unk(this, (BinArray_unk*)data);
        break;
    }
    case 'occl':
        d->m10 = __Fix_unk(this, d->m10);
        d->m20 = __Fix_unk(this, d->m20);
        break;
    case 'occt':
        fn_80470C20(header, (BinOcct_unk*)data);
        break;
    }
    return (char*)data + header->mSize;
}

// inferred: hermite basis (h00 h10, h01 h11 by u^3 and u^2): 2u^3 - 3u^2 + 1, u^3 - 2u^2 + u,
// -2u^3 + 3u^2, u^3 - u^2
extern "C" float lbl_8078FBF0[8] = {2.0f, 1.0f, -3.0f, -2.0f, -2.0f, 1.0f, 3.0f, -1.0f};

#include "atn/QuantS16_unk.h"

// inferred: frame and value of a track key (GQR5 for the frames, GQR6 with mScale for the values)
static inline float TrackFrame_unk(const short* p) {
    return LoadS16Q5_unk(p);
}

static inline float TrackValue_unk(const short* p) {
    return LoadS16Q6_unk(p);
}

// inferred: key of a linear track (type 3)
struct TrackKeyLinear_unk {
    short mFrame;
    short mValue;
};

// inferred: key of a hermite track (types other than 0, 3 and 4)
struct TrackKeyHermite_unk {
    short mFrame;
    short mValue;
    short mTangent;
};

// inferred: hermite interpolation between the keys p0 and p1 at t (0..dt): the (value, tangent) pairs
// are read with psq_l through GQR6 (set by the caller) and the tangents are scaled by dt. Handwritten
// paired-single assembly (asm approved 2026-12-11); equivalent C:
//   u = t / dt; h00 = 2u^3 - 3u^2 + 1; h10 = u^3 - 2u^2 + u; h01 = -2u^3 + 3u^2; h11 = u^3 - u^2;
//   return v0 * h00 + v1 * h01 + (m0 * h10 + m1 * h11) * dt (basis in lbl_8078FBF0)
extern "C" asm float fn_80471FD0(register float t, register float dt, register const short* p0,
                                 register const short* p1, register const float* basis) {
    nofralloc
    fres f11, dt
    psq_l f4, 0x0(basis), 0, 0
    psq_l f5, 0x8(basis), 0, 0
    fmul f12, t, f11
    psq_l f6, 0x10(basis), 0, 0
    psq_l f7, 0x18(basis), 0, 0
    fmul f11, f12, f12
    ps_merge10 f8, f4, f12
    ps_merge10 f10, f4, dt
    ps_merge00 f9, f11, f11
    ps_mul f9, f9, f8
    psq_l f0, 0x0(p0), 0, 6
    psq_l f3, 0x0(p1), 0, 6
    ps_madds1 f11, f4, f9, f8
    ps_muls1 f12, f6, f9
    ps_madds0 f11, f5, f9, f11
    ps_madds0 f12, f7, f9, f12
    ps_mul f11, f0, f11
    ps_mul f12, f3, f12
    ps_add f11, f12, f11
    ps_mul f11, f11, f10
    ps_sum0 f1, f11, f11, f11
    blr
}

// inferred: moves `key` to the last key at or before frame (a stale index restarts from 0) and returns
// the index of the next key
template <class K>
static inline short FindTrackKey_unk(const K* keys, int count, short& key, float frame) {
    if (key > count - 2 || key < 0) {
        key = 0;
    }
    if (frame < TrackFrame_unk(&keys[key].mFrame)) {
        key = 0;
    }
    int next;
    while (frame >= TrackFrame_unk(&keys[next = key + 1].mFrame) && key < count - 1) {
        key++;
    }
    return next;
}

float SceneTrack_unk::fn_8047202C(const short& key, float frame) {
    // inferred: the key cache is written through the const reference
    short& cur = const_cast<short&>(key);
    if (mType == 0) {
        return *(float*)mKeys;
    }
    if (mType == 3) {
        SetGQR6S16_unk(mScale);
        const TrackKeyLinear_unk* keys = (const TrackKeyLinear_unk*)mKeys;
        int count = mCount;
        if (frame <= TrackFrame_unk(&keys[0].mFrame)) {
            return TrackValue_unk(&keys[0].mValue);
        }
        if (frame >= TrackFrame_unk(&keys[count - 1].mFrame)) {
            return TrackValue_unk(&keys[count - 1].mValue);
        }
        short next = FindTrackKey_unk(keys, count, cur, frame);
        const TrackKeyLinear_unk& a = keys[cur];
        const TrackKeyLinear_unk& b = keys[next];
        float fa = TrackFrame_unk(&a.mFrame);
        float fb = TrackFrame_unk(&b.mFrame);
        float va = TrackValue_unk(&a.mValue);
        float vb = TrackValue_unk(&b.mValue);
        float d = fb - fa;
        float u = (frame - fa) / d;
        return vb * u + (1.0f - u) * va;
    }
    if (mType == 4) {
        SetGQR6S16_unk(mScale);
        const short* values = (const short*)mKeys;
        if (frame < 0.0f) {
            return TrackValue_unk(&values[0]);
        }
        int i = (int)frame;
        if (i >= mCount - 1) {
            return TrackValue_unk(values + mCount - 1);
        }
        float u = frame - i;
        const short* p = &values[i];
        float v0 = TrackValue_unk(&p[0]);
        float v1 = TrackValue_unk(&p[1]);
        return v1 * u + (1.0f - u) * v0;
    }
    SetGQR6S16_unk(mScale);
    const TrackKeyHermite_unk* keys = (const TrackKeyHermite_unk*)mKeys;
    int count = mCount;
    if (frame <= TrackFrame_unk(&keys[0].mFrame)) {
        return TrackValue_unk(&keys[0].mValue);
    }
    if (frame >= TrackFrame_unk(&keys[count - 1].mFrame)) {
        return TrackValue_unk(&keys[count - 1].mValue);
    }
    short next = FindTrackKey_unk(keys, count, cur, frame);
    const TrackKeyHermite_unk& a = keys[cur];
    const TrackKeyHermite_unk& b = keys[next];
    float fa = TrackFrame_unk(&a.mFrame);
    float fb = TrackFrame_unk(&b.mFrame);
    return fn_80471FD0(frame - fa, fb - fa, &a.mValue, &b.mValue, lbl_8078FBF0);
}

// inferred: empty function without references, kept by the linker
extern "C" void fn_80472340() {}
