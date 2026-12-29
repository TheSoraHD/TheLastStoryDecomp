#include "game/GameLoadBackground.h"
#include "atn/NandManager.h"
#include "atn/Memory.h"

GameLoadBackground* GameLoadBackground::fn_803B33F8(atn::Task* parent) {
    if (parent != 0) {
        return new ((MemoryTag)1, "", "", 0) GameLoadBackground(parent);
    }
    return 0;
}

void GameLoadBackground::vf10() {
    int work[2]; // inferred: output buffer, layout unknown
    if (m154) {
        if (lbl_8087EF68 == 0 || lbl_8087EF68->fn_800A4228(work) == 0) {
            fn_803B8270();
        }
    }
}

void GameLoadBackground::fn_803B3530(const char* name, void* buffer, int size, int arg3) {
    int work[2]; // inferred: output buffer, layout unknown
    m158 = buffer;
    m14C = size;
    strcpy(mName, name);
    fn_803B8200(0);
    lbl_8087EF68->fn_800A49C4(name, buffer, size, arg3, work);
}
