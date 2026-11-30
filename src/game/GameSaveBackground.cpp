#include "game/GameConfig_unk.h"
#include "atn/NandManager.h"
#include "game/GameSaveBackground.h"
#include "atn/Memory.h"

extern "C" char* strcpy(char* dst, const char* src);

extern "C" GameConfig_unk* lbl_8087F0A8;
#include "atn/LoadManager.h"
extern "C" atn::Loader* lbl_8087F518;
extern "C" int lbl_8087DCC8;
extern "C" int lbl_8087DCCC;
extern "C" int lbl_8087F434;

GameSaveBackground* GameSaveBackground::fn_803B8C6C(atn::Task* parent) {
    if (parent != 0) {
        return new ((MemoryTag)1, "", "", 0) GameSaveBackground(parent);
    }
    return 0;
}

int GameSaveBackground::vf0C() {
    return fn_800D3FA4() != 0;
}

void GameSaveBackground::vf10() {
    int out;
    int work;
    int work2[2];
    char name[0x100];
    if (m154) {
        if (lbl_8087EF68 == 0 || lbl_8087EF68->fn_800A4228(work2) == 0) {
            fn_803B8270();
            if (lbl_8087EF68 != 0 && lbl_8087EF68->mLastError != 0) {
                m15C = -1;
                return;
            }
            if (m160) {
                m160 = 0;
                fn_803B83A4(name, &out, -1);
                int arg = out;
                m158 = &mHeader;
                m14C = sizeof(Unk_803CE3B8);
                strcpy(mName, name);
                fn_803B8200(0);
                lbl_8087EF68->fn_800A48B8(name, &mHeader, sizeof(Unk_803CE3B8), arg, &work);
            }
            if (m15C >= 0) {
                if (m15C == 0) {
                    lbl_8087DCCC = 1;
                    lbl_8087F434 = 0;
                } else {
                    lbl_8087DCC8 = 1;
                }
                m15C = -1;
            }
        }
    }
}

void GameSaveBackground::fn_803B8E60(void* data, int arg1, int arg2) {
    int out;
    int work;
    char name[0x100];
    if (lbl_8087F0A8->m198 == 0) {
        fn_803B83A4(name, &out, arg1);
        m160 = 1;
        m15C = arg1;
        mHeader.fn_803CE408();
        mHeader.fn_803CE448();
        int arg = out;
        if (arg2 != 0 && lbl_8087F518->m3EF4 != 0 && lbl_8087F518 != 0) {
            lbl_8087F518->fn_8046EED8();
        }
        m158 = data;
        m14C = sizeof(GameSaveFile_unk); // 0x13560
        strcpy(mName, name);
        fn_803B8200(0);
        lbl_8087EF68->fn_800A48B8(name, data, sizeof(GameSaveFile_unk), arg, &work);
    }
}

void GameSaveBackground::fn_803B8F50(const char* name, void* data, int size, int arg, int flag) {
    int work;
    if (flag && lbl_8087F518->m3EF4 != 0 && lbl_8087F518 != 0) {
        lbl_8087F518->fn_8046EED8();
    }
    m158 = data;
    m14C = size;
    strcpy(mName, name);
    fn_803B8200(0);
    lbl_8087EF68->fn_800A48B8(name, data, size, arg, &work);
}
