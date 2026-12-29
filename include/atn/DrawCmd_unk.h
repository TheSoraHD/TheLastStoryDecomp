#ifndef ATN_DRAWCMD_UNK_H
#define ATN_DRAWCMD_UNK_H

#include "atn/GXDecl.h"
#include "atn/Color.h"

// inferred: draw queue of atn::RenderManager (0x958 and 0x895C), filled by atn/ModelDraw_unk.cpp.
// The constructor of DrawCmd_unk and DrawQueue_unk::push_back are defined in atn/ModelDraw_unk.cpp
// (their only user). Names invented.

struct Material_unk;
struct DrawMesh_unk;
namespace atn {
class Scene;
}
struct VtxArray_unk;

#include "atn/DrawCallback_unk.h"

// inferred: the colour of a draw is an atn::Color (Model passes its m40; copies through Color's copy
// constructor, lfs/stfs, in fn_8009D58C)
typedef atn::Color DrawColor_unk;

// inferred: draw command of a mesh (0x4C bytes; 0x1000 of them built by the constructor 0x800BC874)
struct DrawCmd_unk {
    // inferred: its default arguments (added by the definition in atn/RenderSystem_unk.cpp) build the commands
    // of mCmds in the constructor 0x800BC874
    inline DrawCmd_unk(unsigned int flags, Material_unk* mat, DrawMesh_unk* mesh, Mtx* mtx, atn::Scene* lens,
                       void* vtx, VtxArray_unk* arrays, DrawColor_unk color, void* m34, void* m38,
                       DrawCallback_unk cb);
    inline DrawCmd_unk(unsigned int, Material_unk*, DrawMesh_unk*, Mtx*, atn::Scene*, void*, VtxArray_unk*, DrawColor_unk,
                       void*, void*, ModelCallback_unk); // inferred: the one of the default arguments
    inline void SetSortKey_unk(); // inferred: weak copy 0x800BC438 (atn/RenderSetting_unk)

    int m00; // inferred: sort key
    unsigned int m04;
    Material_unk* m08;
    DrawMesh_unk* m0C;
    atn::Scene* m10;
    Mtx* m14;
    void* m18;
    VtxArray_unk* m1C;
    void* m20;
    DrawColor_unk m24;
    void* m34;
    void* m38;
    // inferred: the callbacks one by one (0x8009DB74 copies them word by word, not by pairs)
    void (*mFunc1)(void*, void*); // 0x3C
    void (*mFunc2)(void*, void*);
    void* mArg1;
    void* mArg2;
};

struct DrawSortKey_unk {
    void fn_800BECF0(unsigned int);
    // inferred: no constructor (0x8009DABC keeps both stores of the temporary); names invented
    void Set_unk(int key, int index) { mKey = key; mIndex = index; }
    int GetIndex_unk() const { return mIndex; }
    int mKey;
    int mIndex;
};

template <class T, int N>
struct DrawQueueBase_unk {
    DrawQueueBase_unk() : mSize(0) {} // inferred: 0x800BC874 clears the size before building the elements
    unsigned int mSize;
    T mData[N];
};
template <class T, int N>
struct DrawQueue_unk : public DrawQueueBase_unk<T, N> {
    DrawQueue_unk() {}
    inline void push_back(const T& v);
};

extern "C" void fn_800BC438(DrawCmd_unk* cmd); // inferred: computes the sort key (atn/RenderSetting_unk.cpp)
// inferred: functions of atn/ModelDraw_unk.cpp: sets the lights and the material of a mesh (all null: forgets the last
// ones) and draws a command
extern "C" void fn_8009BF3C(DrawMesh_unk* mesh, Material_unk* mat, atn::Scene* lens, DrawColor_unk* color);
extern "C" void fn_8009DE60(DrawCmd_unk* cmd, float dist);
extern "C" float lbl_8087D81C;

#endif
