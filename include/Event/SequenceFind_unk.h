#ifndef EVENT_SEQUENCEFIND_UNK_H
#define EVENT_SEQUENCEFIND_UNK_H

// inferred: searches in the lists of the sequence, inlined in their users (file name invented)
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

// inferred: element of a list by its id
template <class T>
T* DataList_unk<T>::Find_unk(int id) {
    for (int i = 0; i < (int)this->size(); i++) {
        T* p = &(*this)[i];
        if (id == p->m14) {
            return p;
        }
    }
    return 0;
}
} // namespace Event

#endif
