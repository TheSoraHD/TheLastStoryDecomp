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
} // namespace Event

#endif
