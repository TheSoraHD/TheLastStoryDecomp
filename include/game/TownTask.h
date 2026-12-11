#ifndef GAME_TOWNTASK_H
#define GAME_TOWNTASK_H

#include "game/MapTask.h"
#include "game/ResHandle.h"
#include "math/Vec.h"
#include "atn/LH_Binary.h"
#include "std/string.h"
#include "std/vector.h"

class TownTpcLoader;

// inferred: one of the 3x3 loaded map blocks around the player (0x14 bytes); names invented
struct TownBlock_unk {
    TownBlock_unk() : mX(-1), mZ(-1), mParts(0), m10(0) {}
    int m00;
    int mX;  // 0x04
    int mZ;  // 0x08
    MapTask* mParts;            // 0x0C: inferred: map of the block
    TownTpcLoader* m10;         // 0x10: inferred: NPC loader of the block
};

// inferred: list of the blocks shown with a block (block ids, -1 = none; constructor in game/TownTask.cpp);
// names invented
struct TownBlockList_unk {
    TownBlockList_unk();
    int m[9];
};
// inferred: element of the block trees (key, list; 0x28 bytes; constructor in game/TownTask.cpp); names
// invented
struct TownPair_unk {
    TownPair_unk(const int&, const TownBlockList_unk&);
    int mKey;
    TownBlockList_unk mList;
};
// inferred: red-black tree node (0x34 bytes); names invented
struct TownNode_unk {
    TownNode_unk* mLeft;   // 0x00
    TownNode_unk* mRight;  // 0x04
    TownNode_unk* mParent; // 0x08
    TownPair_unk mValue;   // 0x0C
};
struct TownTree_unk;
// inferred: tree header (size, root, ?, leftmost; the end node is &mRoot); nodes are freed by fn_805B99A8.
// The destructor is inlined through five levels (five null checks of the address in ~TownTask); the class
// names are invented.
struct TownTreeBase_unk {
    TownNode_unk* fn_805B80B0(const int*, TownNode_unk**, bool*, bool*);
    TownNode_unk* fn_805B9838(TownNode_unk*, bool, bool, const TownPair_unk*);
    void fn_805B99A8(TownNode_unk*);
    TownTreeBase_unk() : mSize(0), mRoot(0), mBegin((TownNode_unk*)&mRoot) {}
    ~TownTreeBase_unk() {
        if (mRoot != 0) {
            fn_805B99A8(mRoot);
        }
    }
    unsigned int mSize;
    TownNode_unk* mRoot;
    int m08;
    TownNode_unk* mBegin;
};
struct TownTree1_unk : public TownTreeBase_unk {
    ~TownTree1_unk() {}
};
struct TownTree2_unk : public TownTree1_unk {
    ~TownTree2_unk() {}
};
struct TownTree3_unk : public TownTree2_unk {
    ~TownTree3_unk() {}
};
struct TownTree_unk : public TownTree3_unk {
    ~TownTree_unk() {}
};
// inferred: vector of the town (destructor inlined through four levels); element type unknown
typedef std::vector<void*> TownList_unk;

// inferred from __vt__8TownTask (0x807978C8): the map task of the towns
class MiniMapTask; // game/MiniMapTask.h
class TownTask : public MapTask {
public:
    atn::Vector3 fn_805B81F0(int, int) const;
    TownBlockList_unk fn_805B827C(int, int, int);
    static TownTask* Create_unk(atn::Task* parent, int type, int id, int subId); // inferred: stripped by the linker
    TownTask(atn::Task* parent, int type, int id, int subId); // 0x805B6C5C
    virtual ~TownTask();         // 0x805B6EAC
    virtual int vf0C();          // 0x805B721C
    virtual void vf10();         // 0x805B7398
    virtual void vf14();         // 0x805B7B20
    void fn_805B7B04(atn::Vector3& pos); // inferred: sets the position
    void fn_805B7B24();
    void fn_805B8DB4(int arg);
    void fn_805B8110(const atn::Vector3* pos, int* x, int* z); // inferred: block of a position, clamped
    int fn_805B96A8(const atn::Vector3* pos); // inferred: nonzero when the position is in the town area
    // inferred: the loader at 0x58 holds the minimap csv (name invented)
    atn::LH_Binary* GetBinary_unk() { return &mFile; }

    ResHandle m11C; // inferred: debug menu group
    int m120;       // inferred: initialized flag
    int m124;
    int m128;
    int m12C;
    int m130;
    float m134;
    int m138;
    int m13C;
    atn::Vector3 m140;
    std::string m14C;
    std::string m158;
    float m164;
    atn::Vector3 m168;
    int m174;
    int m178;
    TownBlock_unk mBlocks[9]; // 0x17C
    TownTree_unk m230;
    TownTree_unk m240;
    int mWidth;  // 0x250
    int mHeight; // 0x254
    MiniMapTask* m258; // inferred: minimap (fn_804A7EA4, boot/minimap_town.csv)
    TownList_unk m25C;
};

// inferred: TownTask::sInstance (kept under the label name: CharaTask, ChaserGuard, GimmickCommon, MarketTask and
// TownTpcLoader use it)
extern "C" TownTask* lbl_8087FA20;

#endif
