#ifndef ATN_FILELIST_H
#define ATN_FILELIST_H

#include "std/string.h"
#include "std/vector.h"

namespace atn {

class FileList {
public:
    int fn_8006BD78(const char*, ...);
    // inferred: list entry (0x10 bytes)
    struct Entry {
        int m00;
        std::string mName; // 0x04
    };

    FileList(); // 0x8006BBCC
    virtual ~FileList();
    // inferred: name of an entry (weak copy 0x8046D19C, atn/Loader.cpp)
    const char* GetStrings(int i) const { return mEntries[i].mName.c_str(); }
    // codegen: fills the list with the files of `dir` with the extension `ext`; atn::Loader builds
    // the list on the stack (the vtable 0x80777BC0 only has the destructor: no pure virtual)
    int fn_8006C3F0(const char* dir, const char* ext, int flags);
    int fn_8006C300(const char* name, int arg); // inferred: index of `name`, negative if missing

    int m04;
    std::vector<Entry> mEntries; // 0x08
};

// releases a buffer loaded from a file (through the loader unless `own` is set); 0x8006BB6C
void FileFreeBuffer(char* buf, bool own);

} // namespace atn

// inferred: paths and files (free functions of atn/FileList.cpp)
extern "C" {
int fn_8006AA20(const char* name);
std::string& fn_8006AD24(std::string& path, const std::string& ext);
std::string fn_8006AFF8(const std::string& a, const std::string& b);
std::string fn_8006B174(const std::string& path);
std::string fn_8006B2D8(const std::string& path);
void* fn_8006BA8C(const char* path, unsigned long* size, int own); // inferred: loads a file
}

#endif
