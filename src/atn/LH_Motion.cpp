#include "atn/LH_Motion.h"
#include "atn/LoadCore.h"
#include "std/string.h"
#include "atn/Loader_unk.h"
#include "atn/LoadManager.h"
#include "atn/LoaderFind_unk.h"
#include "atn/LoadMotion.h"

extern "C" int fn_800DC500(const char* name, unsigned long len); // inferred: name to id
extern "C" char* strrchr(const char* s, int c);               // inferred: strrchr


namespace atn {

// The weak copy of Loader::Get_unk<LoadMotion> that this file emits at 0x804766B0 is compiled
// in atn/LH_Motion_cont.cpp (NONMATCHING); declared here so that vf0C calls it without
// instantiating it.
template <>
LoadMotion* Loader::Get_unk<LoadMotion>(const char*, int);

// inferred: file name part of a path (after the last '\\' or '/')
inline const char* __FileName_unk(const char* path) {
    const char* s = strrchr(path, 0x5C);
    if (s == 0) {
        s = strrchr(path, 0x2F);
        if (s == 0) {
            return path;
        }
        return s + 1;
    }
    return s + 1;
}

LoadMotion::LoadMotion(const char* path) : LoadCore(path) {
    m5C = 0;
    m60 = 0;
    std::string name(path);
    std::string::size_type pos = name.rfind('/');
    if (pos != std::string::npos) {
        name = std::string(name, pos + 1);
    }
    pos = name.rfind('.');
    if (pos != std::string::npos) {
        name.erase(pos);
    }
    m5C = fn_800DC500(name.c_str(), name.size());
    const char* file = __FileName_unk(path);
    if (strlen(file) > 3 && file[0] == 'f' && file[1] == 'c' && file[2] == '_') {
        m60 = 4;
    } else {
        m60 = -1;
    }
}

LoadMotion::~LoadMotion() {}

void LoadMotion::vf0C() {
    if (mState == 2) {
        fn_80473104(3);
        Loader_unk loader;
        loader.fn_804714A4();
        loader.fn_804714B0(m54, m50, LoaderCallback_unk(), 0);
    }
}

void LH_Motion::vf0C(const char* path) {
    fn_80473F88();
    mCore = lbl_8087F518->Get_unk<LoadMotion>(path, 1);
}

} // namespace atn
