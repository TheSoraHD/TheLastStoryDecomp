#ifndef MP_MANAGER2_H
#define MP_MANAGER2_H

// MP::Manager2 (lbl_8087F610, vtable 0x807916E0): the session manager of the multiplayer mode (src/atn/PacketPack.cpp),
// with the players (PPPlayer_unk), the characters, the requests and the level tables. Names invented.

#include "atn/FadeCommon.h"
#include "atn/ResLoader_unk.h"
#include "atn/EfpHandle_unk.h"
class GameTask;
#include "atn/LH_Binary.h"
#include "atn/SoundRef.h"
#include "atn/Camera_unk.h"
#include "MP/SaveLoad.h"
#include "game/ResHandle.h"
#include "std/vector.h"
#include "atn/net/Manager.h"
#include "MP/MpLevel_unk.h"
#include "MP/MpReward_unk.h"
namespace gs {
struct WarpPoint; // game/GameScene.h
}
#include "MP/PPRequestData_unk.h"
#include "MP/MpMessage_unk.h"
#include "std/list.h"
#include "atn/FixedArray.h"
#include "MP/MpCharaRef_unk.h"
#include "std/msl_common.h"

// inferred: state of a player sent by message 0x16 (0x7C bytes); names invented
struct PPPair_unk {
    int m00;
    int m04;
};
struct PPPlayerState_unk {
    PPPlayerState_unk() { memset(this, 0, sizeof(*this)); }
    int m00;
    int m04;
    float m08;
    float m0C;
    float m10;
    float m14;
    float m18;
    float m1C;
    int m20;
    PPPair_unk m24;
    PPPair_unk m2C;
    PPPair_unk m34;
    PPPair_unk m3C;
    PPPair_unk m44;
    PPPair_unk m4C;
    PPPair_unk m54;
    PPPair_unk m5C;
    PPPair_unk m64;
    PPPair_unk m6C;
    PPPair_unk m74;
};

// inferred: block of a player slot (0x314 bytes, four of them from 0xE8; -1 at 0x00 when unused); names invented
struct PPEquipBits_unk {
    unsigned short mOn : 1;   // inferred: tested by the state 19 of vf10
    unsigned short m04_14 : 1;
    unsigned short mLevel : 8;
    unsigned short m04_0 : 6;
};
// inferred: 8-byte entry of an equipment (copied as a block by fn_804F1950); names invented
struct PPEquipItem_unk {
    unsigned int m[2];
};
// inferred: the part of an equipment sent by message 0x1C (fn_804F1950); names invented
struct PPEquipHead_unk {
    PPEquipHead_unk() {
        m00 = -1;
        m04.mOn = 0;
        m08 = -1;
        for (int i = 0; i < 8; i++) {
            mIds[i] = -1;
        }
        memset(mExtra, 0, sizeof(mExtra));
    }
    int m00;
    PPEquipBits_unk m04;
    int m08;
    union {
        PPEquipItem_unk mItems[8];
        struct {
            int mIds[8];
            unsigned char mExtra[0x20];
        };
    };
};
extern "C" unsigned long wcslen(const wchar_t* s);
extern "C" wchar_t* wmemcpy(wchar_t* dst, const wchar_t* src, unsigned long n);
// inferred: wide name of an equipment (32 characters): the assignment copies the text (wcslen + wmemcpy when
// the buffers differ, as the wide atn::static_string of game/PopupTask.h), the copy constructor the whole
// buffer (layout from the swap 0x804E0CE4); its declared destructor and the direct base PPEquipBase_unk give the member
// copies of the original (0x804D16F8, 0x804FE2DC, 0x804DF4B8, 0x804E291C); name invented
struct PPWideName_unk {
    ~PPWideName_unk() {}
    PPWideName_unk() { mStr[0] = 0; }
    PPWideName_unk& operator=(const PPWideName_unk& o) {
        const wchar_t* str = o.mStr;
        if (str != mStr) {
            wmemcpy(mStr, str, wcslen(str) + 1);
        }
        return *this;
    }
    wchar_t mStr[32];
};
// inferred: entry of an equipment (0x14 bytes, 32 of them at 0x50; layout from the copy in the swap
// 0x804E0CE4); names invented
struct PPEquipSlot_unk {
    PPEquipSlot_unk() : m00(-1), m02(0), m04(-1.0f), m08(1.0f), m0C(1.0f), m10(-1.0f) {}
    short m00;
    short m02;
    float m04;
    float m08;
    float m0C;
    float m10;
};
// inferred: second part of an equipment (from 0x4C; the swap 0x804E0CE4 assigns it through its own source
// pointer); names invented
struct PPEquipBody_unk {
    PPEquipBody_unk() : m00(-1), m284(0) {}
    int m00;
    PPEquipSlot_unk m04[32];
    int m284;
    PPWideName_unk m288;
};
// inferred: data of an equipment, below its methods (one more level in the copy); name invented
struct PPEquipBase_unk : PPEquipHead_unk {
    PPEquipBody_unk m4C;
};
struct PPEquip_unk : PPEquipBase_unk {
    // inferred: copies the part sent by message 0x1C
    void Set_unk(const PPEquipHead_unk& head) {
        m00 = head.m00;
        m04 = head.m04;
        m08 = head.m08;
        for (int i = 0; i < 8; i++) {
            mItems[i] = head.mItems[i];
        }
    }
};

// inferred: flags of a player slot (MSB first); names invented
struct PPPlayerFlags_unk {
    unsigned int mActive : 1; // inferred: slot in use
    unsigned int m30 : 1;
    unsigned int m29 : 1;
    unsigned int m28 : 1;     // inferred: set and cleared by messages 0x10 and 0x11
    unsigned int m27 : 1;     // inferred: set by message 0x17
    unsigned int m26 : 1;     // inferred: set by message 0x18 on the player and its team
    unsigned int m22 : 4;     // inferred: value of message 0x12 (team, see fn_804E4C5C)
    unsigned int m14 : 8;
    unsigned int m13 : 1;     // inferred: set from the state of fn_804EE9F0
    unsigned int m12 : 1;     // inferred: set from the state of fn_804EE9F0
    unsigned int m10 : 2;
    unsigned int m06 : 4;
    unsigned int m02 : 4;
    unsigned int m01 : 1;             // inferred: cleared on the server when the match ends (fn_804FB220)
    unsigned int m00 : 1;
};

// inferred: the character reference of a player slot (null at construction; the second one, mDC, is set by
// fn_804D1F6C instead); name invented
struct PPCharaRefNull_unk : MpCharaRef_unk {
    PPCharaRefNull_unk() { mChara = 0; }
};
struct PPPlayer_unk;
// inferred: player slot of MP::Manager2 (0xD5C bytes, array at +0x5E4); names invented
struct PPPlayer_unk {
    unsigned char fn_804D64B4();
    // inferred: implicit destructor (weak copy 0x804D1FD8, from the one of PPWideName_unk)
    // inferred: weak copy 0x804D16F8 (construction of the array m2B8C in the constructor of MP::Manager2)
    PPPlayer_unk() {
        for (int i = 0; i < 4; i++) {
            mD38[i] = -1;
        }
        fn_804D1F6C();
    }
    void fn_804D1F6C();
    unsigned int fn_804EE4F0(const void*);
    void fn_804EE834();
    void fn_804EE9F0();
    void fn_804EFE98();
    void fn_804EFF74(unsigned int);
    void fn_804F1478();
    void fn_804F1488();
    void fn_804F1498();
    void fn_804F1564(unsigned int);
    void fn_804F1950();
    void fn_804F1CA0();
    void fn_804F1D70();
    void fn_804F1F24();
    void fn_804F1F34();
    void fn_804F2C44();
    void fn_804F34B4(unsigned int);
    void fn_804F36F4(unsigned int);
    void fn_804F36F8();
    void fn_804F3D80();
    void fn_804F47FC(unsigned int);
    PPCharaRefNull_unk mRef;              // 0x00: inferred: the character of the player
    union {
        int m004[12];                 // inferred: copy of the character information (fn_804D8078)
        struct {
            int m04;
            void* m08;
            void* m0C;
        };
    };
    PPPlayerState_unk m34;            // inferred: state sent by message 0x16
    union {
        int mB0;
        int m0B0[6];
        // inferred: mC8 shares the block of mB0 (the member copy of the swap 0x804E0CE4 copies 0xB0-0xCB as one block)
        struct { int mB0pad_unk[6]; int mC8; };
    };
    unsigned char mAid;               // 0xCC: inferred: network id of the player
    union {
        PPPlayerFlags_unk mFlags;     // 0xD0
        unsigned int mFlagWord;       // inferred: the flags as a word (cleared at once)
    };
    union {
        int mD4;                      // inferred: copy of the flags kept by the server (fn_804DD9CC)
        PPPlayerFlags_unk mD4Flags;
    };
    int mD8;
    union {
        MpCharaRef_unk mDC;           // inferred: a second character reference
        int mDCScore;                 // inferred: summed as the team score in fn_804E4C5C
    };
    int mE0;
    int mE4;
    PPEquip_unk mEquip0;              // 0xE8: inferred: four members, not an array (the constructor 0x804D16F8
    PPEquip_unk mEquip1;              // builds them unrolled and the code uses constant indices only)
    PPEquip_unk mEquip2;
    PPEquip_unk mEquip3;

    int mD38[5];                      // inferred: values of message 0x15
    unsigned int mD4C;                // inferred: bits 10-11 set by message 0x2E
    short mD50;
    unsigned char m0D52;
    unsigned char mD53;
    int mD54;
    int mD58;                         // inferred: score (players of equal score share a rank)

};

namespace std {

// inferred: reallocation of the resize of the player slots (weak copies 0x804FC8CC growth, 0x804FF3D0 storage of
// the buffer, 0x804FCA34 new slots, 0x804FE2DC move of the old slots, 0x804FC9C0 buffer destructor), as the
// push_back of include/Event/EventVector_unk.h. Names invented.
template <class T>
struct __vec_pp_unk {
    static unsigned int __grow_by_unk(vector<T>& v, unsigned int n);
    // inferred: the first argument (the new size) is not used
    static void __reserve_unk(__vec_split_unk<T>& buf, unsigned int, unsigned int cap);
    static void __append_n_unk(__vec_split_unk<T>& buf, unsigned int n);
    static void __push_front_unk(__vec_split_unk<T>& buf, T* first, T* last);
};

// inferred: growth without the length check of the new capacity
template <class T>
__declspec(noinline) unsigned int __vec_pp_unk<T>::__grow_by_unk(vector<T>& v, unsigned int n) {
    if (n > v.max_size() - v.mCap) {
        __msl_error("vector length error");
    }
    unsigned int cap = v.mCap;
    if (cap < v.max_size() / 3) {
        cap += __vec_max_unk((unsigned int)((cap + 1) * 3 / 5), n);
    } else if (cap < v.max_size() / 3 * 2) {
        cap += __vec_max_unk((unsigned int)((cap + 1) / 2), n);
    } else {
        cap = v.max_size();
    }
    return cap;
}

template <class T>
__declspec(noinline) void __vec_pp_unk<T>::__reserve_unk(__vec_split_unk<T>& buf, unsigned int, unsigned int cap) {
    if (cap > (unsigned int)-1 / sizeof(T)) {
        __msl_error("vector length error");
    }
    buf.mData = __vec_alloc_sel_unk<T>::alloc(cap);
    buf.mCap = cap;
}

template <class T>
static inline void __pp_construct_unk(T* p, const T& x) { new (p) T(x); }
// inferred: n new slots at the end, each a copy of a default constructed one (names invented)
template <class T>
static inline void __pp_fill_unk(__vec_split_unk<T>& buf, unsigned int n) {
    T* p = buf.begin() + buf.mSize;
    for (; n != 0; n--, p++) {
        __pp_construct_unk(p, T());
        buf.mSize++;
    }
}
template <class T>
__declspec(noinline) void __vec_pp_unk<T>::__append_n_unk(__vec_split_unk<T>& buf, unsigned int n) {
    __pp_fill_unk(buf, n);
}

template <class T>
__declspec(noinline) void __vec_pp_unk<T>::__push_front_unk(__vec_split_unk<T>& buf, T* first, T* last) {
    T* p = buf.begin();
    while (last > first) {
        --p;
        --last;
        new (p) T(*last);
        buf.mStart--;
        buf.mSize++;
    }
}

} // namespace std

// inferred: the player slots of MP::Manager2 are a std::vector (resize 0x804D6688 and the weak copies
// 0x804FC8CC-0x804FF3D0 of its growth)
typedef std::vector<PPPlayer_unk> PPPlayerArray_unk;
// inferred: slot of the team player of network id `aid` (none for a main player id); name invented
inline PPPlayer_unk* PPFindTeam_unk(PPPlayerArray_unk* players, unsigned int aid) {
    if ((aid & 0xF0) != 0) {
        for (unsigned int i = 0; i < players->size(); i++) {
            PPPlayer_unk* player = &(*players)[i];
            if (aid == player->mAid) {
                return player;
            }
        }
    }
    return 0;
}

// inferred: entry of the character list of MP::Manager2 (0xB4 bytes, array at +0x5F0); names invented
// inferred: character information copied from the character (0x30 bytes, fn_804D8078)
struct PPCharaInfo_unk {
    PPCharaInfo_unk* fn_804D8078(const PPCharaInfo_unk*);
    PPCharaInfo_unk() {} // inferred: declared (the copy constructor of an entry goes member by member, 0x804E7434)
    int m[12];
};
// inferred: words 0x34-0xAF of an entry: cleared together (0x804E9C64) and assigned as a block by push_back (loop
// 0x804E9F04), copied member by member by the copy constructor (layout from 0x804E7434); name invented
struct PPCharaWork_unk {
    int m34;
    int m38;
    float m3C;
    float m40;
    float m44;
    float m48;
    float m4C;
    float m50;
    int m54;
    int m58[8];
    int m78[2];
    PPCharaInfo_unk m80;
};
struct PPCharaEntry_unk {
    MpCharaRef_unk mRef;
    int m04[12];
    PPCharaWork_unk m34;
    union {
        struct {
            unsigned int mActive : 1; // 0xB0: inferred: the entry is used (fn_804E7AC0)
            unsigned int mB0_0 : 31;
        };
        unsigned int mB0; // inferred: the whole flag word (MP::Manager2::vf14 passes it to its debug sprintf)
    };
};

// inferred: the character list of MP::Manager2 is a std::vector (push_back inlined in fn_804E9C64)
typedef std::vector<PPCharaEntry_unk> PPCharaArray_unk;

// inferred: word arrays of MP::Manager2 cleared by their constructor (memset between the member initializations
// of the constructor 0x804D0328); name invented
template <int N>
struct PPWords_unk {
    PPWords_unk() { memset(m, 0, sizeof(m)); }
    int m[N];
};

// inferred: result block of MP::Manager2 at 0x2B80 (game mode, result state of the game fn_804E4A60 and the
// ranking copied by fn_804E4C5C); its destructor and the one of the ranking add the null checks of `this` of
// ~Manager2 (0x804D2308); names invented
struct PPRanking_unk : public atn::FixedArray_unk<PPPlayer_unk, 8> {
    ~PPRanking_unk() {}
};
struct PPResult_unk {
    ~PPResult_unk() {}
    int m00;
    int m04;
    PPRanking_unk m08;
    // inferred: the values of the game after the ranking (MP/D2AMpMenuResult reads them from the result: 0x966C-0x96B4
    // of MP::Manager2)
    int m6AEC;
    int m6AF0;                        // inferred: result of fn_804E4A60 (fn_804E448C)
    int m6AF4;                        // inferred: item won in the game (code, count)
    int m6AF8;
    int m6AFC;                        // inferred: value for the players marked m30 (fn_804E4D70)
    int m6B00;                        // inferred: experience after the game (fn_804E448C)
    int m6B04;                        // inferred: level of m6B00
    int m6B08;
    int m6B0C;
    int m6B10;
    int m6B14[8];                     // inferred: per aid values of message 0x35
};

// inferred: state variable of MP::Manager2 (value and last value set); names invented
struct PPStateVar_unk {
    PPStateVar_unk* fn_804D169C(int);
    int fn_804D5F04();
    int fn_804D5FA8();
    void fn_804FB220(int);
    PPStateVar_unk() : mValue(0), mLast(0) {}
    int mValue;
    int mLast;
};

// inferred: MSL list: the storage and the clear live two levels below the list (three null checks of `this` in
// ~Manager2, as std::vector); names invented
struct PPListImp_unk : public std::__list_owned_imp_unk<int> {
    ~PPListImp_unk() {}
    // inferred: fn_804D6058 builds the end from the sentinel itself (the base of the count is computed again,
    // 0x804D6088)
    void Clear_unk() { erase(begin(), iterator(&mTail)); }
};
struct PPList_unk : public PPListImp_unk {
    ~PPList_unk() {}
};
// inferred: level data of MP::Manager2 (0x8C bytes at +0x610, given to fn_805076F8 and fn_80507310); it starts
// with the level table (count and array freed with delete[] by the destructor); names invented
// inferred: request of the network thread (0x28 bytes at 0x99C0); names invented
struct PPThreadRequest_unk {
    PPThreadRequest_unk() : m00(0), m04(0) {
        for (int i = 0; i < 8; i++) {
            mFuncs[i] = 0;
        }
    }
    int m00;
    int m04;
    void* mFuncs[8];
};

// inferred: entries of MP::Manager2 built by its ctor (only the cleared members are known); names invented
// inferred: request of this machine waiting for its answer (0x18 bytes, 32 of them at +0x48 of MP::Manager2)
struct PPRequest_unk {
    PPRequest_unk() : m04(0) {}
    int mUsed;
    int m04;
    int m08;
    PPRequestData_unk m0C; // inferred: reply
    unsigned char m14;
    unsigned char m15;
    unsigned char m16[0x18 - 0x16];
};
// inferred: element of the arrays new[]-ed by the entries of MP::Manager2::m2A50 (only its empty
// destructor is known: weak copy 0x804D1478)
struct PPTableItem_unk {
    ~PPTableItem_unk() {}
    unsigned char m00[4];
};
// inferred: entry of the table m2A50 (12 bytes; ctor 0x804D13FC, dtor 0x804D1410); names invented
struct PPTableEntry_unk {
    PPTableEntry_unk() : m00(0), m04(0), m08(0) {}
    ~PPTableEntry_unk() {
        if (m08 != 0) {
            delete[] m08;
        }
    }
    int m00;
    int m04;
    PPTableItem_unk* m08;
};
// inferred: table of MP::Manager2 at 0x2A50 (21 entries and a buffer); names invented
struct PPTable_unk {
    PPTable_unk() : mFC(0) {}
    ~PPTable_unk() {
        if (mFC != 0) {
            delete[] mFC;
        }
        mFC = 0;
    }
    PPTableEntry_unk mEntries[21];
    unsigned char* mFC;
};
// inferred: MP::Manager2 (lbl_8087F610), only the members used here; names invented
#define MP2_ASSERT_UNK(x) ((void)0)
namespace MP {
struct Manager2;
}
extern "C" MP::Manager2* lbl_8087F610; // inferred: the instance (null in single player)
namespace MP {
// inferred: MP::Manager2 (vtable 0x807916E0: dtor, vf0C, vf10, vf14 and atn::Task::vf18)
struct Manager2 : public atn::Task {
    int fn_804DCA4C(int id, int arg);
    int fn_804DB3B4() const;
    int fn_804DB408() const;
    int fn_804E4C5C() const;
    int fn_804FB968(CharaTask*) const;
    void fn_804F5A94();
    bool fn_804F5A98(unsigned char, int, unsigned char);
    void fn_804F5FCC();
    int fn_804F5E38(unsigned int);
    int fn_804F5C9C(unsigned int);
    PPRequestData_unk* fn_804F5B08(unsigned int);
    int fn_804EB1AC();
    int fn_804EB26C(int*);
    int fn_804EB2D8();
    int fn_804EB3CC(int);
    int fn_804EB400(CharaTask*);
    int fn_804EB480(PPPlayer_unk*);
    int fn_804EB4AC(PPPlayer_unk*);
    bool fn_804EB5D8();
    PPEquip_unk* fn_804EB650(CharaTask*, int);
    int fn_804EB750(CharaTask*, int);
    PPPlayer_unk* fn_804EB7C4(CharaTask*);
    PPCharaEntry_unk* fn_804EB814(CharaTask*);
    PPPlayer_unk* fn_804EB870();
    int fn_804F50DC(PPPlayer_unk*, unsigned short, unsigned short);
    void fn_804F8464();
    const wchar_t* fn_804FA7C8(int, int);
    const wchar_t* fn_804FA88C(int);
    const wchar_t* fn_804FA8E8(int);
    void fn_804FA948(int, unsigned int);
    void fn_804FAA7C(unsigned int, PPPlayer_unk*);
    void fn_804FAD48(int);
    const wchar_t* fn_804FAF48(int*, int);
    void fn_804FB470(int, int);
    void fn_804FB530();
    void fn_804FB550();
    void fn_804FB668();
    void fn_804FB674();
    unsigned int fn_804FC010();
    void fn_804FC0D4(int);
    int fn_804FC7E0(atn::FixedArray_unk<gs::WarpPoint*, 32>*, int);
    void fn_804E448C();
    void fn_804E49A4();
    int fn_804E4A20();
    int fn_804E4B44(PPPlayer_unk*);
    int fn_804E4C34();
    int fn_804E4D70(PPPlayer_unk*);
    int fn_804E4DD4(unsigned int, unsigned int);
    void fn_804E4E74();
    void fn_804E4EB0();
    void fn_804E5BC4();
    void fn_804E6518();
    void fn_804E679C();
    void fn_804E6DD0();
    void fn_804E7628();
    void fn_804E7AC0();
    int fn_804E82C4(int);
    int fn_804E8A80(int);
    int fn_804E8BF4(CharaTask*, CharaTask*);
    void fn_804E9360();
    void fn_804E9C64();
    bool fn_804EA520();
    void fn_804EA534(int, int);
    int fn_804EA5DC(int);
    void fn_804EA608(int, int);
    void fn_804EA6B0(signed char, int);
    void fn_804EA75C(int, int);
    void fn_804EA810(int, int);
    void fn_804EA8B8(int);
    int fn_804EAA50();
    void fn_804EAA5C(int);
    void fn_804EAA68(int);
    void fn_804EAA84(CharaTask*, int, int);
    unsigned int fn_804EAEE0(CharaTask*);
    int fn_804EAFD0();
    int fn_804EB010(CharaTask*);
    int fn_804DBD08(int);
    int fn_804DBE24(char*, char**);
    int fn_804DBEC8(int, char*, char**, int*);
    int fn_804DC114(int);
    void fn_804DC358();
    int fn_804DC374(int);
    int fn_804DC450(int);
    int fn_804DC7C0(int);
    int fn_804DC80C(int);
    void fn_804DC858();
    void fn_804DCA54();
    PPPlayer_unk* fn_804DD158(unsigned int);
    int fn_804DD1A8(int);
    int fn_804DD280(int);
    void fn_804DD294(int, int*);
    void fn_804DD33C(int, int*);
    CharaTask* fn_804DD3F0();
    int fn_804DD574(unsigned int, int);
    unsigned int fn_804DD9CC(PPPlayer_unk*, unsigned int);
    void fn_804DDA04();
    void fn_804DDD50();
    int fn_804DDE34(int); // inferred: the argument is not used (D2AMpMenuLobby passes the menu mode)
    int fn_804DDFFC();
    int fn_804DE2F8(int);
    bool fn_804DE560(int*, bool*);
    int fn_804DE884();
    void fn_804DF11C(unsigned int);
    void fn_804DF310();
    int fn_804DF404();
    void fn_804DF4B8();
    inline PPPlayer_unk* fn_804D5F0C(int);
    void fn_804D824C(PPPlayer_unk*, int);
    void fn_804D8610();
    void fn_804D87B0();
    void fn_804D8910();
    void fn_804D90E0();
    void fn_804D97F0();
    void fn_804D996C();
    int fn_804D9BF4(int, int, int);
    int fn_804D9C14(PPPlayer_unk*, int);
    bool fn_804DA2D0(int);
    void fn_804DA34C();
    void fn_804DA398();
    void fn_804DA3F4();
    void fn_804DA478();
    void fn_804DA48C(int);
    void fn_804DA4A0(int);
    void fn_804DA690();
    void fn_804DB1C4(CharaTask*, int);
    int fn_804DB474();
    Manager2(atn::Task* parent);
    // inferred: creates the instance once (weak copy 0x80572ED8 of atn/SequenceUnitParam1_const_int; its ""
    // literals are @STRING@ pools in .sdata)
    static Manager2* Create_unk(atn::Task* parent) {
        if (lbl_8087F610 == 0) {
            lbl_8087F610 = new ((MemoryTag)1, "", "", 0) Manager2(parent);
        }
        return lbl_8087F610;
    }
    virtual ~Manager2();
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();

    // inferred: names invented (inline accessors of the units that read the session)
    // inferred: the message table m2A50 as the table of MP/MpMessage_unk.h (MP/D2AMpMenuMessageList,
    // MP/D2AMpMenuSetMessage); the real element type is not known yet (see PPTable_unk)
    MpMessageTable_unk& Messages_unk() { return *(MpMessageTable_unk*)&m2A50; }
    // inferred: weak copies of game/GameUI (0x803D6DF4, 0x803D6E1C, 0x803D7060); PacketPack calls them out of line
    bool IsWaiting_unk() const {
        bool r = false;
        if (mStateVar.mValue == 30 && m50C < 5) {
            r = true;
        }
        return r;
    }
    // inferred: the result block (weak copy 0x8037308C of game/GameTask, also called by atn/PacketPack); the empty
    // asserts put it over the inlining budget (as the original, called out of line); name invented
    PPResult_unk* GetResult_unk() {
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        return &m2B80;
    }
    // inferred: empty asserts: atn/PacketPack vf10 is over the inlining budget and calls this accessor out of line
    int GetM50C_unk() const {
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0); MP2_ASSERT_UNK(this != 0);
        return m50C;
    }
    int IsState30_unk() const { return mStateVar.mValue == 30; }              // MP/CharaListeners_unk, game/GameUI
    // inferred: the level and the last attack of the characters are shown (byte of m5A8; GameUI::fn_803D022C)
    unsigned char IsShowLevel_unk() const { return m5A8; }
    bool IsStarting_unk() { return mStateVar.mValue == 30 && m50C < 5; }      // RecycleBuffer_gmk/ItemSlotAnime
    int GetPlayerCount_unk() const { return mPlayers.size(); }     // gmk/Brazier
    // inferred: player of the session with an aid (MP/D2AMpMenuLobby)
    PPPlayer_unk* FindMember_unk(unsigned int aid) {
        for (int j = 0; j < (int)mPlayers.size(); j++) {
            PPPlayer_unk* m = &mPlayers[j];
            if (m->mFlags.mActive == 1 && aid == m->mAid) {
                return m;
            }
        }
        return 0;
    }
    PPPlayer_unk* GetPlayer_unk(int i) {                           // MP/D2AMpMenuCockpit: player i or null
        if (i >= 0 && i < (int)mPlayers.size()) {
            return &mPlayers[i];
        }
        return 0;
    }
    bool IsFreeMode_unk() const {                                   // game/BattleTask: modes 0 and 1
        bool r = true;
        if (mMode != 0 && mMode != 1) {
            r = false;
        }
        return r;
    }
    PPRequest_unk mRequests[32];      // 0x48: inferred: mUsed cleared at the end of the ctor
    int m348;                         // inferred: room of the next game (fn_804D9BF4)
    int m34C;
    int m350;
    int m354;
    atn::net::NewNetPlayerInfo_unk m358[8]; // inferred: built with the default values (L"<none>")
    int m4F8;
    PPStateVar_unk mStateVar;         // 0x4FC: inferred: mValue is the state (30 = in game)
    int m504;                         // inferred: reset to -1 when the match ends (fn_804FB220)
    short m508;                       // inferred: reset to 3629 when the match ends
    short m50A;                       // inferred: set to 90 when a player slot is added
    int m50C;                         // inferred: sub state of the game (GetM50C_unk)
    ResHandle m510;                   // inferred: folder "Multiplayer" of the debug menu
    MP::SaveLoad* mSaveLoad;          // 0x514
    int m518;                         // inferred: debug menu flags (Game, Debug, Clients, Players, Control info)
    int m51C;
    int m520;
    int m524;
    int m528;
    int m52C;                         // inferred: "Propagate Setting"
    int m530;
    int m534;
    int m538;
    int m53C;                         // inferred: the room is open (sent to atn::net::Manager::m0C)
    int mMode;                        // 0x540: inferred: game mode
    int m544;
    int m548;                         // inferred: mode of the last frame
    int m54C;
    int m550;
    int m554;
    int m558;
    int m55C;                         // inferred: values of messages 0x0C and 0x0E
    int m560;                         // inferred: settings of message 0x0F (m560-m598)
    int m564;                         // inferred: also the time limit of the game (seconds)
    int m568;
    PPWords_unk<8> m56C;              // inferred: warp point kept per player slot (fn_804EAA84)
    PPWords_unk<3> m58C;              // inferred: weighted choices (fn_804E679C)
    int m598;
    int m59C;                         // inferred: aid of the server
    int m5A0;
    int m5A4;
    int m5A8;
    int m5AC;                         // inferred: the settings of message 0x0F arrived
    int m5B0;
    unsigned char m5B4;
    unsigned char m05B5[0x5B8 - 0x5B5];
    long long mStartTime;             // 0x5B8: inferred: OSGetTime of the start of the game
    int m5C0;
    int m5C4;                         // inferred: "Respawn time"
    float m5C8;                       // inferred: "CharaSpeedInterpK"

    int mFrame;                       // 0x5CC: inferred: frame counter of vf10
    int m5D0;                         // inferred: "Lobby update timer"
    int m5D4;                         // inferred: "Visual update timer"
    int m5D8;                         // inferred: "Status update timer"
    int m5DC;                         // inferred: "Sync update timer"

    GameTask* mGame;                  // 0x5E0
    PPPlayerArray_unk mPlayers;       // 0x5E4
    PPCharaArray_unk mCharas;         // 0x5F0
    PPPlayer_unk* mOwnPlayer;         // 0x5FC: inferred: used when the character has no slot
    int m600;
    int m604;
    int m608;
    int m60C;
    MpLevelTable_unk m610;             // inferred: object given to fn_805076F8
    MpRewardTable_unk m69C;           // inferred: rewards (read by fn_805061C8)
    PPTable_unk m2A50;                // inferred: destroyed by the destructor (entries 0x804D1410)
    atn::LH_Binary m2B50;             // inferred: resources loaded in state 3
    atn::LH_Binary m2B58;
    atn::LH_Binary m2B60;
    atn::LH_Binary m2B68;
    atn::SoundRef m2B70;
    atn::SoundRef m2B74;              // inferred: sounds stopped by fn_804DA398
    atn::SoundRef m2B78;
    atn::FadeColor* m2B7C;            // inferred: fade of the multiplayer (its mDelay is raised during the load, fn_804D2508)
    PPResult_unk m2B80;               // inferred: result of the game (m00, m04 state, m08 ranking)
    atn::EfpFile m96B4;               // inferred: effects of the game (fn_804DF404)
    atn::EffFile m96C0;
    unsigned char m96CC[0x20];
    unsigned char m96EC[0x20];
    unsigned char m970C[0x20];
    unsigned char m972C[0x20];
    int m974C;                        // inferred: id given to the ranking requests
    int m9750;
    int m9754;
    int m9758;
    int m975C;                        // inferred: reset to 300 when the match ends (fn_804FB220)
    int m9760;
    int m9764;
    int m9768;
    int m976C;                        // inferred: set by fn_804FB530
    atn::Task* m9770;                 // inferred: MP::Text task
    atn::Camera m9774;                // inferred: camera of the lobby
    atn::EfpFile m9968;
    atn::Task* m9974;
    unsigned char m9978;
    unsigned char m9979;              // inferred: aid of the server of the last frame
    unsigned char m997A[0x997C - 0x997A];
    int m997C;
    int m9980;
    unsigned char m9984[8];           // inferred: two 8-byte blocks of message 0x28
    unsigned char m998C[8];
    unsigned char m9994[8];           // inferred: values of the aids of m9984 (fn_804DD1A8)
    unsigned char m999C;
    unsigned char m999D;
    unsigned char m999E[0x99A0 - 0x999E];
    int m99A0;                        // inferred: count down shown by the lobby
    PPList_unk m99A4;
    unsigned char m99B0;              // inferred: a packet must be sent back after the loop (to m99B1)
    unsigned char m99B1;
    unsigned char m99B2[0x99B4 - 0x99B2];
    int m99B4;
    int m99B8;                        // inferred: timer
    bool m99BC;                       // inferred: the damage is applied locally (game/DamageCalc_unk)
    unsigned char m99BD[0x99C0 - 0x99BD];
    PPThreadRequest_unk m99C0;        // inferred: request sent to the network thread
    unsigned char m99E8;
    unsigned char m99E9[0x99EC - 0x99E9];
    int m99EC;                        // inferred: 60 when the state 11 is entered (fn_804FB220)
    unsigned char m99F0[4];
    int m99F4[8];                     // inferred: per team flags of message 0x18

    int m9A14[8];                     // inferred: per aid flags set by messages 0x38 and 0x3B
    int m9A34[8];
    int m9A54[8];                     // inferred: per aid sequence of the last message 0x1040
    unsigned char m9A74[3];
    unsigned char m9A77;
    long long m9A78;
    unsigned char m9A80;
};
} // namespace MP

// inferred: searches over the lists of MP::Manager2 (atn/PacketPack.cpp)
// inferred: the slot holds a player of a team (team in the high nibble of the aid byte)
static inline int IsTeamPlayer_unk(PPPlayer_unk* player) {
    if (player != 0 && player->mAid != 0xFF && (player->mAid & 0xF0) != 0) {
        return 1;
    }
    return 0;
}
// inferred: the search of fn_804DD158 written with a local for the slot (inlined in fn_804D90E0, fn_804EB010 and
// fn_804F3EEC, whose registers differ from the inlined copies of fn_804DD158); name invented
static inline PPPlayer_unk* PPFindSlot_unk(MP::Manager2* mgr, unsigned int aid) {
    for (int i = 0; i < (int)mgr->mPlayers.size(); i++) {
        PPPlayer_unk* player = &mgr->mPlayers[i];
        if (player->mFlags.mActive == 1 && aid == player->mAid) {
            return player;
        }
    }
    return 0;
}
// inferred: players in use of the team `team`; names invented
static inline int PPCountTeam_unk(MP::Manager2* mgr, unsigned int team) {
    int count = 0;
    for (int i = 0; i < (int)mgr->mPlayers.size(); i++) {
        PPPlayer_unk* player = &mgr->mPlayers[i];
        if (player->mFlags.mActive && player->mRef.mChara != 0 && player->mFlags.m22 == team) {
            count++;
        }
    }
    return count;
}
// inferred: slot of the player of `chara`
static inline PPPlayer_unk* PPSlotOfChara_unk(MP::Manager2* mgr, CharaTask* chara) {
    for (int i = 0; i < (int)mgr->mPlayers.size(); i++) {
        if (mgr->mPlayers[i].mFlags.mActive == 1 && mgr->mPlayers[i].mRef.mChara == chara) {
            return &mgr->mPlayers[i];
        }
    }
    return 0;
}
// inferred: slot `index` of the manager, 0 out of range (body of the weak copy fn_804D5F0C, inlined here)
static inline PPPlayer_unk* PPSlot_unk(MP::Manager2* mgr, int index) {
    if (index >= 0 && index < (int)mgr->mPlayers.size()) {
        return &mgr->mPlayers[index];
    }
    return 0;
}
// inferred: score of the team `team` (sum over the ranking m2B8C)
static inline int PPTeamScore_unk(const MP::Manager2* mgr, int team) {
    int score[3];
    memset(score, 0, sizeof(score));
    for (unsigned int i = 0; i < mgr->m2B80.m08.size(); i++) {
        const PPPlayer_unk& player = mgr->m2B80.m08.mData[i];
        score[player.mFlags.m22] += player.mDCScore;
    }
    return score[team];
}
// inferred: index of a character in the list m5F0 (-1 when it is not there)
static inline int FindCharaIndex_unk(MP::Manager2* mgr, CharaTask* chara) {
    for (int i = 0; i < (int)mgr->mCharas.size(); i++) {
        if (mgr->mCharas[i].mRef.mChara == chara) {
            return i;
        }
    }
    return -1;
}
// inferred: player slot of an aid (as PPFindSlot_unk, compiled at its own place); name invented
static inline PPPlayer_unk* PPListSlot_unk(MP::Manager2* mgr, unsigned int aid) {
    for (int i = 0; i < (int)mgr->mPlayers.size(); i++) {
        PPPlayer_unk* player = &mgr->mPlayers[i];
        if (player->mFlags.mActive == 1 && aid == player->mAid) {
            return player;
        }
    }
    return 0;
}
// inferred: character of the player of network id `aid` (slots in use only)
static inline CharaTask* PPCharaOfAid_unk(MP::Manager2* mgr, const unsigned char& aid) {
    for (int i = 0; i < (int)mgr->mPlayers.size(); i++) {
        if (mgr->mPlayers[i].mFlags.mActive == 1 && aid == mgr->mPlayers[i].mAid) {
            return mgr->mPlayers.begin()[i].mRef.mChara;
        }
    }
    return 0;
}
// inferred: name invented
static inline int PPScoreOf_unk(const PPPlayer_unk* player) {
    return player->mDCScore;
}
// inferred: the player is of the team `team` (inlined in fn_804DCA54)
static inline bool PPInTeam_unk(PPPlayer_unk* player, unsigned int team) {
    return player->mFlags.m22 == team;
}

#endif
