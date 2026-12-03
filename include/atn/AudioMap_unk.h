#ifndef ATN_AUDIOMAP_UNK_H
#define ATN_AUDIOMAP_UNK_H

#include "std/tree.h"
#include "std/msl_common.h"
#include "std/new.h"

// inferred: std::map of MSL C++ (nodes {left, right, parent, value}); only what this file uses,
// names invented. Extra is the size of the word between the root and the leftmost node (the maps
// of 0x10 bytes have one).
template <class K, class V, int Extra>
class AudioMap_unk {
public:
    struct Value {
        Value() {}
        Value(const K& k, const V& v) : first(k), second(v) {}
        K first;
        V second;
    };
    struct Node {
        Node* mLeft;
        Node* mRight;
        Node* mParent;
        Value mValue;
    };

    AudioMap_unk() : mSize(0), mRoot(0), mLeftmost(end()) {}
    ~AudioMap_unk() {
        if (mRoot != 0) {
            Destroy(mRoot);
        }
    }
    Node* end() { return (Node*)&mRoot; }
    // inferred: MSL __tree::lower_bound, inlined by find (with the result declared before the node)
    Node* lower_bound_unk(const K& key) {
        Node* result = end();
        Node* node = mRoot;
        while (node != 0) {
            if (!(node->mValue.first < key)) {
                result = node;
                node = node->mLeft;
            } else {
                node = node->mRight;
            }
        }
        return result;
    }
    Node* find(const K& key) {
        Node* result = lower_bound_unk(key);
        if (result == end() || key < result->mValue.first) {
            result = end();
        }
        return result;
    }
    void clear() {
        if (mRoot != 0) {
            Destroy(mRoot);
            mSize = 0;
            mRoot = 0;
            mLeftmost = end();
        }
    }
    void Destroy(Node* node);
    static Node* __allocate() {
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
    Node* FindInsertPos(const K& key, Node*& pred, bool& left, bool& leftmost);
    Node* InsertNode(Node* parent, bool left, bool leftmost, const Value& value);
    void insert(const Value& value) {
        Node* pred;
        bool leftmost;
        bool left;
        Node* parent = FindInsertPos(value.first, pred, left, leftmost);
        if (pred == 0 || pred->mValue.first < value.first) {
            InsertNode(parent, left, leftmost, value);
        }
    }
    V& operator[](const K& key) {
        Node* pred;
        bool left;
        bool leftmost;
        Node* parent = FindInsertPos(key, pred, left, leftmost);
        Value* v;
        if (pred == 0 || (v = &pred->mValue, v->first < key)) {
            v = &InsertNode(parent, left, leftmost, Value(key, V()))->mValue;
        }
        return v->second;
    }

    unsigned long mSize;
    Node* mRoot;
    unsigned char mExtra[Extra];
    Node* mLeftmost;
};

template <class K, class V, int Extra>
typename AudioMap_unk<K, V, Extra>::Node* AudioMap_unk<K, V, Extra>::FindInsertPos(const K& key, Node*& pred,
                                                                                   bool& left, bool& leftmost) {
    pred = 0;
    Node* parent = end();
    Node* node = mRoot;
    left = true;
    leftmost = true;
    while (node != 0) {
        parent = node;
        if (key < node->mValue.first) {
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

template <class K, class V, int Extra>
typename AudioMap_unk<K, V, Extra>::Node* AudioMap_unk<K, V, Extra>::InsertNode(Node* parent, bool left,
                                                                                bool leftmost, const Value& value) {
    if (mSize == 0xFFFFFFFF) {
        __msl_error("tree::insert length error");
    }
    NodeHolder_unk holder(&mRoot, __allocate());
    ::new (&holder.mNode->mValue) Value(value);
    Node* node = holder.release();
    node->mRight = 0;
    node->mLeft = 0;
    ::new (&node->mParent) Node*(parent);
    if (left) {
        parent->mLeft = node;
    } else {
        parent->mRight = node;
    }
    mSize++;
    std::__red_black_tree_void::balance_insert((std::__tree_node_base_void*)node, (std::__tree_node_base_void*)mRoot);
    if (leftmost) {
        mLeftmost = node;
    }
    return node;
}

// inferred: release assert of the maps (the expression is evaluated, the result is ignored). It makes the
// recursive Destroy big enough for the inliner to expand two levels, as in the original (without it MWCC
// expands three).
#define AUDIOMAP_ASSERT(x) ((void)(x))

template <class K, class V, int Extra>
void AudioMap_unk<K, V, Extra>::Destroy(Node* node) {
    if (node->mLeft != 0) {
        AUDIOMAP_ASSERT(node->mLeft->mParent == node);
        Destroy(node->mLeft);
    }
    if (node->mRight != 0) {
        AUDIOMAP_ASSERT(node->mRight->mParent == node);
        Destroy(node->mRight);
    }
    delete node;
}

// inferred: the maps without the extra word
template <class K, class V>
class AudioMap_unk<K, V, 0> {
public:
    struct Value {
        K first;
        V second;
    };
    struct Node {
        Node* mLeft;
        Node* mRight;
        Node* mParent;
        Value mValue;
    };

    AudioMap_unk() : mSize(0), mRoot(0), mLeftmost(end()) {}
    ~AudioMap_unk() {
        if (mRoot != 0) {
            Destroy(mRoot);
        }
    }
    Node* end() { return (Node*)&mRoot; }
    // inferred: MSL __tree::lower_bound, inlined by find
    Node* lower_bound_unk(const K& key) {
        Node* result = end();
        Node* node = mRoot;
        while (node != 0) {
            if (!(node->mValue.first < key)) {
                result = node;
                node = node->mLeft;
            } else {
                node = node->mRight;
            }
        }
        return result;
    }
    // inferred: the key is copied to a local (gives the register of the key of fn_80049CDC)
    Node* find(const K& key) {
        K k = key;
        Node* result = lower_bound_unk(k);
        if (result == end() || k < result->mValue.first) {
            result = end();
        }
        return result;
    }
    void clear() {
        if (mRoot != 0) {
            Destroy(mRoot);
            mSize = 0;
            mRoot = 0;
            mLeftmost = end();
        }
    }
    void Destroy(Node* node);

    unsigned long mSize;
    Node* mRoot;
    Node* mLeftmost;
};

template <class K, class V>
void AudioMap_unk<K, V, 0>::Destroy(Node* node) {
    if (node->mLeft != 0) {
        AUDIOMAP_ASSERT(node->mLeft->mParent == node);
        Destroy(node->mLeft);
    }
    if (node->mRight != 0) {
        AUDIOMAP_ASSERT(node->mRight->mParent == node);
        Destroy(node->mRight);
    }
    delete node;
}

// inferred: the maps of the device are destroyed through five nested destructors (~AudioDevice tests
// the address of each map five times before the tree is freed), as the layers of an MSL std::map over
// its tree. Names invented.
template <class K, class V, int N>
struct AudioMapL1_unk : public AudioMap_unk<K, V, N> {
    ~AudioMapL1_unk() {}
};
template <class K, class V, int N>
struct AudioMapL2_unk : public AudioMapL1_unk<K, V, N> {
    ~AudioMapL2_unk() {}
};
template <class K, class V, int N>
struct AudioMapL3_unk : public AudioMapL2_unk<K, V, N> {
    ~AudioMapL3_unk() {}
};
template <class K, class V, int N>
struct AudioMapL4_unk : public AudioMapL3_unk<K, V, N> {
    ~AudioMapL4_unk() {}
};

#endif
