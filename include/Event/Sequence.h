#ifndef EVENT_SEQUENCE_H
#define EVENT_SEQUENCE_H

#include "atn/Task.h"
#include "atn/LH_Binary.h"
#include "atn/Array_unk.h"
#include "atn/SoundRef.h"
#include "atn/static_string.h"
#include "math/Vec.h"
#include "std/string.h"
#include "std/vector.h"
#include <boost/shared_ptr.hpp>
#include "Event/Node.h"
#include "Event/CommonData.h"
#include "Event/MotionData.h"
#include "Event/Path.h"
#include "Event/DummyData.h"
#include "Event/StringData.h"
#include "Event/Actor.h"
#include "game/IntVector_unk.h"
#include "atn/ResRef_unk.h"
#include "game/GameMessageList.h"

class GameMessageWindow;
namespace atn {
class D2A_Task;
}

// inferred: assertions compiled out (they only count for the inlining budget)
#define SEQ_ASSERT_UNK(x) ((void)0)
#define SEQ_ASSERT10_UNK                                                                                          \
    SEQ_ASSERT_UNK(0);                                                                                              \
    SEQ_ASSERT_UNK(0);                                                                                              \
    SEQ_ASSERT_UNK(0);                                                                                              \
    SEQ_ASSERT_UNK(0);                                                                                              \
    SEQ_ASSERT_UNK(0);                                                                                              \
    SEQ_ASSERT_UNK(0);                                                                                              \
    SEQ_ASSERT_UNK(0);                                                                                              \
    SEQ_ASSERT_UNK(0);                                                                                              \
    SEQ_ASSERT_UNK(0);                                                                                              \
    SEQ_ASSERT_UNK(0)
#define SEQ_ASSERT100_UNK                                                                                         \
    SEQ_ASSERT10_UNK;                                                                                               \
    SEQ_ASSERT10_UNK;                                                                                               \
    SEQ_ASSERT10_UNK;                                                                                               \
    SEQ_ASSERT10_UNK;                                                                                               \
    SEQ_ASSERT10_UNK;                                                                                               \
    SEQ_ASSERT10_UNK;                                                                                               \
    SEQ_ASSERT10_UNK;                                                                                               \
    SEQ_ASSERT10_UNK;                                                                                               \
    SEQ_ASSERT10_UNK;                                                                                               \
    SEQ_ASSERT10_UNK


namespace Event {

class Action;
class Cut;
class Label;
class Dialog;
class Sequence;

// inferred: list of event data of one kind with the sequence that owns them (0x10 bytes: the vector
// and the owner; the destructor tests the address four times, one more level than std::vector).
// Name invented.
template <class T>
class DataList_unk : public std::vector<T> {
public:
    DataList_unk() : mOwner(0) {}
    // inferred: the assertions put the destructor of Event::Sequence over the inlining budget (it calls
    // the member destructors out of line)
    ~DataList_unk() {
        SEQ_ASSERT100_UNK;
        SEQ_ASSERT100_UNK;
        SEQ_ASSERT100_UNK;
    }
    // inferred: entry with the id `id` (template member emitted at the end of Event/ActionActorPosition.cpp,
    // 0x8055A400; defined there)
    T* Find_unk(int id);
    // inferred: all the data of the list is loaded (inlined in Event::Sequence::fn_8054011C)
    bool IsLoaded_unk() {
        for (int i = 0; i < (int)this->size(); i++) {
            if ((*this)[i].vf10() == 0) {
                return false;
            }
        }
        return true;
    }
    // inferred: appends a new entry made from the owner and returns it (r3 = &back()); defined at the end of
    // Event/Sequence.cpp (the one of the actors, 0x80543108) and in Event/EventParser_unk.cpp. Declared before
    // SetOwner_unk, as its copy comes out before 0x805436B0
    T* Add_unk(const char* name, int arg);
    void SetOwner_unk(Sequence* owner);
    // inferred: never called (the linker removes it); defined for Event::Path at the end of Event/Sequence.cpp
    // to emit the weak copies of the reallocation of vector<Path> there. Name invented.
    T* AddSlow_unk(const char*, int);

    Sequence* mOwner;
};

// inferred: defined outside the class: the instances come out in reverse order of first use, as in
// the original (0x805436B0-0x805436F8)
template <class T>
void DataList_unk<T>::SetOwner_unk(Sequence* owner) {
    mOwner = owner;
}


// inferred: the lists in the order of the members of Sequence (their weak copies come out in reverse order: Actor first,
// 0x80543108)
typedef DataList_unk<MotionData> MotionDataList_unk;
typedef DataList_unk<AnimationData> AnimationDataList_unk;
typedef DataList_unk<EffectData> EffectDataList_unk;
typedef DataList_unk<ModelData> ModelDataList_unk;
typedef DataList_unk<DummyData> DummyDataList_unk;
typedef DataList_unk<StringData> StringDataList_unk;
typedef DataList_unk<CameraData> CameraDataList_unk;
typedef DataList_unk<PoseData> PoseDataList_unk;
typedef DataList_unk<MovieData> MovieDataList_unk;
typedef DataList_unk<Path> PathList_unk;
typedef DataList_unk<Actor> ActorList_unk;

// inferred: message slot of the sequence (0x24 bytes, four at 0x1F0; names invented)
struct ScreenEffect_unk {
    void Reset_unk() {
        m00 = 0;
        m10 = 0.0f;
        m08 = 0.0f;
        m04 = 0.0f;
        m0C = 0.5f;
        m14 = 0;
        m18 = 0;
        m1C = -1;
        m20 = 0;
    }

    GameMessage* m00; // inferred: the message shown (its text is drawn by fn_80541588)
    float m04;           // inferred: start frame
    float m08;           // inferred: length in frames
    float m0C;
    float m10;
    int m14;
    int m18;
    int m1C;
    unsigned int m20; // inferred: flags (bit 6 and 7: no fade in / out)
};

// inferred: two lists of an entry of the list at 0x184 (names invented)
// inferred: the second vector of the curve (lengths of the segments); a derived class (its destructor
// tests the address four times)
struct FloatVector_unk : public std::vector<float> {};

// inferred: curve path of the sequence ("CURV"): cubic Bezier segments through mPoints (3n + 1 points),
// their lengths and the total. The members are weak copies first emitted by Event/Manager.cpp
// (0x8048A264-0x8048AF9C). Names invented.
struct EffectLists_unk {
    // inferred: clear of a list of elements without a destructor: the old size goes through a local of an enum type,
    // which the optimizer does not propagate (0x8048A290 lwz r0, 0x8048A2A0 lwz r6). Names invented.
    enum Count_unk { COUNT_ZERO };
    EffectLists_unk() { Clear_unk(); } // inferred: built by the reader of "CURV" (Event/EventParser_unk)
    // inferred: the zero of the number of segments is loaded first (0x8048A294 li r5)
    void Clear_unk() {
        Count_unk none = COUNT_ZERO;
        mPoints.clear();
        m0C = 0.0f;
        Count_unk lengths = (Count_unk)mLengths.mSize;
        mLengths.mSize -= lengths;
        m1C = none;
    }
    // inferred: the copy is in an inline helper over the inline budget: Set_unk keeps its tiny members
    // (size, operator[]) and calls Clear_unk, the two resize and fn_8048A968 (docs/inlining.md, R5)
    // NONMATCHING: 99.96% - only the relocation of vector<float>::resize (fn_8032BE88, extern "C" in
    // game/Em403WarLion.cpp)
    void Set_unk(const std::vector<atn::Vector3>& points) {
        SEQ_ASSERT100_UNK;
        Set_unk(points.size(), &points[0]);
    }
    void Set_unk(int n, const atn::Vector3* src) {
        Clear_unk();
        mPoints.resize(n);
        for (int i = 0; i < n; i++) {
            mPoints[i] = src[i];
        }
        if ((int)mPoints.size() < 4 ? false : (int)(mPoints.size() - 1) % 3 == 0) {
            m0C = 0.0f;
            m1C = (mPoints.size() - 1) / 3;
            mLengths.resize(m1C);
            for (int i = 0; i < m1C; i++) {
                mLengths[i] = fn_8048A968(i);
                m0C += mLengths[i];
            }
        }
    }
    atn::Vector3 GetPoint_unk(int i) const {
        if (i >= 0 && i < (int)mPoints.size()) {
            return mPoints[i];
        }
        return lbl_807C7030;
    }
    int GetCount_unk() const { return mPoints.size(); }
    // inferred: point of a cubic Bezier segment (control points 3 * segment to 3 * segment + 3). The point is
    // assigned to a local and returned (one more copy in 0x8048A968 and 0x8052DAD8)
    atn::Vector3 GetCurvePoint_unk(int segment, float t) const {
        float u = 1.0f - t;
        int i = segment * 3;
        atn::Vector3 p;
        p = mPoints[i] * u * u * u + mPoints[i + 1] * 3.0f * t * u * u +
            mPoints[i + 2] * 3.0f * t * t * u + mPoints[i + 3] * t * t * t;
        return p;
    }
    // inferred: position inside a segment of the length `length` (0 at its start)
    static float GetRate_unk(const float& d, const float& length) {
        return d == 0.0f ? 0.0f : d / length;
    }
    static float GetDistance_unk(const atn::Vector3& a, const atn::Vector3& b) { return (a - b).Length_unk(); }
    // inferred: point at `x` in [0, 1] of the whole path (by length; weak copy 0x8052DAD8 in game/NewCampTask.cpp)
    atn::Vector3 GetPos_unk(float x) const {
        if (x <= 0.0f) {
            return mPoints[0];
        }
        if (x >= 1.0f) {
            return mPoints[mPoints.size() - 1];
        }
        float d = m0C * x;
        for (int i = 0; i < m1C; i++) {
            if (d <= mLengths[i]) {
                return GetCurvePoint_unk(i, GetRate_unk(d, mLengths[i]));
            }
            d -= mLengths[i];
        }
        return lbl_807C7030;
    }
    // inferred: length of a segment, sampled 64 times (weak copy 0x8048A968)
    float fn_8048A968(int segment) {
        float length = 0.0f;
        float t = 0.0f;
        atn::Vector3 prev;
        prev = GetCurvePoint_unk(segment, t);
        for (int i = 0; i < 64; i++) {
            t = (float)(i + 1) / 64.0f;
            atn::Vector3 p;
            p = GetCurvePoint_unk(segment, t);
            length += GetDistance_unk(p, prev);
            prev = p;
        }
        return length;
    }

    std::vector<atn::Vector3> mPoints; // 0x00
    float m0C;                         // inferred: total length
    FloatVector_unk mLengths;          // 0x10: inferred: lengths of the segments
    int m1C;                           // inferred: number of segments
};

// inferred: entry of the list at 0x184 of the sequence (0x24 bytes): an id and its value, as std::pair. Name invented.
template <class T>
struct ListEntry_unk {
    int m00;
    T m04;
};
typedef ListEntry_unk<EffectLists_unk> EffectEntry24_unk;
} // namespace Event
namespace std {
// inferred: storage of a vector of these entries: as the generic one of std/vector.h, but clear takes the end pointer
// before the count (weak copy 0x8053E588: the end in r30 and the count in r29). A partial specialization and not one of
// clear() alone: the weak copy of the original comes out with those of the other templates (0x8053E3B0-0x8053E658)
template <class U>
struct __vec_storage_unk<Event::ListEntry_unk<U> > {
    typedef Event::ListEntry_unk<U> T;
    __vec_storage_unk() : mData(0), mSize(0), mCap(0) {}
    ~__vec_storage_unk() {
        if (mData != 0) {
            __shrink_unk(0);
            ::operator delete(mData);
        }
    }
    unsigned int __size_unk() const { return mSize; }
    void clear() {
        T* p = mData + mSize;
        unsigned int n = mSize;
        unsigned int& size = mSize;
        size -= n;
        for (; n != 0; n--) {
            --p;
            p->~T();
        }
    }
    void __shrink_unk(unsigned int newSize) {
        T* p = mData + mSize;
        unsigned int n = mSize - newSize;
        unsigned int& size = mSize;
        size -= n;
        for (; n != 0; n--) {
            --p;
            p->~T();
        }
    }
    __vec_allocator_unk<T>& __alloc_unk() { return *(__vec_allocator_unk<T>*)&mCap; }

    T* mData;
    unsigned int mSize;
    unsigned int mCap;
};
} // namespace std
namespace Event {

// inferred: one byte flags at 0x58 of the sequence (names invented)
struct SequenceState_unk {
    SequenceState_unk() : m00(0), m02(0), m03(0) {}
    unsigned short m00;
    unsigned char m02;
    unsigned char m03;
};

// inferred: entry of the "ContinueEffectList" array (8 bytes)
struct ContinueEffect_unk {
    int m00;
    void* m04; // inferred: owner of the effect (an action)
};

// inferred: event sequence (Event/Sequence.cpp, 0x2C8 bytes): a task that owns the cuts and the data of
// an event; the callers of other files see it as EventManager_unk (Event/Behavior.h), and it is the
// owner of the Event::*Data. Member names are invented.
class Sequence : public atn::Task, public Node {
public:
    inline int fn_80223EB0();
    inline DataList_unk<Actor>* fn_80224620();

    Sequence(atn::Task* parent);
    virtual ~Sequence();
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();

    static Sequence* fn_8053E86C(atn::Task* parent); // inferred: creates a sequence

    void fn_8053E8C8(int state); // inferred: sets the state
    int GetId_unk() { return m190; }
    SequenceState_unk GetState_unk() { return m58; } // inferred: weak copy 0x804805AC (Event/Manager.cpp) // inferred: weak copy 0x8047E5D4 (Event/Manager.cpp); name invented
    void fn_8053E8D0();
    void fn_8053ED4C();
    void fn_8053EF70();
    void fn_8053F1B4();
    void fn_8053F6EC();
    void fn_8053F818();
    int fn_8054011C();
    void fn_80540664(int arg);
    void fn_805406A0();
    void fn_805406BC(int keep = 0);
    Cut* fn_80540A08();
    int fn_80541198(Cut* cut);
    Cut* fn_805411DC();
    Cut* fn_80541210();
    void fn_80541244(int index);
    Label* fn_805412A8(int index);
    void fn_8054136C(int label);
    void fn_80541520(int index, int frame);
    void fn_80541534(int index, int frame);
    void fn_80541548(int slot, GameMessage* msg, unsigned int kind, int style, int size, unsigned int flags,
                     float start, float length, float speed0, float speed1);
    void fn_80541588(const wchar_t* text, float x, float y, int show, int align, unsigned int color,
                     unsigned int flags, float alpha);
    atn::Vector3 fn_80541BD8(const atn::Vector3& pos) const;
    atn::Vector3 fn_80541C94(const atn::Vector3& v) const;
    float fn_80541CF0(float yaw);
    int fn_80541CFC(int kind, int num);
    void fn_80541F18();
    void fn_8054204C(int id, const EffectLists_unk& lists); // inferred: adds the curve `id` (list at 0x184)
    EffectLists_unk* fn_80543060(int id);
    void fn_805430A0(unsigned int index, int key, void* owner);
    void* fn_805430BC(unsigned int index, int key);

    // inferred: inline helpers (names invented)
    unsigned int GetFlag7_unk() const { return m98_7; }
    unsigned int GetFlag11_unk() const { return m98_11; }
    unsigned int GetFlag15_unk() const { return (m98 >> 16) & 1; }
    bool IsCutIndex_unk(int i) const { return i >= 0 && i < (int)mB8.size(); }
    inline Cut* FindCutByIndex_unk(int index); // inferred: defined in Event/Sequence.cpp
    // inferred: lookup of a path by id (inlined in ActionActorPosition::vf0C; defined there)
    inline Path* FindPath_unk(int id);
    inline DataList_unk<Actor>* GetActors_unk(); // inferred: weak copy 0x80551D20 (Event/ActionActorPosition.cpp)
    Actor* FindActor_unk(int id) {
        for (int i = 0; i < (int)m164.mSize; i++) {
            Actor* actor = &m164.mData[(unsigned int)i];
            if (id == actor->m14) {
                return actor;
            }
        }
        return 0;
    }

    // inferred: defined in other files (Event/EventLoader_unk.cpp, Event/EventParser_unk.cpp...)
    int fn_80575F0C();
    void* fn_80575F6C();
    void fn_80576030(const char* path, void* arg);
    void fn_8057D5F4(const char* path, void* arg);
    void fn_805501DC(Action* arg); // inferred: sets the action that holds the sequence (m1C0)
    void fn_80550254();
    void fn_80575FCC();
    void fn_80576258();
    // inferred: defined in Event/ActionActorBehavior.cpp
    void fn_8054F9DC();
    void fn_8054FAD4();
    void fn_8054FB10(int mark);
    void fn_8054FBC8();
    void fn_8054FFE0();
    void fn_8054FBE0(int run);
    void fn_80550CE0();
    void fn_80550A78();
    int fn_8047F400(); // inferred: the sequence is ending (Event/Manager.cpp)
    int fn_8057D8C0(); // inferred: reads the chunks of the event data (Event/EventParser_unk.cpp)
    // inferred: inlined by the reader of "SEMS" (Event/EventParser_unk.cpp); name invented
    void SetMessage_unk(const char* name) { m68 = name; }

    // inferred: flag setters (called out of line by the constructor)
    inline void SetFlag3_unk(int on); // inferred: defined in Event/Sequence.cpp
    void SetFlag4_unk(int on) { m98_4 = on != 0; }
    void SetFlag7_unk(int on) { m98_7 = on != 0; }
    void SetFlag8_unk(int on) { m98_8 = on != 0; }
    void SetFlag9_unk(int on) { m98_9 = on != 0; }
    // inferred: weak copy 0x80116B98 (Event/Path.cpp)
    int IsPadCamera_unk() { return mPadCamera_unk; }

    int m50; // inferred: kind of event (1 and 3: in game)
    int m54;
    SequenceState_unk m58;
    IntVector_unk m5C;
    std::string m68;
    char m74[0x20];
    int m94;
    union {
        struct {
            unsigned int m98_0 : 1;
            unsigned int m98_1 : 1;
            unsigned int m98_2 : 1;
            unsigned int m98_3 : 1;
            unsigned int m98_4 : 1;
            unsigned int mNoKill_unk : 1; // inferred: keeps the d2anime tasks alive when set
            unsigned int m98_6 : 1;
            unsigned int m98_7 : 1;
            unsigned int m98_8 : 1;
            unsigned int m98_9 : 1;
            unsigned int m98_10 : 1;
            unsigned int m98_11 : 1;
            unsigned int m98_12 : 1;
            unsigned int mPadCamera_unk : 1; // inferred: the event camera is moved with the pad
            unsigned int m98_14 : 1;
            unsigned int m98_15 : 1;
            unsigned int m98_16 : 1;
            unsigned int m98_17 : 15;
        };
        unsigned int m98;
    };
    atn::Vector3 m9C;
    atn::Vector3 mA8;
    float mB4; // inferred: yaw of the event (fn_80541C94)
    std::vector<boost::shared_ptr<Cut> > mB8; // 0xB8: inferred: cuts
    DataList_unk<MotionData> mC4;
    DataList_unk<AnimationData> mD4;
    DataList_unk<EffectData> mE4;
    DataList_unk<ModelData> mF4;
    DataList_unk<DummyData> m104;
    DataList_unk<StringData> m114; // inferred: named entries (streams of the multi audio actions)
    DataList_unk<CameraData> m124;
    DataList_unk<PoseData> m134;
    DataList_unk<MovieData> m144;
    DataList_unk<Path> m154;
    DataList_unk<Actor> m164;
    atn::SoundRef m174[4];
    std::vector<EffectEntry24_unk> m184;
    int m190; // inferred: id of the event
    int m194; // inferred: state
    float m198; // inferred: current frame
    float m19C;
    int m1A0;
    int m1A4;
    int mLabelCount; // 0x1A8: inferred: highest label index given to Event::Cut::fn_8053B030
    int m1AC;
    int m1B0;
    int m1B4;
    int m1B8;
    Actor* m1BC; // inferred: actor of the current character section (fn_80550A78)
    Action* m1C0; // inferred: action that holds the sequence (its vf08 returned 3; fn_805501DC)
    atn::LH_Binary m1C4;
    unsigned long m1CC; // inferred: size of the event data when it is owned (m98_0), written by fn_8006BA8C
    void* m1D0; // inferred: event data when it is owned
    GameMessageList m1D4;
    GameMessageWindow* m1EC;
    ScreenEffect_unk m1F0[4];
    Dialog* m280;
    int m284;
    int m288;
    int m28C;
    int m290;
    atn::SimpleArray<ContinueEffect_unk> m294;
    ResRef_unk m29C;
    atn::static_string<32, char, std::char_traits<char> > m2A0;
    atn::D2A_Task* m2C0; // inferred: d2anime of the end of the event
    int m2C4;
};

} // namespace Event

#endif
