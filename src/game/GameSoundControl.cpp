#include "game/GameSoundControl.h"
#include "game/GameTask.h"
#include "game/BattleTask.h"
#include "game/GameBgm.h"
#include "atn/Memory.h"
#include "atn/FixedArray.h"
#include "atn/SoundManager.h"
#include "game/GameSaveBackground.h"
#include "game/Input_unk.h"
#include "game/GameConfig_unk.h"
#include "game/MapTask.h"
#include "Event/Manager.h"
#include "Event/Sequence.h"

// inferred: the fade of the field (GameTask::m5620/m5624, atn::FadeCommon) is near its end (written as a macro: the original evaluates it in the branch
// conditions); name invented
#define FADE_ENDING(s)                                                                           \
    ((IsFadeIn_unk(s) && (s)->mFrame - (s)->mDelay <= 0) ||                                      \
     (IsFadeOut_unk(s) && (s)->mFrame - (s)->mDuration - (s)->mDelay >= 0))

// inferred: whether the first colour of a fade is more opaque than the second one (0x803CDD64), and the opposite, which
// the original computes as a value (xor/cntlzw/slw, 0x803CDD7C); names invented
static inline bool IsFadeIn_unk(const atn::FadeCommon* fade) {
    return fade->mColor0 >> 24 > fade->mColor1 >> 24;
}
static inline bool IsFadeOut_unk(const atn::FadeCommon* fade) {
    return !(fade->mColor0 >> 24 > fade->mColor1 >> 24);
}
// inferred: the two fades of the field (names invented)
static inline atn::FadeCommon* FieldFade_unk(GameTask* field) {
    atn::FadeCommon* fade = field->m5620;
    return fade;
}
static inline atn::FadeCommon* FieldFade2_unk(GameTask* field) {
    atn::FadeCommon* fade = field->m5624;
    return fade;
}

extern "C" GameTask* lbl_8087F430;
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
namespace atn {
class AudioDevice;
}
extern "C" atn::AudioDevice* lbl_8087EE90;
class EnvSeManager;
extern "C" EnvSeManager* lbl_8087F418;
namespace Event {
class Manager;
}
extern "C" Event::Manager* lbl_8087F540;
extern "C" GameConfig_unk* lbl_8087F0A8;

// inferred: global checks (names invented)
inline bool HasSoundCfg_unk() {
    if (lbl_8087EFE8 == 0) {
        return false;
    }
    return true;
}
inline bool Has8087F418_unk() {
    if (lbl_8087F418 == 0) {
        return false;
    }
    return true;
}

GameSoundControl* GameSoundControl::sInstance;

GameSoundControl* GameSoundControl::fn_803CD9A8(atn::Task* parent) {
    if (parent != 0 && sInstance == 0) {
        sInstance = new ((MemoryTag)10, "", "", 0) GameSoundControl(parent);
    }
    return sInstance;
}

GameSoundControl::~GameSoundControl() {
    sInstance = 0;
}

void GameSoundControl::fn_803CDAE4() {
    if (lbl_8087F430 != 0 && lbl_8087F430->fn_803761FC() && GameBgm::sInstance != 0) {
        int state = GameBgm::sInstance->m84 != 0 ? GameBgm::sInstance->mNext.mId : GameBgm::sInstance->mReq.mId;
        if (state <= 0 || state == 0x67) {
            GameBgm::sInstance->fn_8037D4C0(0x65, 1.0f, 0, 1, 0);
        }
    }
}

void GameSoundControl::fn_803CDB64() {}

void GameSoundControl::fn_803CDB68() {
    if (lbl_8087F430 != 0 && lbl_8087F430->fn_803761FC() && GameBgm::sInstance != 0) {
        BattleTask* state = lbl_8087F048;
        if (state->m38C90.m10 == 0) {
            if (state->m38C90.m0C >= 3) {
                if (state->m38C90.m00 * 2 <= state->m38C90.m04) {
                    GameBgm::sInstance->fn_8037D4C0(0x6B, 1.0f, 0, 1, 0);
                } else {
                    GameBgm::sInstance->fn_8037D4C0(0x66, 1.0f, 0, 1, 0);
                }
            } else {
                GameBgm::sInstance->fn_8037D4C0(0x65, 1.0f, 0, 1, 0);
            }
        } else {
            GameBgm::sInstance->fn_8037D4C0(0xC9, 1.0f, 0, 1, 0);
        }
    }
}

void GameSoundControl::fn_803CDC48() {
    if (lbl_8087F430 != 0 && lbl_8087F430->fn_803761FC() && GameBgm::sInstance != 0) {
        GameBgm::sInstance->fn_8037D4C0(0x67, 1.0f, 0, 1, 0);
    }
}

void GameSoundControl::vf10() {
    fn_803CDF84();
    int boss = 0;
    if (lbl_8087F430 != 0 && lbl_8087F430->GetCurrentMap() != 0) {
        MapTask* info = lbl_8087F430->GetCurrentMap();
        if (info->mType == 2 && info->mId == 0x36 && info->mSubId == 1) {
            boss = 1;
        }
    }
    GameTask* field = lbl_8087F430;
    int quiet = 0;
    if (field != 0) {
        if (field->m54E4 == 8 && lbl_8087F540 != 0 && lbl_8087F540->m70 != 0 &&
            lbl_8087F540->m70->m194 != 10) {
            atn::FadeCommon* s = FieldFade_unk(field);
            if (s->mActive != 0 && FADE_ENDING(s)) {
                quiet = 1;
            }
            s = FieldFade2_unk(field);
            if (s->mActive != 0 && FADE_ENDING(s)) {
                quiet = 1;
            }
        }
        if ((field->mFlags & 2) != 2 || field->m550C.mState != 0) {
            quiet = 1;
        }
        if (lbl_8087F0A8->mInput.fn_80124B60()) {
            atn::FadeCommon* s = FieldFade_unk(lbl_8087F430);
            if (s->mActive != 0 && (s->mZ < -1.0f || boss) && FADE_ENDING(s)) {
                quiet = 1;
            }
        }
    }
    if (lbl_8087EFE8 != 0) {
        if (quiet) {
            for (int i = 0; i < 9; i++) {
                switch (i) {
                case 1:
                case 2:
                case 4:
                case 5:
                case 7:
                    break;
                default:
                    lbl_8087EFE8->fn_800D03AC(i, 0.0f, 5);
                    break;
                }
            }
        } else {
            for (int i = 0; i < 9; i++) {
                switch (i) {
                case 1:
                case 2:
                case 4:
                case 5:
                case 7:
                    break;
                default:
                    lbl_8087EFE8->fn_800D03AC(i, 1.0f, 5);
                    break;
                }
            }
        }
    }
}

// inferred: state of BattleTask at 0x38CCC (only the two tested here are known; names invented). An enum: with int
// locals the two loads change registers
enum BattleSoundState_unk {
    BATTLE_SOUND_START_UNK = 1,
    BATTLE_SOUND_END_UNK = 3
};

void GameSoundControl::fn_803CDF84() {
    if (lbl_8087EE90 == 0 || !HasSoundCfg_unk()) {
        return;
    }
    if (lbl_8087F430 == 0 || GameBgm::sInstance == 0 || !Has8087F418_unk()) {
        return;
    }
    if (lbl_8087F430->fn_80375184() && lbl_8087F430->fn_803761FC() && lbl_8087F048 != 0) {
        BattleSoundState_unk cur = (BattleSoundState_unk)lbl_8087F048->m38CCC;
        BattleSoundState_unk prev = (BattleSoundState_unk)lbl_8087F048->m38CD0;
        if (cur != prev) {
            switch (cur) {
            case BATTLE_SOUND_START_UNK:
                GameBgm::sInstance->fn_8037D4C0(0x6C, 1.0f, 0, 1, 0);
                break;
            case BATTLE_SOUND_END_UNK:
                GameBgm::sInstance->fn_8037D4C0(0x6B, 1.0f, 0, 1, 0);
                break;
            }
        }
    }
}

// ---------------------------------------------------------------------------------------------
// inferred: helpers placed after GameSoundControl in the link order (names invented)

void GameSoundControl::fn_803CE070() {}


// inferred: saved position of the stream `id` (-1 when missing)
int GameSoundControl::fn_803CE074(unsigned int id) {
    for (SoundPos_unk* p = m64.mData; p != m64.mData + m64.mSize; p++) {
        if (p->mId == id) {
            return p->mPos;
        }
    }
    return -1;
}

// inferred: stores the position of the stream `id`
int GameSoundControl::fn_803CE0B4(unsigned int id, int pos) {
    if (m64.size() >= 4) {
        return 0;
    }
    if (pos >= 0) {
        for (SoundPos_unk* p = m64.mData; p != m64.mData + m64.mSize; p++) {
            if (p->mId == id) {
                p->mPos = pos;
                return 1;
            }
        }
        SoundPos_unk e;
        e.mId = id;
        e.mPos = pos;
        m64.push_back(e);
        return 1;
    }
    return 0;
}

extern "C" int fn_803CE148() {
    return 0x2D5000;
}

extern "C" int fn_803CE154() {
    return 0x2D5000;
}


// inferred: the map is a battle map (area 1, or area 2 rooms 0x10 / 0x44-1)
extern "C" int fn_803CE160(int area, int room, int sub) {
    int ret = 0;
    if (area <= 0 || room <= 0) {
        if (lbl_8087F430 != 0 && lbl_8087F430->GetCurrentMap() != 0) {
            area = lbl_8087F430->GetCurrentMap()->mType;
            room = lbl_8087F430->GetCurrentMap()->mId;
            sub = lbl_8087F430->GetCurrentMap()->mSubId;
        } else if (lbl_8087F540 != 0) {
            Event::Sequence* r = lbl_8087F540->m70; // inferred: the running event
            if (r != 0) {
                area = r->GetState_unk().m02;
                room = r->GetState_unk().m00;
                sub = r->GetState_unk().m03;
            } else {
                return 0;
            }
        }
    }
    if (area == 1) {
        ret = 1;
    }
    if (area == 2) {
        if (room == 0x10) {
            ret = 1;
        } else if (room == 0x44 && sub == 1) {
            ret = 1;
        }
    }
    return ret;
}

// inferred: the map allows the field BGM
extern "C" int fn_803CE278(int area, int room, int sub) {
    int ret = 1;
    if (area <= 0 || room <= 0) {
        if (lbl_8087F430 != 0 && lbl_8087F430->GetCurrentMap() != 0) {
            area = lbl_8087F430->GetCurrentMap()->mType;
            room = lbl_8087F430->GetCurrentMap()->mId;
            sub = lbl_8087F430->GetCurrentMap()->mSubId;
        } else if (lbl_8087F540 != 0) {
            Event::Sequence* r = lbl_8087F540->m70; // inferred: the running event
            if (r != 0) {
                area = r->GetState_unk().m02;
                room = r->GetState_unk().m00;
                sub = r->GetState_unk().m03;
            } else {
                return 1;
            }
        }
    }
    if (area == 1) {
        ret = 0;
    }
    if (area == 2) {
        switch (room) {
        case 5:
        case 6:
        case 7:
        case 13:
        case 24:
        case 35:
            break;
        case 40:
            if ((unsigned int)(sub - 9) > 3) {
                ret = 0;
            }
            break;
        case 14:
        case 29:
        case 30:
        case 31:
        case 33:
        case 34:
        case 51:
        case 60:
        case 61:
        case 66:
            if (sub != 9) {
                ret = 0;
            }
            break;
        default:
            ret = 0;
            break;
        }
    }
    return ret;
}

// inferred: save header (game/GameSaveBackground.h)
extern "C" void* memset(void* dst, int c, unsigned long n);

Unk_803CE3B8::Unk_803CE3B8() {
    m00 = 0;
    m04 = 0;
    m08 = 0;
    m0A = 0;
    memset(m0C, 0, sizeof(m0C));
}

void Unk_803CE3B8::fn_803CE408() {
    m00 = lbl_8087F430->m10D0;
    GameConfig_unk* sys = lbl_8087F0A8;
    if (sys == 0) {
        return;
    }
    m08 = lbl_8087F0A8->m113C;
    if (lbl_8087F0A8->m1140 != 0) {
        m0A |= 1;
    }
}

void Unk_803CE3B8::fn_803CE448() {}

// inferred: the header is out of range (name invented)
int Unk_803CE3B8::fn_803CE44C() const {
    if (this->m00 < 0 || 999999 < this->m00) {
        return 1;
    }
    if (this->m04 < 0 || 999 < this->m04) {
        return 1;
    }
    if (this->m08 < 0 || 17 <= this->m08) {
        return 1;
    }
    return 0;
}
