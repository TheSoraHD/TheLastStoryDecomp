// inferred file name (splits-auto): AI helpers used by AI/AiCommon_unk and game/AiTarget.
#include "game/GameConfig_unk.h"
#include "game/CharaTask.h"
#include "game/TeamAIManager.h"

extern "C" GameConfig_unk* lbl_8087F0A8;

// inferred: current character and its link, set by game/AiTarget and read by AI/AiCommon_unk
extern "C" {
CharaTask* lbl_8087EE60;
TeamAI_unk* lbl_8087EE64;
}

#define AI_MAX(a, b) ((a) > (b) ? (a) : (b))
#define AI_MIN(a, b) ((a) < (b) ? (a) : (b))

extern "C" void fn_800142C4(CharaTask* p) {
    lbl_8087EE60 = p;
}

extern "C" void fn_800142CC(TeamAI_unk* p) {
    lbl_8087EE64 = p;
}

// inferred: priority bonus that grows as the status value (hit point ratio?) drops below 0.7
extern "C" int fn_800142D4(CharaTask* chara) {
    int ret = 0;
    if (((unsigned int)chara->mStatus.m14 & 0x2000) == 0x2000) {
        ret = lbl_8087F0A8->m0A4;
    }
    if (0.0f < chara->mStatus.fn_8012DB04() && chara->mStatus.fn_8012DB04() < 1.0f) {
        ret += (int)(30.0f * AI_MIN(AI_MAX(1.0f - (0.3f + chara->mStatus.fn_8012DB04()), 0.0f), 1.0f));
    }
    return ret;
}

// inferred: same as fn_800142D4 with a factor of 60
extern "C" int fn_800143E8(CharaTask* chara) {
    int ret = 0;
    if (((unsigned int)chara->mStatus.m14 & 0x2000) == 0x2000) {
        ret = lbl_8087F0A8->m0A4;
    }
    if (0.0f < chara->mStatus.fn_8012DB04() && chara->mStatus.fn_8012DB04() < 1.0f) {
        ret += (int)(60.0f * AI_MIN(AI_MAX(1.0f - (0.3f + chara->mStatus.fn_8012DB04()), 0.0f), 1.0f));
    }
    return ret;
}
