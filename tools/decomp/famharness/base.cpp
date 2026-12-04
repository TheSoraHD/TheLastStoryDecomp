#include "atn/LoadManager.h"
namespace atn {
class LoadX : public LoadCore {
public:
    LoadX(const char* path) : LoadCore(path), m5C(0) {}
    virtual ~LoadX();
    void* m5C;
};
//PRE
struct L2 : public Loader {
    L2();
//FIND
    template <class T> T* Get2_unk(const char* path, int cached);
};
template <class T>
T* L2::Get2_unk(const char* path, int cached) {
    char fullPath[0x100];
    fn_8046D1EC(fullPath, path);
    fn_8006A950(fullPath);
    fn_8006B404(fullPath);
    unsigned int hash = fn_800DC6B4(fullPath);
//BODY
    if (core == 0) {
        core = new ((MemoryTag)2, "", "", 0) T(fullPath);
        if (fn_8046C3FC(core) != 0) {
            mList.push_back(core);
        } else {
            core->fn_80473104(4);
            fn_8046F5CC(core);
        }
    } else {
        core->fn_804730D4();
    }
    return core;
}
template LoadX* L2::Get2_unk<LoadX>(const char*, int);
}
