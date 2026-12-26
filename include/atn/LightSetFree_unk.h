#ifndef ATN_LIGHTSETFREE_UNK_H
#define ATN_LIGHTSETFREE_UNK_H

#include "math/Vec.h"

// inferred: up to four lights sorted by distance (atn/LightUtil_unk.cpp). The two selectors are
// called here on uninitialized temporaries: they return the set by value (declared here as
// static members; include/atn/Light_unk.h declares them as members of an existing set, which
// gives the same symbols)
namespace atn {
struct Light;
}
typedef atn::Light Light_unk;
struct LightList_unk;
struct LightSet_unk {
    LightSet_unk();
    static LightSet_unk fn_8007A36C(LightList_unk* list, const atn::Vector3& pos, float radius, int arg);
    static LightSet_unk fn_8007A41C(LightList_unk* list);

    int mCount;
    Light_unk* mLight[4];
    float mDist[4];
};
extern "C" LightList_unk* lbl_8087EEF8;

#endif
