#ifndef ATN_NET_PACKETPACK_H
#define ATN_NET_PACKETPACK_H

#include "atn/net/PPDATA.h"
#include "atn/MemoryManager.h"
#include "std/list.h"


namespace atn {
namespace net {

class FuncMessage;
class Crypt;

// inferred: one peer of the session (element of PacketPack::mUsers, 0x920 bytes). Name invented.
struct PPUser_unk {
    // inferred: the id is stored in the body, after the queues are built (0x8050D7EC)
    PPUser_unk(unsigned int id) : mActive(1), mId(-1), m08(0), m0C(0), m10(0) { mId = id; }
    ~PPUser_unk() {
        if (m08 != 0) {
            atn::MemoryManager::Instance()->Free(m08);
            m08 = 0;
        }
        if (m0C != 0) {
            atn::MemoryManager::Instance()->Free(m0C);
            m0C = 0;
        }
    }

    unsigned char mActive; // 0x00
    unsigned int mId;      // 0x04: inferred: aid of the peer
    unsigned short* m08;   // 0x08: inferred: next sequence number per message id
    unsigned short* m0C;   // 0x0C: inferred: last received sequence number per message id
    unsigned int m10;      // 0x10: number of message ids
    PPDATAU mU;            // 0x20
    PPDATAR mR;            // 0x4A0
};

// inferred: the list of peers destroys its nodes in its destructor (std/list.h has no destructor so that the
// other users are not changed); three levels as in the MSL list (destructor of PacketPack, 0x804D14B8, as
// atn/CompositeCache_unk.cpp)
struct PPUserListImp_unk : public std::list<PPUser_unk> {
    PPUserListImp_unk() {
        PPUserListImp_unk* self = this;
        self->mSize = 0;
        std::__list_node_base_unk* tail = &self->mTail;
        tail->mNext = tail;
        tail->mPrev = tail;
    }
    // codegen: std::list::erase of a range with the element destroyed through the iterator (operator*): the
    // registers of the destructors of PacketPack; the generic one of std/list.h goes through the node
    iterator erase(const_iterator first, const_iterator last) {
        if (first != last) {
            std::__list_node_base_unk* lastPrev = last.mNode->mPrev;
            first.mNode->mPrev->mNext = lastPrev->mNext;
            lastPrev->mNext->mPrev = first.mNode->mPrev;
            while (first != last) {
                const_cast<PPUser_unk&>(*first).~PPUser_unk();
                std::__list_node_base_unk* node = first.mNode;
                ++first;
                ::operator delete(node);
                mSize--;
            }
        }
        return iterator(last.mNode);
    }
    ~PPUserListImp_unk() {
        const PPUserListImp_unk& self = *this;
        erase(self.begin(), self.end());
    }
};
struct PPUserListMid_unk : public PPUserListImp_unk {
    ~PPUserListMid_unk() {}
};
struct PPUserList_unk : public PPUserListMid_unk {
    ~PPUserList_unk() {}
};

// inferred: packet packer (atn/PacketPack.cpp, vtable 0x80791718); names invented. The members
// after the virtual functions are defined in atn/PPDATAU.cpp.
class PacketPack {
public:
    void fn_804EE4E0(unsigned int, unsigned short);
    void fn_804EE4E8(unsigned int, unsigned short);
    void fn_804EE4EC(const void*, unsigned short);
    int fn_8050E410(unsigned char**, unsigned int);
    PacketPack() : m10(0) {} // inferred: inlined in MP::Manager2::Manager2
    virtual ~PacketPack();
    // 0x804AE3C4 (weak copy, defined inline in MP/CryptMP.cpp: atn/PPDATAU.cpp calls it without
    // emitting a copy): inferred: end marker id
    virtual int vf0C();
    virtual unsigned char vf10();    // inferred: number of message ids
    virtual unsigned char vf14(int arg);
    virtual FuncMessage* vf18(unsigned char id);

    int fn_8050D7EC(unsigned int id); // inferred: adds (or reactivates) a peer
    int fn_8050DC58(int reliable, int id); // inferred: sends the queues that are due
    void fn_8050DDDC(unsigned int id, int reliable);
    void fn_8050DE34();
    void fn_8050DE5C();
    void fn_8050DEA8(); // inferred: syncs the peers with the connected aids
    int fn_8050E094(int id, int arg, const void* src, int reliable); // inferred: queues a message
    int fn_8050E510(Crypt* crypt);
    void* fn_8050E530(void* data, unsigned int size);
    int fn_8050E598(unsigned int id, const unsigned char* header); // inferred: 1 = old sequence number
    void fn_8050E62C(int ok, const char* fmt, ...); // inferred: assert (empty in release)
    // inferred: shared 4 KB work buffer (lbl_8087F600), allocated on first use; it does not use the
    // packer (defined inline in atn/PacketPack.cpp, where the message handlers read their data)
    inline void* GetWorkBuffer_unk();

    // inferred: marks the peer `id` as gone
    // inferred: the id is read before the end of the list, as with const_iterator (0x8050E048); it only clears the mark
    void __Deactivate_unk(unsigned int id) {
        const std::list<PPUser_unk>& l = mUsers;
        std::list<PPUser_unk>::const_iterator end = l.end();
        for (std::list<PPUser_unk>::const_iterator it = l.begin(); it != end; ++it) {
            if (id == (*it).mId) {
                ((PPUser_unk&)*it).mActive = 0;
                return;
            }
        }
    }

    PPUserList_unk mUsers; // 0x04
    Crypt* m10;
};

} // namespace net
} // namespace atn

// inferred: sets (unless -1) and returns the frame count of the unreliable queues (atn/PPDATAU.cpp)
extern "C" int fn_8050E618(int count);

extern "C" void* lbl_8087F600; // inferred: work buffer of the packets (atn/PacketPack.cpp)

// inferred: name and value of the debug key of the matchmaking (weak objects emitted first by atn/PacketPack.cpp,
// lbl_80791B00 and lbl_8087E160)
inline const char* GetDebugMatchKey_unk() { return "lw_debug"; }
inline int& GetDebugMatchValue_unk() {
    static int sValue = 1;
    return sValue;
}

// inferred: empty object with a destructor, static local of an inline function of the messages (its guard and storage
// are emitted by atn/PacketPack.cpp: lbl_8087F5F8/lbl_8087F5FC)
struct NetMsgStatic_unk {
    ~NetMsgStatic_unk(); // 0x804D8188 (atn/PacketPack.cpp)
    int m00;
};
inline void __NetMsgStatic_unk() {
    static NetMsgStatic_unk s;
    s.m00 = 0;
}

#endif
