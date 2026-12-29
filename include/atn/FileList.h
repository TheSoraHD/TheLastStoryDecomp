#ifndef ATN_FILELIST_H
#define ATN_FILELIST_H

#include "std/string.h"
#include "std/vector.h"
#include "atn/FilePath_unk.h"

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

extern "C" void fn_8006A9A4(std::string& path);
extern "C" std::string fn_8006AC08(const std::string& path); // inferred: extension of a path
extern "C" std::string fn_8006B46C(const std::string& path); // inferred: "_xx" to the file language suffix
extern "C" std::string fn_8006B53C(const std::string& path); // inferred: the same with the text language
extern "C" std::string fn_8006B594(const std::string& path); // inferred: without the language suffixes
extern "C" int fn_8006BA30();
extern "C" const char* fn_8006BA38(); // inferred: suffix of the file language ("jp", "en"...)
extern "C" void fn_8006BA54(int lang); // inferred: sets the file language
extern "C" int fn_8006BA6C();
extern "C" void fn_8006BA74(int lang);

#endif
