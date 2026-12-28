// Event/EventParser_unk.cpp (0x805763F8-0x8057E83C, file name invented): reader of the binary event files.
// The data is a list of chunks (tag, size, data); each tag has a handler in a table (.rodata 0x80760DE8)
// that fills the Event::Sequence being loaded. Handler names are built from the tags; the other names are
// invented.
#include "std/string.h"
#include "Event/EventSpVector_unk.h"
#include "Event/PathCubic.h"

namespace std {
// inferred: the long bit read through an inline function returning bool (0x8057DC74: cntlzw/srwi twice, with the first
// word in r6). Name invented.
template <class F>
inline bool __long_bit_unk(const F& flags) { return flags.mIsLong; }
template <>
inline string::basic_string(const string& str) {
    if (!__long_bit_unk(str.mFlags)) {
        mRaw = str.mRaw;
    } else {
        __zero();
        reserve(str.mLong.mSize);
        do_replace(0, 0, str.mLong.mData, str.mLong.mData + str.mLong.mSize, random_access_iterator_tag());
    }
}
}

namespace std {
// inferred: copy of the vectors of Event::PathSpline_unk (as in Event/Sequence.cpp, 0x805455CC): the count goes through an
// inline function returning int, as distance() of MSL (it gets its register after the new storage). Declared before
// Event/PathSpline.h, whose implicit copy constructor uses them. Names invented.
template <class T>
inline int __copy_dist_unk(const T* first, const T* last) { return last - first; }
template <class T>
const T* __copy_begin_unk(const vector<T>& v) { return v.mData; }
template <class T>
const T* __copy_end_unk(const vector<T>& v) { return v.mData + v.mSize; }
template <>
inline void vector<Event::PathCubic_unk>::__init_unk(const Event::PathCubic_unk* first, const Event::PathCubic_unk* last) {
    size_type n = __copy_dist_unk(first, last);
    if (n != 0) {
        __check_length_unk(n);
        // inferred: stored through a reference: the storage takes its register in front of the constants of the loop
        vector<Event::PathCubic_unk>& self = *this;
        self.mData = __vec_alloc_sel_unk<Event::PathCubic_unk>::alloc(n);
        self.mCap = n;
        __construct_at_end_unk(first, last);
    }
}
template <>
inline vector<Event::PathCubic_unk>::vector(const vector<Event::PathCubic_unk>& x) {
    MSL_VEC_ASSERT10_UNK;
    MSL_VEC_ASSERT10_UNK;
    __init_unk(__copy_begin_unk(x), __copy_end_unk(x));
}
// inferred: the sum goes through an inline function (0x8057E800: the size in r3 and the count in r0)
inline unsigned int __add_size_unk(unsigned int a, unsigned int b) { return a + b; }
template <>
inline void vector<float>::__construct_at_end_unk(const float*& first, const float* const& last) {
    memmove(this->mData + this->mSize, first, (last - first) * sizeof(float));
    this->mSize = __add_size_unk(this->mSize, __dist_unk(first, last));
}
template <>
inline void vector<float>::__init_unk(const float* first, const float* last) {
    size_type n = __copy_dist_unk(first, last);
    if (n != 0) {
        __check_length_unk(n);
        vector<float>& self = *this;
        self.mData = __vec_alloc_sel_unk<float>::alloc(n);
        self.mCap = n;
        __construct_at_end_unk(first, last);
    }
}
template <>
inline vector<float>::vector(const vector<float>& x) {
    MSL_VEC_ASSERT10_UNK;
    MSL_VEC_ASSERT10_UNK;
    __init_unk(__copy_begin_unk(x), __copy_end_unk(x));
}
}
#include "Event/Path.h"
namespace std {
// inferred: the check of the new storage (its message is the weak string of __allocate). The callers reserve it: with
// one body for both, either the copy of Event::Path (0x8057DC38) or the growth of push_back (ParsePOIN_unk) gets other registers.
// Specialized members of std::vector and of its helper; the parameter holds the address.
template <>
inline Event::PathPoint_unk* vector<Event::PathPoint_unk>::__allocate(size_type n) {
    if (n == 0) {
        __msl_error("Memory allocation failure");
    }
    return (Event::PathPoint_unk*)n;
}
template <>
inline Event::PathPoint_unk* __vec_word_sel_unk<Event::PathPoint_unk, 0>::alloc(unsigned int n) {
    void* p = ::operator new(n * sizeof(Event::PathPoint_unk));
    return vector<Event::PathPoint_unk>::__allocate((unsigned int)p);
}
// inferred: the new storage through one expression: it takes its register behind the counts of all the other vectors
// (r25 at 0x8057DDEC) and in front of its own count (r16 at 0x8057E42C). Names invented.
inline unsigned int __copy_bytes_unk(unsigned int n) { return n * sizeof(Event::PathPoint_unk); }
inline Event::PathPoint_unk* __copy_alloc_unk(unsigned int n) {
    return vector<Event::PathPoint_unk>::__allocate((unsigned int)::operator new(__copy_bytes_unk(n)));
}
// inferred: the ends of the range go through inline functions, as begin() and end() of MSL; the start is read again for
// the count (r26 at 0x8057DDA0, r19 at 0x8057E3F4). Name invented.
template <class T>
inline void __copy_from_unk(vector<T>& v, const vector<T>& x) {
    const T* first = __copy_begin_unk(x);
    const T* last = __copy_end_unk(x);
    unsigned int n = __copy_dist_unk(__copy_begin_unk(x), last);
    if (n != 0) {
        v.__check_length_unk(n);
        vector<T>& self = v;
        self.mData = __copy_alloc_unk(n);
        self.mCap = n;
        T* p = v.mData + v.mSize;
        for (; first != last; ++first, ++p) {
            new (p) T(*first);
            ++v.mSize;
        }
    }
}
template <>
inline vector<Event::PathPoint_unk>::vector(const vector<Event::PathPoint_unk>& x) {
    MSL_VEC_ASSERT10_UNK;
    MSL_VEC_ASSERT10_UNK;
    __copy_from_unk(*this, x);
}
} // namespace std
#include "Event/Sequence.h"
#include "Event/EventVector_unk.h"
namespace std {
// inferred: the copy of the element one inline level deeper (0x8057E33C and 0x8057E3B4: stack slots 8 and 0x14 of the tags of the two
// std::string). Name invented.
inline void __copy_construct_unk(Event::Path* p, const Event::Path& x) { new (p) Event::Path(x); }
template <>
inline void __vec_event_buf_unk<Event::Path>::__append_n_unk(unsigned int n, const Event::Path& x) {
    Event::Path* p = mStart + this->mData + this->mSize;
    for (; n != 0; n--, p++) {
        __copy_construct_unk(p, x);
        this->mSize++;
    }
}
}
#include "Event/Cut.h"
#include "Event/Action.h"
#include "Event/Path.h"
#include "Event/MotionData.h"
#include "std/string_members.h"
#include "Event/EffectListsSet_unk.h"
#include "std/vector_object_cap_unk.h"

extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" int fn_802180A8(const char* s); // inferred: motion id from its name
extern "C" bool fn_800696B4();            // inferred: the platform is little endian (game/IffChunkFile_unk)
extern "C" void* fn_8006BA8C(const char* path, unsigned long* size, int flag); // inferred: loads a file

namespace std {

// inferred: push_back of the data of the sequence (elements with a destructor, std/vector_object_unk.h)
template <>
inline void vector<Event::PathPoint_unk>::__push_unk(size_type, const Event::PathPoint_unk& x) {
    __vec_object_cap_unk<Event::PathPoint_unk>::__push_unk(*this, x);
}
template <>
inline void vector<Event::MotionData>::__push_unk(size_type, const Event::MotionData& x) {
    __vec_object_unk<Event::MotionData>::__push_unk(*this, x);
}
template <>
inline void vector<Event::AnimationData>::__push_unk(size_type, const Event::AnimationData& x) {
    __vec_object_unk<Event::AnimationData>::__push_unk(*this, x);
}
template <>
inline void vector<Event::EffectData>::__push_unk(size_type, const Event::EffectData& x) {
    __vec_object_unk<Event::EffectData>::__push_unk(*this, x);
}
template <>
inline void vector<Event::ModelData>::__push_unk(size_type, const Event::ModelData& x) {
    __vec_object_unk<Event::ModelData>::__push_unk(*this, x);
}
template <>
inline void vector<Event::DummyData>::__push_unk(size_type, const Event::DummyData& x) {
    __vec_object_unk<Event::DummyData>::__push_unk(*this, x);
}
template <>
inline void vector<Event::CameraData>::__push_unk(size_type, const Event::CameraData& x) {
    __vec_object_unk<Event::CameraData>::__push_unk(*this, x);
}
template <>
inline void vector<Event::PoseData>::__push_unk(size_type, const Event::PoseData& x) {
    __vec_object_unk<Event::PoseData>::__push_unk(*this, x);
}
template <>
inline void vector<Event::MovieData>::__push_unk(size_type, const Event::MovieData& x) {
    __vec_object_unk<Event::MovieData>::__push_unk(*this, x);
}
template <>
inline void vector<Event::StringData>::__push_unk(size_type, const Event::StringData& x) {
    __vec_object_unk<Event::StringData>::__push_unk(*this, x);
}
// inferred: push_back of the points of a curve (ParseCVPT_unk, 0x8057C474), in the form of __vec_object_unk but
// reading the size at each use (0x8057C838: the size in r0); name invented
static inline void __push_point_unk(vector<atn::Vector3>& v, const atn::Vector3& x) {
    if (v.mSize < v.mCap) {
        __vec_object_unk<atn::Vector3>::__push_fast_unk(v, v.mSize, x);
    } else if (!__vec_object_unk<atn::Vector3>::__expand_by_unk(v, 1)) {
        __vec_object_unk<atn::Vector3>::__realloc_unk(v, 1, x);
    }
}
template <>
inline void vector<atn::Vector3>::__push_unk(size_type, const atn::Vector3& x) {
    __push_point_unk(*this, x);
}

} // namespace std

namespace Event {

// inferred: declared inline in Event/Action.h
inline ActionKey_unk::ActionKey_unk() {}

// inferred: only declared in Event/Path.h and Event/Sequence.h: a body that assigns a string there instantiates its size()
// before operator==, and Event/Puppeteer_CharaTask has the two weak copies in the opposite order (0x8000EB8C, 0x8000EC88)
inline void Path::SetName2_unk(const char* name) { m1C = name; }
inline void Sequence::SetMessage_unk(const char* name) { m68 = name; }

// inferred: list of nodes owned by the reader (a class derived from std::vector, its destructor tests the
// address four times)
typedef std::vector<Node*> NodeList_unk;

// inferred: state of the reader (0x5C bytes, cleared when it is created by Sequence::fn_8057D5F4): the
// objects the next chunks refer to
struct ParserState_unk {
    ParserState_unk() {
        unsigned int* w = (unsigned int*)this;
        for (int i = 0; i < 0x17; i++) {
            w[i] = 0;
        }
    }
    // inferred: deletes the nodes of m04
    ~ParserState_unk() {
        for (int i = 0; i < (int)m04.size(); i++) {
            delete m04[i];
        }
    }
    int m00;
    NodeList_unk m04; // inferred: nodes owned by the reader
    Sequence* m10;      // inferred: the sequence being loaded
    Cut* m14;           // inferred: current cut ("CUT ")
    Label* m18;         // inferred: current label ("LABE")
    Section* m1C;       // inferred: current section ("SECT")
    Channel* m20;       // inferred: current channel ("CHAN")
    Action* m24;        // inferred: current action ("ACTI", "ACT2")
    ActionParam_unk* m28; // inferred: current parameter ("PARA", "PAST")
    MotionData* m2C;    // inferred: current data of each list ("..ID")
    AnimationData* m30;
    EffectData* m34;
    ModelData* m38;
    CommonData* m3C;    // inferred: dummy data ("DUID")
    StringData* m40;
    CameraData* m44;
    PoseData* m48;
    MovieData* m4C;
    Path* m50;
    Actor* m54;
    EffectLists_unk* m58; // inferred: current curve ("CURV")
};

static ParserState_unk* sState_unk; // inferred: the reader (lbl_8087F9B8)

// inferred: assignment of the node names with the length taken through an inline (with strlen called
// directly in the ternary, the length goes to a higher register than the new string)
static inline unsigned long StrLen_unk(const char* s) { return strlen(s); }
static inline void SetNodeName_unk(String_unk& name, const char* s) {
    name.assign(s, s != 0 ? StrLen_unk(s) : 0);
}

// inferred: group chunks ("..GR"): their children are read as chunks of their own
static int ParseGroup_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    return 0;
}

// inferred: positions of the message layouts (.bss of Event/Manager.cpp)
#include "Event/MessageLayoutPos_unk.h"

// inferred: converts the parameters of the old versions of some actions after reading
static void FixAction_unk(Action* action) {
    if (action->m0C == 0xC) {
        float x = action->fn_80539330(fn_800DC880("pos_x"))->m04.f;
        float offset = action->fn_80539330(fn_800DC880("offset"))->m04.f;
        if (x != 0.0f || offset != 0.0f) {
            float best = 999999.0f;
            int layout = 0;
            for (int i = 0; i < 3; i++) {
                float dx = x - lbl_807C8AB0[i].x;
                float dy = offset - lbl_807C8AB0[i].y;
                float d = dx * dx + dy * dy;
                if (d < best) {
                    best = d;
                    layout = i;
                }
            }
            ActionParam_unk* p = action->fn_80539330(fn_800DC880("layout"));
            p->m00 = 0x1F;
            p->m04.i = layout;
            p = action->fn_80539330(fn_800DC880("pos_x"));
            p->m00 = 1;
            p->m04.f = 0.0f;
            p = action->fn_80539330(fn_800DC880("offset"));
            p->m00 = 1;
            p->m04.f = 0.0f;
        }
    } else if (action->m0C == 0x21) {
        if (action->m18 != 0) {
            if (action->fn_80539330(fn_800DC880("transition"))->m04.i == 0) {
                int transition = action->m18;
                ActionParam_unk* p = action->fn_80539330(fn_800DC880("transition"));
                p->m00 = 0;
                p->m04.i = transition;
            }
            action->m18 = 0;
        }
    } else if (action->m0C == 0x1A) {
        if (action->GetParam_unk(0)->m04.i == 3 && action->m18 > 0) {
            int end = action->m10 + action->m18;
            action->m18 = 0;
            action->m14 = end;
        }
    }
}

// inferred: FixAction_unk on every action of the sequence
static void FixActions_unk(Sequence* seq) {
    for (int i = 0; i < (int)seq->mB8.size(); i++) {
        Cut* cut = seq->IsCutIndex_unk(i) ? seq->mB8[i].get() : 0;
        for (int j = 0; j < (int)cut->mSections.size(); j++) {
            Section* section = cut->GetSection_unk(j);
            for (int k = 0; k < (int)section->mChannels.size(); k++) {
                Channel* channel = section->GetChannel_unk(k);
                for (int l = 0; l < (int)channel->mActions.size(); l++) {
                    FixAction_unk(channel->GetAction_unk(l));
                }
            }
        }
    }
}

// inferred: header of the file ("EVEN")
static int ParseCAT_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    unsigned int magic;
    memcpy(&magic, data, 4);
    if (magic != 'EVEN') {
        char name[5];
        memcpy(name, data, 4);
        name[4] = 0;
    }
    return 4;
}

// inferred: settings of the sequence ("SEQU" and "SEQ2" records, 0x28 bytes; the flags moved in "SEQ2")
// inferred: flags of the sequence as stored in the file (copied to Sequence::m58)
struct SequenceStateRec_unk {
    SequenceStateRec_unk() {}
    // inferred: built from the three values (the original loads the fields, stores them to the sequence and only
    // then to the temporary; as parameters they get their registers after the addresses of the two vectors)
    SequenceStateRec_unk(unsigned short a, unsigned char b, unsigned char c) : m00(a), m02(b), m03(c) {}
    unsigned short m00;
    unsigned char m02;
    unsigned char m03;
};
struct SequenceRecord_unk {
    unsigned int mFlags; // inferred: kind (bits 0-3), m54 (bits 4-7), then the flags of m98
    SequenceStateRec_unk mState;
    short m08;
    short m0A;
    float mPos[3];
    float mRot[3];
    float mYaw;
};

inline void SetFlag3_unk(Sequence* seq, int on) { seq->m98_3 = on != 0; }
inline void SetFlag4_unk(Sequence* seq, int on) { seq->m98_4 = on != 0; }
inline void SetFlag7_unk(Sequence* seq, int on) { seq->m98_7 = on != 0; }
inline void SetFlag8_unk(Sequence* seq, int on) { seq->m98_8 = on != 0; }
inline void SetFlag9_unk(Sequence* seq, int on) { seq->m98_9 = on != 0; }

static int ParseSEQ2_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Sequence* seq = sState_unk->m10;
    sState_unk->m14 = 0;
    sState_unk->m18 = 0;
    sState_unk->m1C = 0;
    sState_unk->m20 = 0;
    sState_unk->m24 = 0;
    sState_unk->m28 = 0;
    if (tag == 'SEQU') {
        SequenceRecord_unk rec;
        memcpy(&rec, data, sizeof(rec));
        seq->m50 = rec.mFlags & 0xF;
        seq->m54 = (rec.mFlags >> 4) & 0xF;
        SetFlag3_unk(seq, rec.mFlags & 0x20);
        SetFlag7_unk(seq, rec.mFlags & 0x40);
        SetFlag4_unk(seq, rec.mFlags & 0x80);
        SetFlag8_unk(seq, rec.mFlags & 0x100);
        SetFlag9_unk(seq, rec.mFlags & 0x200);
        SequenceStateRec_unk st(rec.mState.m00, rec.mState.m02, rec.mState.m03);
        seq->m58.m00 = st.m00;
        seq->m58.m02 = st.m02;
        seq->m58.m03 = st.m03;
        seq->m94 = rec.m08;
        seq->m9C = atn::Vector3(rec.mPos[0], rec.mPos[1], rec.mPos[2]);
        seq->mA8 = atn::Vector3(rec.mRot[0], rec.mRot[1], rec.mRot[2]);
        seq->mB4 = rec.mYaw;
        return sizeof(rec);
    } else {
        SequenceRecord_unk rec;
        memcpy(&rec, data, sizeof(rec));
        seq->m50 = rec.mFlags & 0xF;
        seq->m54 = (rec.mFlags >> 4) & 0xF;
        SetFlag3_unk(seq, rec.mFlags & 0x100);
        SetFlag7_unk(seq, rec.mFlags & 0x200);
        SetFlag4_unk(seq, rec.mFlags & 0x400);
        SetFlag8_unk(seq, rec.mFlags & 0x800);
        SetFlag9_unk(seq, rec.mFlags & 0x1000);
        SequenceStateRec_unk st(rec.mState.m00, rec.mState.m02, rec.mState.m03);
        seq->m58.m00 = st.m00;
        seq->m58.m02 = st.m02;
        seq->m58.m03 = st.m03;
        seq->m94 = rec.m08;
        seq->m9C = atn::Vector3(rec.mPos[0], rec.mPos[1], rec.mPos[2]);
        seq->mA8 = atn::Vector3(rec.mRot[0], rec.mRot[1], rec.mRot[2]);
        seq->mB4 = rec.mYaw;
        return sizeof(rec);
    }
}

// inferred: name of the sequence
static int ParseSENA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    SetNodeName_unk(sState_unk->m10->mName, data);
    return size;
}

// inferred: message file of the sequence
static int ParseSEMS_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    sState_unk->m10->SetMessage_unk(data);
    return size;
}

// inferred: adds a number to the list m5C of the sequence
static int ParseARNU_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Sequence* seq = sState_unk->m10;
    int value;
    memcpy(&value, data, 4);
    seq->m5C.push_back((int)value);
    return 4;
}

// inferred: constructors of the data lists, inlined by the readers below
inline AnimationData::AnimationData(Sequence* owner, const char* name, int id) : CommonData(owner, name, id) {
    m1C = 0;
    m18 = 0;
}
inline EffectData::EffectData(Sequence* owner, const char* name, int id) : CommonData(owner, name, id) {
    m1C = 0;
    m18 = 0;
}
inline CameraData::CameraData(Sequence* owner, const char* name, int id) : CommonData(owner, name, id), m18(0) {}
inline PoseData::PoseData(Sequence* owner, const char* name, int id) : CommonData(owner, name, id), m18(0), m1C(0) {}
inline MovieData::MovieData(Sequence* owner, const char* name, int id) : CommonData(owner, name, id), m18(0) {}
inline StringData::StringData(Sequence* owner, const char* name, int id) : CommonData(owner, name, id) {}
inline DummyData::DummyData(Sequence* owner, const char* name, int id) : CommonData(owner, name, id) {
    m18.SetIdentity();
}
inline Path::Path(Sequence* owner, const char* name, int id) : CommonData(owner, name, id), m18(1) {}
inline ModelData::ModelData(Sequence* owner, const char* name, int id) : CommonData(owner, name, id), m24(0) {}

// inferred: same as the one of Event/Sequence.cpp (0x80543108, the actors)
template <class T>
T* DataList_unk<T>::Add_unk(const char* name, int arg) {
    this->push_back(T(mOwner, name, arg));
    return &this->back();
}

// inferred: adds a motion data (its id is offset by 0xEF)
static int ParseMOID_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Sequence* seq = sState_unk->m10;
    int id;
    memcpy(&id, data, 4);
    id += 0xEF;
    seq->mC4.Add_unk("", id);
    sState_unk->m2C = &seq->mC4[seq->mC4.size() - 1];
    return 4;
}

static int ParseMONA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    sState_unk->m2C->SetName_unk(data);
    return size;
}

// inferred: adds an animation data
static int ParseANID_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Sequence* seq = sState_unk->m10;
    int id;
    memcpy(&id, data, 4);
    seq->mD4.Add_unk("", id);
    sState_unk->m30 = &seq->mD4[seq->mD4.size() - 1];
    return 4;
}

static int ParseANNA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    sState_unk->m30->SetName_unk(data);
    return size;
}

// inferred: adds an effect data
static int ParseEFID_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Sequence* seq = sState_unk->m10;
    int id;
    memcpy(&id, data, 4);
    seq->mE4.Add_unk("", id);
    sState_unk->m34 = &seq->mE4[seq->mE4.size() - 1];
    return 4;
}

static int ParseEFNA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    sState_unk->m34->SetName_unk(data);
    return size;
}

// inferred: adds a model data
static int ParseMDID_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Sequence* seq = sState_unk->m10;
    int id;
    memcpy(&id, data, 4);
    seq->mF4.Add_unk("", id);
    sState_unk->m38 = &seq->mF4[seq->mF4.size() - 1];
    return 4;
}

static int ParseMDNA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    sState_unk->m38->SetName_unk(data);
    return size;
}

// inferred: file of the model
static int ParseMDMA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    sState_unk->m38->SetFile_unk(data);
    return size;
}

// inferred: adds a dummy data
static int ParseDUID_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Sequence* seq = sState_unk->m10;
    int id;
    memcpy(&id, data, 4);
    seq->m104.Add_unk("", id);
    sState_unk->m3C = &seq->m104[seq->m104.size() - 1];
    return 4;
}

static int ParseDUNA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    sState_unk->m3C->SetName_unk(data);
    return size;
}

// inferred: adds a camera data
static int ParseCAID_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Sequence* seq = sState_unk->m10;
    int id;
    memcpy(&id, data, 4);
    seq->m124.Add_unk("", id);
    sState_unk->m44 = &seq->m124[seq->m124.size() - 1];
    return 4;
}

static int ParseCANA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    sState_unk->m44->SetName_unk(data);
    return size;
}

// inferred: adds a pose data
static int ParsePOID_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Sequence* seq = sState_unk->m10;
    int id;
    memcpy(&id, data, 4);
    seq->m134.Add_unk("", id);
    sState_unk->m48 = &seq->m134[seq->m134.size() - 1];
    return 4;
}

static int ParsePONA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    sState_unk->m48->SetName_unk(data);
    return size;
}

// inferred: adds a movie data
static int ParseMVID_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Sequence* seq = sState_unk->m10;
    int id;
    memcpy(&id, data, 4);
    seq->m144.Add_unk("", id);
    sState_unk->m4C = &seq->m144[seq->m144.size() - 1];
    return 4;
}

static int ParseMVNA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    sState_unk->m4C->SetName_unk(data);
    return size;
}

// inferred: record of "PATH": id of the path and its type
struct PathRecord_unk {
    int mId;
    short mType;
};

// inferred: adds a path (the empty name through a reference: its address gets the first saved register, as in the
// original)
static int ParsePATH_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    PathRecord_unk rec;
    memcpy(&rec, data, sizeof(rec));
    const char* const& name = "";
    DataList_unk<Path>& paths = sState_unk->m10->m154;
    paths.Add_unk(name, rec.mId);
    Path* path = &paths[paths.size() - 1];
    path->m18 = rec.mType;
    sState_unk->m50 = path;
    return sizeof(rec);
}

static int ParsePANA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    sState_unk->m50->SetName2_unk(data);
    return size;
}


// inferred: appends a point to a path and rebuilds its curves (name invented)
static inline void AddPoint_unk(Path* path, const PathPoint_unk& point) {
    path->mPoints.push_back(point);
    path->fn_8054875C();
}

// inferred: adds a point to the current path
static int ParsePOIN_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    float rec[4];
    memcpy(rec, data, sizeof(rec));
    PathPoint_unk point;
    point.mPos.x = rec[0];
    point.mPos.y = rec[1];
    point.mPos.z = rec[2];
    point.mRotY = rec[3];
    AddPoint_unk(sState_unk->m50, point);
    return sizeof(rec);
}

// inferred: entry of a data list by id (inlined copy of DataList_unk::Find_unk)
template <class T>
static inline T* FindData_unk(DataList_unk<T>& list, int id) {
    for (int i = 0; i < (int)list.size(); i++) {
        if (id == list[i].m14) {
            return &list[i];
        }
    }
    return 0;
}

// inferred: adds an actor (once per id)
// NONMATCHING: 64% - the original builds the Actor inline here (0x1C0 bytes on the stack); our
// DataList_unk<Actor>::Add_unk is the explicit specialization of Event/Sequence.cpp, called out of line
static int ParseACID_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Sequence* seq = sState_unk->m10;
    int id;
    memcpy(&id, data, 4);
    if (FindData_unk(seq->m164, id) == 0) {
        DataList_unk<Actor>& list = seq->m164;
        list.Add_unk("", id);
        sState_unk->m54 = &list[list.size() - 1];
    } else {
        sState_unk->m54 = 0;
    }
    return 4;
}

static int ParseACNA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    if (sState_unk->m54 != 0) {
        sState_unk->m54->SetName_unk(data);
    }
    return size;
}

// inferred: adds a stream data (once per id)
static int ParseSTID_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Sequence* seq = sState_unk->m10;
    int id;
    memcpy(&id, data, 4);
    if (FindData_unk(seq->m114, id) == 0) {
        seq->m114.Add_unk("", id);
        sState_unk->m40 = &seq->m114[seq->m114.size() - 1];
    } else {
        sState_unk->m40 = 0;
    }
    return 4;
}

static int ParseSTNA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    if (sState_unk->m40 != 0) {
        sState_unk->m40->SetName_unk(data);
    }
    return size;
}

// inferred: curve of the sequence (list at 0x184)
// NONMATCHING: order of the stores of the two vector constructors (the original clears the data and capacity
// words of both before the sizes)
static int ParseCURV_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    int id;
    memcpy(&id, data, sizeof(id));
    Sequence* seq = sState_unk->m10;
    EffectLists_unk lists;
    seq->fn_8054204C(id, lists);
    sState_unk->m58 = seq->fn_80543060(id);
    return sizeof(id);
}

// inferred: adds a point to a curve and rebuilds its lengths (name invented)
// inferred: the points are copied into a local vector one by one with push_back (not by the copy constructor)
static inline void AddCurvePoint_unk(EffectLists_unk* curve, const atn::Vector3& p) {
    curve->mPoints.push_back(p);
    std::vector<atn::Vector3> points;
    for (int i = 0; i < (int)curve->mPoints.size(); i++) {
        points.push_back(curve->mPoints[i]);
    }
    curve->Set_unk(points);
}

// inferred: point (x, y) of the current curve
static int ParseCVPT_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    float rec[2];
    memcpy(rec, data, sizeof(rec));
    atn::Vector3 p;
    p.x = rec[0];
    p.y = rec[1];
    p.z = 0.0f;
    AddCurvePoint_unk(sState_unk->m58, p);
    return sizeof(rec);
}

// inferred: record of a cut (0x14 bytes)
struct CutRecord_unk {
    int mIndex;
    unsigned int mFlags; // inferred: skip (bits 0-3), cinematic (bit 4)
    int mNextCut;
    int m0C;
    int m10;
};

static int ParseCUT_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Cut* cut = sState_unk->m10->fn_80540A08();
    sState_unk->m14 = cut;
    sState_unk->m18 = 0;
    sState_unk->m1C = 0;
    sState_unk->m20 = 0;
    sState_unk->m24 = 0;
    sState_unk->m28 = 0;
    CutRecord_unk rec;
    memcpy(&rec, data, sizeof(rec));
    cut->mIndex = rec.mIndex;
    cut->mSkip = rec.mFlags & 0xF;
    cut->mCinematic = rec.mFlags & 0x10;
    cut->mNextCut = rec.mNextCut;
    cut->m2C = rec.m10;
    return sizeof(rec);
}

// inferred: fades of the cut
static int ParseCUFA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Cut* cut = sState_unk->m14;
    short rec[4];
    memcpy(rec, data, sizeof(rec));
    cut->m18 = rec[0];
    cut->m1C = rec[1];
    cut->m20 = rec[2];
    cut->m24 = rec[3];
    return sizeof(rec);
}

static int ParseCUNA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    SetNodeName_unk(sState_unk->m14->mName, data);
    return size;
}

// inferred: record of a label (8 bytes)
struct LabelRecord_unk {
    int mIndex;
    int mFrame;
};

static int ParseLABE_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    LabelRecord_unk rec;
    memcpy(&rec, data, sizeof(rec));
    Label* label = sState_unk->m14->fn_8053B030(rec.mIndex);
    sState_unk->m18 = label;
    sState_unk->m20 = 0;
    sState_unk->m24 = 0;
    sState_unk->m28 = 0;
    label->mFrame = rec.mFrame;
    return sizeof(rec);
}

static int ParseLANA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    SetNodeName_unk(sState_unk->m18->mName, data);
    return size;
}

// inferred: record of a section (8 bytes)
struct SectionRecord_unk {
    int m00;
    short mIndex;
    short m06;
};

static int ParseSECT_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    SectionRecord_unk rec;
    memcpy(&rec, data, sizeof(rec));
    Section* section = sState_unk->m14->fn_8053B828(rec.mIndex);
    sState_unk->m1C = section;
    sState_unk->m20 = 0;
    sState_unk->m24 = 0;
    sState_unk->m28 = 0;
    section->m10 = rec.m00;
    section->m0C = rec.mIndex;
    return sizeof(rec);
}

static int ParseSCNA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    SetNodeName_unk(sState_unk->m1C->mName, data);
    return size;
}

// inferred: record of a channel (4 bytes)
struct ChannelRecord_unk {
    short mCommand;
    short m02;
};

static int ParseCHAN_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Channel* channel = sState_unk->m1C->fn_8053C788();
    sState_unk->m20 = channel;
    sState_unk->m24 = 0;
    sState_unk->m28 = 0;
    ChannelRecord_unk rec;
    memcpy(&rec, data, sizeof(rec));
    channel->m0C = rec.mCommand;
    return sizeof(rec);
}

static int ParseCHNA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    SetNodeName_unk(sState_unk->m20->mName, data);
    return size;
}

// inferred: records of an action ("ACTI" 8 bytes, "ACT2" 12 bytes)
struct ActionRecord_unk {
    short m00;
    short m02;
    short m04;
    short m06;
};
struct ActionRecord2_unk {
    short m00;
    short m02;
    short m04;
    short m06;
    int m08;
};

static int ParseACTI_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Action* action = sState_unk->m20->fn_8053A510(-1);
    sState_unk->m24 = action;
    sState_unk->m28 = 0;
    if (tag == 'ACT2') {
        ActionRecord2_unk rec;
        memcpy(&rec, data, sizeof(rec));
        action->m10 = rec.m00;
        action->m18 = rec.m02;
        action->m1C = rec.m04;
        action->m14 = rec.m06;
        return sizeof(rec);
    } else {
        ActionRecord_unk rec;
        memcpy(&rec, data, sizeof(rec));
        action->m10 = rec.m00;
        action->m18 = rec.m02;
        action->m1C = rec.m04;
        action->m14 = rec.m06;
        return sizeof(rec);
    }
}

static int ParseATNA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    SetNodeName_unk(sState_unk->m24->mName, data);
    return size;
}

// inferred: record of a parameter (8 bytes)
struct ParamRecord_unk {
    unsigned int mHash;
    int mValue;
};

static int ParsePARA_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    int value;
    Action* action = sState_unk->m24;
    ParamRecord_unk rec;
    memcpy(&rec, data, sizeof(rec));
    ActionParam_unk* param = action->fn_80539330(rec.mHash);
    if (param != 0) {
        param->m04.i = rec.mValue;
        const CommandDef_unk* def = fn_800081C0(action->mChannel->m0C);
        int variant = def->mVariantParam;
        if (variant >= 0) {
            value = action->GetParamAt_unk(variant)->m04.i;
            int i = action->fn_805391E4(rec.mHash);
            param->m00 = def->mVariants[value][i].mType;
        }
    }
    sState_unk->m28 = param;
    return sizeof(rec);
}

// inferred: string parameter (a motion name)
static int ParsePAST_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Action* action = sState_unk->m24;
    unsigned int hash;
    memcpy(&hash, data, sizeof(hash));
    int motion = fn_802180A8(data + 4);
    ActionParam_unk* param = action->fn_80539330(hash);
    if (param != 0) {
        param->m04.i = motion;
    }
    sState_unk->m28 = param;
    return size;
}

// inferred: key of the curve of the action
static int ParseFORC_unk(unsigned int tag, int size, const char* data, ParserState_unk* state) {
    Action* action = sState_unk->m24;
    ActionKey_unk rec;
    memcpy(&rec, data, sizeof(rec));
    ActionKey_unk key;
    key.mTime = rec.mTime;
    key.mValue = rec.mValue;
    action->fn_805393F8(key);
    return sizeof(rec);
}

// inferred: header of a chunk
struct ChunkHeader_unk {
    unsigned int mTag;
    int mSize;
};

typedef int (*ParseFunc_unk)(unsigned int tag, int size, const char* data, ParserState_unk* state);
struct ParseEntry_unk {
    unsigned int mTag;
    ParseFunc_unk mFunc;
};

static const ParseEntry_unk sParsers_unk[] = {
    {'CAT ', ParseCAT_unk},
    {'SEQ2', ParseSEQ2_unk},
    {'SENA', ParseSENA_unk},
    {'SEMS', ParseSEMS_unk},
    {'ARGR', ParseGroup_unk},
    {'ARNU', ParseARNU_unk},
    {'MOGR', ParseGroup_unk},
    {'MOID', ParseMOID_unk},
    {'MONA', ParseMONA_unk},
    {'ANGR', ParseGroup_unk},
    {'ANID', ParseANID_unk},
    {'ANNA', ParseANNA_unk},
    {'EFGR', ParseGroup_unk},
    {'EFID', ParseEFID_unk},
    {'EFNA', ParseEFNA_unk},
    {'MDGR', ParseGroup_unk},
    {'MDID', ParseMDID_unk},
    {'MDNA', ParseMDNA_unk},
    {'MDMA', ParseMDMA_unk},
    {'DUGR', ParseGroup_unk},
    {'DUID', ParseDUID_unk},
    {'DUNA', ParseDUNA_unk},
    {'CAGR', ParseGroup_unk},
    {'CAID', ParseCAID_unk},
    {'CANA', ParseCANA_unk},
    {'POGR', ParseGroup_unk},
    {'POID', ParsePOID_unk},
    {'PONA', ParsePONA_unk},
    {'MVGR', ParseGroup_unk},
    {'MVID', ParseMVID_unk},
    {'MVNA', ParseMVNA_unk},
    {'PAGR', ParseGroup_unk},
    {'PATH', ParsePATH_unk},
    {'PANA', ParsePANA_unk},
    {'POIN', ParsePOIN_unk},
    {'ACGR', ParseGroup_unk},
    {'ACID', ParseACID_unk},
    {'ACNA', ParseACNA_unk},
    {'STGR', ParseGroup_unk},
    {'STID', ParseSTID_unk},
    {'STNA', ParseSTNA_unk},
    {'CUT ', ParseCUT_unk},
    {'CUFA', ParseCUFA_unk},
    {'CUNA', ParseCUNA_unk},
    {'LABE', ParseLABE_unk},
    {'LANA', ParseLANA_unk},
    {'SECT', ParseSECT_unk},
    {'SCNA', ParseSCNA_unk},
    {'CHAN', ParseCHAN_unk},
    {'CHNA', ParseCHNA_unk},
    {'ACTI', ParseACTI_unk},
    {'ACT2', ParseACTI_unk},
    {'ATNA', ParseATNA_unk},
    {'PARA', ParsePARA_unk},
    {'PAST', ParsePAST_unk},
    {'FORC', ParseFORC_unk},
    {'CVGR', ParseGroup_unk},
    {'CURV', ParseCURV_unk},
    {'CVPT', ParseCVPT_unk},
};

// inferred: the destructor is called on its own (it keeps its null test) and the memory is freed after it
static inline void DeleteState_unk(ParserState_unk* state) {
    if (state != 0) {
        state->~ParserState_unk();
        ::operator delete(state);
    }
}
// inferred: reads the chunks of the event data of `seq` (inlined in Sequence::fn_8057D5F4 and fn_8057D8C0)
static inline int ReadChunks_unk(Sequence* seq) {
    if (seq->fn_80575F0C() == 0) {
        return 0;
    }
    if (sState_unk != 0) {
        return 0;
    }
    sState_unk = new ((MemoryTag)4, "", "", 0) ParserState_unk;
    sState_unk->m10 = seq;
    const char* data;
    ParserState_unk* state = sState_unk;
    int size = seq->fn_80575F0C();
    data = (const char*)seq->fn_80575F6C();
    for (const char* p = data; p - data < size;) {
        ChunkHeader_unk header = {0, 0};
        memcpy(&header, p, sizeof(header));
        fn_800696B4();
        p += sizeof(header);
        int i;
        int read = -1;
        for (i = 0; i < (int)(sizeof(sParsers_unk) / sizeof(sParsers_unk[0])); i++) {
            const ParseEntry_unk& e = sParsers_unk[i];
            if (e.mFunc != 0 && e.mTag == header.mTag) {
                read = sParsers_unk[i].mFunc(header.mTag, header.mSize, p, state);
                break;
            }
        }
        if (read == -1) {
            read = header.mSize;
        }
        p += read;
    }
    DeleteState_unk(sState_unk);
    sState_unk = 0;
    FixActions_unk(seq);
    return 1;
}

// inferred: fn_8057D8C0 goes through one more inline than fn_8057D5F4 (their registers are in opposite order)
static inline int ReadData_unk(Sequence* seq) { return ReadChunks_unk(seq); }

// inferred: loads the event file `path` (owned data when `owned` is set)
void Sequence::fn_8057D5F4(const char* path, void* owned) {
    m98_0 = (unsigned int)owned;
    if (m98_0 == 1) {
        m1D0 = fn_8006BA8C(path, &m1CC, 0);
        if (ReadChunks_unk(this)) {
            m194 = 4;
        } else {
            m194 = 0;
        }
        fn_80575FCC();
        fn_80541F18();
    } else {
        m1C4.vf0C(path);
        m194 = 3;
    }
}

// inferred: reads the chunks of the event data
int Sequence::fn_8057D8C0() {
    return ReadData_unk(this);
}

} // namespace Event

namespace std {
// inferred: explicit instantiation: the original has the slow path of push_back<Path> (0x8057DB14) in front of the
// construct of the allocator (0x8057DC38), behind the last function of the file
template void vector<Event::Path>::__push_back_slow_unk(const Event::Path&);
} // namespace std
