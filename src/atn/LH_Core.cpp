#include "atn/LoadCore.h"
#include "atn/LoadManager.h"
#include <string.h>
#include "atn/DebugMessages_unk.h"


namespace atn {

LoadCore::LoadCore(const char* path) {
    mState = 1;
    m05 = 0;
    if (path != mPath) {
        memcpy(mPath, path, strlen(path) + 1);
    }
    mRefCount = 1;
    m50 = 0;
    m54 = 0;
    m58 = 0;
    m48 = fn_800DC6B4(mPath);
}

LoadCore::~LoadCore() {
    fn_80473130();
}

void LoadCore::fn_804730D4() {
    mRefCount++;
}

void LoadCore::fn_804730E4() {
    if (--mRefCount == 0) {
        lbl_8087F518->m3EDC = 1;
    }
}

void LoadCore::fn_80473104(unsigned char state) {
    mState = state;
    if (mState == 4 && lbl_8087EEB8 != 0) {
        lbl_8087EEB8->fn_800698DC(mPath);
    }
}

void LoadCore::fn_80473130() {
    if (m54 != 0 && m58 == 0) {
        lbl_8087F518->fn_8046DD20(m54);
    }
    m54 = 0;
    m50 = 0;
}

void LoadCore::vf0C() {
    if (mState == 2) {
        fn_80473104(3);
    }
}

} // namespace atn
