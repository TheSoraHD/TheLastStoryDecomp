#ifndef GAME_BATTLEEFP_UNK_H
#define GAME_BATTLEEFP_UNK_H

#include "atn/EfpHandle_unk.h"
#include "atn/LH_Xsca.h"
#include "atn/ResLoader_unk.h"

#include "db/BattleEffSeTable_unk.h"
// inferred: loaded resources of one row (0x48 bytes)
struct BattleEfpEntry_unk {
    void fn_800EF3EC();
    BattleEfpEntry_unk() : mData(0), mLoaded(0) {}

    // inferred: nonzero while one of the resources is loading
    bool IsLoading_unk() {
        if (m04.IsLoading()) {
            return true;
        }
        if (m10.IsLoading()) {
            return true;
        }
        if (m1C.IsLoading()) {
            return true;
        }
        if (m28.IsLoading()) {
            return true;
        }
        if (m34.fn_80473F50()) {
            return true;
        }
        return m3C.fn_80473F50();
    }
    void Unload_unk() {
        if (mLoaded != 0) {
            mLoaded = 0;
            m04.Destroy();
            m10.Destroy();
            m1C.Destroy();
            m28.Destroy();
            m34.fn_80473F88();
            m3C.fn_80473F88();
        }
    }

    BattleEfpData_unk* mData;
    atn::EfpFile m04;
    atn::EfpFile m10;
    atn::EffFile m1C;
    atn::EfpFile m28;
    atn::LH_Xsca m34;
    atn::LH_Xsca m3C;
    int mLoaded; // 0x44
};

// inferred: entry of row `id` (0x800EFB78), null if missing
extern "C" BattleEfpEntry_unk* fn_800EFB78(int id);

// inferred: resources of the row `id` (game/BattleEfp_unk.cpp)
extern "C" atn::EfpFile* fn_800EFC64(int id);
extern "C" atn::EffFile* fn_800EFD04(int id);
extern "C" atn::EfpFile* fn_800EFDA0(int id);
extern "C" const char* fn_800EFE3C(int id); // inferred: sound of row `id`
extern "C" atn::EfpFile* fn_800EFBC4(int id); // inferred: battle effect of row `id`
extern "C" atn::EfpFile* fn_800EFDA0(int id); // inferred: skill effect of row `id`
extern "C" atn::EfpFile* fn_800EFC64(int id); // inferred: effect of a skill
extern "C" int fn_800EF91C(); // inferred: nonzero while the effects of game/BattleEfp_unk load
extern "C" const char* fn_800EFF04(int id); // inferred: firing sound of row `id`
extern "C" atn::EffFile* fn_800EFD04(int id); // inferred: effect resources of a bullet
extern "C" void fn_800EF588(int mode, int level);
extern "C" void fn_800EFA18(int mode, int level);
extern "C" void fn_800EF8DC();
extern "C" const char* fn_800EFEA0(int id); // inferred: loop sound of a skill effect

#endif
