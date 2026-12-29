// inferred: reader of XSF files (chunks of {size, type, flags}, "XSF@" magic, byte swapped when the
// magic is "@FSX") and the curves read from them (one MSL std::map<float, key> per channel, laid out
// by hand as in game/GameEventScript.h). Names invented.

#include "std/string.h"
#include "std/tree.h"
#include "std/new.h"

extern "C" int fn_8006969C(); // inferred: nonzero when the data must be byte swapped

#include "atn/XsfCurveSet_unk.h"
#include "atn/XsfFile_unk.h"
#include "std/string_members.h"


// inferred: byte swap written with the rlwimi intrinsic (slwi + three rlwimi in the original)
static inline unsigned int __Swap32_unk(unsigned int x) {
    unsigned int r = x << 24;
    r = __rlwimi(r, x, 8, 24, 31);
    r = __rlwimi(r, x, 24, 16, 23);
    r = __rlwimi(r, x, 8, 8, 15);
    return r;
}

static inline void __SwapInPlace16_unk(unsigned short* p) {
    __sthbrx(*p, p, 0);
}

// codegen: swapped copy of a float into *dst (MWCC turns the store of the expression into stwbrx); called
// through __SwapF_unk (one more inline level gives the schedule of the original)
static inline void __StoreSwappedF_unk(float* dst, float f) {
    unsigned int v = *(unsigned int*)&f;
    v = (v << 24) | (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000);
    *(unsigned int*)dst = v;
}
static inline void __SwapF_unk(float* dst, float f) {
    __StoreSwappedF_unk(dst, f);
}

// inferred: keys of a chunk with the other byte order
extern "C" void fn_805BE8FC(void* self, unsigned int* chunk, XsfCurveSet_unk* curves, int channel) {
    unsigned int count = __Swap32_unk(chunk[0]);
    const unsigned int& size = __Swap32_unk(chunk[1]);
    float* p = (float*)(chunk + 2);
    for (unsigned int i = 0; i < count; i++) {
        float time;
        float value;
        __SwapF_unk(&time, p[0]);
        __SwapF_unk(&value, p[1]);
        if (size > 8) {
            float inX;
            float inY;
            float outX;
            float outY;
            __SwapF_unk(&inX, p[2]);
            __SwapF_unk(&inY, p[3]);
            __SwapF_unk(&outX, p[4]);
            __SwapF_unk(&outY, p[5]);
            curves->fn_805BF4B4(channel, time, value, inX, inY, outX, outY);
        } else {
            curves->fn_805BF590(channel, time, value);
        }
        p = (float*)((char*)p + (size & ~3));
    }
}

// codegen: keys of a chunk
// The step is declared before p but computed after it (registers of count/step and order of p).
extern "C" void fn_805BEA34(void* self, unsigned int* chunk, XsfCurveSet_unk* curves, int channel) {
    unsigned int count = chunk[0];
    unsigned int size = chunk[1];
    unsigned int step;
    float* p = (float*)(chunk + 2);
    step = size & ~3;
    for (unsigned int i = 0; i < count; i++) {
        float time = p[0];
        float value = p[1];
        if (size > 8) {
            curves->fn_805BF4B4(channel, time, value, p[2], p[3], p[4], p[5]);
        } else {
            curves->fn_805BF590(channel, time, value);
        }
        p = (float*)((char*)p + step);
    }
}

// codegen: byte swap as a C expression (the terms in the order of the rlwimi at 0x805BEB98; MWCC stores a
// swapped word with stwbrx)
#define XSF_SWAP32_UNK(x) (((x) << 24) | (((x) >> 8) & 0xFF00) | ((x) >> 24) | (((x) << 8) & 0xFF0000))

// inferred: header of a chunk in the byte order of the machine (name invented)
static inline void SwapHeader_unk(XsfChunk_unk* p) {
    unsigned short* type = &p->mType;
    unsigned short* flags = &p->mFlags;
    unsigned int size = p->mSize;
    unsigned int swapped = XSF_SWAP32_UNK(size);
    p->mSize = swapped;
    __SwapInPlace16_unk(type);
    __SwapInPlace16_unk(flags);
}

static const char sMagic[] = "XSF@";
static const char sMagicSwapped[] = "@FSX";


XsfFile_unk::XsfFile_unk(void* data) {
    mData = (unsigned int*)data;
    m04 = data;
    mValid = 0;
    mSwapped = 0;
    mFirst = 0;
    fn_805BEB54();
}

XsfFile_unk::~XsfFile_unk() {}

// codegen: like fn_805BF660, the original did not go through the IRO optimizer: the result of the swap of a size keeps a
// register of its own (size in r3, addresses in r5 and r4 at 0x805BEBFC-0x805BEC18) and the two magics are swapped
// into r3 and r0 before both copies (0x805BEB98-0x805BEBBC). An alignment attribute on a variable gives that.
void XsfFile_unk::fn_805BEB54() {
    unsigned int magic = *(unsigned int*)sMagic;
    unsigned int swapped = *(unsigned int*)sMagicSwapped;
    unsigned int* data = mData;
    unsigned int value = *data;
    int swap __attribute__((aligned(4))) = fn_8006969C();
    if (swap != 0) {
        unsigned int s;
        unsigned int m;
        m = XSF_SWAP32_UNK(magic);
        s = XSF_SWAP32_UNK(swapped);
        magic = m;
        swapped = s;
    }
    if (value == magic) {
        mValid = 1;
        mSwapped = 0;
    } else if (value == swapped) {
        mValid = 1;
        mSwapped = 1;
        for (XsfChunk_unk* p = (XsfChunk_unk*)(mData + 1); p->mSize != 0;
             p = (XsfChunk_unk*)((char*)p + p->mSize)) {
            SwapHeader_unk(p);
        }
    } else {
        mValid = 0;
    }
    mFirst = (XsfChunk_unk*)(mData + 1);
}


void XsfIter_unk::fn_805BEC68(XsfChunk_unk* p) {
    mChunk = p;
}

int XsfIter_unk::fn_805BEC70() {
    if ((mChunk != 0 ? mChunk->mFlags : 0) & 1) {
        return 1;
    }
    return 0;
}

// inferred: next chunk of the same level
XsfChunk_unk* XsfIter_unk::fn_805BECA0() {
    XsfChunk_unk* p = mChunk;
    if (IsValid(p)) {
        unsigned short type = GetType(p);
        do {
            p = (XsfChunk_unk*)((char*)p + p->mSize);
            if (!IsValid(p)) {
                break;
            }
            if (type == GetType(p)) {
                return p;
            }
            if (type > GetType(p)) {
                break;
            }
        } while (p->mSize != 0);
    }
    return 0;
}

// inferred: first child chunk
XsfChunk_unk* XsfIter_unk::fn_805BED50() {
    XsfChunk_unk* p = mChunk;
    if (IsValid(p)) {
        unsigned int type = GetType(p) + 1;
        do {
            p = (XsfChunk_unk*)((char*)p + p->mSize);
            if (!IsValid(p)) {
                break;
            }
            if (type == GetType(p)) {
                return p;
            }
            if (type > GetType(p)) {
                break;
            }
        } while (p->mSize != 0);
    }
    return 0;
}

// inferred: number of child chunks (the original tests `first` once, before the loop, and walks with a
// running pointer)
int XsfIter_unk::fn_805BEE04() {
    XsfChunk_unk* p;
    XsfChunk_unk* first = mChunk;
    char* cur = (char*)first;
    unsigned int type = GetType(first) + 1;
    int count = 0;
    bool valid = first != 0;
    for (;;) {
        p = (XsfChunk_unk*)(cur + (valid ? first->mSize : 0));
        if (!IsValid(p)) {
            return count;
        }
        if (type > GetType(p)) {
            return count;
        }
        if (type == GetType(p)) {
            count++;
        }
        cur += GetSize(p);
    }
}

XsfCurveSet_unk::XsfCurveSet_unk(const char* name)
    : mLength(0.0f), m04(0.0f), m08(0.0f), m0C(0.0f), mStart(0.0f), mEnd(0.0f), mName(name != 0 ? name : "") {}

XsfCurveSet_unk::~XsfCurveSet_unk() {}

int XsfCurveSet_unk::fn_805BF1E8(int channel) {
    return mChannels[channel].mSize != 0;
}

float XsfCurveSet_unk::fn_805BF204(float time, int channel) {
    return fn_805BF214(time, &mChannels[channel]);
}

// inferred: value of a channel at a time (linear or curve segment between the keys around it)
float XsfCurveSet_unk::fn_805BF214(float time, Channel_unk* channel) {
    if (channel->mSize == 0) {
        return 0.0f;
    }
    if (time < channel->Begin_unk()->mValue.first) {
        return channel->Begin_unk()->mValue.second.mValue;
    }
    XsfKeyNode_unk* next = channel->End_unk();
    XsfKeyNode_unk* node = channel->mRoot;
    while (node != 0) {
        if (!channel->mComp(node->mValue.first, time)) {
            next = node;
            node = node->mLeft;
        } else {
            node = node->mRight;
        }
    }
    if (next == channel->End_unk()) {
        float value = 0.0f;
        for (XsfKeyNode_unk* p = channel->Begin_unk(); p != channel->End_unk(); XsfKeyNode_unk::Next_unk(p)) {
            value = p->mValue.second.mValue;
        }
        return value;
    }
    if (time == next->mValue.first) {
        return next->mValue.second.mValue;
    }
    XsfKeyIter_unk it(next);
    --it;
    XsfKeyNode_unk* prev = it.mNode;
    float t0 = prev->mValue.first;
    float t1 = next->mValue.first;
    float v0 = prev->mValue.second.mValue;
    float v1 = next->mValue.second.mValue;
    if (!prev->mValue.second.mCurve || !next->mValue.second.mCurve) {
        float r = (time - t0) / (t1 - t0);
        return r * (v1 - v0) + v0;
    }
    if (prev->mValue.second.mOutX == 0.0f && prev->mValue.second.mOutY == 0.0f) {
        return v0;
    }
    XsfCurvePoint_unk a(t0, v0, prev->mValue.second.mOutX, prev->mValue.second.mOutY);
    XsfCurvePoint_unk b(t1, v1, next->mValue.second.mInX, next->mValue.second.mInY);
    CurveSegment_unk seg;
    seg.fn_80507790(time, &a.mX, &b.mX, 1);
    return seg.fn_805077F0();
}

void XsfCurveSet_unk::fn_805BF410(float time, float* out, int x, int y, int z) {
    out[0] = fn_805BF214(time, &mChannels[x]);
    out[1] = fn_805BF214(time, &mChannels[y]);
    out[2] = fn_805BF214(time, &mChannels[z]);
}

// codegen: noinline: the original calls it with bl
__declspec(noinline) int XsfCurveSet_unk::fn_805BF4B4(int channel, float time, float v0, float v1, float v2, float v3, float v4) {
    return mChannels[channel].Insert_unk(XsfKeyPair_unk(time, XsfKey_unk(v0, v1, v2, v3, v4, true)));
}

// codegen: noinline: the original calls it with bl
__declspec(noinline) int XsfCurveSet_unk::fn_805BF590(int channel, float time, float value) {
    return mChannels[channel]
        .Insert_unk(XsfKeyPair_unk(time, XsfKey_unk(value, 0.0f, 0.0f, 0.0f, 0.0f, false)));
}

template <class T>
static inline const T& Min_unk(const T& a, const T& b) {
    return b < a ? b : a;
}
template <class T>
static inline const T& Max_unk(const T& a, const T& b) {
    return a < b ? b : a;
}

// codegen: left child read through a reference (fn_805BF660 loads it again after the test; name invented)
static inline XsfKeyNode_unk* const& LeftOf_unk(XsfKeyNode_unk* const& node) {
    return node->mLeft;
}

// inferred: time range of the keys of all the channels
// inferred: the original did not go through the IRO optimizer: it tests size == 0 twice on the same compare
// (0x805BF68C/0x805BF690) and keeps a dead branch behind another (0x805BF70C/0x805BF710). A variable with an
// alignment attribute gives that; which one had it is not known (here `start`, 4 bytes: nothing else changes).
void XsfCurveSet_unk::fn_805BF660() {
    float start __attribute__((aligned(4))) = 3.4028235e38f;
    float end = 1.1754944e-38f;
    for (int i = 0; i < 13; i++) {
        if (mChannels[i].mSize != 0) {
            if (mChannels[i].mSize == 0) {
            } else if (mChannels[i].mSize == 1) {
                XsfKeyIter_unk first(mChannels[i].Begin_unk());
                start = Min_unk((*first).first, start);
                end = Max_unk((*first).first, end);
            } else {
                XsfKeyNode_unk* last = mChannels[i].End_unk();
                XsfKeyIter_unk first(mChannels[i].Begin_unk());
                // inferred: XsfKeyNode_unk::Prev_unk
                if (LeftOf_unk(last) != 0) {
                    last = last->mLeft;
                    XsfKeyNode_unk* right;
                    while ((right = last->mRight) != 0) {
                        last = right;
                    }
                } else {
                    XsfKeyNode_unk* parent;
                    while (last == (parent = last->Parent_unk())->mLeft) {
                        last = parent;
                    }
                    last = parent;
                }
                start = Min_unk((*first).first, start);
                end = Max_unk(last->mValue.first, end);
            }
        }
    }
    mStart = start;
    mEnd = end;
    mLength = mEnd - mStart;
}

template <class Node>
Node* XsfKeyTree_unk<Node>::FindInsertPos_unk(const float& key, Node*& pred, bool& left, bool& leftmost) {
    pred = 0;
    Node* parent = End_unk();
    Node* node = mRoot;
    left = true;
    leftmost = true;
    while (node != 0) {
        parent = node;
        if (mComp(key, node->mValue.first)) {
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
Node* XsfKeyTree_unk<Node>::InsertNode_unk(Node* parent, bool left, bool leftmost, const typename Node::Value& value) {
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
