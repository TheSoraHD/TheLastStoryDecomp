#ifndef ATN_MINDOWSCOMMON_H
#define ATN_MINDOWSCOMMON_H

#include <string.h>
#include "atn/Mindows_unk.h"

namespace atn {
inline MindowsCommon::MindowsCommon(MindowsFolder* parent, const char* name, int realtime) {
    if (name != mName) {
        memcpy(mName, name, strlen(name) + 1);
    }
    mNext = 0;
    mParent = parent;
    m4C = realtime;
    mArg = 0;
    mFunc = 0;
}
} // namespace atn


// Item creation (the game calls them with their automatic names)

extern "C" void fn_80089620(void* owner); // inferred: creates the debug menu

#endif
