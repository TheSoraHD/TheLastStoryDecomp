#ifndef EVENT_SEQUENCEFIND_UNK_H
#define EVENT_SEQUENCEFIND_UNK_H

// inferred: search of a cut (inline in Event/Manager and Event/ActionActorBehavior; file name invented)
#include "Event/Sequence.h"
#include "Event/Cut.h"

namespace Event {
// inferred: same body as in Event/Sequence.cpp (declared inline in Event/Sequence.h)
inline Cut* Sequence::FindCutByIndex_unk(int index) {
    for (int i = 0; i < (int)mB8.size(); i++) {
        if (index == mB8[i]->mIndex) {
            return mB8[i].get();
        }
    }
    return 0;
}
} // namespace Event

#endif
