#include "atn/GraphicsDevice.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskApi_unk.h"
#include "game/GameCamera.h"
#include "game/GameTask.h"
#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "game/GameVoice.h"
#include "math/Vec.h"
#include "atn/Memory.h"
#include "atn/SoundRef.h"
#include "atn/Texture_unk.h"
#include "Event/Behavior.h"
#include "game/CharaTask.h"
#include "Event/DialogHead.h"
#include "atn/LipSync_unk.h"
#include "game/GimmickCommon.h"
#include "std/string.h"
#include "atn/DrawHelper.h"
#include "std/string_members.h"
#include "Event/Dialog.h"
#include "Event/Cut.h"
#include "Event/Section.h"
#include "Event/Channel.h"
#include "Event/Action.h"
#include "game/GameConfig_unk.h"

// Everything below is inferred from Event::Dialog (0x802280B4..0x80229DF0); names are invented.


namespace Event {
class Dialog;
}

extern "C" int fn_8006AA20(const char* path); // inferred: nonzero if the file exists

extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;

#include "atn/TextAnimation.h"

// inferred: parameters of a text (fn_800DAB68)
struct DialogColor_unk {
    DialogColor_unk(unsigned int color) {
        r = (1.0f / 255.0f) * (float)((color >> 16) & 0xFF);
        g = (1.0f / 255.0f) * (float)((color >> 8) & 0xFF);
        b = (1.0f / 255.0f) * (float)(color & 0xFF);
        a = (1.0f / 255.0f) * (float)(color >> 24);
    }
    float r, g, b, a;
};
struct DialogColor4_unk {
    float r, g, b, a;
};
struct DialogText_unk {
    DialogText_unk() {}
    int mSlot;
    float m04;
    std::basic_string<wchar_t> mText;
    DialogVec2_unk mPos;
    int mAlign;
    int mKind;
    int m24;
    DialogColor4_unk mColor;
    float mSize;
    float m3C;
    int m40;
};

// inferred: the field task (lbl_8087F430): map of its options and sub mode of its camera
extern "C" GameTask* lbl_8087F430;

#include "atn/PostFxManager.h"

extern "C" atn::RenderConfig* lbl_8087EFA8; // inferred: render settings (the dof at 0xD4, the color matrix at 0x324)
// inferred: fog and bloom targets of the dialog (.sdata of this unit, values of the original; the zero stays in
// .sdata with explicit_zero_data)
extern "C" float lbl_8087DBB8 = 1.0f;
extern "C" float lbl_8087DBBC = 500.0f;
extern "C" float lbl_8087DBC0 = 30.0f;
extern "C" float lbl_8087DBC4 = 10.0f;
extern "C" float lbl_8087DBC8 = 0.8f;
extern "C" float lbl_8087DBCC = 0.8f;
#pragma push
#pragma explicit_zero_data on
extern "C" float lbl_8087DBD0 = 0.0f;
#pragma pop
extern "C" float lbl_8087DBD4 = 0.3f;
extern "C" wchar_t lbl_8087DBD8[2] = L"\x3000"; // inferred: one ideographic space

// inferred: pad and font, as declared by the menus of MP/D2AMpMenu_unk.h
struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70;
extern "C" int fn_800A555C(void* pad, int port, int button); // inferred: button triggered
namespace atn {
class Font_unk;
}
extern "C" atn::Font_unk* lbl_8087EEC8;
extern "C" float fn_8006EF48(void* font, float size, const wchar_t* text, int a, int b, float f2);

extern "C" atn::SoundRef fn_800C31F4(const char* name, int arg2, int arg3, float volume);

extern "C" GameConfig_unk* lbl_8087F0A8;



namespace Event {

// inferred: key of a speech balloon: character id / 10000, character type and kind
union DialogKey_unk {
    struct {
        unsigned short mId;
        unsigned char mType;
        unsigned char mKind;
    } s;
    unsigned int w;
};

// inferred: m184 and m190 are lip sync data (atn/LipSync_unk.h); m184 is passed to DialogHead::fn_80227F78

static const char* const sSound = "SE_UICOM_027";
static const DialogPos_unk sPos[4] = {{0.07f, 0.645f, 1}, {0.9f, 0.645f, 2}, {0.6f, 0.4f, 1}, {0.3f, 0.2f, 1}};

inline void Dialog::ResetPos_unk() {
    float w = lbl_8087EEE0->mWidth;
    float h = lbl_8087EEE0->mHeight;
    for (int i = 0; i < 4; i++) {
        // inferred: y computed before x, stored x then y (load and register order of the original)
        float y = h * sPos[i].y;
        float x = w * sPos[i].x;
        mSlots[i].mXY.x = x;
        mSlots[i].mXY.y = y;
    }
}

inline unsigned int Dialog::MakeKey_unk(Actor* actor, int kind) {
    DialogKey_unk key;
    key.w = 0;
    CharaTask* chara = actor->fn_80012934();
    if (chara != 0) {
        key.s.mType = chara->fn_80179AB4();
        key.s.mId = chara->fn_80179A34() / 10000;
        key.s.mKind = kind;
    }
    return key.w;
}

// inferred: name of the balloon file of a character (defined after the creator)
static std::basic_string<char> GetPath_unk(Actor* actor, int kind);

inline Dialog::Head_unk* Dialog::FindHead_unk(Actor* actor, int kind) {
    int i;
    unsigned int key = MakeKey_unk(actor, kind);
    for (i = 0; i < 16; i++) {
        if (key == mHeads[i].mKey) {
            return &mHeads[i];
        }
    }
    GetPath_unk(actor, kind);
    return 0;
}

// inferred: looks up the actor `id` (result by reference, as in Event/ActionActorPosition.cpp). Name invented.
static inline void FindActor_unk(Actor*& out, Sequence* event, int id) {
    for (int i = 0; i < (int)event->m164.size(); i++) {
        Actor* p = &event->m164[i];
        if (id == p->m14) {
            out = p;
            return;
        }
    }
    out = 0;
}

// inferred: parameters 1 and 3 of a balloon action, kept together. Names invented.
struct BalloonArgs_unk {
    int mKind;
    int mArg;
};

// inferred: copies the default lip sync keys. Name invented.
static inline void CopyKeys_unk(Dialog* dialog) {
    const LipSyncKey_unk* key;
    unsigned int i;
    for (i = 0; i < dialog->m184.mCount; i++) {
        key = &dialog->m190.mKeys[i];
        dialog->m184.mKeys[i] = *key;
    }
}

Dialog::Dialog(atn::Task* parent)
    : atn::Task(parent), m110(0), m114(-1), m118(0), m11C(-1), m150(-1), m198(0), m199(0) {
    for (int i = 0; i < 4; i++) {
        mSlots[i].mPos = &sPos[i];
        mSlots[i].mHead = 0;
    }
    for (int i = 0; i < 16; i++) {
        mHeads[i].mHead = 0;
    }
    ResetPos_unk();
    m198 = 0;
    m48 = 0;
    Actor* actor;
    Sequence* event = (Sequence*)m20;
    for (int i = 0; i < (int)event->mB8.size(); i++) {
        Cut* cut = event->IsCutIndex_unk(i) ? event->mB8[i].get() : 0;
        for (int j = 0; j < (int)cut->mSections.size(); j++) {
            Section* section = cut->IsSectionIndex_unk(j) ? cut->mSections[j].get() : 0;
            if (section->m0C != 4) {
                continue;
            }
            for (int k = 0; k < (int)section->mChannels.size(); k++) {
                Channel* channel = section->IsChannelIndex_unk(k) ? section->mChannels[k].get() : 0;
                if (channel->m0C != 0x29) {
                    continue;
                }
                for (int l = 0; l < (int)channel->mActions.size(); l++) {
                    Action* cmd = channel->GetAction_unk(l);
                    FindActor_unk(actor, event, cmd->GetParam_unk(0)->m04.i);
                    if (actor == 0) {
                        continue;
                    }
                    BalloonArgs_unk args;
                    args.mKind = cmd->GetParam_unk(1)->m04.i;
                    args.mArg = cmd->GetParam_unk(3)->m04.i;
                    Head_unk* head = FindHead_unk(actor, args.mKind);
                    if (head == 0) {
                        if (m48 >= 16) {
                            break;
                        }
                        mHeads[m48].mKey = MakeKey_unk(actor, args.mKind);
                        std::basic_string<char> path = GetPath_unk(actor, args.mKind);
                        if (fn_8006AA20(path.c_str()) != 0) {
                            mHeads[m48].mHead = DialogHead::fn_802251F8(this, actor->fn_80012934());
                            mHeads[m48].mHead->fn_800D246C(1);
                        }
                        head = &mHeads[m48++];
                    }
                    if (head->mHead != 0) {
                        head->mHead->fn_80227D2C(args.mKind, args.mArg);
                    }
                }
            }
        }
    }
    m10C = fn_801F3FF8(this, "/data/d2anime/ui_c_event_button.d2a", 0);
    m10C->fn_800D246C(1);
    m120.fn_800D5908("/data/texture/ui_c_event_under_filter.texture");
    m120.m2D = 0;
    m120.m2E = 0;
    m190.Resize_unk(8, 4);
    for (unsigned int i = 0; i < m190.mCount; i++) {
        m190.mKeys[i].mVowel = 5;
        m190.mKeys[i].mTime = 1.0f;
    }
    m184.Resize_unk(m190.mCount, 0);
    CopyKeys_unk(this);
}

Dialog* Dialog::fn_802288D0(atn::Task* parent) {
    return new ((MemoryTag)1, "", "", 0) Dialog(parent);
}

// NONMATCHING: 99.57% - registers inside the inlined basic_string(const char*) constructors
static std::basic_string<char> GetPath_unk(Actor* actor, int kind) {
    CharaTask* chara = actor->fn_80012934();
    if (chara == 0) {
        return std::basic_string<char>("");
    }
    if (chara->GetModel_unk()->GetRes_unk() == 0) {
        return std::basic_string<char>("");
    }
    std::basic_string<char> name(chara->GetModel_unk()->fn_8008B130());
    return name;
}

void Dialog::fn_80228AF4(int slot, Actor* actor, int kind, int arg, int frames, int option) {
    fn_80228AF8(slot, actor, kind, arg, frames, option);
}

void Dialog::fn_80228AF8(int slot, Actor* actor, int kind, int arg, int frames, int option) {
    Head_unk* head = FindHead_unk(actor, kind);
    if (head != 0) {
        if (mSlots[slot].mHead != 0) {
            mSlots[slot].mHead->mFlags |= 4;
        }
        DialogHead* h = head->mHead;
        if (h != 0) {
            mSlots[slot].mHead = h;
            h->fn_80227434(kind, arg, slot == 1);
            int flag = 0;
            GameTask* field = lbl_8087F430;
            if (field != 0) {
                int map = field->mOption.mMap;
                if ((map == 14 && field->mOption.mSub == 6) || (map == 0x1D && field->mOption.mSub == 6)) {
                    flag = 1;
                }
            }
            h->fn_80226B28(flag, slot == 1);
            h->mFlags &= ~4;
            h->fn_800D246C(0);
        }
    }
}

void Dialog::fn_80228CA0(int slot, const wchar_t* text, int align, int size, int arg, float f1, float f2,
                         unsigned int color, int mode, int offset) {
    float fontSize = 0.0f; // inferred: the pool of the original has this 0.0f (0x80883094) before the 16.0f
    if (size == 0) {
        fontSize = 16.0f;
    } else if (size == 1) {
        fontSize = 20.0f;
    } else {
        fontSize = 28.0f;
    }
    if (mode == 0) {
        mSlots[slot].mXY.x = lbl_8087EEE0->mWidth * mSlots[slot].mPos->x;
        mSlots[slot].mXY.y += 26.0f;
        if (offset == 0) {
            mSlots[slot].mXY.y += 2.0f;
        }
        if (offset == 1) {
            mSlots[slot].mXY.y += -2.0f;
        }
        if (offset == 2) {
            mSlots[slot].mXY.y += -3.0f;
        }
    } else if (mode == 2) {
        mSlots[slot].mXY.x += fn_8006EF48(lbl_8087EEC8, fontSize, lbl_8087DBD8, 1, 1, 0.0f);
    }
    if (m11C != slot) {
        lbl_8087F008->fn_800DAA3C(0);
    }
    m11C = slot;
    DialogText_unk param;
    param.mSlot = slot;
    param.m04 = f1;
    param.mText = text;
    param.mPos = mSlots[slot].mXY;
    param.mAlign = align;
    param.mKind = mSlots[slot].mPos->mKind;
    switch (param.mKind) {
    case 1:
        param.mAlign = 1;
        break;
    case 2:
        param.mAlign = 2;
        break;
    }
    param.m24 = 1;
    DialogColor_unk c(color);
    param.mColor.r = c.r;
    param.mColor.g = c.g;
    param.mColor.b = c.b;
    param.mColor.a = c.a;
    param.mSize = fontSize;
    param.m3C = f2;
    param.m40 = offset;
    lbl_8087F008->fn_800DAB68((atn::TextAnimEntry_unk*)&param); // inferred: DialogText_unk is the entry without m44
    mSlots[slot].mXY.x += fn_8006EF48(lbl_8087EEC8, fontSize, text, 1, 1, 0.0f);
}

// inferred: actor taking part in the conversation
static inline bool IsTalking_unk(Actor* actor) {
    return actor->m20 == 1 || actor->m20 == 7;
}

void Dialog::fn_80228FD8() {
    Actor* actor;
    Sequence* event = (Sequence*)m20;
    for (int i = 0; i < (int)event->m164.size(); i++) {
        actor = &event->m164[i];
        if (IsTalking_unk(actor)) {
            if (actor->fn_800128FC()->m55C == 6) {
                actor->fn_800128FC()->fn_8016EB48(0, 0, 0);
            }
            if (actor->fn_800128FC()->mFlag6) {
                actor->fn_800128FC()->fn_80155DAC(0);
            }
            if (actor->fn_800128FC()->m1208 != 0) {
                actor->fn_800128FC()->fn_801750FC();
            }
            actor->fn_80012054(0, 1, 0x14, 1.0f, 0.0f);
        }
    }
    if (lbl_8087F430 != 0) {
        m118 = lbl_8087F430->fn_80370174(3);
        lbl_8087F430->fn_80370320(3, 1, 0);
        GameCamera* camera = &lbl_8087F430->mCamera;
        if (camera->m7FC != 0) {
            camera->fn_80389838(0);
        }
    }
    lbl_8087F008->fn_800DAA3C(0);
    lbl_8087EF8C->m778 = 0x11;
    m150 = 0;
    mFog = lbl_8087EFA8->mDof;
    m198 = 0;
    m199 = 1;
}

int Dialog::fn_802291BC() {
    if (lbl_8087F008->mA4 == 0) {
        return 0;
    }
    if (m10C->IsFlag_unk(4) && lbl_8087F008->mA4 <= -1) {
        m10C->mSpeed = 1.0f;
        m10C->fn_800D246C(0);
        m10C->mFlags &= ~4;
    }
    return 1;
}

void Dialog::fn_80229240() {
    lbl_8087EF8C->m778 = 14;
    if (lbl_8087F430 != 0) {
        lbl_8087F430->fn_80370320(3, m118, 0);
    }
    m150 = -1;
    fn_802292AC(1);
    m199 = 0;
}

void Dialog::fn_802292AC(int hide) {
    if (hide != 0) {
        for (int i = 0; i < 4; i++) {
            DialogHead* head = mSlots[i].mHead;
            if (head != 0) {
                head->mFlags |= 4;
                head->fn_800D246C(1);
            }
        }
    }
    ResetPos_unk();
    m198 = 0;
    m10C->mSpeed = -1.0f;
    m10C->mFlags &= ~4;
    m10C->fn_800D246C(0);
    lbl_8087F008->fn_800DAA3C(10);
    lbl_8087F540->m2390 = 0;
    m110 = 0;
}

void Dialog::fn_80229414() {
    if (fn_800A555C(lbl_8087EF70, 0, 4) != 0 || lbl_8087F540->m2448 != 0) {
        if (m110 == 1 && lbl_8087F008->mA4 <= -1) {
            if (lbl_8087F008->fn_800DBCC8() != 0) {
                lbl_8087F540->fn_80489C98();
                lbl_8087F008->fn_800DBC1C();
                m110 = 3;
            } else {
                lbl_8087F540->fn_80489C98();
                lbl_8087F008->fn_800DBC1C();
                m110 = 2;
                m114 = 2;
                m198 = 1;
            }
        }
        if (m110 == 3) {
            fn_800C31F4(sSound, 0, -1, 1.0f);
            fn_802292AC(0);
            for (int i = 0; i < 4; i++) {
                if (mSlots[i].mHead != 0) {
                    mSlots[i].mHead->fn_80227F78(&m184);
                }
            }
            if (lbl_8087F498 != 0) {
                lbl_8087F498->fn_803EBAC8(15, 1);
            }
        }
    }
    if (m110 == 1 && lbl_8087F008->mA4 <= -1 && lbl_8087F008->fn_800DBCC8() != 0) {
        lbl_8087F540->fn_80489C98();
        lbl_8087F008->fn_800DBC1C();
        m110 = 2;
        m114 = 2;
        m198 = 1;
    }
    if (m110 == 0 && lbl_8087F540->m70 != 0 && lbl_8087F540->m70->m194 == 10) {
        m110 = 1;
    }
    if (m110 == 2) {
        if (m114 == 0) {
            m110 = 3;
        }
        if (m114 > 0) {
            m114--;
        }
    }
}

// NONMATCHING: 99.32% - the original keeps the strength-reduced pointer in r30 and the character in
// r31 (tried the declaration orders and a pointer loop)
// inferred: character shown by a head (name invented)
inline CharaTask* HeadChara_unk(DialogHead* head) {
    return head->m1428;
}

DialogHead* Dialog::fn_8022960C(Actor* actor) {
    if (actor == 0 || actor->fn_80012934() == 0) {
        return 0;
    }
    for (int i = 0; i < m48; i++) {
        DialogHead* head = mHeads[i].mHead;
        if (head != 0 && !head->IsFlag_unk(4) && HeadChara_unk(head) == actor->fn_80012934()) {
            return mHeads[i].mHead;
        }
    }
    return 0;
}

int Dialog::vf0C() {
    for (int i = 0; i < m48; i++) {
        DialogHead* head = mHeads[i].mHead;
        if (head != 0) {
            if (head->IsFlag_unk(2)) {
                head->fn_800D246C(0);
                mHeads[i].mHead->mFlags |= 4;
            } else {
                return 0;
            }
        }
    }
    if (!m10C->IsFlag_unk(2)) {
        return 0;
    }
    if (m120.fn_800D59B8() != 0) {
        return 0;
    }
    m10C->mFlags |= 4;
    m10C->mRepeat = 0;
    return 1;
}

#define DIALOG_MIN_UNK(a, b) ((a) < (b) ? (a) : (b))

// inferred: a + t * (b - a) with the target by reference (name invented)
static inline float LerpF_unk(float a, const float& b, float t) {
    return a + t * (b - a);
}

// inferred: the render settings through an accessor: the original keeps both loads (0x80229964, 0x802299B4) in r8, behind
// the fields of the fog (name invented)
static inline atn::RenderConfig* Render_unk() {
    return lbl_8087EFA8;
}

// inferred: fog of the render settings faded from `src` to the dialog fog (name invented)
static inline void FadeFog_unk(const DofParam_unk& src, float t) {
    DofParam_unk fog = src;
    // inferred: turned on in two steps: the original gives its 1 the register before the integer fields (li r3 at
    // 0x8022990C, r0/r4-r7 for the fields); any constant assigned directly (more than 300 forms) takes the last one, r8
    fog.mEnabled = 0;
    fog.mEnabled++;
    fog.mStart = LerpF_unk(src.mStart, lbl_8087DBB8, t);
    fog.mEnd = LerpF_unk(src.mEnd, lbl_8087DBBC, t);
    fog.mNearStart = LerpF_unk(src.mNearStart, lbl_8087DBC0, t);
    fog.mNearEnd = LerpF_unk(src.mNearEnd, lbl_8087DBC4, t);
    fog.mBlurWidth = LerpF_unk(src.mBlurWidth, lbl_8087DBC8, t);
    fog.mBlurHeight = LerpF_unk(src.mBlurWidth, lbl_8087DBCC, t);
    Render_unk()->mDof = fog;
}

void Dialog::fn_802297AC() {
    if (!m10C->IsFlag_unk(4) && m10C->mSpeed < 0.0f && m10C->mFrame <= 1.0f) {
        m10C->mFlags |= 4;
    }
    if (lbl_8087F0A8 != 0) {
        Input_unk* input = &lbl_8087F0A8->mInput;
        ButtonUv_unk uv = input->fn_80124C6C(0);
        m10C->SetParam2_unk("btnUv", uv);
        m10C->SetParam2_unk("btnUvMask", uv);
    }
    fn_80229414();
    lbl_8087F008->fn_800D9560();
    if (lbl_8087F0A8 != 0) {
        lbl_8087F0A8->mInput.fn_80122330(0);
    }
    if (m150 >= 0 && ++m150 <= 30) {
        float t = DIALOG_MIN_UNK(1.0f, m150 / 30.0f);
        FadeFog_unk(mFog, t);
        ColorMatrixParam_unk bloom = Render_unk()->m324;
        bloom.mEnabled = 1;
        bloom.mMono = 1;
        bloom.mMonoRate = lbl_8087DBD0 + t * (lbl_8087DBD4 - lbl_8087DBD0);
        lbl_8087EFA8->m324 = bloom;
    }
}

void Dialog::vf14() {
    if (m150 >= 0) {
        float w = lbl_8087EEE0->mWidth;
        float h = lbl_8087EEE0->mHeight;
        float t = DIALOG_MIN_UNK(1.0f, m150 / 30.0f);
        atn::Color c(0.0f, 0.0f, 0.0f, 0.75f * t);
        lbl_8087EEB0->fn_8005E7F4(c.ToU32(), 0, &m120, 0.0f, h - 256.0f, 100.0f, w, 256.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    }
}

Dialog::~Dialog() {}

void Dialog::vf10() {}

} // namespace Event
