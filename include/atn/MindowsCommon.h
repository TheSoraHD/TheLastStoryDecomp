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
extern "C" void fn_800874C8(atn::MindowsFolder* self, const char* name, int* value, int min, int max, int step,
                            atn::MindowsFunc_unk func, void* arg); // AddInt
extern "C" void fn_800875F8(atn::MindowsFolder* self, const char* name, unsigned int* value, unsigned int min,
                            unsigned int max, unsigned int step, atn::MindowsFunc_unk func, void* arg); // AddUInt
extern "C" void fn_8008771C(atn::MindowsFolder* self, const char* name, float* value, float min, float max,
                            float step, atn::MindowsFunc_unk func, void* arg); // AddFloat
extern "C" void fn_80087858(atn::MindowsFolder* self, const char* name, float* value, float min, float max,
                            float step, atn::MindowsFunc_unk func, void* arg); // AddRadian
extern "C" void fn_80087994(atn::MindowsFolder* self, const char* name, int* value, atn::MindowsFunc_unk func,
                            void* arg); // AddBool
extern "C" void fn_80087AA0(atn::MindowsFolder* self, const char* name, unsigned int* value, unsigned int mask,
                            atn::MindowsFunc_unk func, void* arg); // AddFlag
extern "C" void fn_80087BB4(atn::MindowsFolder* self, const char* name, float* value, float min, float max,
                            float step, atn::MindowsFunc_unk func, void* arg); // x, y
extern "C" void fn_80087E9C(atn::MindowsFolder* self, const char* name, float* value, float min, float max,
                            float step, atn::MindowsFunc_unk func, void* arg); // x, y, z
extern "C" void fn_8008826C(atn::MindowsFolder* self, const char* name, float* value, float min, float max,
                            float step, atn::MindowsFunc_unk func, void* arg); // x, y, z, w
extern "C" void fn_80088724(atn::MindowsFolder* self, const char* name, float* value, float min, float max,
                            float step, atn::MindowsFunc_unk func, void* arg); // x, y, z in degrees
extern "C" void fn_80088AF4(atn::MindowsFolder* self, const char* name, float* value, float min, float max,
                            float step, atn::MindowsFunc_unk func, void* arg); // R, G, B, A
extern "C" void fn_80088FAC(atn::MindowsFolder* self, const char* name, float* value, float min, float max,
                            float step, atn::MindowsFunc_unk func, void* arg); // R, G, B
extern "C" atn::MindowsFolder* fn_8008937C(atn::MindowsFolder* self, const char* name); // AddFolder

#endif
