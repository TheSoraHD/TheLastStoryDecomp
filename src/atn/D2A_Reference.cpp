#include "atn/D2A_Reference.h"

namespace atn {

D2A_Reference::D2A_Reference(D2A_Data* owner, int id) : D2A_Common(owner, id) {
    mType = 5;
    mRect.mValues[4] = -100.0f;
    mRect.mTables[2].fn_801F04FC(0, 1, 1.0f);
    mRect.mTables[3].fn_801F04FC(0, 1, 1.0f);
}

D2A_Reference::~D2A_Reference() {}

void D2A_Reference::vf18() {}

// inferred: function of this file removed by the linker (nothing calls it; name invented). Trace in the original: the
// two "" of D2A_Buffer_unk<unsigned int>::Alloc are at 0x8087DAF8, between the .sdata of atn/D2A_MessageTable_unk and
// of atn/D2A_Texture, much before the loader that calls Alloc (atn/D2Anime_unk); only a function that is not inline
// makes a unit emit them, and this class is the only one of the range with such an array.
void D2A_Reference::AllocChildren_unk(unsigned int count) {
    m12C.Alloc(count);
}

} // namespace atn
