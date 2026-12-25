#include "std/string_members.h"
#include "Event/Behavior.h"
#include "Event/Action.h"
#include "Event/Channel.h"
#include "Event/Section.h"
#include "Event/Cut.h"
#include "atn/Model_unk.h"
#include "game/MslSort_unk.h"
namespace std {
// inferred: push_back of the two first keys of a curve (0x80537C2C, 0x80537EE0): same algorithm as std/vector.h, but
// its copies have the destination in r6 and the source in r5, and the push_back of fn_805393F8 (0x805393F8), which is
// the generic one, has them the other way round: two instances that no single form of std::vector gives (names
// invented). In front of the resize of the attributes: the messages of __allocate go to .data in the inverse order of
// their first use (0x80793AF0 attributes, 0x80793B0C keys)
static inline void __front_keys_unk(__vec_split_unk<Event::ActionKey_unk>& buf, Event::ActionKey_unk* first,
                                    Event::ActionKey_unk* last) {
    Event::ActionKey_unk* p = buf.mStart + buf.mData;
    while (last > first) {
        --p;
        --last;
        new (p) Event::ActionKey_unk(*last);
        buf.mStart--;
        buf.mSize++;
    }
}
static inline void __swap_out_keys_unk(vector<Event::ActionKey_unk>& v, __vec_split_unk<Event::ActionKey_unk>& buf) {
    __front_keys_unk(buf, v.mData, v.mData + v.mSize);
    v.mSize = 0;
    __vec_swap_unk(v.mCap, buf.mCap);
    __vec_swap_unk(v.mData, buf.mData);
    __vec_swap_unk(v.mSize, buf.mSize);
}
static inline void __push_first_key_unk(vector<Event::ActionKey_unk>& v, const Event::ActionKey_unk& x) {
    unsigned int n = v.size();
    unsigned int c = v.mCap;
    if (n < c) {
        v.__push_fast_unk(n, x);
        return;
    }
    v.__expand_by_cap_unk(1, c);
    __vec_split_unk<Event::ActionKey_unk> buf(&v.mCap);
    __vec_grow_sel_unk<Event::ActionKey_unk>::__alloc_split_unk(v, buf, 1);
    buf.__append_copies_unk(1, x);
    __swap_out_keys_unk(v, buf);
}

// inferred: resize of the attributes of an action (Event::Action::fn_805377F0, 0x805377F0), specialized here because
// the new elements are {0x28, 0} (0x80537910: li 40; the header leaves ActionParam_unk without a constructor: one there
// renumbers the 12 units that include it) and the value is only built when n != 0. Same algorithm as
// std/vector.h; names invented
template <>
inline void __vec_imp_unk<Event::ActionParam_unk>::__append_n_unk(unsigned int n) {
    Event::ActionParam_unk* p = this->mData + this->mSize;
    if (n != 0) {
        Event::ActionParam_unk x;
        x.m00 = 0x28;
        x.m04.i = 0;
        for (; n != 0; n--, p++) {
            new (p) Event::ActionParam_unk(x);
            this->mSize++;
        }
    }
}

// inferred: copy member by member (lwz; stw; lwz; stw at 0x80537B54: the element has a constructor)
static inline void __construct_param_unk(Event::ActionParam_unk* p, const Event::ActionParam_unk& x) {
    if (p != 0) {
        p->m00 = x.m00;
        p->m04.i = x.m04.i;
    }
}
static inline void __push_front_params_unk(__vec_split_unk<Event::ActionParam_unk>& buf, Event::ActionParam_unk* first,
                                           Event::ActionParam_unk* last) {
    Event::ActionParam_unk* p = buf.begin();
    while (last > first) {
        --p;
        --last;
        __construct_param_unk(p, *last);
        buf.mStart--;
        buf.mSize++;
    }
}
static inline void __swap_out_params_unk(vector<Event::ActionParam_unk>& v,
                                         __vec_split_unk<Event::ActionParam_unk>& buf) {
    __push_front_params_unk(buf, v.mData, v.mData + v.mSize);
    v.mSize = 0;
    __vec_swap_unk(v.mCap, buf.mCap);
    __vec_swap_unk(v.mData, buf.mData);
    __vec_swap_unk(v.mSize, buf.mSize);
}
static inline void __check_params_unk(vector<Event::ActionParam_unk>& v, unsigned int n, unsigned int cap) {
    if (n > v.max_size() - cap) {
        __msl_error("vector length error");
    }
}
static inline unsigned int __recommend_params_unk(vector<Event::ActionParam_unk>& v, unsigned int cap, unsigned int n) {
    if (cap < v.max_size() / 3) {
        cap += __vec_max_unk((unsigned int)((cap + 1) * 3 / 5), n);
    } else if (cap < v.max_size() / 3 * 2) {
        cap += __vec_max_unk((unsigned int)((cap + 1) / 2), n);
    } else {
        cap = v.max_size();
    }
    return cap;
}
// inferred: __grow_cap_unk with the new capacity in a local of the caller
static inline void __grow_params_unk(vector<Event::ActionParam_unk>& v, unsigned int n, unsigned int& cap) {
    if (n > v.max_size() - v.mCap) {
        __msl_error("vector length error");
    }
    cap = v.mCap;
    if (cap < v.max_size() / 3) {
        cap += __vec_max_unk((unsigned int)((cap + 1) * 3 / 5), n);
    } else if (cap < v.max_size() / 3 * 2) {
        cap += __vec_max_unk((unsigned int)((cap + 1) / 2), n);
    } else {
        cap = v.max_size();
    }
    if (cap > v.max_size()) {
        __msl_error("vector length error");
    }
}
template <>
inline void vector<Event::ActionParam_unk>::__append_unk(size_type n) {
    size_type cap;
    size_type old; // inferred: declared after cap (r31 and r27)
    if (n > capacity() || this->mSize > capacity() - n) {
        // inferred: expand_by of MSL (its growth is dead code)
        old = this->mCap;
        __check_params_unk(*this, __vec_sum_unk(this, n) - capacity(), old);
        __recommend_params_unk(*this, old, n);
    } else {
        this->__append_n_unk(n);
        return;
    }
    __vec_split_unk<Event::ActionParam_unk> buf(&this->mCap);
    __grow_params_unk(*this, this->mSize + n - this->mCap, cap);
    buf.mData = __vec_alloc_sel_unk<Event::ActionParam_unk>::alloc(cap);
    buf.mCap = cap;
    buf.mStart = this->mSize;
    Event::ActionParam_unk* p = buf.mStart + buf.mData + buf.mSize;
    if (n != 0) {
        Event::ActionParam_unk x;
        x.m00 = 0x28;
        x.m04.i = 0;
        for (; n != 0; n--, p++) {
            new (p) Event::ActionParam_unk(x);
            buf.mSize++;
        }
    }
    __swap_out_params_unk(*this, buf);
}
} // namespace std

extern "C" atn::Vector3 lbl_807C7030; // inferred: zero vector

extern "C" const Event::ParamDef_unk* fn_80008210(int id, int* count, int variant); // inferred: attributes of a command

namespace Event {

// inferred: declared inline in Event/Action.h
inline ActionKey_unk::ActionKey_unk() {}

Action::Action(Channel* channel, int index)
    : mChannel(channel), m0C(0), m10(0), m14(0), m18(0), m1C(0) {
    fn_805377F0(channel->m0C, index);
}

// inferred: sets the action to the command `id` (its variant `variant`): the attributes take their defaults
// and the curve goes from (0, 1) to (1, 1)
void Action::fn_805377F0(int id, int variant) {
    m0C = 0;
    m10 = 0;
    m14 = 0;
    mParams.clear();
    mKeys.clear();
    m38 = 0;
    int count;
    const ParamDef_unk* defs = fn_80008210(id, &count, variant);
    if (defs == 0 || count == 0) {
        return;
    }
    m0C = id;
    mParams.resize(count);
    for (int i = 0; i < count; i++) {
        mParams[i].m04.i = defs[i].mDefault;
        mParams[i].m00 = defs[i].mType;
    }
    ActionKey_unk start;
    start.mTime = 0.0f;
    start.mValue = 1.0f;
    std::__push_first_key_unk(mKeys, start);
    ActionKey_unk end;
    end.mTime = 1.0f;
    end.mValue = 1.0f;
    std::__push_first_key_unk(mKeys, end);
}

Section* Action::fn_805381A0() {
    void* context = reinterpret_cast<void**>(this)[2];
    return reinterpret_cast<Section**>(context)[2];
}

} // namespace Event

extern "C" void* fn_805381AC(void* self) {
    void* context = reinterpret_cast<void**>(self)[2];
    return reinterpret_cast<void**>(context)[2];
}

extern "C" void* fn_805381B8(void* self) {
    void* context = reinterpret_cast<void**>(self)[2];
    context = reinterpret_cast<void**>(context)[2];
    return reinterpret_cast<void**>(context)[2];
}

namespace Event {

EventManager_unk* Action::fn_805381C8() {
    void* context = reinterpret_cast<void**>(this)[2];
    context = reinterpret_cast<void**>(context)[2];
    context = reinterpret_cast<void**>(context)[2];
    return reinterpret_cast<EventManager_unk**>(context)[2];
}

} // namespace Event

extern "C" void* fn_805381DC(void* self) {
    void* context = reinterpret_cast<void**>(self)[2];
    context = reinterpret_cast<void**>(context)[2];
    context = reinterpret_cast<void**>(context)[2];
    return reinterpret_cast<void**>(context)[2];
}

namespace Event {

atn::Vector3 Action::fn_805381F0(int n) {
    atn::Vector3 v;
    v.x = GetParamAt_unk(n)->m04.f;
    v.y = GetParamAt_unk(n + 1)->m04.f;
    v.z = GetParamAt_unk(n + 2)->m04.f;
    return v;
}

} // namespace Event

namespace Event {

// inferred: const copy of Action::GetParamAt_unk for the const getters (a declaration in Event/Action.h
// renumbers the labels of every unit that includes it)
static inline const ActionParam_unk* GetConstParam_unk(const Action* action, int n) {
    bool valid = false;
    if (n >= 0 && n < (int)action->mParams.size()) {
        valid = true;
    }
    return valid ? &action->mParams[n] : 0;
}

atn::Vector3 Action::fn_805382BC(int n) const {
    EventManager_unk* manager = (EventManager_unk*)mChannel->mSection->mCut->mSequence;
    Actor* actor = manager->FindActor_unk(GetConstParam_unk(this, n)->m04.i);
    atn::Vector3 v;
    v.x = GetConstParam_unk(this, n + 1)->m04.f;
    v.y = GetConstParam_unk(this, n + 2)->m04.f;
    v.z = GetConstParam_unk(this, n + 3)->m04.f;
    if (actor->m20 == 6) {
        return manager->fn_80541BD8(v);
    }
    Mtx m;
    PSMTXRotRad(m, 'y', actor->fn_80011964());
    PSMTXMultVec(m, &v, &v);
    v += actor->fn_80010374();
    return v;
}

// inferred: position of the parameters n+2..n+4 relative to the node n+1 of the actor n (turned by the yaw
// of the node), or to the actor itself when it has no model or no node
atn::Vector3 Action::fn_805384CC(int n) {
    EventManager_unk* manager = (EventManager_unk*)mChannel->mSection->mCut->mSequence;
    Actor* actor = manager->FindActor_unk(GetParamAt_unk(n)->m04.i);
    atn::Vector3 v;
    v.x = GetParamAt_unk(n + 2)->m04.f;
    v.y = GetParamAt_unk(n + 3)->m04.f;
    v.z = GetParamAt_unk(n + 4)->m04.f;
    if (actor->m20 == 6) {
        return manager->fn_80541BD8(v);
    }
    atn::Model* model = actor->fn_80012A1C();
    unsigned int node = GetParamAt_unk(n + 1)->m04.i;
    if (model != 0 && node != 0) {
        MtxPtr mtx = model->GetNodeMtxByHash_unk(node);
        if (mtx != 0) {
            const atn::Matrix3x4* nm = (const atn::Matrix3x4*)mtx;
            atn::Vector3 rot = nm->GetRow_unk(2).ToRotationZ_unk();
            Mtx m;
            float yaw = rot.y;
            PSMTXRotRad(m, 'y', yaw);
            PSMTXMultVec(m, &v, &v);
            v += nm->GetTrans_unk();
        }
    } else {
        Mtx m;
        PSMTXRotRad(m, 'y', actor->fn_80011964());
        PSMTXMultVec(m, &v, &v);
        v += actor->fn_80010374();
    }
    return v;
}

MtxPtr Action::fn_805389B8(int n) const {
    // inferred: the event manager is the Sequence of the cut (fn_80541C94 is in Event/Sequence)
    EventManager_unk* const& manager = (EventManager_unk*)mChannel->mSection->mCut->mSequence;
    Actor* actor = manager->FindActor_unk(GetConstParam_unk(this, n)->m04.i);
    atn::Vector3 pos;
    __VecCopy(&pos.x, &lbl_807C7030.x);
    MtxPtr mtx = 0;
    atn::Model* model = actor->fn_80012A1C();
    if (model != 0) {
        mtx = model->GetNodeMtx_unk(model->fn_800928B0(GetConstParam_unk(this, n + 1)->m04.i, 0));
    }
    return mtx;
}

atn::Vector3 Action::fn_80538B18(int n) {
    atn::Vector3 v;
    v.x = GetParamAt_unk(n)->m04.f;
    v.y = GetParamAt_unk(n + 1)->m04.f;
    v.z = GetParamAt_unk(n + 2)->m04.f;
    void* context = reinterpret_cast<void**>(this)[2];
    context = reinterpret_cast<void**>(context)[2];
    context = reinterpret_cast<void**>(context)[2];
    return reinterpret_cast<EventManager_unk**>(context)[2]->fn_80541C94(v);
}

atn::Vector3 Action::fn_80538C14(int n) {
    atn::Vector3 v;
    v.x = GetParamAt_unk(n)->m04.f;
    v.y = GetParamAt_unk(n + 1)->m04.f;
    v.z = GetParamAt_unk(n + 2)->m04.f;
    return v;
}

void Action::fn_80538CE0(int n, const atn::Vector3& v) {
    SetFloat_unk(n, v.x);
    SetFloat_unk(n + 1, v.y);
    SetFloat_unk(n + 2, v.z);
}

void Action::fn_80538DC4(int n) {
    atn::Vector3 v;
    v.x = GetParamAt_unk(n)->m04.f;
    v.y = GetParamAt_unk(n + 1)->m04.f;
    v.z = GetParamAt_unk(n + 2)->m04.f;
    v = fn_805381C8()->fn_80541BD8(v);
    SetTyped_unk(n, 4, v.x);
    SetTyped_unk(n + 1, 5, v.y);
    SetTyped_unk(n + 2, 6, v.z);
}

void Action::fn_80538FD4(int n) {
    atn::Vector3 v;
    v.x = GetParamAt_unk(n)->m04.f;
    v.y = GetParamAt_unk(n + 1)->m04.f;
    v.z = GetParamAt_unk(n + 2)->m04.f;
    v = fn_805381C8()->fn_80541C94(v);
    SetTyped_unk(n, 1, v.x);
    SetTyped_unk(n + 1, 1, v.y);
    SetTyped_unk(n + 2, 1, v.z);
}

int Action::fn_805391E4(unsigned int hash) {
    const CommandDef_unk* def = fn_800081C0(m0C);
    // inferred: empty asserts of the release build (with them it is not inlined into its callers,
    // as in the original)
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    const ParamDef_unk* params = def->mParams;
    for (int i = 0; i < def->mParamCount; i++) {
        if (def->mVariantParam >= 0 && i >= def->mVariantParam) {
            params = def->mVariants[GetParamAt_unk(def->mVariantParam)->m04.i];
        }
        if (hash == params[i].mHash) {
            return i;
        }
    }
    return -1;
}

ActionParam_unk* Action::fn_805392BC(unsigned int hash) {
    int i = fn_805391E4(hash);
    if (i != -1) {
        return GetParamAt_unk(i);
    }
    return 0;
}

ActionParam_unk* Action::fn_80539330(unsigned int hash) {
    int i = fn_805391E4(hash);
    if (i != -1) {
        return GetParamAt_unk(i);
    }
    return 0;
}

// inferred: const (m10 is loaded before the stack frame is made)
float Action::fn_805393A4(int frame) const {
    return (float)(frame - m10) / (float)(m14 - m10);
}

// inferred: comparator of the curve keys (its address is passed to std::sort by fn_805393F8); inline: its copy
// (0x80539858) comes behind its user and in front of the instances of the sort
inline bool KeyLess_unk(const ActionKey_unk& a, const ActionKey_unk& b) {
    return a.mTime < b.mTime;
}

// inferred: clamp of a key component to [lo, hi]
inline float KeyClamp_unk(float v, float lo, float hi) {
    v = (hi <= v) ? hi : v;
    return (lo >= v) ? lo : v;
}

// inferred: index of the key at `time` (-1: none)
inline int KeyFind_unk(std::vector<ActionKey_unk>& keys, float time) {
    for (int i = 0; i < (int)keys.size(); i++) {
        if (time == keys[i].mTime) {
            return i;
        }
    }
    return -1;
}

// inferred: sorts the keys of a curve by time (name invented; the iterators are locals of the inline)
inline void SortKeys_unk(std::vector<ActionKey_unk>& keys) {
    MslSort_unk(MslIter_unk<ActionKey_unk>(keys.begin()), MslIter_unk<ActionKey_unk>(keys.end()), KeyLess_unk);
}

// inferred: sets the key of the curve at its time (time and value clamped to [0, 1]), keeps the curve
// sorted and returns the index of the key
int Action::fn_805393F8(const ActionKey_unk& key) {
    ActionKey_unk k;
    k.mTime = key.mTime;
    k.mValue = key.mValue;
    k.mTime = KeyClamp_unk(k.mTime, 0.0f, 1.0f);
    k.mValue = KeyClamp_unk(k.mValue, 0.0f, 1.0f);
    int index = KeyFind_unk(mKeys, k.mTime);
    if (index == -1) {
        mKeys.push_back(k);
    } else {
        mKeys[index] = k;
    }
    SortKeys_unk(mKeys);
    for (int i = 0; i < (int)mKeys.size(); i++) {
        if (k.mTime == mKeys[i].mTime && k.mValue == mKeys[i].mValue) {
            return i;
        }
    }
    return -1;
}

// inferred: const accessor of the curve of an action (fn_8053A2E8 reads the keys through it in its loop test:
// the original reloads the buffer there and keeps the first load for the rest)
static inline const std::vector<ActionKey_unk>& KeysOf_unk(const Action* action) {
    return action->mKeys;
}

float Action::fn_8053A2E8(float t) {
    int last = mKeys.size();
    if (last == 0) {
        return 1.0f;
    }
    if (t <= mKeys[0].mTime) {
        return mKeys[0].mValue;
    }
    last--;
    if (t >= mKeys[last].mTime) {
        return mKeys[last].mValue;
    }
    for (int i = 0; i < last; i++) {
        if (t <= KeysOf_unk(this)[i + 1].mTime) {
            ActionKey_unk& b = mKeys[i + 1];
            ActionKey_unk& a = mKeys[i];
            if (a.mTime == b.mTime) {
                return 0.5f * (a.mValue + b.mValue);
            }
            float r = (t - a.mTime) / (b.mTime - a.mTime);
            return r * (b.mValue - a.mValue) + a.mValue;
        }
    }
    return 1.0f;
}

void Action::vf0C(int n, int value) {
    GetParamAt_unk(n)->m04.i = value;
}

Action::~Action() {}

// inferred: the reader of the action attributes was stripped by the linker (free function here: the class
// header is included without std::string); only its literals are left in
// @stringBase0 ("." and the basic_string errors of the out-of-line append), as in Event/Label.cpp.
// Reconstructed minimally so that the pool keeps its layout.
void fn_ActionStripped_unk(std::string& path) {
    path += ".";
}

} // namespace Event
