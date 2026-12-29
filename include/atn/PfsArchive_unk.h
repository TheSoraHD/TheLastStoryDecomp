#ifndef ATN_PFSARCHIVE_UNK_H
#define ATN_PFSARCHIVE_UNK_H

// inferred: pfs archives of the load manager (see src/atn/FileSystem_unk.cpp and src/atn/ResRef_unk.cpp)
#include "atn/LoadManager.h"
#include "atn/LH_Binary.h"
#include <string.h>
#include "atn/ResRef_unk.h"

namespace atn {

class FileList;

// inferred: entry of an archive index (16 bytes): path hash and offset in the data file
struct PfsEntry_unk {
    unsigned int mHash;
    unsigned int mOffset;
    unsigned int mSize;       // 0x08: inferred: size of the file (atn/LoadManager_unk.cpp)
    unsigned int mPackedSize; // 0x0C: inferred: compressed size, 0 when stored
};

// inferred: fixed-size path (cleared by its constructor, copied only from another buffer)
struct PathName_unk {
    PathName_unk() { m[0] = 0; }
    void operator=(const char* src) {
        if (src != m) {
            memcpy(m, src, strlen(src) + 1);
        }
    }
    operator char*() { return m; }
    char m[0x40];
};

// inferred: pfs archive (constructor 0x8046FA18, built by atn::Loader). Name invented.
class PfsArchive_unk {
public:
    PfsArchive_unk(const char* name, const char* index, int flags);
    int fn_8046FBB0(const char* path) const;
    PfsEntry_unk* fn_8046FD1C(int index) const;
    void* fn_8046FD2C(int index);
    int fn_8046FD7C(atn::FileList* out, const char* dir, const char* ext, int flags);
    void fn_80470198();
    void fn_804701F8();
    int fn_80470264();
    int fn_804702BC();

    int mCount;              // 0x00
    PfsEntry_unk* mEntries;  // 0x04
    LH_Binary mIndex;        // 0x08
    LH_Binary mData;         // 0x10
    int m18;
    LH_Binary m1C;           // 0x1C
    int mEntry;              // 0x24: inferred: disc entry of the data file
    unsigned int mHash;      // 0x28
    int mRefCount;           // 0x2C
    PathName_unk mName;      // 0x30
    int m70;                 // 0x70: inferred: data kept in memory (no copy)
    int m74;
    int mIndexLoaded;        // 0x78
};

// inferred: data of a loaded handle
struct PfsHandle_unk : public LoadHandle {
    void* fn_80470564();
};

} // namespace atn


extern "C" atn::PfsArchive_unk* fn_8046EF08(atn::Loader* mgr, const char* name, const char* index,
                                            int flags); // inferred: opens an archive

// inferred: the archive data is loaded (name invented)
static inline int IsLoaded_unk(atn::PfsArchive_unk* archive) {
    int loaded = 0;
    if (archive->mData.fn_80473EFC() == 3 && archive->mData.fn_80470580() != 0) {
        loaded = 1;
    }
    return loaded;
}

#endif
