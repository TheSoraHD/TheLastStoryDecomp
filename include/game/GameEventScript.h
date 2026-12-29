#ifndef GAME_GAMEEVENTSCRIPT_H
#define GAME_GAMEEVENTSCRIPT_H

#include "atn/Array_unk.h"
#include "atn/LH_Binary.h"
#include "atn/Task.h"
#include "game/EventScriptCmd_unk.h"
#include "std/vector.h"
#include "std/tree.h"
#include "std/msl_common.h"
#include "std/string.h"

class CharaTask;
class GameScene;

// inferred: compiled event script (commands from 0xD0; names invented)
struct ScriptData_unk {
    unsigned char m00[0xCC];
    unsigned int mCmdCount; // 0xCC
    ScriptCmd_unk mCmds;    // 0xD0: first command
};


// inferred from __vt__15GameEventScript: event script of a scene (created by fn_80393610 for
// GameScene::m134); only the members used by game/GameScene.cpp, method names invented
// inferred: node of the tree of events (std::map<int, int> laid out by hand; names invented)
// inferred: event of a script file (names invented)
struct ScriptEventEntry_unk {
    int mId;
    int mOffset;
};
struct ScriptEventPair_unk {
    ScriptEventPair_unk(const int& key, const int& value) : first(key), second(value) {}
    int first;  // inferred: event id (block of 10000 per file)
    int second; // inferred: offset of the event in its file
};
struct ScriptEventNode_unk {
    typedef ScriptEventPair_unk Value;
    static const int& Key_unk(const Value& value) { return value.first; }
    ScriptEventNode_unk* mLeft;
    ScriptEventNode_unk* mRight;
    __msl_size_t mParent; // inferred: parent pointer, bit 0 = red (std::__tree_node_base)
    Value mValue;
};
// inferred: entry of the map of finished events (std::map<int, bool>; the default value is a bool()
// temporary, kept in .sdata; names invented)
struct ScriptDonePair_unk {
    ScriptDonePair_unk(const int& key, const bool& value) : first(key), second(value) {}
    int first;   // inferred: event id
    bool second; // inferred: finished
};
// inferred: node of the map of finished events (names invented)
struct ScriptDoneNode_unk {
    typedef ScriptDonePair_unk Value;
    static const int& Key_unk(const Value& value) { return value.first; }
    ScriptDoneNode_unk* mLeft;
    ScriptDoneNode_unk* mRight;
    __msl_size_t mParent; // inferred: parent pointer, bit 0 = red (std::__tree_node_base)
    Value mValue;
};
// inferred: the red-black tree of std::map<int, int> / std::map<int, bool> (MSL <tree>) as the script uses it:
// size, root (the end node is at &mRoot) and first node; the nodes are freed by the recursive Destroy_unk
// (weak copies 0x803AD508 for the map, 0x803AD278 for the finished events). Names invented.
template <class Node>
struct ScriptTreeData_unk {
    ScriptTreeData_unk() : mSize(0), mRoot(0), mFirst((Node*)&mRoot) {}
    ~ScriptTreeData_unk() {
        if (mRoot != 0) {
            Destroy_unk(mRoot);
        }
    }
    // codegen: the release asserts of the parents are evaluated (as AudioMap_unk::Destroy of
    // atn/AudioDevice.cpp): they make the body big enough for the inliner to expand two levels
    Node* End_unk() { return (Node*)&mRoot; }
    // inferred: MSL __tree::find_insert_position / insert_node (weak copies 0x8039BEA4 and 0x803AD3D8 for the
    // map; as AudioMap_unk of atn/AudioDevice.cpp)
    Node* FindInsertPos_unk(const int& key, Node*& pred, bool& left, bool& leftmost);
    Node* InsertNode_unk(Node* parent, bool left, bool leftmost, const typename Node::Value& value);
    void Destroy_unk(Node* node);
    static Node* Allocate_unk() {
        Node* p = (Node*)::operator new(sizeof(Node));
        if (p == 0) {
            __msl_error("Memory allocation failure");
        }
        return p;
    }
    // inferred: frees the node if the construction does not finish (names invented)
    struct NodeHolder_unk {
        NodeHolder_unk(void* alloc, Node* node) : mAlloc(alloc), mNode(node) {}
        ~NodeHolder_unk() {
            if (mNode != 0) {
                delete mNode;
            }
        }
        Node* release() {
            Node* node = mNode;
            mNode = 0;
            return node;
        }
        void* mAlloc;
        Node* mNode;
    };

    int mSize;
    Node* mRoot;
    Node* mFirst;
};

template <class Node>
Node* ScriptTreeData_unk<Node>::FindInsertPos_unk(const int& key, Node*& pred, bool& left, bool& leftmost) {
    pred = 0;
    Node* parent = End_unk();
    Node* node = mRoot;
    left = true;
    leftmost = true;
    while (node != 0) {
        parent = node;
        if (key < Node::Key_unk(node->mValue)) {
            node = node->mLeft;
            left = true;
        } else {
            pred = node;
            node = node->mRight;
            left = false;
            leftmost = false;
        }
    }
    return parent;
}

template <class Node>
Node* ScriptTreeData_unk<Node>::InsertNode_unk(Node* parent, bool left, bool leftmost,
                                               const typename Node::Value& value) {
    if (mSize == 0xFFFFFFFF) {
        __msl_error("tree::insert length error");
    }
    NodeHolder_unk holder(&mRoot, Allocate_unk());
    ::new (&holder.mNode->mValue) typename Node::Value(value);
    Node* node = holder.release();
    node->mRight = 0;
    node->mLeft = 0;
    ::new (&node->mParent) __msl_size_t((__msl_size_t)parent);
    if (left) {
        parent->mLeft = node;
    } else {
        parent->mRight = node;
    }
    mSize++;
    std::__red_black_tree_void::balance_insert((std::__tree_node_base_void*)node, (std::__tree_node_base_void*)mRoot);
    if (leftmost) {
        mFirst = node;
    }
    return node;
}

template <class Node>
void ScriptTreeData_unk<Node>::Destroy_unk(Node* node) {
    if (node->mLeft != 0) {
        (void)((Node*)node->mLeft->mParent == node);
        Destroy_unk(node->mLeft);
    }
    if (node->mRight != 0) {
        (void)((Node*)node->mRight->mParent == node);
        Destroy_unk(node->mRight);
    }
    delete node;
}
// inferred: the layers of std::map / std::set over the tree (the destructor tests the object five times)
template <class Node>
struct ScriptTreeL4_unk : public ScriptTreeData_unk<Node> {
    ~ScriptTreeL4_unk() {}
};
template <class Node>
struct ScriptTreeL3_unk : public ScriptTreeL4_unk<Node> {
    ~ScriptTreeL3_unk() {}
};
template <class Node>
struct ScriptTreeL2_unk : public ScriptTreeL3_unk<Node> {
    ~ScriptTreeL2_unk() {}
};
template <class Node>
struct ScriptTree_unk : public ScriptTreeL2_unk<Node> {
    ~ScriptTree_unk() {}
};
// inferred: 0x18-byte entry of the logs of GameEventScript (constructor 0x803AB948; names invented)
struct ScriptLog_unk {
    ScriptLog_unk();
    int m00;
    int m04;
    int m08;
    int m0C;
    int m10;
    int m14;
};
// inferred: 0x14-byte record of GameEventScript::m12C (names invented)
struct ScriptRecord14_unk {
    CharaTask* mChara;
    ScriptData_unk* mData; // inferred: script of the record (GameEventScript::m94)
    ScriptCmd_unk* mLabel; // inferred: label command to run (fn_8039F08C)
    int m0C;               // inferred: GameEventScript::m9C
    int m10;               // inferred: GameEventScript::mA0
};
// inferred: 0xC-byte record of GameEventScript::m118 (names invented)
struct ScriptNpcFlag_unk {
    ScriptNpcFlag_unk() : m00(-1), mFlags(0), m08(-1.0f) {} // 0x80395794
    int m00;             // inferred: index of the script picked in the point, -1 if none
    unsigned int mFlags; // inferred: 0x20: the leader can start its talk event
    float m08;           // inferred: distance of the talk event (the nearest goes to mF4)
};

// inferred: draw flags of a map part set by the scripts (bit 0 drawn, bit 1 set; bit 2 locator
// drawn, bit 3 set); names invented
struct ScriptPartsFlag_unk {
    unsigned int mHash;
    unsigned int mFlags;
};

namespace atn {
struct Sphere;
class ColliBox;
class Vector3;
}
namespace gs {
struct EventSphere;
struct EventBox;
struct NpcSetPoint;
} // namespace gs
struct ScriptFileHeader_unk; // game/GameEventScript.cpp

class GameEventScript : public atn::Task {
public:
    GameEventScript(atn::Task* parent, const char* path, int area, int map); // 0x803936A4
    virtual ~GameEventScript(); // 0x80394320
    virtual int vf0C();         // 0x80394BA4: inferred: waits for the three script files
    void fn_80394C68();
    void fn_8039B2BC(); // inferred: talk markers of the event boxes (vf10)
    void fn_8039B7B0(); // inferred: talk markers of the event spheres (vf10)         // inferred: prepares the flags of the points (GameScene::fn_803C0F48)
    void fn_80395848(int check);
    void fn_80399148(); // inferred: approach events of the event boxes (vf10)
    void fn_80399734(); // inferred: approach events of the event spheres (vf10)
    void PrintLog_unk(atn::SimpleArray<ScriptLog_unk>& log); // inferred: 0x803AB428 (name invented)
    void fn_803AB96C(int scope, unsigned int index, int old, int value); // inferred: logs a flag change (GameTask)
    // inferred: talk flags, markers and approach events of the character points of one manager (weak copies
    // of vf10; names invented)
    template <class Manager>
    void ApproachCharas_unk(Manager* manager, atn::SimpleArray<gs::NpcSetPoint>& points,
                            atn::SimpleArray<ScriptNpcFlag_unk>& flags, int kind);
    template <class Manager>
    void TalkCharas_unk(Manager* manager, atn::SimpleArray<gs::NpcSetPoint>& points,
                        atn::SimpleArray<ScriptNpcFlag_unk>& flags, int kind);
    template <class Point>
    int CountCharas_unk(atn::SimpleArray<Point>& points, atn::SimpleArray<ScriptNpcFlag_unk>& flags,
                               int kind, CharaTask* leader, const atn::Vector3& pos, unsigned int mask, float range);
    template <class Sphere>
    int CountSpheres_unk(atn::SimpleArray<Sphere>& spheres,
                                atn::SimpleArray<ScriptNpcFlag_unk>& states, CharaTask* leader,
                                const atn::Vector3& pos, unsigned int mask, float range);
    template <class Manager>
    void CharaMarkers_unk(Manager* manager, atn::SimpleArray<gs::NpcSetPoint>& points,
                          atn::SimpleArray<ScriptNpcFlag_unk>& flags, int kind);
    // inferred: script of the character points of one manager (weak copies 0x803965FC friends, 0x803972A8
    // enemies, 0x80397BEC npcs; name invented)
    template <class Manager>
    void UpdatePoints_unk(atn::SimpleArray<gs::NpcSetPoint>& points, atn::SimpleArray<ScriptNpcFlag_unk>& flags,
                          atn::SimpleArray<ScriptLog_unk>& logs, Manager* manager, int kind, int check,
                          CharaTask* keep);
    inline int HasEventInRange_unk(const atn::SimpleArray<int>& scripts); // inferred: name invented
    inline int HasPointEvent_unk(const gs::NpcSetPoint& point);            // inferred: name invented
    virtual void vf10();        // 0x80398704
    virtual void vf14();        // 0x8039BC6C
    // inferred: compiles a script file `index` (data, size)
    void fn_8039BDB4(int index, const ScriptFileHeader_unk* header, int size);
    inline int& EventOffset_unk(const int& key); // inferred: mEvents[key] (name invented)
    inline bool& Done_unk(const int& key); // inferred: mDone[key] (name invented)
    int fn_80398530(int event);          // inferred: the event is done
    int fn_80398590(int event, int arg); // inferred: the event can start
    inline int CanStartArg_unk(int event, int arg); // inferred: body of fn_80398590 (name invented)
    inline int CanStart_unk(int event); // inferred: fn_80398590 testing every condition (name invented)
    int fn_8039CCD0(const ScriptCmd_unk* cmd); // inferred: the next enabled command is a choice
    inline int RunFrame_unk(); // inferred: runs the command that waits (vf10; name invented)
    int fn_8039CF8C(ScriptData_unk* data, ScriptCmd_unk* cmd); // inferred: runs the script from cmd (0: waits)
    inline int FindEvent_unk(int id); // inferred: address of the event `id`, 0 if missing (defined in the .cpp)
    int fn_8039CC24(int id);             // inferred: event with the given id
    int fn_803ABFD4(atn::Task* chara);
    int fn_803ACD50(int id);
    // inferred: the sphere is in the event box `index` (or, with `group`, in one of its group)
    int fn_803ACE18(int index, const atn::Sphere* sphere, int group);
    // inferred: the sphere touches the event sphere `index` (or, with `group`, one of its group)
    int fn_803ACF88(int index, const atn::Sphere* sphere, int group); // inferred: the event has a condition of kind -2
    int fn_803AC088(); // inferred: count of the reachable talk events (flag 16)
    int fn_803AC230(); // inferred: count of the reachable talk events (flags 16 and 32)
    // inferred: helpers of fn_803AC088/fn_803AC230 (weak copies 0x803AEA24 and 0x803AE718; names invented)
    // inferred: the camera looks at `chara` within `range`; `line` receives the segment of the camera
    int fn_803AC3D8(CharaTask* chara, atn::Vector3* line, int wait, float range);
    int fn_803AC708(CharaTask* chara);
    int fn_803AC978(CharaTask* chara);
    void fn_8039AB10(); // inferred: finds the talk event box of the leader
    void fn_8039AF50(); // inferred: finds the talk event sphere of the leader
    inline int HasTalkEvent_unk(atn::SimpleArray<gs::NpcSetPoint>& points, atn::SimpleArray<ScriptNpcFlag_unk>& flags,
                                CharaTask* chara); // inferred: unused (fn_803AC978 writes its loops in place); kept: removing it renumbers the @N of the units that include this header
    void fn_803ACD08();

    // inferred: next command after `cmd` (inline; out-of-line copy 0x8039CCB4)
    ScriptCmd_unk* NextCmd_unk(ScriptCmd_unk* cmd);
    ScriptCmd_unk* NextCmd_unk(const ScriptCmd_unk* cmd) {
        return (ScriptCmd_unk*)((const char*)cmd + lbl_8074ED24[cmd->mCmd]);
    }
    int fn_8039BF04(int kind, int flag, int op, int type, int value); // inferred: flag command
    inline int SetFlag_unk(int kind, int flag, int value); // inferred: name invented
    int fn_8039C7F0(int a, int b, int c, int d, int e); // inferred: condition of a jump
    void fn_803957F0(int id); // inferred: clears the flag 2 of the NPC set point `id`
    // inferred: index of the last script of the point whose event can start, -1 if none
    int fn_80395F34(const gs::EventSphere* sphere);
    int fn_80396298(const gs::EventBox* box);
    int fn_80396F44(const gs::NpcSetPoint* point);
    void fn_8039F9A4(CharaTask* chara, const ScriptArgs_unk* args);
    void fn_8039FBFC(CharaTask* chara, const ScriptArgs_unk* args);
    // inferred: character named by a script command (kind 0: leader or party member 1, 1: NPC, 2: enemy,
    // 3: party member); defined in game/GameEventScript.cpp
    inline CharaTask* GetChara_unk(int kind, int id) const;
    // inferred: label command (type 9, flag bit 0 clear) with the given id, null if missing
    ScriptCmd_unk* FindLabel_unk(int id) {
        ScriptData_unk* data = m94;
        ScriptCmd_unk* cmd = &data->mCmds;
        for (unsigned int i = 0; i < data->mCmdCount; i++) {
            if (cmd->mCmd == 9 && (cmd->m04 & 1) != 1 && static_cast<ScriptArgs_unk*>(cmd)->m08 == id) {
                return cmd;
            }
            cmd = NextCmd_unk(cmd);
        }
        return 0;
    }
    // inferred: script commands (member function pointers of the command table in .data);
    // the (start, step) pairs reset the step counter mB8 and run the first step
    void fn_8039D178(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039D274(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039D1E8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039D3E0(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039D930(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039D99C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039D9B0(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039DA00(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039DA10(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039DA38(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039E280(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039E80C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039E8A8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039EACC(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A02C8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A2600(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A2210(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A24A4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A6230(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A6324(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A7C28(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A7CC0(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A47A4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A81F8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A3AB4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A48A8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A5384(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A6B9C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A6CDC(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A6E24(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    // inferred: the other commands of the table (declared ahead, written as they are decompiled)
    void fn_8039D4C4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039DB2C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039E328(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039EBB8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039F08C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039F600(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A0040(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A064C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A08D4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A0D74(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A0F4C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A1B20(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A1DB0(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A26F4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A2E20(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A3444(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A372C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A3D20(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A3FFC(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A4568(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A4A7C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A5118(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A54C0(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A5650(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A5804(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A5A8C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A5CDC(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A5FF8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A6410(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A6744(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A68B8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A6F90(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A7124(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A7954(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A7D94(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A7EB8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A7FBC(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A8284(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A9C40(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A9DBC(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AA5E4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AAAE4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AAC60(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AADCC(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AAF74(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AB06C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AB37C(CharaTask* chara);
    void fn_8039E834(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039E9C4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039E9D4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039EA50(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039F7D8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_8039F878(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A03A0(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A03C8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A04C0(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A0520(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A0AB8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A0B1C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A0B80(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A0BE4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A0C48(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A0CAC(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A0D10(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A2154(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A2378(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A330C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A362C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A3654(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A36D8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A3BF4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A3CA8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A4400(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A4474(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A450C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A49F4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A39F8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A59D4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A5A10(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A5F14(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A5F88(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A61CC(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A61F4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A66B0(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A6F68(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A7BB0(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A83FC(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A8464(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A8470(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A90E8(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A9138(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A914C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A9558(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A956C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A98C4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803A98EC(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AA82C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AA954(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AAA74(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AAD58(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AB144(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AB1B0(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AB1F4(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AB26C(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AB328(ScriptResult_unk& result, const ScriptCmd_unk* cmd);
    void fn_803AB368(ScriptResult_unk& result, const ScriptCmd_unk* cmd);

    atn::LH_Binary m48[3]; // inferred: script files
    int m60;
    int m64[3];                 // inferred: base address of the events of each block of 10000 ids (one per file)
    const ScriptEventEntry_unk* m70[3]; // inferred: events (id, offset) of each file
    ScriptTree_unk<ScriptEventNode_unk> mEvents; // 0x7C: inferred: offset of the events by id (std::map<int, int>)
    GameScene* mScene; // 0x88: inferred: scene that owns the script (GameScene::m134)
    int m8C; // inferred: a script is running
    ScriptCmd_unk* m90; // inferred: command being run
    ScriptData_unk* m94; // inferred: compiled script of the running event
    CharaTask* m98; // inferred: character that approached; cleared when the approach events are checked (fn_80399148)
    int m9C; // inferred: id of the running event (printed by fn_8039BC6C)
    int mA0;
    int mA4;
    int mA8; // inferred: a message window is open
    ScriptCmd_unk* mAC; // inferred: command after the choice of the message window
    int mB0;
    int mB4;
    int mB8; // inferred: step of the running command
    int mBC;
    int mC0; // inferred: frame counter of the running command
    int mC4; // inferred: flag 0x1000 of the status of the character under control (fn_803A9C40)
    unsigned char mC8[0xD0 - 0xC8];
    int mD0;
    int mD4;
    int mD8;
    int mDC; // inferred: kind 0 of GetChara_unk is the leader
    int mE0; // inferred: 0x24 after an event (fn_803A1DB0)
    CharaTask* mE4; // inferred: character the camera looks at (fn_803A7124, vf10)
    int mE8; // inferred: an event of the event manager is running
    int mEC;
    int mF0;
    ScriptNpcFlag_unk* mF4; // inferred: nearest talk event of the leader (fn_8039AF50)
    int mF8;
    atn::SimpleArray<ScriptNpcFlag_unk> mFC; // inferred: one per EventBox of the scene (fn_8039AB10)
    atn::SimpleArray<atn::ColliBox> m104; // inferred: boxes of the events (destroyed with ColliBox::~ColliBox)
    atn::SimpleArray<ScriptNpcFlag_unk> m10C; // inferred: one per EventSphere of the scene (fn_803AC708)
    atn::SimpleArray<ScriptNpcFlag_unk> m114; // inferred: one per NpcSetPoint of the scene (fn_803957F0)
    atn::SimpleArray<ScriptNpcFlag_unk> m11C; // inferred: one per EnemySetPoint of the scene (fn_803AC978)
    atn::SimpleArray<ScriptNpcFlag_unk> m124; // inferred: one per FriendSetPoint of the scene (fn_803AC978)
    std::vector<ScriptRecord14_unk> m12C; // inferred: records removed by id (fn_803AB37C)
    ScriptTree_unk<ScriptDoneNode_unk> mDone; // 0x138: inferred: finished events (std::map<int, bool>)
    atn::SimpleArray<atn::SimpleVector<int> > m144; // inferred: groups of event boxes (fn_803ACE18)
    atn::SimpleArray<atn::SimpleVector<int> > m14C; // inferred: groups of event spheres (fn_803ACF88)
    ScriptPartsFlag_unk m154[64]; // inferred: draw flags of the map parts by name hash (fn_803A68B8)
    // inferred: log of the events checked for each point of the scene while m37C is set (EventBox, EventSphere,
    // NpcSetPoint, EnemySetPoint, FriendSetPoint)
    atn::SimpleArray<ScriptLog_unk> m354;
    atn::SimpleArray<ScriptLog_unk> m35C;
    atn::SimpleArray<ScriptLog_unk> m364;
    atn::SimpleArray<ScriptLog_unk> m36C;
    atn::SimpleArray<ScriptLog_unk> m374;
    int m37C; // inferred: cleared while a command writes a flag of the field (fn_803A6F90)
    int m380;
    std::vector<std::string> m384; // inferred: size 0x390 (operator new in fn_80393610)
};

extern "C" GameEventScript* fn_80393610(atn::Task* parent, const char* path, int area, int map); // inferred: creates the event script

#endif
