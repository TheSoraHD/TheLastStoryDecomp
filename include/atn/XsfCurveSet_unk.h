#ifndef ATN_XSFCURVESET_UNK_H
#define ATN_XSFCURVESET_UNK_H

// inferred: curve set of an XSF file (src/atn/XsfParser_unk.cpp): duration, a vector copied from the chunk
// header, the time range of the keys, the name and 13 channels of keys (one MSL std::map<float, key> each,
// laid out by hand). Names invented.

#include "std/string.h"
#include "std/tree.h"
#include "std/new.h"
#include "math/Vec.h" // atn::Vector3 (fn_8052C688, fn_8052C6A4)

// inferred: segment of a game curve built from two keys (defined in atn/Bezier_unk.cpp)
struct CurveSegment_unk {
    void fn_80507790(float, const float*, const float*, unsigned char);
    float fn_805077F0();

    float mX[4];
    float mY[4];
    float mTime;           // 0x20
    unsigned char mBezier; // 0x24
};

// inferred: point of a curve segment: key time and value, tangent (x, y)
struct XsfCurvePoint_unk {
    XsfCurvePoint_unk(float x, float y, float tx, float ty) : mX(x), mY(y), mTX(tx), mTY(ty) {}
    float mX;
    float mY;
    float mTX;
    float mTY;
};

// inferred: key of a curve: value, tangent in (x, y), tangent out (x, y) and whether the segment is
// a curve (else linear)
struct XsfKey_unk {
    XsfKey_unk(float value, float inX, float inY, float outX, float outY, bool curve)
        : mValue(value), mInX(inX), mInY(inY), mOutX(outX), mOutY(outY), mCurve(curve) {}
    float mValue; // 0x00
    float mInX;   // 0x04
    float mInY;   // 0x08
    float mOutX;  // 0x0C
    float mOutY;  // 0x10
    bool mCurve;  // 0x14
};

// inferred: std::pair<const float, XsfKey_unk>
struct XsfKeyPair_unk {
    XsfKeyPair_unk(const float& time, const XsfKey_unk& key) : first(time), second(key) {}
    const float first;
    XsfKey_unk second;
};

// inferred: node of the map of keys
struct XsfKeyNode_unk {
    typedef XsfKeyPair_unk Value;
    XsfKeyNode_unk* mLeft;
    XsfKeyNode_unk* mRight;
    __msl_size_t mParent; // bit 0: red (a word as wide as a pointer, as std::__tree_node_base)
    XsfKeyPair_unk mValue; // 0x0C

    XsfKeyNode_unk* Parent_unk() const { return (XsfKeyNode_unk*)(mParent & ~1); }
    // inferred: iterator increment / decrement of the MSL tree, in place
    static void Next_unk(XsfKeyNode_unk*& node) {
        if (node->mRight != 0) {
            XsfKeyNode_unk* n = node->mRight;
            while (n->mLeft != 0) {
                n = n->mLeft;
            }
            node = n;
        } else {
            while (node != node->Parent_unk()->mLeft) {
                node = node->Parent_unk();
            }
            node = node->Parent_unk();
        }
    }
    static void Prev_unk(XsfKeyNode_unk*& node) {
        if (node->mLeft != 0) {
            XsfKeyNode_unk* n = node->mLeft;
            while (n->mRight != 0) {
                n = n->mRight;
            }
            node = n;
        } else {
            while (node == node->Parent_unk()->mLeft) {
                node = node->Parent_unk();
            }
            node = node->Parent_unk();
        }
    }
};

// inferred: iterator of the map
struct XsfKeyIter_unk {
    XsfKeyIter_unk(XsfKeyNode_unk* node) : mNode(node) {}
    XsfKeyIter_unk& operator--() {
        XsfKeyNode_unk::Prev_unk(mNode);
        return *this;
    }
    XsfKeyPair_unk& operator*() const { return mNode->mValue; }
    XsfKeyNode_unk* mNode;
};

// inferred: result of an insert (std::pair<iterator, bool>)
struct XsfInsert_unk {
    XsfInsert_unk(XsfKeyNode_unk* const& node, const bool& done) : first(node), second(done) {}
    XsfKeyNode_unk* first;
    bool second;
};

// inferred: the MSL red-black tree of std::map<float, XsfKey_unk>: size, root (the end node is at
// &mRoot), the compare object and the first node. Names invented.
template <class Node>
struct XsfKeyTree_unk {
    XsfKeyTree_unk() : mSize(0), mRoot(0), mFirst(End_unk()) {}
    ~XsfKeyTree_unk() {
        if (mRoot != 0) {
            Destroy_unk(mRoot);
        }
    }
    Node* End_unk() { return (Node*)&mRoot; }
    Node* Begin_unk() { return mFirst; }
    // inferred: last node (std::map::rbegin)
    Node* Last_unk() {
        if (mSize == 0) {
            return End_unk();
        }
        if (mSize == 1) {
            return mFirst;
        }
        XsfKeyIter_unk it(End_unk());
        --it;
        return it.mNode;
    }
    // inferred: declared in the order of their weak copies (0x805BF794, 0x805BF8F4, 0x805BFA54)
    Node* InsertNode_unk(Node* parent, bool left, bool leftmost, const typename Node::Value& value);
    void Destroy_unk(Node*);
    Node* FindInsertPos_unk(const float& key, Node*& pred, bool& left, bool& leftmost);
    static Node* Allocate_unk() {
        Node* p = (Node*)::operator new(sizeof(Node));
        if (p == 0) {
            __msl_error("Memory allocation failure");
        }
        return p;
    }
    // inferred: frees the node if the construction does not finish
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
    bool Insert_unk(const typename Node::Value& value) {
        Node* pred;
        bool leftmost;
        bool left;
        Node* parent = FindInsertPos_unk(value.first, pred, left, leftmost);
        if (pred == 0 || mComp(pred->mValue.first, value.first)) {
            return XsfInsert_unk(InsertNode_unk(parent, left, leftmost, value), true).second;
        }
        return XsfInsert_unk(pred, false).second;
    }

    unsigned int mSize;
    Node* mRoot;
    // inferred: std::less<float>
    struct Less_unk {
        bool operator()(const float& a, const float& b) const { return a < b; }
    } mComp; // 0x08
    Node* mFirst;             // 0x0C
};

template <class Node>
void XsfKeyTree_unk<Node>::Destroy_unk(Node* node) {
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

// inferred: the layers of std::map over the tree (the destructor tests the object five times)
template <class Node>
struct XsfKeyTreeL4_unk : public XsfKeyTree_unk<Node> {
    ~XsfKeyTreeL4_unk() {}
};
template <class Node>
struct XsfKeyTreeL3_unk : public XsfKeyTreeL4_unk<Node> {
    ~XsfKeyTreeL3_unk() {}
};
template <class Node>
struct XsfKeyTreeL2_unk : public XsfKeyTreeL3_unk<Node> {
    ~XsfKeyTreeL2_unk() {}
};
template <class Node>
struct XsfKeyMap_unk : public XsfKeyTreeL2_unk<Node> {
    ~XsfKeyMap_unk() {}
};

// inferred: curve set: duration, a vector copied from the chunk header, the time range of the keys,
// the name and 13 channels of keys
struct XsfCurveSet_unk {
    // inferred: weak copy 0x8052C6A4
    atn::Vector3 fn_8052C6A4(float time) {
        atn::Vector3 v;
        fn_805BF410(time, &v.x, 7, 8, 9);
        return v;
    }
    // inferred: weak copy 0x8052C688
    atn::Vector3 fn_8052C688(float time) {
        atn::Vector3 v;
        fn_805BF410(time, &v.x, 1, 2, 3);
        return v;
    }
    float fn_8052DECC() { return mEnd; } // inferred: weak copy 0x8052DECC
    typedef XsfKeyMap_unk<XsfKeyNode_unk> Channel_unk;

    XsfCurveSet_unk(const char* name);
    ~XsfCurveSet_unk();
    int fn_805BF1E8(int channel);
    float fn_805BF204(float time, int channel);
    float fn_805BF214(float time, Channel_unk* channel);
    void fn_805BF410(float time, float* out, int x, int y, int z);
    int fn_805BF4B4(int channel, float time, float v0, float v1, float v2, float v3, float v4);
    int fn_805BF590(int channel, float time, float value);
    void fn_805BF660();

    float mLength; // 0x00
    float m04;     // 0x04: inferred: vector copied from the chunk header by atn/Xsca_unk
    float m08;
    float m0C;
    float mStart;  // 0x10
    float mEnd;    // 0x14
    std::string mName;          // 0x18
    Channel_unk mChannels[13];  // 0x24
};

// inferred: keys of a chunk (atn/XsfParser_unk.cpp), with the other byte order and with the native one
extern "C" void fn_805BE8FC(void* self, unsigned int* chunk, XsfCurveSet_unk* curves, int channel);
extern "C" void fn_805BEA34(void* self, unsigned int* chunk, XsfCurveSet_unk* curves, int channel);

#endif
