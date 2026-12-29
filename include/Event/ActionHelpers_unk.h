#ifndef EVENT_ACTIONHELPERS_UNK_H
#define EVENT_ACTIONHELPERS_UNK_H

// inferred: accessors shared by the action processors of Event (file name invented)
#include "Event/Action.h"
#include "Event/Actor.h"
#include "Event/Manager.h"
#include "atn/ColorF_unk.h"
#include "atn/Util_unk.h"

namespace Event {
// inferred: integer parameter `n` of an action. Name invented.
static inline int ParamInt_unk(Action* arg, int n) {
    return arg->GetParam_unk(n)->m04.i;
}
// inferred: time of a frame of the event manager
static inline float FrameTime_unk() {
    return lbl_8087F540->mB4;
}
// inferred: a at rate t, b at 1 - t
static inline float Mix_unk(float a, float b, float t) {
    return a * t + b * (1.0f - t);
}
// inferred: declared in Event/Action.h (a new inline body there renumbers the @N labels)
inline int ActionParam_unk::GetIndex_unk() const {
    return m04.i;
}
} // namespace Event

#endif
