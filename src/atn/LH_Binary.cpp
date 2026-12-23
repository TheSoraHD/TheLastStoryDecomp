#include "atn/LH_Binary.h"
#include "atn/LoadManager.h"
#include "atn/LoaderFind_unk.h"

namespace atn {

void* LH_Binary::fn_80470580() {
    if (mCore != 0) {
        return ((LoadCore*)mCore)->m54;
    }
    return 0;
}

int LH_Binary::fn_8047059C() {
    if (mCore != 0) {
        return (int)((LoadCore*)mCore)->m50;
    }
    return 0;
}

void LH_Binary::vf0C(const char* path) {
    fn_80473F88();
    mCore = lbl_8087F518->Get_unk<LoadCore>(path, 1);
}

} // namespace atn
