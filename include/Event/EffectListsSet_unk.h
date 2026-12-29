#ifndef EVENT_EFFECTLISTSSET_UNK_H
#define EVENT_EFFECTLISTSSET_UNK_H

// inferred: body of Event::EffectLists_unk::Set_unk(int, const atn::Vector3*), out of Event/Sequence.h: read there, its
// resize of a vector<float> instantiates the allocation of the word elements before the ones of string and
// vector<ColorF_unk>, and Event/Puppeteer_CharaTask has the three "Memory allocation failure" strings
// (0x80775A88-0x80775AC0) in the opposite order. Only included by its users (Event/Manager.cpp, Event/Sequence.cpp,
// Event/EventParser_unk.cpp).

#include "Event/Sequence.h"

namespace Event {

inline void EffectLists_unk::Set_unk(int n, const atn::Vector3* src) {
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

} // namespace Event

#endif
