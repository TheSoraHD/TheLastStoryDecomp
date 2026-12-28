#include "Event/EventSpVector_unk.h"

namespace Event {
struct Actor;
class Path;
}
// inferred: the classes of the helpers are named here first: MWCC emits their weak copies in reverse order (0x80544650-
// 0x80545CE4: growth, buffer and move of Actor, buffer and move of Path, storage of Path and of Actor)
namespace std {
template <class T> struct __vec_event_reserve_unk;
template <class T> struct __vec_event_buf_unk;
template <class T> struct __vec_event_grow_unk;
typedef __vec_event_reserve_unk<Event::Actor> __actor_reserve_unk;
typedef __vec_event_reserve_unk<Event::Path> __path_reserve_unk;
typedef __vec_event_buf_unk<Event::Path> __path_buf_unk;
typedef __vec_event_buf_unk<Event::Actor> __actor_buf_unk;
typedef __vec_event_grow_unk<Event::Path> __path_grow_unk;
typedef __vec_event_grow_unk<Event::Actor> __actor_grow_unk;
}
#include "Event/PathCubic.h"

namespace std {
// inferred: copy of the vectors of Event::PathSpline_unk (0x805437E4): the count goes through an inline function,
// as distance() of MSL (it gets its register after the new storage). Declared before Event/PathSpline.h, whose
// implicit copy constructor uses them. Names invented.
template <class T>
unsigned int __copy_count_unk(const T* first, const T* last) { return last - first; }
template <class T>
const T* __copy_begin_unk(const vector<T>& v) { return v.mData; }
template <class T>
const T* __copy_end_unk(const vector<T>& v) { return v.mData + v.mSize; }
template <>
inline vector<Event::PathCubic_unk>::vector(const vector<Event::PathCubic_unk>& x) {
    MSL_VEC_ASSERT10_UNK;
    MSL_VEC_ASSERT10_UNK;
    __init_unk(__copy_begin_unk(x), __copy_end_unk(x));
}
// inferred: count of a range as a signed difference (distance() of MSL): in the move of vector<Event::Path> (0x805455CC)
// the counts take their registers behind the ends of the ranges
template <class T>
int __copy_dist_unk(const T* first, const T* last) { return last - first; }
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
// inferred: the sum goes through an inline function (0x80545B44: the size in r3 and the count in r0)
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
// inferred: the end of the range goes through an inline function, as end() of MSL, and is read again for the count: in
// the copy of Event::ActorAnim_unk (0x80543C00) it takes its register (r26, 0x80543E58) behind the new storage of the
// first vector (r30, 0x80543C6C), and in the copy of IntVector_unk (0x805444C0) behind the count
template <>
inline vector<int>::vector(const vector<int>& x) {
    MSL_VEC_ASSERT10_UNK;
    MSL_VEC_ASSERT10_UNK;
    const int* first = __copy_begin_unk(x);
    const int* last = __copy_end_unk(x);
    size_type n = __copy_count_unk(first, __copy_end_unk(x));
    if (n != 0) {
        __check_length_unk(n);
        this->mData = __vec_alloc_sel_unk<int>::alloc(n);
        this->mCap = n;
        __construct_at_end_unk(first, last);
    }
}
} // namespace std
#include "Event/Path.h"
namespace std {
// inferred: copy of vector<PathPoint_unk> as in Event/Path.cpp: the size in bytes and the new storage share one variable
// and __allocate only checks it (r17 at 0x8054577C, behind the constants of the loop)
template <class T>
unsigned int __copy_count2_unk(const T* first, const T* last) {
    unsigned int n = last - first;
    return n;
}
template <>
inline Event::PathPoint_unk* vector<Event::PathPoint_unk>::__allocate(size_type n) {
    if (n == 0) {
        __msl_error("Memory allocation failure");
    }
    return (Event::PathPoint_unk*)n;
}
template <class T>
inline T* __copy_alloc_unk(unsigned int n) {
    n = n * sizeof(T);
    n = (unsigned int)::operator new(n);
    return vector<T>::__allocate(n);
}
template <>
inline vector<Event::PathPoint_unk>::vector(const vector<Event::PathPoint_unk>& x) {
    MSL_VEC_ASSERT10_UNK;
    MSL_VEC_ASSERT10_UNK;
    const Event::PathPoint_unk* first = __copy_begin_unk(x);
    const Event::PathPoint_unk* last = __copy_end_unk(x);
    size_type n = __copy_count2_unk(__copy_begin_unk(x), __copy_end_unk(x));
    if (n != 0) {
        __check_length_unk(n);
        vector<Event::PathPoint_unk>& self = *this;
        self.mData = __copy_alloc_unk<Event::PathPoint_unk>(n);
        self.mCap = n;
        __construct_at_end_unk(first, last);
    }
}
} // namespace std

#include "math/Vec.h"
namespace std {
// inferred: copy of the points of a curve (0x80542684): the ends of the range go through inline functions, as begin() and
// end() of MSL, and the start is read again for the count: it takes its register (r30, 0x805426B0) in front of the end (r29)
template <>
inline vector<atn::Vector3>::vector(const vector<atn::Vector3>& x) {
    MSL_VEC_ASSERT10_UNK;
    MSL_VEC_ASSERT10_UNK;
    const atn::Vector3* first = __copy_begin_unk(x);
    const atn::Vector3* last = __copy_end_unk(x);
    size_type n = __copy_dist_unk(__copy_begin_unk(x), last);
    if (n != 0) {
        __check_length_unk(n);
        this->mData = __vec_alloc_sel_unk<atn::Vector3>::alloc(n);
        this->mCap = n;
        // inferred: the loop written here (not through __construct_at_end_unk): in the move of the entries of the slow
        // push_back (0x80542D2C) the start keeps r19 and the end r29
        atn::Vector3* p = this->mData + this->mSize;
        for (; first != last; ++first, ++p) {
            new (p) atn::Vector3(*first);
            ++this->mSize;
        }
    }
}
} // namespace std

#include "atn/D2A_Data.h"
// Event/Sequence.cpp (0x8053D0F4-0x80546000): Event::Sequence, the task that owns the cuts and the data
// of an event. One TU with the inline virtuals of Event::StringData/DummyData (0x805430E8) and the
// template instances emitted after them (vector growth, DataList_unk::SetOwner_unk...).
#include "Event/Sequence.h"
// inferred: never called (the linker removes it): storage of the lists of the sequence; the messages of
// std::vector<T>::__allocate of the lists of data are in the .data of this file in the original (0x80794480-0x807945E9), in
// the order of the members mB8 to m184, and no function that is left uses those of mC4 to m144. Names invented.
namespace Event {
template <class T>
static inline void AllocList_unk(std::vector<T>& list, unsigned int n) {
    list.mData = std::vector<T>::__allocate(n);
    list.mCap = n;
}
void AllocLists_unk(Sequence* seq, std::vector<ActorPair_unk>* pairs, unsigned int n) {
    AllocList_unk(seq->mB8, n);
    AllocList_unk<MotionData>(seq->mC4, n);
    AllocList_unk<AnimationData>(seq->mD4, n);
    AllocList_unk<EffectData>(seq->mE4, n);
    AllocList_unk<ModelData>(seq->mF4, n);
    AllocList_unk<DummyData>(seq->m104, n);
    AllocList_unk<StringData>(seq->m114, n);
    AllocList_unk<CameraData>(seq->m124, n);
    AllocList_unk<PoseData>(seq->m134, n);
    AllocList_unk<MovieData>(seq->m144, n);
    AllocList_unk<Path>(seq->m154, n);
    AllocList_unk<Actor>(seq->m164, n);
    AllocList_unk(seq->m184, n);
    AllocList_unk(*pairs, n);
}
} // namespace Event
#include "Event/EventVector_unk.h"

namespace std {
// inferred: the element is made one inline level deeper than in the generic loop (stack slots of the two iterator tags
// of the strings: 0x8 and 0xC for the first one)
inline void __construct_path_unk(Event::Path* p, const Event::Path& x) { new (p) Event::Path(x); }
template <>
inline void __vec_event_buf_unk<Event::Path>::__push_front_loop_unk(Event::Path* first, Event::Path* last) {
    Event::Path* p = begin();
    while (first < last) {
        --p;
        --last;
        __construct_path_unk(p, *last);
        mStart--;
        this->mSize++;
    }
}
} // namespace std
#include "game/GameTask.h"
#include "Event/Cut.h"
#include "Event/Action.h"
#include "Event/Manager.h"
#include "game/NewStaffRoll.h"
#include "Event/Dialog.h"
#include "atn/Memory.h"
#include "atn/RenderSetting_unk.h"
#include "db/EventIdTable_unk.h"
#include "game/GameScene.h"
#include "game/PlayerManager.h"
#include "game/EnemyManager.h"
#include "game/NpcManager.h"
#include "game/CrowdManager.h"
#include "game/EnemyTask.h"
#include "game/NpcTask.h"
#include "game/PlayerTask.h"
#include "game/GameConfig_unk.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskApi_unk.h"
#include "atn/FadeCommon.h"
#include "atn/MemoryManager.h"
#include "atn/GraphicsDevice.h"
#include "atn/DrawHelper.h"
#include "game/SetConfig.h"
#include "game/GameVoice.h"
#include "game/MapTask.h"
#include "std/string_find_last_of.h"
#include "Event/EffectListsSet_unk.h"
// inferred: the messages of the out-of-line members of basic_string are in the pool of the original (weak
// copies dropped by the linker)
#include "std/string_substr.h"

extern "C" GameTask* lbl_8087F430; // inferred: the field

extern "C" char* strcpy(char* dst, const char* src);
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" int atoi(const char* s);
extern "C" void PSMTXRotRad(Mtx m, char axis, float rad);
extern "C" void PSMTXMultVec(const Mtx m, const atn::Vector3* src, atn::Vector3* dst);

extern "C" PlayerManager* lbl_8087F8A0;         // inferred: the party manager
extern "C" atn::RenderConfig* lbl_8087EFA8;     // inferred: render settings
extern "C" GameConfig_unk* lbl_8087F0A8;        // inferred: game settings
extern "C" int sprintf(char* s, const char* format, ...);
extern "C" int fn_8006AA20(const char* path);    // inferred: the file exists
extern "C" void fn_800C3094(const char* name);   // inferred: loads a message group
extern "C" void fn_800C3124(const char* name);   // inferred: releases a message group
extern "C" int fn_800C310C(const char* name);    // inferred: nonzero while the message group loads
extern "C" void fn_800D2338(atn::Task* task);    // inferred: deletes the task
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash
// inferred: layout pane by name and value by name hash (atn::D2A_Layout_unk)
// inferred: text of a pane (returned by value) and its width with the font lbl_8087EEC8
extern "C" std::basic_string<wchar_t> fn_800A4450(void* pane, int a, int b);
namespace atn {
class Font_unk;
}
extern "C" atn::Font_unk* lbl_8087EEC8;
extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0; // inferred: graphics device (screen size)
extern "C" unsigned long wcslen(const wchar_t* s);
extern "C" wchar_t* wcscpy(wchar_t* dst, const wchar_t* src);
extern "C" wchar_t* fn_800DC3C8(wchar_t* s, const wchar_t* delim, wchar_t** context); // inferred: wcstok
extern "C" std::string fn_8006B2D8(const std::string& path); // inferred: path without its extension
extern "C" atn::D2A_Task* fn_801F3FF8(atn::Task* parent, const char* path, int loop); // inferred: d2anime task
extern "C" float fn_8006EF48(void* font, float size, const wchar_t* text, int a, int b, float f2);

namespace std {
// inferred: copy of a list of equipment (0x80544294): the count is taken from the words, the bytes to move from the
// pointers and the new size from the bytes: the difference is computed again for memmove (0x80544340) and shared by
// the other two (r30, 0x805442BC and 0x8054436C)
template <>
inline void vector<chr::CharaEquip_unk*>::__copy_init_unk(chr::CharaEquip_unk* const* first, chr::CharaEquip_unk* const* last) {
    chr::CharaEquip_unk* const* end;
    chr::CharaEquip_unk* const*& endRef = end; // inferred: the end in its register (r26, 0x805442B8) behind the storage
    endRef = last;
    size_type n = (const int*)end - (const int*)first;
    if (n != 0) {
        __check_length_unk(n);
        this->mData = __vec_alloc_sel_unk<chr::CharaEquip_unk*>::alloc(n);
        this->mCap = n;
        memmove(this->mData + this->mSize, first, (end - first) * sizeof(chr::CharaEquip_unk*));
        this->mSize += ((const char*)end - (const char*)first) / (int)sizeof(chr::CharaEquip_unk*);
    }
}
} // namespace std

namespace std {
// inferred: slow path of push_back of the entries of m184 (0x805428A8). Same steps as __vec_event_unk
// (Event/EventVector_unk.h), all inlined here; how many levels each one goes through decides the stack slots of the
// growth temporaries (8-0x10 for the dead growth of expand_by, 0x14-0x1C for the real one) and the registers. All the
// names are invented.
typedef Event::EffectEntry24_unk __entry_unk;
// inferred: enum type: the optimizer does not propagate a local of it
enum __entry_index_unk { __entry_index_zero_unk = 0, __entry_index_max_unk = 0x7fffffff };

inline __entry_unk* __entry_prev_unk(__entry_unk* p) { return p - 1; }
inline __entry_unk* __entry_advance_unk(__entry_unk* p, unsigned int n) {
    p += n;
    return p;
}
// inferred: the position goes through a function that returns it: it gets its register (r17) behind the one of the
// destructor of its lists (r16, 0x80542F1C)
inline void __destroy_entries_unk(__entry_unk* first, unsigned int n) {
    __entry_unk* last = first + n;
    while (last > first) {
        last = __entry_prev_unk(last);
        last->~__entry_unk();
    }
}
// inferred: the start index in an enum: the first entry in r20 (0x80542EF0) and the buffer in r15 (0x80542ECC)
inline void __destroy_front_entries_unk(__entry_unk* data, unsigned int start, unsigned int n) {
    __entry_index_unk index = (__entry_index_unk)start;
    __destroy_entries_unk(__entry_advance_unk(data, (unsigned int)index), n);
}
template <>
inline void __vec_split_unk<__entry_unk>::__destroy_front_unk() {
    __destroy_front_entries_unk(this->mData, mStart, this->mSize);
    this->mSize = 0;
}
// inferred: the address of the allocator is kept in a local before the fields are cleared (r6, 0x8054297C)
template <>
inline __vec_split_gbase_unk<__entry_unk>::__vec_split_gbase_unk(void* alloc) {
    void* a = alloc;
    unsigned int* w = (unsigned int*)this;
    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
    mAlloc = a;
}
template <>
inline __vec_split_gbase_unk<__entry_unk>::~__vec_split_gbase_unk() {
    if (mData != 0) {
        unsigned int n = mSize;
        mSize = 0;
        __entry_unk* p = mData + n;
        while (n != 0) {
            p = __entry_prev_unk(p);
            p->~__entry_unk();
            n--;
        }
        ::operator delete(mData);
    }
}
inline void* __entry_alloc_unk(vector<__entry_unk>& v) { return &v.mCap; }
inline unsigned int __recommend_entries_unk(vector<__entry_unk>& v, unsigned int n) {
    return __vec_event_grow_unk<__entry_unk>::__grow_by_unk(v, n);
}
// inferred: expand_by: only the dead growth is left; it never grows in place
inline bool __expand_entries_unk(vector<__entry_unk>& v, unsigned int n) {
    __recommend_entries_unk(v, n);
    return false;
}
inline void __push_front_range_unk(__vec_split_unk<__entry_unk>& buf, __entry_unk* first, __entry_unk* last) {
    __entry_unk* p = buf.mStart + buf.mData;
    while (first < last) {
        --p;
        --last;
        new (p) __entry_unk(*last);
        buf.mStart--;
        buf.mSize++;
    }
}
inline void __push_front_entries_unk(__vec_split_unk<__entry_unk>& buf, vector<__entry_unk>& v) {
    __push_front_range_unk(buf, v.mData, v.mData + v.mSize);
}
inline void __realloc_entries_unk(vector<__entry_unk>& v, const __entry_unk& x) {
    __vec_split_unk<__entry_unk> buf(__entry_alloc_unk(v));
    unsigned int cap = __vec_event_grow_unk<__entry_unk>::__grow_by_unk(v, v.mSize + 1 - v.mCap);
    __vec_event_reserve_unk<__entry_unk>::__reserve_unk(buf, 0, cap);
    buf.mStart = v.mSize;
    buf.push_back(x);
    __push_front_entries_unk(buf, v);
    __vec_swap_unk(v.mCap, buf.mCap);
    __vec_swap_unk(v.mData, buf.mData);
    __vec_swap_unk(v.mSize, buf.mSize);
}
inline void __push_entry_slow_unk(vector<__entry_unk>& v, const __entry_unk& x) {
    if (__expand_entries_unk(v, 1)) {
        v.__alloc_unk().construct(v.mData + v.mSize, x);
        ++v.mSize;
    } else {
        __realloc_entries_unk(v, x);
    }
}
template <>
inline void vector<__entry_unk>::__push_back_slow_unk(const __entry_unk& x) {
    // inferred: the assertions only count for the inlining budget: Sequence::fn_8054204C calls this function
    MSL_VEC_ASSERT10_UNK;
    MSL_VEC_ASSERT10_UNK;
    __push_entry_slow_unk(*this, x);
}
} // namespace std

namespace std {
// inferred: push_back of the cuts (see Event/EventSpVector_unk.h)
template <>
inline void vector<boost::shared_ptr<Event::Cut> >::__push_unk(size_type n, const boost::shared_ptr<Event::Cut>& x) {
    size_type c = this->mCap;
    if (n < c) {
        this->__push_fast_unk(n, x);
        return;
    }
    __vec_sp_unk<boost::shared_ptr<Event::Cut> >::__push_slow_unk(*this, x);
}
// inferred: destroy loop of ~vector<shared_ptr<Cut>> (0x8053D4D0), as that of the reallocation buffer. The count is
// used through a reference: it lives in memory until the back end rewrites it, and the original keeps `this` in r25
static inline void __destroy_cuts_unk(boost::shared_ptr<Event::Cut>* p, unsigned int& size, unsigned int newSize) {
    unsigned int n = size - newSize;
    size -= n;
    unsigned int& count = n;
    for (; count != 0; count--) {
        --p;
        p->~shared_ptr();
    }
}
template <>
inline void __vec_storage_unk<boost::shared_ptr<Event::Cut> >::__shrink_unk(unsigned int newSize) {
    __destroy_cuts_unk(this->mData + this->mSize, this->mSize, newSize);
}
} // namespace std

namespace Event {

// inferred: declared inline in Event/Actor.h
inline ActorPair_unk::ActorPair_unk() {}

// inferred: values of the "type" attribute of the sequence
static const ParamEnum_unk sTypeNames_unk[4] = {
    {"invalid", "invalid"},
    {"main", "main"},
    {"backgound", "backgound"},
    {"in game", "in game"},
};

// inferred: values of the "wait_mode" attribute
static const ParamEnum_unk sWaitModes_unk[3] = {
    {"continue", "continue"},
    {"freeze", "freeze"},
    {"black out", "black out"},
};

// inferred: values of the "map_type" attribute
static const ParamEnum_unk sMapTypes_unk[5] = {
    {"world", "world"},
    {"town", "town"},
    {"dungeon", "dungeon"},
    {"mp coop", "mp coop"},
    {"mp pvp", "mp pvp"},
};

// inferred: attributes of the sequence (read from the event file; only the table and its __sinit are
// left)
static const ParamDef_unk sSequenceParams_unk[27] = {
    {"name", fn_800DC880("name"), 0x1C, ParamDefault_unk("")},
    {"type", fn_800DC880("type"), 0x1F, ParamDefault_unk(1), 4, sTypeNames_unk},
    {"wait_mode", fn_800DC880("wait_mode"), 0x1F, ParamDefault_unk(0), 3, sWaitModes_unk},
    {"map_type", fn_800DC880("map_type"), 0x24, ParamDefault_unk(2), 5, sMapTypes_unk},
    {"map_id", fn_800DC880("map_id"), 0x25, ParamDefault_unk(0)},
    {"map_sub", fn_800DC880("map_sub"), 0x26, ParamDefault_unk(0)},
    {"msg_file", fn_800DC880("msg_file"), 0x23, ParamDefault_unk("")},
    {"start_cut", fn_800DC880("start_cut"), 0x1A, ParamDefault_unk(0)},
    {"hands", fn_800DC880("hands"), 2, ParamDefault_unk(1)},
    {"fov", fn_800DC880("fov"), 2, ParamDefault_unk(1)},
    {"origin_x", fn_800DC880("origin_x"), 4, ParamDefault_unk(0.0f)},
    {"origin_y", fn_800DC880("origin_y"), 5, ParamDefault_unk(0.0f)},
    {"origin_z", fn_800DC880("origin_z"), 6, ParamDefault_unk(0.0f)},
    {"pos_x", fn_800DC880("pos_x"), 4, ParamDefault_unk(0.0f)},
    {"pos_y", fn_800DC880("pos_y"), 5, ParamDefault_unk(0.0f)},
    {"pos_z", fn_800DC880("pos_z"), 6, ParamDefault_unk(0.0f)},
    {"angle_y", fn_800DC880("angle_y"), 3, ParamDefault_unk(0.0f)},
    {"cut_num", fn_800DC880("cut_num"), 0, ParamDefault_unk(0)},
    {"cam_pos_x", fn_800DC880("cam_pos_x"), 4, ParamDefault_unk(0.0f)},
    {"cam_pos_y", fn_800DC880("cam_pos_y"), 5, ParamDefault_unk(0.0f)},
    {"cam_pos_z", fn_800DC880("cam_pos_z"), 6, ParamDefault_unk(0.0f)},
    {"cam_tar_x", fn_800DC880("cam_tar_x"), 4, ParamDefault_unk(0.0f)},
    {"cam_tar_y", fn_800DC880("cam_tar_y"), 5, ParamDefault_unk(0.0f)},
    {"cam_tar_z", fn_800DC880("cam_tar_z"), 6, ParamDefault_unk(0.0f)},
    {"bgm", fn_800DC880("bgm"), 2, ParamDefault_unk(1)},
    {"c-event", fn_800DC880("c-event"), 2, ParamDefault_unk(0)},
    {"backup_loc", fn_800DC880("backup_loc"), 2, ParamDefault_unk(0)},
};

// inferred: the assertions put the constructor over the inlining budget, as in the original
inline void Sequence::SetFlag3_unk(int on) {
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    m98_3 = on != 0;
}

// inferred: the constructor passes the inlining budget: every inline it uses is called out of line
// (weak copies 0x8053D3E0-0x8053E658 behind it, in order of first use)
Sequence::Sequence(atn::Task* parent) : atn::Task(parent), m50(0), m54(0), m94(0), mB4(0.0f), m190(-1), m194(1),
    m198(0.0f), m19C(0.0f), m1A0(0), m1A4(-1), mLabelCount(0), m1AC(0), m1BC(0), m1C0(0), m1CC(0), m1D0(0),
    m1EC(0), m280(0), m28C(0), m290(0) {
    m98 = 0;
    SetFlag3_unk(1);
    SetFlag4_unk(1);
    SetFlag7_unk(0);
    SetFlag8_unk(0);
    SetFlag9_unk(0);
    m9C = lbl_807C7030;
    mA8 = lbl_807C7030;
    m1B0 = 0;
    m1B4 = 0;
    m1B8 = 0;
    for (int i = 0; i < 4; i++) {
        m1F0[i].Reset_unk();
    }
    strcpy(m74, "");
    m288 = 0;
    m284 = 0;
    mC4.SetOwner_unk(this);
    mD4.SetOwner_unk(this);
    mE4.SetOwner_unk(this);
    mF4.SetOwner_unk(this);
    m104.SetOwner_unk(this);
    m124.SetOwner_unk(this);
    m134.SetOwner_unk(this);
    m144.SetOwner_unk(this);
    m154.SetOwner_unk(this);
    m164.SetOwner_unk(this);
    m164.Add_unk("!world", 0);
    m184.clear();
    m294.Resize_unk(4, 4, "ContinueEffectList");
}

Sequence::~Sequence() {
    fn_805406BC();
}

Sequence* Sequence::fn_8053E86C(atn::Task* parent) {
    return new ((MemoryTag)4, "", "", 0) Sequence(parent);
}

int Sequence::vf0C() {
    return 1;
}

void Sequence::fn_8053E8C8(int state) {
    m194 = state;
}

// inferred: scene of the current map (the field's, or the event manager's without a field)
static inline GameScene* GetScene_unk() {
    return lbl_8087F430 != 0 ? lbl_8087F430->m10D8 : (lbl_8087F540->m1A6C != 0 ? lbl_8087F540->m1A6C : 0);
}

// inferred: accessors of the render settings (as in game/GameTask.cpp; members of another namespace, defined
// outside namespace Event as standard C++ requires)
} // namespace Event
inline ColorMatrixParam_unk* atn::RenderConfig::GetColorMatrix_unk() {
    return &m324;
}
namespace Event {

// inferred: start of the event: stops the characters and the managers the event hides
void Sequence::fn_8053E8D0() {
    if (lbl_8087F540 == 0) {
        return;
    }
    if (m50 == 1 || m50 == 3) {
        int id = m190;
        EventIdEntry_unk* entry = EventIdTable_unk::fn_8020F130()->fn_8020F71C(id);
        if (entry != 0) {
            GameScene* scene = GetScene_unk();
            if ((entry->mFlags & 1) == 1 && lbl_8087F8A0 != 0) {
                lbl_8087F8A0->FreezeTask();
            }
            if ((entry->mFlags & 2) == 2 && EnemyManager::sInstance != 0) {
                if (scene != 0) {
                    for (EnemyTask* enemy = EnemyManager::sInstance->mHead; enemy != 0; enemy = enemy->mNext) {
                        if (!enemy->IsFlag_unk(4)) {
                            lbl_8087F430->m10D8->fn_803CCC84(2, enemy->m58);
                            enemy->fn_8016E4C4(0);
                        }
                    }
                }
                EnemyManager::sInstance->FreezeTask();
            }
            if ((entry->mFlags & 4) == 4 && NpcManager::sInstance != 0) {
                NpcManager::sInstance->FreezeTask();
            }
            if ((entry->mFlags & 8) == 8 && CrowdManager::sInstance != 0) {
                CrowdManager::sInstance->FreezeTask();
            }
        }
        for (PlayerTask* player = lbl_8087F8A0 != 0 ? lbl_8087F8A0->mHead : 0; player != 0; player = player->mNext) {
            player->fn_8016E71C(0, 0);
        }
        for (EnemyTask* enemy = EnemyManager::sInstance != 0 ? EnemyManager::sInstance->mHead : 0; enemy != 0;
             enemy = enemy->mNext) {
            enemy->fn_8016E71C(0, 0);
        }
        for (NpcTask* npc = NpcManager::sInstance != 0 ? NpcManager::sInstance->mHead : 0; npc != 0; npc = npc->mNext) {
            npc->fn_8016E71C(0, 0);
        }
    }
    fn_805501DC(0);
    for (int i = 0; i < (int)m164.size(); i++) {
        m164[i].fn_8000F1EC();
    }
    if (m98_3) {
        for (int i = 0; i < (int)m164.size(); i++) {
            Actor* actor = &m164[i];
            if (actor->m18_7 != 1) {
                actor->fn_8001282C(-1, 0);
            }
        }
    }
    if (lbl_8087F540->m2400 != 0 && (m190 == 0x270E || m190 == 0x151B)) {
        lbl_8087F540->m2400->fn_800D246C(0);
        lbl_8087F540->m2400->mPos = 0.0f;
    }
    if (m50 == 1 || m50 == 3) {
        lbl_8087F540->fn_80482ED8();
        if (lbl_8087EFA8 != 0) {
            ColorMatrixParam_unk* cm = lbl_8087EFA8->GetColorMatrix_unk();
            cm->mMono = 0;
            cm->mMonoRate = 0.0f;
            lbl_8087EFA8->SetColorMatrix(*cm);
        }
        for (int i = 0; i < 4; i++) {
            lbl_8087F540->mCameras[i].fn_80112784();
            if (m98_4 == 1) {
                lbl_8087F540->mCameras[i].SetFovy_unk(0.5235988f);
            } else {
                lbl_8087F540->mCameras[i].SetFovy_unk(1.0471976f);
            }
        }
        lbl_8087F540->m1A38 = 0;
        if (m280 != 0) {
            m280->fn_80228FD8();
        }
        if (lbl_8087F430 != 0 && lbl_8087F430->GetCurrentMap() != 0 && lbl_8087F8A0 != 0 &&
            lbl_8087F8A0->mHead != 0) {
            const atn::Vector3* pos = &lbl_8087F8A0->mHead->mPos;
            lbl_8087F430->GetCurrentMap()->fn_804A0580(1, pos);
        }
    }
}

// inferred: end of the event: shows the characters again and resumes the managers
void Sequence::fn_8053ED4C() {
    if (lbl_8087F540 == 0) {
        return;
    }
    if (lbl_8087F540->m2400 != 0 && m190 != 0x151B && m190 != 0x151F && m190 != 0x151E) {
        lbl_8087F540->m2400->fn_800D246C(1);
        lbl_8087F540->m2400->mPos = 0.0f;
    }
    if (m50 == 1 || m50 == 3) {
        if (lbl_8087F0A8->m194 == 0 || m190 != 0x19D) {
            lbl_8087F540->fn_80483714(GetFlag7_unk(), m98_15);
        }
        for (int i = 0; i < 4; i++) {
            lbl_8087F540->mCameras[i].fn_80112784();
        }
        lbl_8087F540->fn_8047F994(1, 0);
        lbl_8087F540->fn_804817D4();
        lbl_8087F540->fn_8047F8B0();
        m1EC->fn_803B57EC();
        lbl_8087F540->m1AA0 = 0;
        lbl_8087F540->fn_8048169C(0);
        lbl_8087F540->fn_8048E904();
        lbl_8087F540->fn_80484FBC();
        lbl_8087F540->fn_8048F184(0);
        lbl_8087F540->fn_8048F184(1);
    }
    if (m280 != 0) {
        m280->fn_80229240();
    }
    for (int i = 0; i < 4; i++) {
        m1F0[i].Reset_unk();
    }
    if (!m98_15) {
        fn_8053EF70();
    }
}

// inferred: shows the characters hidden by fn_8053E8D0 and restarts the managers
void Sequence::fn_8053EF70() {
    if (lbl_8087F540 == 0) {
        return;
    }
    for (int i = 0; i < (int)m164.size(); i++) {
        m164[i].fn_8000FAE8();
    }
    if (m50 == 1 || m50 == 3) {
        EventIdEntry_unk* entry = EventIdTable_unk::fn_8020F130()->fn_8020F71C(m190);
        if (entry != 0) {
            GameScene* scene = GetScene_unk();
            if (scene != 0) {
                scene->fn_803CCCC0();
            }
            if ((entry->mFlags & 1) == 1 && lbl_8087F8A0 != 0) {
                lbl_8087F8A0->MeltTask();
            }
            if ((entry->mFlags & 2) == 2 && EnemyManager::sInstance != 0) {
                EnemyManager::sInstance->MeltTask();
            }
            if ((entry->mFlags & 4) == 4 && NpcManager::sInstance != 0) {
                NpcManager::sInstance->MeltTask();
            }
            if ((entry->mFlags & 8) == 8 && CrowdManager::sInstance != 0) {
                CrowdManager::sInstance->MeltTask();
            }
        }
        if (lbl_8087F0A8->m194 == 0 || m190 != 0x19D) {
            lbl_8087F540->fn_80483E94(m98_7);
        }
    }
}

void Sequence::vf10() {
    fn_8053F1B4();
    for (int i = 0; i < (int)m164.size(); i++) {
        m164[i].fn_8000EE8C();
    }
    if (m280 != 0 && m194 >= 5) {
        bool ending = m194 == 11 || m194 == 12;
        if (!ending) {
            m280->fn_802297AC();
        }
    }
}

// inferred: state machine of the sequence
void Sequence::fn_8053F1B4() {
    switch (m194) {
    case 2:
    case 3:
        if (m1C4.fn_80473F50() != 0) {
            break;
        }
        fn_8057D8C0();
        fn_80575FCC();
        fn_80541F18();
        m194 = 4;
        fn_80576258();
        break;
    case 4:
        m194 = 5;
        if (m98_10 == 1) {
            fn_8053F6EC();
            m98_10 = 0;
        } else {
            FreezeTask();
        }
        break;
    case 6:
        lbl_8087F540->fn_80489A50(0, 0);
        if (m98_12) {
            if (m29C.fn_8047054C() != 0) {
                break;
            }
            fn_8053F818();
            m98_12 = 0;
        } else if (fn_8054011C() != 0) {
            m29C.fn_80470528();
            if (GetFlag11_unk() == 1) {
                m194 = 9;
                m98_11 = 0;
            } else {
                m194 = 8;
            }
        }
        break;
    case 7:
        fn_8053ED4C();
        m194 = 8;
        break;
    case 9: {
        if (lbl_8087F540->m2380 > 0) {
            lbl_8087F540->fn_8047F580();
        }
        fn_8053E8D0();
        m194 = 10;
        if ((unsigned int)(m190 - 0x238D) <= 5) {
            atn::D2A_Task* task = static_cast<atn::D2A_Task*>(mD4.mData[0].m18);
            float width =
                fn_8006EF48(lbl_8087EEC8, 20.0f, fn_800A4450(task->mData.m10.fn_801FEC74("mapName"), 0, 0).c_str(), 1, 1, 0.0f);
            task->mData.m10.fn_801FECE0(fn_800DC6B4("strLength"), width);
        }
    }
    case 10:
        fn_80550254();
        break;
    case 11:
        m194 = 12;
        m2C4 = 0;
    case 12:
        if (lbl_8087F0A8->m194 == 0 || m190 != 0x19D) {
            break;
        }
        if (m2C4 > 0) {
            if (--m2C4 == 0) {
                m194 = 13;
            }
            break;
        }
        m2C0->fn_800D246C(0);
        if (!m2C0->IsEnd_unk()) {
            break;
        }
        if (lbl_8087F0A8->mInput.fn_801231D0(0) == 0) {
            break;
        }
        m2C0->SetSpeed_unk(-1.5f);
        m2C4 = 30;
        {
            atn::FadeColor* fade = atn::FadeColor::Create(this, 30, -1, 0xFF000000);
            fade->mActive = 1;
            fade->mWait = 10;
            fade->mDeleteAtEnd = 1;
            fade->mZ = -0.01f;
        }
        break;
    case 13:
        fn_8053ED4C();
        m194 = 14;
        break;
    }
}

// inferred: per frame update of the actors (name invented)
inline void UpdateActors_unk(DataList_unk<Actor>& actors) {
    for (int j = 0; j < (int)actors.size(); j++) {
        actors[j].vf0C();
    }
}

void Sequence::vf14() {
    if (m194 == 10) {
        for (int i = 0; i < 4; i++) {
            if (m1F0[i].m00 == 0) {
                continue;
            }
            float frame = m198;
            float start = m1F0[i].m04;
            float end = m1F0[i].m08 + m1F0[i].m04;
            if ((frame < start || end < frame) && !(m1F0[i].m20 & 0x1000000)) {
                m1F0[i].Reset_unk();
                continue;
            }
            float t = 1.0f;
            if (frame < start + 5.0f && !(m1F0[i].m20 & 0x2000000)) {
                t = (frame - start) / 5.0f;
            } else if (frame > end - 5.0f && !(m1F0[i].m20 & 0x1000000)) {
                t = (end - frame) / 5.0f;
            }
            fn_80541588(m1F0[i].m00->mText, m1F0[i].m0C, m1F0[i].m10, m1F0[i].m14, m1F0[i].m18, m1F0[i].m1C, m1F0[i].m20, t);
        }
    }
    if (m98_6 == 1) {
        fn_805406BC(1);
        m98_6 = 0;
    }
    if (m98_16 == 1) {
        if (m98_1 == 1) {
            UpdateActors_unk(m164);
            m98_1 = 0;
            m98_15 = 0;
            m98_16 = 0;
        }
        m98_16 = 0;
    }
}

// inferred: loads the event pack and the message group of the event
void Sequence::fn_8053F6EC() {
    m284 = (int)atn::MemoryManager::Instance()->mMem1.fn_80084F84() +
           (int)atn::MemoryManager::Instance()->mMem2.fn_80084F84();
    if (m194 < 5) {
        m98_10 = 1;
        return;
    }
    if (m98_1 == 1) {
        return;
    }
    char path[0x100];
    sprintf(path, "/eventpacks/%s", m2A0.mStr);
    if (fn_8006AA20(path) != 0) {
        m29C.fn_80470364(path, 0, 1, 0);
        m98_12 = 1;
    } else {
        fn_8053F818();
        m98_12 = 0;
    }
    sprintf(m74, "GROUP_EV%04d\0", m190);
    fn_800C3094(m74);
    m98_1 = 1;
    m194 = 6;
    MeltTask();
}

// inferred: starts loading the data of the event (the message file, the windows, the actor poses)
void Sequence::fn_8053F818() {
    for (int i = 0; i < (int)mC4.size(); i++) {
        mC4[i].vf08();
    }
    for (int i = 0; i < (int)mD4.size(); i++) {
        mD4[i].vf08();
    }
    for (int i = 0; i < (int)mE4.size(); i++) {
        mE4[i].vf08();
    }
    for (int i = 0; i < (int)mF4.size(); i++) {
        mF4[i].vf08();
    }
    for (int i = 0; i < (int)m104.size(); i++) {
        m104[i].vf08();
    }
    for (int i = 0; i < (int)m124.size(); i++) {
        m124[i].vf08();
    }
    for (int i = 0; i < (int)m134.size(); i++) {
        m134[i].vf08();
    }
    for (int i = 0; i < (int)m144.size(); i++) {
        m144[i].vf08();
    }
    for (int i = 0; i < (int)m154.size(); i++) {
        m154[i].vf08();
    }
    for (int i = 0; i < (int)m164.size(); i++) {
        m164[i].vf08();
    }
    if (m68.size() != 0) {
        std::string::size_type pos = m68.find_last_of('_');
        if (pos == std::string::npos) {
            m68 = fn_8006B2D8(m68) + "_xx.u16";
        } else if (m68.substr(pos).size() == 7) {
            m68 = m68.substr(0, pos) + "_xx.u16";
        } else {
            m68 = fn_8006B2D8(m68) + "_xx.u16";
        }
        m1D4.fn_803B3C10(m68.c_str());
    }
    if (m1EC == 0) {
        m1EC = GameMessageWindow::fn_803B5470(this);
        if (m280 == 0) {
            if (m98_8 == 1 && (m50 == 1 || m50 == 3)) {
                m280 = Dialog::fn_802288D0(this);
            }
            for (int i = 0; i < (int)mB8.size(); i++) {
                Cut* cut = IsCutIndex_unk(i) ? mB8[i].get() : 0;
                for (int j = 0; j < (int)cut->mSections.size(); j++) {
                    Section* section = cut->IsSectionIndex_unk(j) ? cut->mSections[j].get() : 0;
                    if (section->m0C != 3) {
                        continue;
                    }
                    for (int k = 0; k < (int)section->mChannels.size(); k++) {
                        Channel* channel = section->IsChannelIndex_unk(k) ? section->mChannels[k].get() : 0;
                        if (channel->m0C != 0x26) {
                            continue;
                        }
                        for (int l = 0; l < (int)channel->mActions.size(); l++) {
                            Action* action = channel->IsActionIndex_unk(l) ? channel->mActions[l].get() : 0;
                            if (action->GetParam_unk(0)->m04.i == 2) {
                                Actor* actor = FindActor_unk(section->m10);
                                int a = action->GetParam_unk(1)->m04.h[1];
                                int b = action->GetParam_unk(1)->m04.h[0];
                                actor->fn_800127CC(a, b);
                            }
                        }
                    }
                }
            }
            if (m190 == 0x270E) {
                lbl_8087F540->fn_8048FE88();
                lbl_8087F540->m2400->fn_800D246C(1);
            }
            if (m190 == 0x151B) {
                lbl_8087F540->fn_8048FE88();
                lbl_8087F540->m2400->fn_800D246C(1);
                lbl_8087F540->m2400->mSpeed = lbl_8087F540->m2400->mSpeed / 1.31f;
                lbl_8087F540->m2400->mWait = 1763.0f;
            }
            if (lbl_8087F0A8->m194 != 0 && m190 == 0x19D) {
                m2C0 = fn_801F3FF8(this, "/data/d2anime/ui_demo_end.d2a", 0);
                m2C0->fn_800D246C(1);
                m2C0->mRepeat = 0;
            }
        }
    }
}

// inferred: instantiated here: its "basic_string: out_of_range" follows the strings of fn_8053F818 in the
// pool (before "vector length error" of fn_80540A08)
} // namespace Event

template std::string std::string::substr(std::string::size_type pos, std::string::size_type n) const;

namespace Event {

// inferred: the data of the event is loaded
int Sequence::fn_8054011C() {
    if (m98_1 != 1) {
        return 0;
    }
    if (m98_12) {
        return 0;
    }
    for (int i = 0; i < (int)m164.size(); i++) {
        Actor* actor = &m164[i];
        if (actor != 0) {
            bool chara = actor->m20 == 1 || actor->m20 == 7;
            if (chara) {
                CharaTask* task = actor->fn_800128FC();
                if (task != 0 && task->fn_8013655C() != 0) {
                    return 0;
                }
            }
        }
    }
    if (!mC4.IsLoaded_unk()) {
        return 0;
    }
    if (!mD4.IsLoaded_unk()) {
        return 0;
    }
    if (!mE4.IsLoaded_unk()) {
        return 0;
    }
    if (!mF4.IsLoaded_unk()) {
        return 0;
    }
    if (!m104.IsLoaded_unk()) {
        return 0;
    }
    if (!m124.IsLoaded_unk()) {
        return 0;
    }
    if (!m134.IsLoaded_unk()) {
        return 0;
    }
    if (!m144.IsLoaded_unk()) {
        return 0;
    }
    if (!m164.IsLoaded_unk()) {
        return 0;
    }
    if (m1D4.fn_803B3CA8() != 0) {
        return 0;
    }
    if (!m1EC->IsFlag_unk(2)) {
        return 0;
    }
    if (m280 != 0 && !m280->IsFlag_unk(2)) {
        return 0;
    }
    if (fn_800C310C(m74) != 0) {
        return 0;
    }
    if (lbl_8087F498 != 0 && lbl_8087F498->fn_803EB234() != 0) {
        return 0;
    }
    if (lbl_8087F540->IsBgmBusy_unk()) {
        return 0;
    }
    int used = m284 - ((int)atn::MemoryManager::Instance()->mMem1.fn_80084F84() +
                       (int)atn::MemoryManager::Instance()->mMem2.fn_80084F84());
    m288 = used != 0 ? used : m288;
    for (int i = 0; i < (int)m134.size(); i++) {
        m134[i].fn_80204230();
    }
    return lbl_8087F540->fn_8048FF34() == 0;
}

void Sequence::fn_80540664(int arg) {
    if (m98_1 == 1) {
        m98_6 = 1;
    }
    if (arg == 0 && m98_1 == 1) {
        m98_16 = 1;
    }
}

void Sequence::fn_805406A0() {
    if (m98_1 == 1) {
        m98_16 = 1;
    }
}

// inferred: releases the data of the event
void Sequence::fn_805406BC(int keep) {
    if (m98_1 != 1) {
        return;
    }
    mNoKill_unk = keep != 0;
    m29C.fn_80470528();
    for (int i = 0; i < (int)mC4.size(); i++) {
        mC4[i].vf0C();
    }
    for (int i = 0; i < (int)mD4.size(); i++) {
        mD4[i].vf0C();
    }
    for (int i = 0; i < (int)mE4.size(); i++) {
        mE4[i].vf0C();
    }
    for (int i = 0; i < (int)mF4.size(); i++) {
        mF4[i].vf0C();
    }
    for (int i = 0; i < (int)m104.size(); i++) {
        m104[i].vf0C();
    }
    for (int i = 0; i < (int)m124.size(); i++) {
        m124[i].vf0C();
    }
    for (int i = 0; i < (int)m134.size(); i++) {
        m134[i].vf0C();
    }
    for (int i = 0; i < (int)m144.size(); i++) {
        m144[i].vf0C();
    }
    for (int i = 0; i < (int)m154.size(); i++) {
        m154[i].vf0C();
    }
    if (!m98_15) {
        for (int i = 0; i < (int)m164.size(); i++) {
            m164[i].vf0C();
        }
    }
    m1D4.fn_803B3AC4();
    if (keep != 0) {
        if (m1EC != 0) {
            fn_800D2338(m1EC);
            m1EC = 0;
        }
        if (m280 != 0) {
            fn_800D2338(m280);
            m280 = 0;
        }
        if (lbl_8087F540->m2400 != 0 && m190 != 0x151B && m190 != 0x151F) {
            lbl_8087F540->fn_8048FEF0();
        }
    }
    fn_800C3124(m74);
    m198 = 0.0f;
    m19C = 0.0f;
    if (!m98_15) {
        m98_1 = 0;
    }
    m98_14 = 0;
    m194 = 4;
}

// inferred: appends a new cut, numbered after the highest index
Cut* Sequence::fn_80540A08() {
    int index = 0;
    for (int i = 0; i < (int)mB8.size(); i++) {
        if (mB8[i]->mIndex >= index) {
            index = mB8[i]->mIndex + 1;
        }
    }
    mB8.push_back(boost::shared_ptr<Cut>(new ((MemoryTag)4, "", "", 0) Cut(this, index)));
    return mB8.back().get();
}

// inferred: index of a cut (-1 if missing)
int Sequence::fn_80541198(Cut* cut) {
    Cut* target = cut; // inferred: read once (0x805414CC: r6 in the inlined copy of fn_8054136C)
    for (unsigned int i = 0; i < mB8.size(); i++) {
        if (target == mB8[i].get()) {
            return i;
        }
    }
    return -1;
}

// inferred: current cut (same code as fn_80541210)
Cut* Sequence::fn_805411DC() {
    int i = m1A0;
    if (i < 0 || i >= (short)mB8.size()) {
        return 0;
    }
    return mB8[i].get();
}

// inferred: current cut
Cut* Sequence::fn_80541210() {
    int i = m1A0;
    if (i < 0 || i >= (short)mB8.size()) {
        return 0;
    }
    return mB8[i].get();
}

// inferred: goes to cut `index`
void Sequence::fn_80541244(int index) {
    m1A0 = index;
    m1A4 = -1;
    m198 = 0.0f;
    m19C = 0.0f;
    if (m194 != 10) {
        return;
    }
    for (int i = 0; i < (int)m164.size(); i++) {
        Actor* actor = &m164[i];
        if (actor != 0) {
            actor->mB8[0] = 0;
            actor->mB8[1] = 0;
            actor->mB8[2] = 0;
        }
    }
}

// inferred: label `index` of any cut
Label* Sequence::fn_805412A8(int index) {
    for (int i = 0; i < (int)mB8.size(); i++) {
        Cut* cut = IsCutIndex_unk(i) ? mB8[i].get() : 0;
        for (int j = 0; j < (int)cut->mLabels.size(); j++) {
            Label* label = cut->IsLabelIndex_unk(j) ? cut->mLabels[j].get() : 0;
            if (index == label->mIndex) {
                return label;
            }
        }
    }
    return 0;
}

inline Cut* Sequence::FindCutByIndex_unk(int index) {
    for (int i = 0; i < (int)mB8.size(); i++) {
        if (index == mB8[i].get()->mIndex) {
            return mB8[i].get();
        }
    }
    return 0;
}

// inferred: jumps to a label (0x8000: to the start of a cut)
void Sequence::fn_8054136C(int label) {
    if (label == -1) {
        return;
    }
    if (label & 0x8000) {
        int index = label & ~0x8000;
        Sequence* seq = this; // inferred: the search gives the cut its register (r5 at 0x80541398) before the index
        Cut* cut = seq->FindCutByIndex_unk(index);
        fn_80541520(fn_80541198(cut), 0);
    } else {
        Label* found = fn_805412A8(label);
        if (found != 0) {
            fn_80541520(fn_80541198(found->mCut), found->mFrame);
        }
    }
}

void Sequence::fn_80541520(int index, int frame) {
    m1B0 = 1;
    m1B4 = index;
    m1B8 = frame;
}

void Sequence::fn_80541534(int index, int frame) {
    m1B0 = 2;
    m1B4 = index;
    m1B8 = frame;
}

void Sequence::fn_80541548(int slot, GameMessage* msg, unsigned int kind, int style, int size, unsigned int flags,
                           float start, float length, float speed0, float speed1) {
    ScreenEffect_unk& effect = m1F0[slot];
    effect.m00 = msg;
    effect.m04 = start;
    effect.m08 = length;
    effect.m0C = speed0;
    effect.m10 = speed1;
    effect.m14 = kind;
    effect.m18 = style;
    effect.m1C = size;
    if (effect.m20 & 0x1000000) {
        flags |= 0x2000000;
    }
    effect.m20 = flags;
}

// inferred: 0-1 component to 0-255 (rounded), as atn::ColorToU8_unk with the component by reference; name invented
static inline unsigned int SeqByte_unk(const float& f) {
    unsigned int u = f >= 1.0f ? 255 : (f <= 0.0f ? 0 : (unsigned int)(f * 255.0f + 0.5f));
    return u;
}

// inferred: atn::Color::ToU32 with SeqByte_unk; name invented
static inline unsigned int SeqToU32_unk(const atn::Color& c) {
    unsigned int ur = SeqByte_unk(c.r);
    unsigned int ug = SeqByte_unk(c.g);
    unsigned int ub = SeqByte_unk(c.b);
    unsigned int ua = SeqByte_unk(c.a);
    return (ua << 24) | (ur << 16) | (ug << 8) | ub;
}

// inferred: color 0xAARRGGBB to floats, as ColorF_unk(unsigned int); name invented
static inline void SeqFromArgb_unk(atn::Color& c, unsigned int argb) {
    c.r = 1.0f / 255.0f * ((argb >> 16) & 0xFF);
    c.g = 1.0f / 255.0f * ((argb >> 8) & 0xFF);
    c.b = 1.0f / 255.0f * (argb & 0xFF);
    c.a = 1.0f / 255.0f * (argb >> 24);
}

// inferred: draws a text of the event (lines separated by "\\n"), outlined or with a shadow
void Sequence::fn_80541588(const wchar_t* text, float x, float y, int show, int align, unsigned int color,
                           unsigned int flags, float alpha) {
    if (show == 0 && align == 0 && SetConfig::sInstance->mDialog.mShowDialog == 0) {
        return;
    }
    float top;
    float width = lbl_8087EEE0->GetWidth_unk();
    float height = lbl_8087EEE0->GetHeight_unk();
    int len = wcslen(text);
    if (len == 0) {
        return;
    }
    wchar_t buf[0x100];
    wcscpy(buf, text);
    wchar_t* p = buf;
    int lines = 1;
    for (int i = 0; i < len - 1; i++, p++) {
        if (p[0] == L'\\' && p[1] == L'n') {
            p[1] = '\n';
            lines++;
            p[0] = '\n';
        }
    }
    if (lines > 1) {
        top = (20.0f * -(lines - 1)) / 2.0f;
    } else {
        top = 0.0f;
    }
    atn::Color c;
    SeqFromArgb_unk(c, color);
    c.a = alpha; // the alpha of the color is not used
    int a = 255.0f * alpha;
    wchar_t* context;
    int line = 0;
    for (wchar_t* tok = fn_800DC3C8(buf, L"\n", &context); tok != 0; tok = fn_800DC3C8(0, L"\n", &context)) {
        float px;
        switch (align) {
        case 0:
            px = width * x - 0.5f * fn_8006EF48(lbl_8087EEC8, 20.0f, tok, 1, 1, 0.0f);
            break;
        case 1:
            px = width * x;
            break;
        case 2:
            px = width * x - fn_8006EF48(lbl_8087EEC8, 20.0f, tok, 1, 1, 0.0f);
            break;
        }
        float dy = 20.0f * line++;
        float py = top + (height * y + dy);
        if (flags & 1) {
            lbl_8087EEB0->fn_80061824(px - 1.0f, py - 1.0f, -1.0f, 20.0f, 20.0f, tok, a << 24, 1, 1, 0.0f, 0,
                0, 0.0f, 0.0f, 0xFF000000);
            lbl_8087EEB0->fn_80061824(px - 1.0f, 1.0f + py, -1.0f, 20.0f, 20.0f, tok, a << 24, 1, 1, 0.0f, 0,
                0, 0.0f, 0.0f, 0xFF000000);
            lbl_8087EEB0->fn_80061824(1.0f + px, 1.0f + py, -1.0f, 20.0f, 20.0f, tok, a << 24, 1, 1, 0.0f, 0,
                0, 0.0f, 0.0f, 0xFF000000);
            lbl_8087EEB0->fn_80061824(1.0f + px, py - 1.0f, -1.0f, 20.0f, 20.0f, tok, a << 24, 1, 1, 0.0f, 0,
                0, 0.0f, 0.0f, 0xFF000000);
        } else if (flags & 2) {
            lbl_8087EEB0->fn_80061824(1.0f + px, 1.0f + py, -1.0f, 20.0f, 20.0f, tok, a << 24, 1, 1, 0.0f, 0,
                0, 0.0f, 0.0f, 0xFF000000);
        }
        lbl_8087EEB0->fn_80061824(px, py, -1.0f, 20.0f, 20.0f, tok, SeqToU32_unk(c), 1, 1, 0.0f, 0, 0, 0.0f,
            0.0f, 0xFF000000);
    }
}

// inferred: event position to world
atn::Vector3 Sequence::fn_80541BD8(const atn::Vector3& pos) const {
    atn::Vector3 v = pos;
    v.x -= m9C.x;
    v.y -= m9C.y;
    v.z -= m9C.z;
    float yaw = mB4;
    Mtx m;
    PSMTXRotRad(m, 'y', yaw);
    PSMTXMultVec(m, &v, &v);
    v.x += mA8.x;
    v.y += mA8.y;
    v.z += mA8.z;
    return v;
}

// inferred: rotates `v` by the yaw of the event
atn::Vector3 Sequence::fn_80541C94(const atn::Vector3& v) const {
    float yaw = mB4;
    atn::Vector3 r = v;
    Mtx m;
    PSMTXRotRad(m, 'y', yaw);
    PSMTXMultVec(m, &r, &r);
    return r;
}

// inferred: event yaw to world
float Sequence::fn_80541CF0(float yaw) {
    return yaw + mB4;
}

// inferred: an actor named after a character of kind `kind` ("np", "em", "fr") and number `num` exists
// inferred: the name is read through CommonData::GetName_unk (the long-string bit is tested again at every
// access) and the digits are copied with buf[n++] (the counter stays next to the strength-reduced pointer)
int Sequence::fn_80541CFC(int kind, int num) {
    for (int i = 0; i < (int)m164.size(); i++) {
        Actor* actor = &m164[i];
        if (actor->GetName_unk().size() == 0) {
            continue;
        }
        if (actor->GetName_unk()[0] == '!') {
            continue;
        }
        int match = 0;
        switch ((unsigned short)((actor->GetName_unk()[0] << 8) | actor->GetName_unk()[1])) {
        case 'em':
            match = kind == 2;
            break;
        case 'fr':
            match = kind == 3;
            break;
        case 'np':
            match = kind == 1;
            break;
        }
        if (match == 0) {
            continue;
        }
        char buf[0x20];
        memset(buf, 0, sizeof(buf));
        int n = 0;
        for (int j = 2; j < (int)actor->GetName_unk().size(); j++) {
            if (actor->GetName_unk()[j] >= '0' && actor->GetName_unk()[j] <= '9') {
                buf[n++] = actor->GetName_unk()[j];
            }
        }
        int value = atoi(buf);
        if (value == num) {
            return 1;
        }
    }
    return 0;
}

// inferred: actor of a character section (the id is read inside the inline: it gets its register after the actor);
// name invented
static inline Actor* SectionActor_unk(Sequence* seq, Section* section) {
    int id = section->m10;
    for (int i = 0; i < (int)seq->m164.mSize; i++) {
        Actor* actor = &seq->m164.mData[(unsigned int)i];
        if (id == actor->m14) {
            return actor;
        }
    }
    return 0;
}

// inferred: marks the actors that no character section of a cut uses
void Sequence::fn_80541F18() {
    for (int i = 0; i < (int)m164.size(); i++) {
        m164[i].m18_7 = 1;
    }
    for (int i = 0; i < (int)mB8.size(); i++) {
        Cut* cut = IsCutIndex_unk(i) ? mB8[i].get() : 0;
        for (int j = 0; j < (int)cut->mSections.size(); j++) {
            Section* section = cut->IsSectionIndex_unk(j) ? cut->mSections[j].get() : 0;
            if (section->m0C == 3) {
                Actor* actor = SectionActor_unk(this, section);
                if (actor != 0) {
                    actor->m18_7 = 0;
                }
            }
        }
    }
}

}
namespace std {
// inferred: the buffer of the push_back of the points is reserved through the member of the vector, as the one of
// pointers, int and float (Event::Sequence::fn_8054204C, 0x8054204C)
template <>
struct __vec_grow_sel_unk<atn::Vector3> {
    static void __alloc_split_unk(vector<atn::Vector3>& v, __vec_split_unk<atn::Vector3>& buf, unsigned int n) {
        v.__alloc_split_unk(buf, n);
    }
};
}
namespace Event {

// inferred: adds a point to a list (name invented)
static inline void AddPoint_unk(std::vector<atn::Vector3>& points, const atn::Vector3& p) {
    points.push_back(p);
}

// inferred: adds the curve `id` to the list at 0x184 (a copy of the points of `lists`, lengths recomputed); the
// construct and the reallocation of m184.push_back are called as in the original (Event/EventVector_unk.h)
void Sequence::fn_8054204C(int id, const EffectLists_unk& lists) {
    EffectEntry24_unk entry;
    std::vector<atn::Vector3> points;
    for (int i = 0; i < lists.GetCount_unk(); i++) {
        AddPoint_unk(points, lists.GetPoint_unk(i));
    }
    if (points.size() != 0) {
        entry.m04.Set_unk(points);
    }
    entry.m00 = id;
    m184.push_back(entry);
}



// inferred: effect lists of the entry `id` of the list at 0x184
EffectLists_unk* Sequence::fn_80543060(int id) {
    for (int i = 0; i < (int)m184.size(); i++) {
        if (id == m184[i].m00) {
            return &m184[i].m04;
        }
    }
    return 0;
}

// inferred: sets the continue effect `index`
void Sequence::fn_805430A0(unsigned int index, int key, void* owner) {
    if (index > 3) {
        return;
    }
    ContinueEffect_unk& effect = m294[index];
    effect.m00 = key;
    effect.m04 = owner;
}

// inferred: id of the continue effect `index` with the key `key` (-1 if none)
void* Sequence::fn_805430BC(unsigned int index, int key) {
    if (index <= 3 && key == m294[index].m00) {
        return m294[index].m04;
    }
    return (void*)-1;
}

// TAIL: the functions below come after all the others of the file

// inferred: returns 1 (li r3, 0x1)
int StringData::vf10() const { return 1; }

void StringData::vf0C() {}

void StringData::vf08() {}

// inferred: returns 1 (li r3, 0x1)
int DummyData::vf10() const { return 1; }

void DummyData::vf0C() {}

void DummyData::vf08() {}

template <class T>
T* DataList_unk<T>::Add_unk(const char* name, int arg) {
    this->push_back(T(mOwner, name, arg));
    return &this->back();
}

// inferred: never called (the linker removes it): makes room for `n` more paths; it emits here the weak copies of the
// reallocation of vector<Path> that the original keeps in this file (0x80544748, 0x80545290, 0x805455CC,
// 0x80545B90) and that Event/EventParser_unk.cpp calls. It appends nothing: the copies that append (0x8057DB14,
// 0x8057DC38, 0x8057E274) are in Event/EventParser_unk.cpp in the original
template <class T>
T* DataList_unk<T>::AddSlow_unk(const char*, int n) {
    std::__vec_event_unk<T>::__reserve_more_unk(*this, n);
    return this->mData;
}

// inferred: never called (the linker removes it): see AllocLists_unk
void GrowPaths_unk(Sequence* seq, int n) { seq->m154.AddSlow_unk("", n); }

} // namespace Event
