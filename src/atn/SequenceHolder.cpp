// atn/SequenceHolder.cpp: table of the game sequences (atn::SequenceHolder::SequenceUnit, created by the
// SequenceUnitParam1<> templates and looked up by atn::SequenceControl).
#include "atn/SequenceControl.h"
#include "atn/SequenceHolder.h"

#include <boost/lambda/lambda.hpp>
#include <boost/lambda/bind.hpp>

// inferred: lookups used through a void* by SequenceControl (see include/atn/SequenceControl.h)

namespace atn {

// inferred: id of the sequence called `name` (0 if there is none)
int SequenceControl::fn_800C37FC(const char* name) {
    SequenceHolder::SequenceUnitBase* unit = mTable->fn_800C3D74(name);
    if (unit != 0) {
        return unit->mId;
    }
    return 0;
}

// inferred: reserves room for `n` units (the count is evaluated before the vector, as in the original)
static inline void ReserveUnits_unk(unsigned int n, std::vector<SequenceHolder::SequenceUnitBase*>& units) {
    units.reserve(n);
}

SequenceHolder::SequenceHolder() : mCount(0) {
    ReserveUnits_unk(0x80, mUnits);
}

// inferred: not static and before its caller, so that its literal comes first in the pool; auto-inlined
// into fn_800C3990 and the out-of-line copy is removed by the linker (approved exception 2026-11-20)
void SequenceHolderAddUnit_unk(SequenceHolder* holder, SequenceHolder::SequenceUnitBase* unit) {
    holder->Add_unk(unit);
}
// inferred: the copy of the unit through an auto-inlined function too (its destructors are emitted right after it,
// before fn_800C3990, as in the original)
SequenceHolder::SequenceUnit* SequenceHolderCopyUnit_unk(const SequenceHolder::SequenceUnit& unit) {
    return new ((MemoryTag)1, "", "", 0) SequenceHolder::SequenceUnit(unit);
}
int SequenceHolder::fn_800C3990(const SequenceUnit& unit) {
    SequenceUnit* copy = SequenceHolderCopyUnit_unk(unit);
    copy->mId = ++mCount;
    SequenceHolderAddUnit_unk(this, copy);
    return copy->mId;
}

int SequenceHolder::SequenceUnitBase::fn_800C3D6C() const {
    return mId;
}

} // namespace atn

// inferred: std::equal
inline bool __Equal_unk(const char* first, const char* last, const char* other) {
    for (; first != last; ++first, ++other) {
        if (*first != *other) {
            return false;
        }
    }
    return true;
}

// inferred: the units are compared with a name by boost::lambda (`*_1 == name`)
namespace atn {
inline bool operator==(const SequenceHolder::SequenceUnitBase& unit, const char* name) {
    const char* str = unit.mName;
    unsigned long n = strlen(str);
    return name[n] == '\0' && __Equal_unk(str, str + n, name);
}
} // namespace atn

// inferred: std::find_if (MSL C++ <algorithm> is not reconstructed); the predicate is copied once more
// on the way in
template <class It, class Pred>
inline It __FindIf2_unk(It first, It last, Pred pred) {
    while (first != last && !pred(*first)) {
        ++first;
    }
    return first;
}

namespace atn {

// inferred: lookup of the first unit that satisfies the predicate
template <class Pred>
inline SequenceHolder::SequenceUnitBase* __Find_unk(SequenceHolder* holder, Pred pred) {
    SequenceHolder::SequenceUnitBase** it = holder->mUnits.begin();
    SequenceHolder::SequenceUnitBase** end = holder->mUnits.end();
    it = __FindIf2_unk(it, end, pred);
    return it != end ? *it : 0;
}

// noinline: fn_800C37FC calls it with bl (MWCC would inline it here).
__declspec(noinline) SequenceHolder::SequenceUnitBase* SequenceHolder::fn_800C3D74(const char* name) {
    return __Find_unk(this, *boost::lambda::_1 == name);
}

// inferred: end of the range in a struct of one field: the end is allocated before the words of the member pointer
// (0x800C3ED4: add r31, r27, r0; member pointer in r28-r30)
struct UnitEnd_unk {
    UnitEnd_unk(SequenceHolder::SequenceUnitBase** pos) : mPos(pos) {}
    SequenceHolder::SequenceUnitBase** mPos;
};
template <class Pred>
inline SequenceHolder::SequenceUnitBase** __FindUnit2_unk(SequenceHolder::SequenceUnitBase** first, UnitEnd_unk last, Pred pred) {
    while (first != last.mPos && !pred(*first)) {
        ++first;
    }
    return first;
}
template <class Pred>
inline SequenceHolder::SequenceUnitBase** __FindUnit_unk(SequenceHolder::SequenceUnitBase** first, UnitEnd_unk last, Pred pred) {
    return __FindUnit2_unk(first, last, pred);
}

SequenceHolder::SequenceUnitBase* SequenceHolder::fn_800C3E84(unsigned int id) {
    SequenceUnitBase** it = __FindUnit_unk(mUnits.begin(), UnitEnd_unk(mUnits.end()),
                                           boost::lambda::bind(&SequenceUnitBase::fn_800C3D6C, boost::lambda::_1) == id);
    return it != mUnits.end() ? *it : 0;
}

SequenceHolder::SequenceUnitBase* SequenceHolder::fn_800C3FB0(int index) {
    int i = 0;
    for (SequenceUnitBase** it = mUnits.begin(); it != mUnits.end(); ++it, ++i) {
        if (i == index) {
            return *it;
        }
    }
    return 0;
}

Task* SequenceHolder::SequenceUnit::vf0C(Task* parent) {
    return mFunc(parent);
}


} // namespace atn
