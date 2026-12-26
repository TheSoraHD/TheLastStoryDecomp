#include "atn/Csv.h"
#include "atn/Memory.h"
#include "atn/Array_unk.h"
#include "std/string.h"
#include "std/string_members.h"
#include "std/new.h"
#include "std/tree.h"
#include "atn/AudioMap_unk.h"

// The real file reads /boot/voice_table.csv: per character id, 43 voice names and 8 parameters.

extern "C" int strcmp(const char* a, const char* b);
extern "C" int atoi(const char* s);
extern "C" int rand();
extern "C" int sprintf(char* s, const char* format, ...);
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash

// inferred: resource manager (lbl_8087F518): loads a whole file / releases it
namespace atn {
class Loader;
}
#include "atn/LoadManager.h"

static const char sFileNameStr[] = "/boot/voice_table.csv";
static const char* const sFileName = sFileNameStr; // inferred: .rodata array + .sdata2 pointer

namespace atn {

// inferred: pointer to a string owned elsewhere (see atn/ptr_string_base_wchar_t_0.cpp)
template <class T, int N>
class ptr_string_base {
public:
    ptr_string_base() : mPtr(0) {}
    virtual ~ptr_string_base() {}
    const T* c_str() const { return mPtr != 0 ? mPtr : &sEmpty_unk; }

    T* mPtr;
    static const T sEmpty_unk; // inferred: the empty string is a 4-byte .sdata2 object (0x80882FEC)
};

template <class T, int N>
const T ptr_string_base<T, N>::sEmpty_unk = 0;

} // namespace atn

// inferred: one line of the voice table (0x17C bytes; names invented)
struct VoiceEntry_unk {
    const char* fn_8021FD7C(int kind) const;
    int fn_8021FFB0(int i) const;

    int mId;                                      // 0x000
    atn::ptr_string_base<char, 0> mNames[0x2B];   // 0x004
    int mParams[8];                               // 0x15C
};

// inferred: .sbss of this unit
extern "C" {
VoiceEntry_unk* lbl_8087F350; // inferred: entries
int lbl_8087F354;             // inferred: number of entries
char* lbl_8087F358;           // inferred: buffer with all the names
}


// inferred: the name map of the voice table: the std::map<unsigned int, const char*> of
// atn/AudioMap_unk.h with the insert of MSL (only this file inserts in a map of this type; the
// original emits InsertNode and FindInsertPos here). Names invented.
template <class K, class V>
class VoiceNameMap_unk : public AudioMapL3_unk<K, V, 0> {
public:
    typedef typename AudioMap_unk<K, V, 0>::Node Node;
    typedef typename AudioMap_unk<K, V, 0>::Value Value;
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
    // inferred: std::pair<iterator, bool> of insert (the bool bound to a const reference: true and false are read from
    // .sdata, 0x8021F904). With a destructor: the original keeps the stores of the result, which nobody reads
    struct InsertResult_unk {
        InsertResult_unk(Node* const& f, const bool& s) : first(f), second(s) {}
        ~InsertResult_unk() {}
        Node* first;
        bool second;
    };
    Node* FindInsertPos(const K& key, Node*& pred, bool& left, bool& leftmost);
    Node* InsertNode(Node* parent, bool left, bool leftmost, const Value& value);
    InsertResult_unk insert(const Value& value) {
        Node* pred;
        bool leftmost;
        bool left;
        Node* parent = FindInsertPos(value.first, pred, left, leftmost);
        if (pred == 0 || pred->mValue.first < value.first) {
            return InsertResult_unk(InsertNode(parent, left, leftmost, value), true);
        }
        return InsertResult_unk(pred, false);
    }

};

// inferred: id of a row of the table: "xx1_2_3" gives 123 (the first two characters are a prefix). Here the original keeps the text in a register (r21, 0x8021F738), before its
// length (r18), and fn_8021FC00 computes name + 2 each time (0x8021FC44, 0x8021FC78)
static int ParseRowId_unk(const char* name) {
    if (name == 0 || strlen(name) <= 2) {
        return -1;
    }
    // inferred: a struct of one field (with a plain local the two registers are swapped)
    struct {
        const char* v;
    } p;
    p.v = name + 2;
    std::string s(p.v);
    for (;;) {
        std::string::size_type pos = s.find("_");
        if (pos == std::string::npos) {
            break;
        }
        s.erase(pos, 1);
    }
    return atoi(s.c_str());
}

// The locals are declared in the order of the registers of the original (r25-r18).
extern "C" void fn_8021F47C() {
    int index;
    const char* name1;
    int pos;
    const char* name2;
    int i1;
    int total = 0;
    void* data;
    VoiceEntry_unk* entry;
    atn::Csv csv;
    if (lbl_8087F350 == 0) {
        unsigned long size;
        data = lbl_8087F518->fn_8046DC5C(sFileName, &size, 0x20);
        atn::SimpleVector<unsigned int> seen;
        VoiceNameMap_unk<unsigned int, const char*> names;
        csv.SetData((const char*)data, size);
        while (csv.fn_8005BBF8() != 0) {
            const char* field = csv.fn_8005B9CC();
            if (field[0] == ';' || field[0] == '#') {
                continue;
            }
            if (strcmp(field, "") != 0) {
                continue;
            }
            if (strcmp(csv.fn_8005B9CC(), "") == 0) {
                continue;
            }
            for (i1 = 0; i1 < 0x2B; i1++) {
                name1 = csv.fn_8005B9CC();
                bool found = false;
                for (unsigned int j = 0; j < seen.mSize; j++) {
                    if (seen[j] == fn_800DC6B4(name1)) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    total += strlen(name1) + 1;
                }
            }
            lbl_8087F354++;
        }
        lbl_8087F350 = new ((MemoryTag)1, "", "", 0) VoiceEntry_unk[lbl_8087F354];
        lbl_8087F358 = new ((MemoryTag)1, "", "", 0) char[total];
        pos = 0;
        csv.SetData((const char*)data, size);
        index = 0;
        while (csv.fn_8005BBF8() != 0) {
            const char* field = csv.fn_8005B9CC();
            if (field[0] == ';' || field[0] == '#') {
                continue;
            }
            if (strcmp(field, "") != 0) {
                continue;
            }
            const char* idName = csv.fn_8005B9CC();
            if (strcmp(idName, "") == 0) {
                continue;
            }
            entry = &lbl_8087F350[index];
            entry->mId = ParseRowId_unk(idName);
            csv.fn_8005B9CC(); // inferred: a column that is not used
            for (int i = 0; i < 0x2B; i++) {
                name2 = csv.fn_8005B9CC();
                const unsigned int& hash = fn_800DC6B4(name2);
                VoiceNameMap_unk<unsigned int, const char*>::Node* it = names.find(hash);
                if (it == names.end()) {
                    sprintf(lbl_8087F358 + pos, "%s\0", name2);
                    entry->mNames[i].mPtr = lbl_8087F358 + pos;
                    VoiceNameMap_unk<unsigned int, const char*>::Value value;
                    value.first = hash;
                    value.second = lbl_8087F358 + pos;
                    VoiceNameMap_unk<unsigned int, const char*>::InsertResult_unk res = names.insert(value);
                    pos += strlen(name2) + 1;
                } else {
                    entry->mNames[i].mPtr = (char*)it->mValue.second;
                }
            }
            for (int i = 0; i < 8; i++) {
                entry->mParams[i] = atoi(csv.fn_8005B9CC());
            }
            index++;
        }
        lbl_8087F518->fn_8046DD20(data);
    }
}

// inferred: parses "xx1_2_3" into 123 (the first two characters are a prefix)
static int ParseId_unk(const char* name) {
    if (name == 0 || strlen(name) <= 2) {
        return -1;
    }
    std::string s(name + 2);
    for (;;) {
        std::string::size_type pos = s.find("_");
        if (pos == std::string::npos) {
            break;
        }
        s.erase(pos, 1);
    }
    return atoi(s.c_str());
}

extern "C" VoiceEntry_unk* fn_8021FC00(const char* name) {
    int id = ParseId_unk(name);
    for (int i = 0; i < lbl_8087F354; i++) {
        if (id == lbl_8087F350[i].mId) {
            return &lbl_8087F350[i];
        }
    }
    return 0;
}

const char* VoiceEntry_unk::fn_8021FD7C(int kind) const {
    // note: written `0x2B <= kind`; with `kind >= 0x2B` MWCC merges both tests into one cmplwi
    if (kind < 0 || 0x2B <= kind) {
        return 0;
    }
    switch (kind) {
    case 0:
    case 1:
        kind = rand() % 2;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        kind = rand() % 4 + 2;
        break;
    case 6:
    case 7:
        kind = rand() % 2 + 6;
        break;
    case 8:
    case 9:
        kind = rand() % 2 + 8;
        break;
    case 10:
    case 11:
        kind = rand() % 2 + 10;
        break;
    case 12:
    case 13:
        kind = rand() % 2 + 12;
        break;
    case 19:
    case 20:
        kind = rand() % 2 + 19;
        break;
    case 21:
    case 22:
    case 23:
    case 24:
        kind = rand() % 4 + 21;
        break;
    case 25:
    case 26:
        kind = rand() % 2 + 25;
        break;
    case 28:
    case 29:
        kind = rand() % 2 + 28;
        break;
    case 30:
    case 31:
        kind = rand() % 2 + 30;
        break;
    case 32:
    case 33:
    case 34:
    case 35:
        kind = rand() % 4 + 32;
        break;
    case 38:
    case 39:
        kind = rand() % 2 + 38;
        break;
    case 40:
    case 41:
        kind = rand() % 2 + 40;
        break;
    }
    if (strlen(mNames[kind].c_str()) == 0) {
        return 0;
    }
    return mNames[kind].c_str();
}

int VoiceEntry_unk::fn_8021FFB0(int i) const {
    if (i < 0 || 8 <= i) {
        return 0;
    }
    return mParams[i];
}

template <class K, class V>
typename VoiceNameMap_unk<K, V>::Node* VoiceNameMap_unk<K, V>::InsertNode(Node* parent, bool left, bool leftmost, const Value& value) {
    if (this->mSize == 0xFFFFFFFF) {
        __msl_error("tree::insert length error");
    }
    NodeHolder_unk holder(&this->mRoot, __allocate());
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
    this->mSize++;
    std::__red_black_tree_void::balance_insert((std::__tree_node_base_void*)node, (std::__tree_node_base_void*)this->mRoot);
    if (leftmost) {
        this->mLeftmost = node;
    }
    return node;
}

template <class K, class V>
typename VoiceNameMap_unk<K, V>::Node* VoiceNameMap_unk<K, V>::FindInsertPos(const K& key, Node*& pred, bool& left, bool& leftmost) {
    pred = 0;
    Node* parent = this->end();
    Node* node = this->mRoot;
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

// inferred: explicit instantiation: "tree::insert length error" goes before the strings of std::string in the pool
template VoiceNameMap_unk<unsigned int, const char*>::Node* VoiceNameMap_unk<unsigned int, const char*>::InsertNode(
    Node* parent, bool left, bool leftmost, const Value& value);

// inferred: explicit instantiation: the string of reserve() goes before the ones of do_replace() in the pool
template void std::basic_string<char>::reserve(std::basic_string<char>::size_type);
