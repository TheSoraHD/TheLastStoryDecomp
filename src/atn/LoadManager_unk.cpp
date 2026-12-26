#include "sdk/dvd.h"
// Asynchronous disc reader of the load manager: requests read in 256 KB chunks by two read slots,
// decompressed while they arrive, and the queue of the loads (atn::Loader::fn_8046C3FC).
// Names invented (the pool only has ".pk").
#include "atn/LoadManager.h"
#include "atn/MemoryManager.h"
#include "atn/LH_Binary.h"
#include "atn/FixedArray.h"
#include "atn/PfsArchive_unk.h"

extern "C" char* strstr(const char* s, const char* sub);
extern "C" int DVDConvertPathToEntrynum(const char* path); // inferred: DVDConvertPathToEntrynum

extern "C" int DVDFastOpen(int entry, DVDFileInfo* file);
extern "C" int DVDClose(DVDFileInfo* file);
extern "C" int DVDReadAsyncPrio(DVDFileInfo* file, void* addr, int length, int offset,
                                void (*callback)(int, DVDFileInfo*), int prio);
extern "C" void DCFlushRangeNoSync(void* addr, unsigned long size);
extern "C" void DCZeroRange(void* addr, unsigned long size);

// inferred: engine memory manager (see atn/DwcAllocator_unk.cpp)

// inferred: decompression (whole buffer, and by parts with the CXUncompContextLZ of the SDK); the length is
// slot->mLength, left in r5 by the comparison before the call
#include "sdk/cx.h"

namespace atn {

// inferred: read of a resource (0x50 bytes)
struct ReadRequest_unk {
    ReadRequest_unk(LoadCore* core)
        : mCore(core), mSize(0), mBuffer(0), mPos(0), mOffset(0), mDone(0), mPackedSize(0),
          m3C(0), m40(0), mUrgent(0) {}
    LoadCore* mCore;           // 0x00
    unsigned int mSize;        // 0x04
    void* mBuffer;             // 0x08
    int m0C;
    unsigned long long mPos;   // 0x10: position of the file on disc
    unsigned int mOffset;      // 0x18: offset in the file
    unsigned int mDone;        // 0x1C: bytes read
    int mPackedSize;           // 0x20: nonzero when compressed
    CXUncompContextLZ mDecoder;      // 0x24
    int m3C;
    int m40;
    int mUrgent;               // 0x44: .pk files are read first
    int mEntry;                // 0x48
};

struct ReadSlot_unk;

// inferred: reader (0x1C bytes, global 0x8087F510)
struct Reader_unk {
    static Reader_unk* Get_unk(); // inferred: creates the reader the first time
    ReadSlot_unk* GetFree_unk();

    std::list<ReadRequest_unk*> mList; // 0x00
    int mActive;                       // 0x0C
    ReadSlot_unk* mSlots;              // 0x10
    int mChunkKB;                      // 0x14
    int m18;
};

// inferred: read slot (0x400B8 bytes): one open file with its requests and a 256 KB buffer
struct ReadSlot_unk {
    ReadSlot_unk();
    void Start_unk(Reader_unk* reader, ReadRequest_unk* req);

    int mState;           // 0x00: 0 free, 1 reading, 2 read
    void* mDst;           // 0x04
    unsigned int mLength; // 0x08
    unsigned int mPos;    // 0x0C
    int mResult;          // 0x10
    DVDFileInfo mFile; // 0x14
    FixedArray_unk<ReadRequest_unk*, 0x10> mRequests; // 0x50
    unsigned char mBuf[0x40020];
    void* mAligned; // 0x400B4
};

} // namespace atn

using namespace atn;

// inferred: the reader, created on first use
extern "C" {
Reader_unk* lbl_8087F510;
}

// inferred: normal member function autoinlined in its two callers; its out-of-line copy is not in
// the DOL (removed by the linker) but it must come first: its "" literals open the file pool
// ("" before ".pk", 0x80755608).
Reader_unk* Reader_unk::Get_unk() {
    if (lbl_8087F510 == 0) {
        void* mem = operator new(sizeof(Reader_unk), (MemoryTag)1, "", "", 0);
        Reader_unk* reader = (Reader_unk*)mem;
        if (reader != 0) {
            reader->mList.mSize = 0;
            std::__list_node_base_unk* tail = &reader->mList.mTail;
            tail->mNext = tail;
            tail->mPrev = tail;
            reader->mActive = 0;
            reader->mChunkKB = 0x100;
            reader->m18 = 0x40;
            reader->mSlots = new ((MemoryTag)2, "", "", 0) ReadSlot_unk[2];
        }
        lbl_8087F510 = reader;
    }
    return lbl_8087F510;
}

ReadSlot_unk::ReadSlot_unk() {
    mState = 0;
    mDst = 0;
    mLength = 0;
    mPos = 0;
    mResult = 0;
    mRequests.mSize = 0;
    mAligned = (void*)(((unsigned int)mBuf + 0x1F) & ~0x1F);
}

extern "C" void fn_8046BBE0(int result, DVDFileInfo* file) {
    ((ReadSlot_unk*)file->block.userData)->mState = 2;
}

extern "C" void fn_8046BF88(Reader_unk* reader);

inline void ReadSlot_unk::Start_unk(Reader_unk* reader, ReadRequest_unk* req) {
    unsigned int length;
    void* dst;
    if (req->mPackedSize != 0) {
        dst = mAligned;
    } else {
        dst = (char*)req->mBuffer + req->mDone;
    }
    if (req->mPackedSize > 0) {
        length = reader->mChunkKB << 10;
        length = req->mPackedSize - req->mDone < length ? req->mPackedSize - req->mDone : length;
    } else {
        length = req->mSize - req->mDone;
    }
    unsigned int pos = req->mOffset + req->mDone;
    mState = 1;
    mLength = length;
    mDst = dst;
    mPos = pos;
    mResult = 0;
    DVDFastOpen(mRequests[0]->mEntry, &mFile);
    mFile.block.userData = this;
    if (DVDReadAsyncPrio(&mFile, mDst, (mLength + 0x1F) & ~0x1F, mPos, fn_8046BBE0, 2) == 0) {
        req->mCore->fn_80473104(4);
        delete req;
        mState = 0;
        mDst = 0;
        DVDClose(&mFile);
        reader->mActive--;
    }
}

template <class T, int N>
inline void Remove_unk(FixedArray_unk<T, N>& a, T* pos) {
    for (int i = pos - &a[0]; i < a.mSize - 1; i++) {
        a[i] = a[i + 1];
    }
    a.mSize--;
}

// inferred: slot->mLength stays in r5 after the first comparison because it is the third argument
// of CXReadUncompLZ (SDK: CXReadUncompLZ(context, data, len))
extern "C" void fn_8046BBF0(Reader_unk* reader, ReadSlot_unk* slot) {
    ReadRequest_unk** it = &slot->mRequests[0];
    while (it != &slot->mRequests[slot->mRequests.mSize]) {
        ReadRequest_unk* req = *it;
        void* src = slot->mDst;
        int done;
        if (req->mPackedSize != 0) {
            if (slot->mResult != -3) {
                if (slot->mLength >= req->mPackedSize && req->mDone == 0) {
                    CXUncompressAny(src, req->mBuffer);
                } else {
                    CXReadUncompLZ(&req->mDecoder, src, slot->mLength);
                }
            }
            unsigned int n = slot->mLength;
            if (req->mPackedSize < n) {
                n = req->mPackedSize;
            }
            req->mDone += n;
            done = req->mDone >= req->mPackedSize;
            if (done && req->mPackedSize != 0) {
                DCFlushRangeNoSync(req->mBuffer, req->mSize);
            }
        } else {
            unsigned int n = slot->mLength;
            if (req->mSize < n) {
                n = req->mSize;
            }
            req->mDone += n;
            done = req->mDone == req->mSize;
        }
        if (done) {
            Remove_unk(slot->mRequests, it);
            int result = slot->mResult;
            ((char*)req->mBuffer)[req->mSize] = 0;
            if (result == -3) {
                req->mCore->fn_80473104(3);
            } else if (result < 0) {
                req->mCore->fn_80473104(4);
            } else {
                req->mCore->fn_80473104(2);
            }
            delete req;
        } else {
            it++;
        }
    }
    if (slot->mRequests.size() == 0) {
        slot->mState = 0;
        slot->mDst = 0;
        DVDClose(&slot->mFile);
        reader->mActive--;
        fn_8046BF88(reader);
    } else {
        slot->Start_unk(reader, slot->mRequests[0]);
    }
}

// inferred: comparison of two iterators taken by value (end in r0 at 0x8046BEE8)
template <class A, class B>
static inline bool IterNe_unk(A a, B b) {
    return a.mNode != b.mNode;
}

// inferred: next request: the first urgent one, else the one nearest the start of the disc
extern "C" std::list<ReadRequest_unk*>::const_iterator fn_8046BEE4(Reader_unk* reader) {
    ReadRequest_unk* req;
    std::list<ReadRequest_unk*>::const_iterator best = reader->mList.begin();
    std::list<ReadRequest_unk*>::iterator it(reader->mList.begin());
    unsigned long long bestPos = (*best)->mPos + (*best)->mOffset;
    for (++it; IterNe_unk(it, reader->mList.end()); ++it) {
        req = *it;
        unsigned long long pos = req->mPos + req->mOffset;
        if (req->mUrgent != 0) {
            best = it;
            return best;
        }
        if (pos < bestPos && req->mCore != 0 && req->mCore->mRefCount > 0) {
            best = it;
            bestPos = pos;
        }
    }
    return best;
}

inline ReadSlot_unk* Reader_unk::GetFree_unk() {
    for (int i = 0; i < 2; i++) {
        if (mSlots[i].mState == 0) {
            mActive++;
            return &mSlots[i];
        }
    }
    return 0;
}

// inferred: position of an iterator in an enum. The original loads the position twice from the stack (0x8046BFBC in r3 for the
// erase, 0x8046BFC0 in r5 for the request): MWCC joins both loads unless one of them goes through a variable that it
// does not propagate and the other has the type of the node
enum NodePos_unk { kNodePosNone_unk = 0, kNodePosMax_unk = 0x7fffffff };
static inline NodePos_unk PosOf_unk(const std::list<ReadRequest_unk*>::const_iterator& it) {
    NodePos_unk pos = (NodePos_unk)(int)it.mNode;
    return pos;
}

// The erase is list::erase(const_iterator).
extern "C" void fn_8046BF88(Reader_unk* reader) {
    while (reader->mList.size() != 0) {
        std::list<ReadRequest_unk*>::const_iterator it = fn_8046BEE4(reader);
        ReadRequest_unk* req = ((std::__list_node_unk<ReadRequest_unk*>*&)it.mNode)->mData;
        reader->mList.erase(std::list<ReadRequest_unk*>::const_iterator((std::__list_node_base_unk*)(int)PosOf_unk(it)));
        LoadCore* core = req->mCore;
        if (core->mRefCount == 0 && strstr(core->mPath, ".pk") == 0) {
            core->m05 = 1;
            ((char*)req->mBuffer)[req->mSize] = 0;
            req->mCore->fn_80473104(3);
            delete req;
            continue;
        }
        ReadSlot_unk* slot = reader->GetFree_unk();
        slot->mRequests.push_back(req);
        slot->Start_unk(reader, req);
        return;
    }
}

// inferred: hands the slots already read over to fn_8046BBF0 (own inline: registers of the loop)
static inline void Update_unk(Reader_unk* reader) {
    for (int i = 0; i < 2; i++) {
        if (reader->mSlots[i].mState == 2) {
            fn_8046BBF0(reader, &reader->mSlots[i]);
        }
    }
}

extern "C" void fn_8046C1C8() {
    Update_unk(Reader_unk::Get_unk());
}

void Loader::fn_8046C2D4(PfsArchive_unk* archive, LoadCore* core, const char* path, int index) {
    archive->fn_8046FD1C(index);
    unsigned int size = archive->fn_8046FD1C(index)->mSize;
    unsigned int packed = archive->fn_8046FD1C(index)->mPackedSize;
    unsigned int alloc = (size + 0x20) & ~0x1F;
    void* buf = 0;
    if (archive->m70 == 0) {
        buf = atn::MemoryManager::Instance()->AllocFromMem2(alloc, 0x20, (MemoryTag)2, "", "", 0, 0);
    }
    void* src = archive->fn_8046FD2C(index);
    if (packed != 0) {
        CXUncompressAny(src, buf);
        DCFlushRangeNoSync(buf, alloc);
    } else if (archive->m70 == 0) {
        memcpy(buf, src, size);
    } else {
        buf = src;
    }
    if (archive->m70 == 0) {
        ((char*)buf)[size] = 0;
    }
    core->m54 = buf;
    core->m50 = (void*)size;
    core->fn_80473104(2);
    if (archive->m70 != 0) {
        core->m58 = (int)archive;
    }
}

// inferred: looks for `path` in the mounted archives
inline void FindMounted_unk(Loader* mgr, const char* path, ReadRequest_unk* req, int& index,
                            unsigned int& offset, unsigned int& size, unsigned int& packed,
                            unsigned long long& pos) {
    for (std::list<PfsArchive_unk*>::iterator it(mgr->mMounted.begin()); IterNe_unk(it, ((const std::list<PfsArchive_unk*>&)mgr->mMounted).end()); ++it) {
        index = (*it)->fn_8046FBB0(path);
        if (index != -1) {
            req->mEntry = (*it)->mEntry;
            offset = (*it)->fn_8046FD1C(index)->mOffset;
            size = (*it)->fn_8046FD1C(index)->mSize;
            packed = (*it)->fn_8046FD1C(index)->mPackedSize;
            DVDFileInfo file;
            DVDFastOpen(req->mEntry, &file);
            pos = (unsigned long long)file.offset << 2;
            DVDClose(&file);
            break;
        }
    }
}

// inferred: position and size of a file on disc
inline void GetFileInfo_unk(int entry, unsigned long long& pos, unsigned int& size) {
    DVDFileInfo file;
    DVDFastOpen(entry, &file);
    pos = (unsigned long long)file.offset << 2;
    size = file.size;
    DVDClose(&file);
}

// inferred: the archive data is loaded
static inline int IsLoaded_unk(PfsArchive_unk* archive) {
    int loaded = 0;
    if (archive->mData.fn_80473EFC() == 3 && archive->mData.fn_80470580() != 0) {
        loaded = 1;
    }
    return loaded;
}

// The second "Memory allocation failure" (std::list<ReadRequest_unk*>) is the weak string of an
// earlier file in the original (0x80779810, shared by the LH_* lists): the list holds the same
// type as those (probably std::list<LoadCore*> or a void* list), not reconstructed.
int Loader::fn_8046C3FC(LoadCore* core) {
    int index = -1;
    const char* path = core->mPath;
    ReadRequest_unk* req;
    unsigned int size = 0;
    unsigned int packed = 0;
    unsigned int offset = 0;
    unsigned long long pos = 0;
    int search = 1;
    if (m3ED8 != 0 && DVDConvertPathToEntrynum(path) >= 0) {
        search = 0;
    }
    if (search) {
        for (std::list<PfsArchive_unk*>::iterator it(mArchives.begin()); IterNe_unk(it, ((const std::list<PfsArchive_unk*>&)mArchives).end()); ++it) {
            int i = (*it)->fn_8046FBB0(path);
            if (i != -1) {
                if (!IsLoaded_unk(*it)) {
                    if ((*it)->fn_80470264() == 0) {
                        continue;
                    }
                    mPending.insert(((const std::list<PendingLoad_unk>&)mPending).begin(), PendingLoad_unk(*it, core, path, i));
                    return 1;
                }
                fn_8046C2D4(*it, core, path, i);
                return 1;
            }
        }
    }
    req = new ((MemoryTag)2, "", "", 0) ReadRequest_unk(core);
    if (m3ED8 == 0) {
        FindMounted_unk(this, path, req, index, offset, size, packed, pos);
    }
    if (index == -1) {
        req->mEntry = DVDConvertPathToEntrynum(path);
        if (req->mEntry == -1) {
            if (m3ED8 != 0) {
                FindMounted_unk(this, path, req, index, offset, size, packed, pos);
            }
            if (index == -1) {
                delete req;
                return 0;
            }
        }
        if (index == -1) {
            GetFileInfo_unk(req->mEntry, pos, size);
        }
    }
    req->mOffset = offset;
    req->mPackedSize = packed;
    unsigned int alloc = (size + 0x20) & ~0x1F;
    req->mUrgent = strstr(path, ".pk") != 0;
    req->mBuffer = atn::MemoryManager::Instance()->AllocFromMem2(alloc, 0x20, (MemoryTag)2, "", "", 0, 1);
    if (req->mBuffer == 0) {
        delete req;
        return 0;
    }
    DCZeroRange(req->mBuffer, alloc);
    req->mSize = size;
    req->mPos = pos;
    core->m54 = req->mBuffer;
    core->m50 = (void*)size;
    if (req->mPackedSize != 0) {
        CXInitUncompContextLZ(&req->mDecoder, req->mBuffer);
    }
    Reader_unk* reader = Reader_unk::Get_unk();
    if (reader->mActive < 2) {
        ReadSlot_unk* slot = reader->GetFree_unk();
        slot->mRequests.push_back(req);
        slot->Start_unk(reader, req);
    } else {
        reader->mList.insert(((const std::list<ReadRequest_unk*>&)reader->mList).end(), req);
    }
    return 1;
}
