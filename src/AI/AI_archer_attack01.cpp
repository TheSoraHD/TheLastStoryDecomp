#include "std/msl_size.h"
#include "db/BulletParam_unk.h"
#include "game/CharaTask.h"
#include "game/CharaManager.h"
#include "game/PlayerTask.h"
#include "game/SkillEffectManager.h"
#include "std/string.h"
#include "std/new.h"
#include "std/tree.h"
#include "atn/Memory.h"
#include "AI/AIValue_unk.h"
#include "game/AiScriptIO_unk.h"
#include "std/string_members.h"

struct AIStringWithAllocator_unk;

// inferred: global AI state. The three objects are separate (the code addresses each one with its own
// lis/addi except where MWCC derives lbl_807C6A40 from lbl_807C68C0 + 0x180), so they are defined
// in this file in .bss order. Input and output blocks: AiScriptInput_unk / AiScriptOutput_unk (game/AiTarget.h).
struct AiTargets_unk { // lbl_807C6B30 (0x48)
    CharaTask* m00; // 0x00: leader (set by fn_8001C088)
    CharaTask* m04; // 0x04: selected target
    CharaTask* m08[16]; // 0x08: candidates (fn_8001A464)
};

extern "C" {

extern CharaManager<PlayerTask>* lbl_8087F8A0;
AiScriptInput_unk lbl_807C68C0;
AiScriptOutput_unk lbl_807C6A40;
AiTargets_unk lbl_807C6B30;
int fn_8001B5B4(atn::Vector3 pos, int arg);
int fn_8001BA88(CharaTask* chara, int point, int a, int b, float c, float d, float e); // inferred: route point search
extern double lbl_8072FF68;
extern unsigned char lbl_807C6B78[];
struct AIScriptMap_unk;
extern AIScriptMap_unk lbl_807C6B84; // inferred: the script map (see AIScriptMap_unk)
// inferred: the two flags of the result of the script map insert (.sdata of this unit: true, then false kept in
// .sdata with explicit_zero_data)
bool lbl_8087D6F0 = true;
#pragma push
#pragma explicit_zero_data on
bool lbl_8087D6F1 = false;
#pragma pop
void __register_global_object(void* object, void (*destructor)(void*, int), void* dso);
int fn_80018078(void* routes, CharaTask* chara);
int fn_80018BAC(void* routes, CharaTask* chara);
void fn_8001AEDC(unsigned int mode, int* a, int* b, int* c, int* d);
void fn_8001A464(CharaTask** list);
void fn_8001A65C(CharaTask** list);
void fn_8001A788(CharaTask** list);
int fn_8001BE00(CharaTask* chara);
int fn_8001B634(CharaTask* chara); // inferred: item to use (0: none)
int fn_8003CDB0();
int fn_8003D298(int a, int b);
float fn_8001BD14(CharaTask* chara); // inferred: attack range of the character
float fn_8001AD80(CharaTask* a, CharaTask* b);
int fn_8001BEB0(CharaTask* chara);
void fn_8001C068(CharaTask* chara, const char* name);
int fn_8001C01C(CharaTask* chara);
int fn_8001A444(int index);
int fn_8001B984(CharaTask* chara); // inferred: item to use (as fn_8001B634)
int fn_8001BF44(CharaTask* a, CharaTask* b);
int fn_8001BF58(CharaTask* chara);
int fn_8001BF64(CharaTask* chara);
int fn_8001BE90(CharaTask* chara);
void fn_8001B4CC(int value);
void fn_8001B508(const char* motion, CharaTask* target);
int fn_8001C038(CharaTask* chara);
int fn_8001BF4C(CharaTask* chara);
void fn_8001BADC(CharaTask* chara, int arg);
int fn_8001B5DC(CharaTask* chara); // inferred: item to use (as fn_8001B634)
int fn_8001BC80(CharaTask* chara, int index);
int fn_8001BC38(CharaTask* chara, int slot);
int fn_8001BEE0(CharaTask* chara); // inferred: hit points in percent
int fn_8003D3F8();
void fn_8001A510(CharaTask** list);
void fn_8001A8A4(int kind, int mode, CharaTask** list);
int fn_8001AC54(CharaTask** list);
int fn_8001BB04(CharaTask* chara, int slot, CharaTask* target);
int fn_8003D084(CharaTask* target);
int fn_8001B714(CharaTask* chara); // inferred: item to use (as fn_8001B634)
int fn_8001BAA4(CharaTask* chara, int arg);
float fn_8001ADE8(int id, CharaTask* chara); // inferred: distance for skill id
int fn_8001BCB4(CharaTask* chara, int slot); // inferred: slot holds a usable skill
int fn_8001B4A4();
class NpcTask* fn_8001AEBC(int id); // inferred: NPC with that id (AI/AiCommon_unk)
int rand();
int fn_8003DBA4();
int fn_8003D6E8();
void fn_8001C284();
void fn_8001E730();
void* fn_8001EA18(const char* name);
AiScriptInput_unk* fn_8001C260();
AiScriptOutput_unk* fn_8001C26C();
AiTargets_unk* fn_8001C278();
int fn_8001ECD0(void*, int);
void fn_8001E1D0(void*, void*, const AIStringWithAllocator_unk*);
}

namespace AI {

namespace Script {

// inferred: base of the AI scripts (only its RTTI is left in .data). The virtuals take no
// arguments and do not use the object: the scripts work on the global AI state
// (lbl_807C68C0, lbl_807C6A40). vf08 is overridden by every script; the defaults return -1.
class CharaAi {
public:
    virtual int vf08() = 0;
    virtual int vf0C(); // 0x8001EDE8
    virtual int vf10(); // 0x8001EDF0
    virtual int vf14(); // 0x8001EDF8
    virtual int vf18(); // 0x8001EE00
    virtual int vf1C(); // 0x8001EE08
    virtual int vf20(); // 0x8001EE10
    virtual int vf24(); // 0x8001EE18
    virtual int vf28(); // 0x8001EE20
    virtual int vf2C(); // 0x8001EE28
    virtual int vf30(); // 0x8001EE30
    virtual int vf34(); // 0x8001EE38
    virtual int vf38(); // 0x8001EE40
    virtual int vf3C(); // 0x8001EE48
    virtual int vf40(); // 0x8001EE50
};

// inferred: one class per script name registered by fn_8001C284 (vtable slots from .data)
class AI_archer_attack01 : public CharaAi {
public:
    AI_archer_attack01();
    static int fn_8001FB08(); // 0x8001FB08
    virtual int vf08(); // 0x8001EE58
    virtual int vf0C(); // 0x8001F6F8
    virtual int vf18(); // 0x8001F248
    virtual int vf1C(); // 0x8001F814
    virtual int vf20(); // 0x8001EEBC
    virtual int vf24(); // 0x8001F478
    virtual int vf28(); // 0x8001F944
    virtual int vf2C(); // 0x8001FA2C
    virtual int vf40(); // 0x8001F674
};
class AI_archer_guard01 : public CharaAi {
public:
    AI_archer_guard01();
    static int fn_800209F0(); // 0x800209F0
    virtual int vf08(); // 0x8001FC40
    virtual int vf0C(); // 0x8002055C
    virtual int vf18(); // 0x8002008C
    virtual int vf1C(); // 0x800206B8
    virtual int vf20(); // 0x8001FCB4
    virtual int vf24(); // 0x800202BC
    virtual int vf28(); // 0x8002082C
    virtual int vf2C(); // 0x80020914
    virtual int vf40(); // 0x800204D8
};
class AI_arganan01 : public CharaAi {
public:
    AI_arganan01();
    virtual int vf08(); // 0x80020B28
    virtual int vf0C(); // 0x80020B80
    virtual int vf18(); // 0x80020E64
    virtual int vf20(); // 0x8002113C
    virtual int vf24(); // 0x80020F40
    virtual int vf2C(); // 0x80021038
    virtual int vf40(); // 0x800210AC
};
class AI_buffer_attackstable01 : public CharaAi {
public:
    AI_buffer_attackstable01();
    virtual int vf08(); // 0x800211B0
    virtual int vf0C(); // 0x8002121C
    virtual int vf2C(); // 0x80021404
    virtual int vf40(); // 0x80021478
};
class AI_buffer_guard01 : public CharaAi {
public:
    AI_buffer_guard01();
    virtual int vf08(); // 0x80021508
    virtual int vf0C(); // 0x80021594
    virtual int vf18(); // 0x80021A20
    virtual int vf20(); // 0x80021D40
    virtual int vf24(); // 0x80021AFC
    virtual int vf2C(); // 0x80021C3C
    virtual int vf40(); // 0x80021CB0
};
class AI_buffer_guard02 : public CharaAi {
public:
    AI_buffer_guard02();
    virtual int vf08(); // 0x80021DB4
    virtual int vf0C(); // 0x80021E40
    virtual int vf18(); // 0x80022308
    virtual int vf20(); // 0x80022628
    virtual int vf24(); // 0x800223E4
    virtual int vf2C(); // 0x80022524
    virtual int vf40(); // 0x80022598
};
class AI_buffer_pointguard01 : public CharaAi {
public:
    AI_buffer_pointguard01();
    virtual int vf08(); // 0x8002269C
    virtual int vf0C(); // 0x800226E4
    virtual int vf1C(); // 0x80022C04
    virtual int vf28(); // 0x80022F44
    virtual int vf2C(); // 0x80022BD4
    virtual int vf40(); // 0x80022E20
};
class AI_em_archer_attack02 : public CharaAi {
public:
    AI_em_archer_attack02();
    static int fn_80023C84(); // 0x80023C84
    virtual int vf08(); // 0x80022F74
    virtual int vf0C(); // 0x800237E8
    virtual int vf14(); // 0x80023C54
    virtual int vf18(); // 0x80023338
    virtual int vf1C(); // 0x80023960
    virtual int vf20(); // 0x80022FAC
    virtual int vf24(); // 0x80023568
    virtual int vf28(); // 0x80023A90
    virtual int vf2C(); // 0x80023B78
    virtual int vf40(); // 0x80023764
};
class AI_em_bridge_archer : public CharaAi {
public:
    AI_em_bridge_archer();
    virtual int vf08(); // 0x80023DBC
    virtual int vf0C(); // 0x80023E90
    virtual int vf18(); // 0x8002403C
    virtual int vf24(); // 0x800240C0
    virtual int vf2C(); // 0x80023DEC
    virtual int vf40(); // 0x80023FAC
};
class AI_em_monster_attack01 : public CharaAi {
public:
    AI_em_monster_attack01();
    virtual int vf08(); // 0x800240F0
    virtual int vf0C(); // 0x80024540
    virtual int vf1C(); // 0x80024110
    virtual int vf20(); // 0x8002433C
    virtual int vf28(); // 0x80024254
    virtual int vf40(); // 0x800244B0
};
class AI_em_scout : public CharaAi {
public:
    AI_em_scout();
    static int fn_80024BC0(); // 0x80024BC0
    virtual int vf08(); // 0x80024718
    virtual int vf0C(); // 0x80024608
    virtual int vf14(); // 0x80024A5C
    virtual int vf1C(); // 0x80024B50
    virtual int vf24(); // 0x800248CC
    virtual int vf28(); // 0x800249EC
    virtual int vf2C(); // 0x80024824
    virtual int vf40(); // 0x80024760
};
class AI_em_sword_attack01 : public CharaAi {
public:
    AI_em_sword_attack01();
    virtual int vf08(); // 0x80024D6C
    virtual int vf0C(); // 0x80025478
    virtual int vf18(); // 0x80024E64
    virtual int vf1C(); // 0x80024F9C
    virtual int vf20(); // 0x800251B4
    virtual int vf24(); // 0x80024DCC
    virtual int vf28(); // 0x800250CC
    virtual int vf40(); // 0x800253E8
};
class AI_em_sword_attack02 : public CharaAi {
public:
    AI_em_sword_attack02();
    virtual int vf08(); // 0x8002552C
    virtual int vf0C(); // 0x80025D2C
    virtual int vf18(); // 0x80025624
    virtual int vf1C(); // 0x8002575C
    virtual int vf20(); // 0x80025A68
    virtual int vf24(); // 0x8002558C
    virtual int vf28(); // 0x80025980
    virtual int vf40(); // 0x80025C9C
};
class AI_em_sword_pointguard01 : public CharaAi {
public:
    AI_em_sword_pointguard01();
    virtual int vf08(); // 0x80025DE0
    virtual int vf0C(); // 0x80026570
    virtual int vf1C(); // 0x80025E30
    virtual int vf20(); // 0x80026310
    virtual int vf28(); // 0x800261C0
    virtual int vf40(); // 0x800264E0
};
class AI_em_type003 : public CharaAi {
public:
    AI_em_type003();
    virtual int vf08(); // 0x80026A40
    virtual int vf0C(); // 0x80026D78
    virtual int vf1C(); // 0x80026AB8
    virtual int vf28(); // 0x80026BEC
    virtual int vf40(); // 0x80026CD4
};
class AI_em_type010 : public CharaAi {
public:
    AI_em_type010();
    virtual int vf08(); // 0x80026E94
    virtual int vf0C(); // 0x80026F30
    virtual int vf1C(); // 0x800270B8
    virtual int vf28(); // 0x800271EC
    virtual int vf40(); // 0x800272D4
};
class AI_em_type102 : public CharaAi {
public:
    AI_em_type102();
    virtual int vf08(); // 0x80027444
    virtual int vf0C(); // 0x800274F0
    virtual int vf18(); // 0x8002765C
    virtual int vf24(); // 0x800276D4
    virtual int vf2C(); // 0x80027458
    virtual int vf40(); // 0x800275CC
};
class AI_em_type103 : public CharaAi {
public:
    AI_em_type103();
    static int fn_800281A0(); // 0x800281A0
    virtual int vf08(); // 0x80028178
    virtual int vf0C(); // 0x8002779C
    virtual int vf18(); // 0x80027954
    virtual int vf1C(); // 0x80027E54
    virtual int vf20(); // 0x80027BB0
    virtual int vf24(); // 0x8002806C
    virtual int vf28(); // 0x80027F84
    virtual int vf2C(); // 0x80027704
    virtual int vf40(); // 0x80027B2C
};
class AI_em_type104 : public CharaAi {
public:
    AI_em_type104();
    static int fn_80028D00(); // 0x80028D00
    virtual int vf08(); // 0x80028CD8
    virtual int vf0C(); // 0x8002836C
    virtual int vf18(); // 0x800284B4
    virtual int vf1C(); // 0x800289B4
    virtual int vf20(); // 0x80028710
    virtual int vf24(); // 0x80028BCC
    virtual int vf28(); // 0x80028AE4
    virtual int vf2C(); // 0x800282D4
    virtual int vf40(); // 0x8002868C
};
class AI_em_type105 : public CharaAi {
public:
    AI_em_type105();
    static int fn_80029500(); // 0x80029500
    virtual int vf08(); // 0x80028E34
    virtual int vf0C(); // 0x800292B0
    virtual int vf18(); // 0x80028F3C
    virtual int vf20(); // 0x80028E64
    virtual int vf24(); // 0x80029018
    virtual int vf2C(); // 0x80029424
    virtual int vf40(); // 0x8002922C
};
class AI_em_type106 : public CharaAi {
public:
    AI_em_type106();
    static int fn_80029B68(); // 0x80029B68
    virtual int vf08(); // 0x8002973C
    virtual int vf0C(); // 0x8002962C
    virtual int vf14(); // 0x80029A84
    virtual int vf1C(); // 0x80029AFC
    virtual int vf24(); // 0x800298F0
    virtual int vf28(); // 0x80029A14
    virtual int vf2C(); // 0x80029848
    virtual int vf40(); // 0x80029784
};
class AI_fr_archer_pick01 : public CharaAi {
public:
    AI_fr_archer_pick01();
    static int fn_8002AD40(); // 0x8002AD40
    virtual int vf08(); // 0x80029D18
    virtual int vf0C(); // 0x8002A774
    virtual int vf18(); // 0x8002A1FC
    virtual int vf1C(); // 0x8002A968
    virtual int vf20(); // 0x80029D7C
    virtual int vf24(); // 0x8002A42C
    virtual int vf28(); // 0x8002AB7C
    virtual int vf2C(); // 0x8002AC64
    virtual int vf40(); // 0x8002A6F0
};
class AI_fr_buffer_pick01 : public CharaAi {
public:
    AI_fr_buffer_pick01();
    virtual int vf08(); // 0x8002AE78
    virtual int vf0C(); // 0x8002AE98
    virtual int vf18(); // 0x8002B358
    virtual int vf20(); // 0x8002B53C
    virtual int vf24(); // 0x8002B434
    virtual int vf2C(); // 0x8002B4C8
    virtual int vf40(); // 0x8002B788
};
class AI_fr_follow_player : public CharaAi {
public:
    AI_fr_follow_player();
    virtual int vf08(); // 0x8002B818
    virtual int vf14(); // 0x8002B88C
    virtual int vf20(); // 0x8002B8FC
};
class AI_fr_magic_pick01 : public CharaAi {
public:
    AI_fr_magic_pick01();
    virtual int vf08(); // 0x8002B9D0
    virtual int vf0C(); // 0x8002BA24
    virtual int vf18(); // 0x8002BBEC
    virtual int vf20(); // 0x8002C00C
    virtual int vf24(); // 0x8002BCC8
    virtual int vf2C(); // 0x8002BF30
    virtual int vf40(); // 0x8002C260
};
class AI_fr_magic_pick02 : public CharaAi {
public:
    AI_fr_magic_pick02();
    virtual int vf08(); // 0x8002C2F0
    virtual int vf0C(); // 0x8002C354
    virtual int vf18(); // 0x8002CC58
    virtual int vf20(); // 0x8002C7D8
    virtual int vf24(); // 0x8002CD34
    virtual int vf2C(); // 0x8002C680
    virtual int vf40(); // 0x8002D108
};
class AI_fr_runaway : public CharaAi {
public:
    AI_fr_runaway();
    virtual int vf08(); // 0x8002D36C
    virtual int vf0C(); // 0x8002D294
    virtual int vf14(); // 0x8002D554
    virtual int vf18(); // 0x8002D648
    virtual int vf24(); // 0x8002D474
    virtual int vf40(); // 0x8002D3B0
};
class AI_fr_sword_attack01 : public CharaAi {
public:
    AI_fr_sword_attack01();
    virtual int vf08(); // 0x8002D704
    virtual int vf0C(); // 0x8002DE6C
    virtual int vf18(); // 0x8002D7F4
    virtual int vf1C(); // 0x8002D960
    virtual int vf20(); // 0x8002DB78
    virtual int vf24(); // 0x8002D75C
    virtual int vf28(); // 0x8002DA90
    virtual int vf40(); // 0x8002DDDC
};
class AI_fr_sword_pick01 : public CharaAi {
public:
    AI_fr_sword_pick01();
    virtual int vf08(); // 0x8002DF20
    virtual int vf0C(); // 0x8002E93C
    virtual int vf18(); // 0x8002E0FC
    virtual int vf1C(); // 0x8002E268
    virtual int vf20(); // 0x8002E564
    virtual int vf24(); // 0x8002DF78
    virtual int vf28(); // 0x8002E47C
    virtual int vf40(); // 0x8002E8AC
};
class AI_fr_sword_pointguard : public CharaAi {
public:
    AI_fr_sword_pointguard();
    virtual int vf08(); // 0x8002EB20
    virtual int vf0C(); // 0x8002EE58
    virtual int vf1C(); // 0x8002EB98
    virtual int vf28(); // 0x8002ECCC
    virtual int vf40(); // 0x8002EDB4
};
class AI_fr_sword_pointguard01 : public CharaAi {
public:
    AI_fr_sword_pointguard01();
    virtual int vf08(); // 0x8002EF74
    virtual int vf0C(); // 0x8002F704
    virtual int vf1C(); // 0x8002EFC4
    virtual int vf20(); // 0x8002F4A4
    virtual int vf28(); // 0x8002F354
    virtual int vf40(); // 0x8002F674
};
class AI_fr_type005 : public CharaAi {
public:
    AI_fr_type005();
    virtual int vf08(); // 0x8002FBD4
    virtual int vf0C(); // 0x8002FC40
    virtual int vf1C(); // 0x8002FECC
    virtual int vf28(); // 0x8002FD54
    virtual int vf40(); // 0x8002FFE0
};
class AI_fr_warppointescape : public CharaAi {
public:
    AI_fr_warppointescape();
    static int fn_80030494(); // 0x80030494
    virtual int vf08(); // 0x800300CC
    virtual int vf0C(); // 0x8003002C
    virtual int vf14(); // 0x80030220
    virtual int vf18(); // 0x800303C0
    virtual int vf20(); // 0x800302A0
    virtual int vf24(); // 0x800302F0
    virtual int vf40(); // 0x8003015C
};
class AI_jackal01 : public CharaAi {
public:
    AI_jackal01();
    static int fn_800314B0(); // 0x800314B0
    virtual int vf08(); // 0x8003068C
    virtual int vf0C(); // 0x80031004
    virtual int vf18(); // 0x80030AFC
    virtual int vf1C(); // 0x80031178
    virtual int vf20(); // 0x80030700
    virtual int vf24(); // 0x80030D2C
    virtual int vf28(); // 0x800312EC
    virtual int vf2C(); // 0x800313D4
    virtual int vf40(); // 0x80030F80
};
class AI_magic_attack01 : public CharaAi {
public:
    AI_magic_attack01();
    virtual int vf08(); // 0x80031758
    virtual int vf0C(); // 0x80031688
    virtual int vf18(); // 0x80031C04
    virtual int vf20(); // 0x800317AC
    virtual int vf24(); // 0x800319AC
    virtual int vf2C(); // 0x80031B28
    virtual int vf40(); // 0x8003191C
};
class AI_magic_attack01_2 : public CharaAi {
public:
    AI_magic_attack01_2();
    virtual int vf08(); // 0x80031DE4
    virtual int vf0C(); // 0x80031CE0
    virtual int vf18(); // 0x80032348
    virtual int vf20(); // 0x80031E38
    virtual int vf24(); // 0x80032090
    virtual int vf2C(); // 0x8003226C
    virtual int vf40(); // 0x80032000
};
class AI_magic_attack02 : public CharaAi {
public:
    AI_magic_attack02();
    virtual int vf08(); // 0x80032424
    virtual int vf0C(); // 0x80032470
    virtual int vf18(); // 0x800328D8
    virtual int vf20(); // 0x80032768
    virtual int vf24(); // 0x800329B4
    virtual int vf2C(); // 0x8003268C
    virtual int vf40(); // 0x80032D60
};
class AI_magic_attackstable01 : public CharaAi {
public:
    AI_magic_attackstable01();
    virtual int vf08(); // 0x80032F04
    virtual int vf0C(); // 0x80032DF0
    virtual int vf2C(); // 0x80032FA8
    virtual int vf40(); // 0x80032F18
};
class AI_magic_cure01 : public CharaAi {
public:
    AI_magic_cure01();
    virtual int vf08(); // 0x80033020
    virtual int vf0C(); // 0x80033040
    virtual int vf18(); // 0x80033418
    virtual int vf20(); // 0x800335FC
    virtual int vf24(); // 0x800334F4
    virtual int vf2C(); // 0x80033588
    virtual int vf40(); // 0x80033764
};
class AI_magic_guard01 : public CharaAi {
public:
    AI_magic_guard01();
    virtual int vf08(); // 0x800337F4
    virtual int vf0C(); // 0x80033854
    virtual int vf18(); // 0x80033978
    virtual int vf20(); // 0x80033CF4
    virtual int vf24(); // 0x80033A54
    virtual int vf2C(); // 0x80033C18
    virtual int vf40(); // 0x80033EA8
};
class AI_magic_guard01_2 : public CharaAi {
public:
    AI_magic_guard01_2();
    virtual int vf08(); // 0x80033F38
    virtual int vf0C(); // 0x80033F98
    virtual int vf18(); // 0x800340F0
    virtual int vf20(); // 0x800344C4
    virtual int vf24(); // 0x800341CC
    virtual int vf2C(); // 0x800343E8
    virtual int vf40(); // 0x800346D0
};
class AI_magic_guard02 : public CharaAi {
public:
    AI_magic_guard02();
    virtual int vf08(); // 0x80034760
    virtual int vf0C(); // 0x800347C0
    virtual int vf18(); // 0x80034A44
    virtual int vf20(); // 0x80035030
    virtual int vf24(); // 0x80034B20
    virtual int vf2C(); // 0x80034F54
    virtual int vf40(); // 0x800351E4
};
class AI_np_approach : public CharaAi {
public:
    AI_np_approach();
    virtual int vf08(); // 0x80035274
    virtual int vf0C(); // 0x800352E8
    virtual int vf14(); // 0x80035440
    virtual int vf20(); // 0x800354C4
    virtual int vf34(); // 0x800355FC
};
class AI_np_approach_plus : public CharaAi {
public:
    AI_np_approach_plus();
    virtual int vf08(); // 0x8003574C
    virtual int vf0C(); // 0x800357BC
    virtual int vf14(); // 0x80035914
    virtual int vf20(); // 0x80035998
    virtual int vf34(); // 0x80035AD0
};
class AI_np_follow_player : public CharaAi {
public:
    AI_np_follow_player();
    virtual int vf08(); // 0x80035C20
    virtual int vf14(); // 0x80035C94
    virtual int vf20(); // 0x80035D04
};
class AI_np_tagger_random : public CharaAi {
public:
    AI_np_tagger_random();
    virtual int vf08(); // 0x80035D18
    virtual int vf0C(); // 0x80035D2C
    virtual int vf14(); // 0x80035EB4
};
class AI_np_type001 : public CharaAi {
public:
    AI_np_type001();
    virtual int vf08(); // 0x80035EE4
    virtual int vf0C(); // 0x80036048
    virtual int vf14(); // 0x80035FD0
};
class AI_np_type002 : public CharaAi {
public:
    AI_np_type002();
    virtual int vf08(); // 0x80036148
    virtual int vf0C(); // 0x800361C0
    virtual int vf14(); // 0x800362C0
    virtual int vf20(); // 0x80036580
};
class AI_np_type003 : public CharaAi {
public:
    AI_np_type003();
    virtual int vf08(); // 0x80036600
    virtual int vf0C(); // 0x80036688
    virtual int vf14(); // 0x80036788
    virtual int vf20(); // 0x80036A08
};
class AI_np_type004 : public CharaAi {
public:
    AI_np_type004();
    virtual int vf08(); // 0x80036A88
    virtual int vf14(); // 0x80036AA8
    virtual int vf20(); // 0x80036B20
};
class AI_np_type005 : public CharaAi {
public:
    AI_np_type005();
    virtual int vf08(); // 0x80036C94
    virtual int vf14(); // 0x80036B34
    virtual int vf20(); // 0x80036BE8
};
class AI_np_wait_reaction : public CharaAi {
public:
    AI_np_wait_reaction();
    virtual int vf08(); // 0x80036CC4
    virtual int vf0C(); // 0x80036CF8
    virtual int vf34(); // 0x80036E3C
};
class AI_np_wait_reaction_minus : public CharaAi {
public:
    AI_np_wait_reaction_minus();
    virtual int vf08(); // 0x80036F8C
    virtual int vf0C(); // 0x80036FCC
    virtual int vf34(); // 0x800370D4
};
class AI_np_wait_reaction_minus2 : public CharaAi {
public:
    AI_np_wait_reaction_minus2();
    virtual int vf08(); // 0x800371E0
    virtual int vf0C(); // 0x80037220
    virtual int vf34(); // 0x80037364
};
class AI_np_wait_reaction_plus : public CharaAi {
public:
    AI_np_wait_reaction_plus();
    virtual int vf08(); // 0x800374E0
    virtual int vf0C(); // 0x80037520
    virtual int vf34(); // 0x80037664
};
class AI_quark01 : public CharaAi {
public:
    AI_quark01();
    static int fn_800384DC(); // 0x800384DC
    virtual int vf08(); // 0x800377AC
    virtual int vf0C(); // 0x8003806C
    virtual int vf18(); // 0x80037944
    virtual int vf1C(); // 0x80037AB0
    virtual int vf20(); // 0x80037D20
    virtual int vf24(); // 0x80037854
    virtual int vf28(); // 0x80037C38
    virtual int vf38(); // 0x8003818C
    virtual int vf3C(); // 0x80038338
    virtual int vf40(); // 0x80037FDC
};
class AI_quark02 : public CharaAi {
public:
    AI_quark02();
    virtual int vf08(); // 0x80038674
    virtual int vf0C(); // 0x80038750
    virtual int vf40(); // 0x800386C0
};
class AI_silence_guard01 : public CharaAi {
public:
    AI_silence_guard01();
    virtual int vf08(); // 0x800388C4
    virtual int vf0C(); // 0x80038924
    virtual int vf18(); // 0x80038A30
    virtual int vf1C(); // 0x80038CA8
    virtual int vf24(); // 0x80038B0C
    virtual int vf40(); // 0x80038C18
};
class AI_sword_guard01 : public CharaAi {
public:
    AI_sword_guard01();
    virtual int vf08(); // 0x80038D90
    virtual int vf0C(); // 0x80039624
    virtual int vf18(); // 0x80038ED4
    virtual int vf1C(); // 0x80039040
    virtual int vf20(); // 0x800392C8
    virtual int vf24(); // 0x80038DF8
    virtual int vf28(); // 0x800391E0
    virtual int vf38(); // 0x8003975C
    virtual int vf40(); // 0x80039594
};
class AI_sword_leaderguard01 : public CharaAi {
public:
    AI_sword_leaderguard01();
    virtual int vf08(); // 0x80039908
    virtual int vf0C(); // 0x8003A0D4
    virtual int vf1C(); // 0x80039950
    virtual int vf20(); // 0x80039E74
    virtual int vf28(); // 0x80039D24
    virtual int vf40(); // 0x8003A044
};
class AI_sword_leaderguard02 : public CharaAi {
public:
    AI_sword_leaderguard02();
    virtual int vf08(); // 0x8003A580
    virtual int vf0C(); // 0x8003AD38
    virtual int vf1C(); // 0x8003A5C8
    virtual int vf20(); // 0x8003AAD8
    virtual int vf28(); // 0x8003A988
    virtual int vf40(); // 0x8003ACA8
};
class AI_sword_leaderguard03 : public CharaAi {
public:
    AI_sword_leaderguard03();
    static int fn_8003BEB0(); // 0x8003BEB0
    virtual int vf08(); // 0x8003B2A4
    virtual int vf0C(); // 0x8003BA30
    virtual int vf1C(); // 0x8003B2F4
    virtual int vf20(); // 0x8003B7D0
    virtual int vf28(); // 0x8003B680
    virtual int vf40(); // 0x8003B9A0
};
class AI_sword_pointguard01 : public CharaAi {
public:
    AI_sword_pointguard01();
    virtual int vf08(); // 0x8003C074
    virtual int vf0C(); // 0x8003C804
    virtual int vf1C(); // 0x8003C0C4
    virtual int vf20(); // 0x8003C5A4
    virtual int vf28(); // 0x8003C454
    virtual int vf40(); // 0x8003C774
};
class AI_return_guard01 : public CharaAi {
public:
    AI_return_guard01();
    virtual int vf08(); // 0x8003CBE0
    virtual int vf0C(); // 0x8003CCD4
    virtual int vf3C(); // 0x8003CDA8
    virtual int vf40(); // 0x8003CC44
};
} // namespace Script
} // namespace AI

// Script primitives. The script steps are built from these inline helpers (inferred from the code:
// every step repeats the same instruction sequences, so they were inlined from common functions).

// inferred: random value in [center - width / 2, center + width / 2)
static inline int RandRange_unk(int center, int width) {
    int lo = center - width / 2;
    int range = center + width / 2 - lo;
    if (range > 0) {
        lo += rand() % range;
    }
    return lo;
}

// inferred: issues a command to the character (fn_8001AEDC takes its four arguments by address)
static inline void Command_unk(int mode, int a, int b, int c, int d) {
    int a_;
    int b_;
    int c_;
    int d_;
    d_ = d;
    c_ = c;
    b_ = b;
    a_ = a;
    fn_8001AEDC(mode, &a_, &b_, &c_, &d_);
}

// inferred: same command, with the argument slots laid out from the last one (em_type003 vf08)
static inline void CommandR_unk(int mode, int a, int b, int c, int d) {
    int d_;
    int c_;
    int b_;
    int a_;
    d_ = d;
    c_ = c;
    b_ = b;
    a_ = a;
    fn_8001AEDC(mode, &a_, &b_, &c_, &d_);
}

// inferred: 1 (and out.m00 set) while out.m10 is still 0
static inline int CheckCount_unk() {
    if (lbl_807C6A40.mC0 >= 1) {
        return -1;
    }
    lbl_807C6A40.mValid = 1;
    return 1;
}

// inferred: attacks the target (in.m20) after a random delay around in.m50 (in.m54 wide)
static inline int AttackRandom_unk() {
    if (lbl_807C68C0.mDone != 0) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, RandRange_unk(lbl_807C68C0.m48[2], lbl_807C68C0.m48[3]), 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

// inferred: random attack delay around in.m50 (in.m54 wide)
static inline int AttackDelay_unk() {
    return RandRange_unk(lbl_807C68C0.m48[2], lbl_807C68C0.m48[3]);
}

// inferred: random wait time around in.m48 (in.m4C wide)
static inline int WaitDelay_unk() {
    return RandRange_unk(lbl_807C68C0.m48[0], lbl_807C68C0.m48[1]);
}

// inferred: attacks the target if it is still valid (fn_8001BE00), otherwise stops
static inline int AttackValid_unk() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        return -1;
    }
    Command_unk(0, 0, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

// inferred: command 6 on a valid target (returns 9), otherwise stops
static inline int Special_unk() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(6, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    Command_unk(0, 0, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

// inferred: in.m1C (distance to the target) below range
static inline bool InRange_unk(float range) {
    return lbl_807C68C0.mTargetDist < range;
}
// inferred: picks an item to use (stored in in.m64) when the target is in range
static inline bool CanUseItem_unk() {
    if (InRange_unk(9999.0f)) {
        int item = fn_8001B634(lbl_807C68C0.mChara);
        if (item > 0) {
            lbl_807C68C0.m60[1] = item;
            return true;
        }
    }
    return false;
}

// inferred: when the target is out of range, approaches it (command 3, returns 6), otherwise
// command 6 (returns 9)
static inline int ApproachOrSpecial_unk() {
    if (lbl_807C68C0.mDone != 0) {
        if (lbl_807C68C0.mTargetDist > fn_8001BD14(lbl_807C68C0.mChara)) {
            if (lbl_807C68C0.mTarget != 0) {
                Command_unk(3, (int)lbl_807C68C0.mTarget, 30, 0, 0);
            }
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        Command_unk(6, 1, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    return -1;
}

// inferred: 6 (and out.m00 set) when in.m08 is set
static inline int Ready_unk() {
    if (lbl_807C68C0.mDone != 0) {
        lbl_807C6A40.mValid = 1;
        return 6;
    }
    return -1;
}

// inferred: 6 when the target is farther than twice in.m30, otherwise command 5 (returns 8)
static inline int FarOrSpecial_unk() {
    if (lbl_807C68C0.mTargetDist > lbl_807C68C0.m30[0] * 2) {
        lbl_807C6A40.mValid = 1;
        return 6;
    }
    if (lbl_807C68C0.mDone != 0) {
        Command_unk(5, 1, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return -1;
}

// inferred: stops (command 0) when in.m08 is set
static inline int Stop_unk() {
    if (lbl_807C68C0.mDone != 0) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

// inferred: as CanUseItem_unk with the other item selection (fn_8001B5DC)
static inline bool CanUseItem2_unk() {
    if (InRange_unk(9999.0f)) {
        int item = fn_8001B5DC(lbl_807C68C0.mChara);
        if (item > 0) {
            lbl_807C68C0.m60[1] = item;
            return true;
        }
    }
    return false;
}

// inferred: turns towards out.m24 (command 12) once, then returns 3
static inline int Turn_unk() {
    Command_unk(12, lbl_807C6A40.mLocal[4], 20, 0, 0);
    lbl_807C6A40.mLocal[5] = 1;
    lbl_807C6A40.mValid = 1;
    return 3;
}

// inferred: command 6 on out.m18 when the target is in range (returns 4)
static inline int ShootInRange_unk() {
    if (lbl_807C68C0.mDone != 0) {
        if (InRange_unk(9999.0f)) {
            Command_unk(6, lbl_807C6A40.mLocal[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

// inferred: distance between two characters (0 when one is missing)
static inline int Distance_unk(CharaTask* a, CharaTask* b) {
    if (a == 0 || b == 0) {
        return 0;
    }
    return fn_8001AD80(a, b);
}

// inferred: route point near base (within 120, then anywhere), base itself when none is found
static inline int PickPoint_unk(int base) {
    int point;
    if ((point = fn_8001BA88(lbl_807C68C0.mChara, base, 1, -1, 120.0f, 100.0f, 9999.0f)) <= 0 &&
        (point = fn_8001BA88(lbl_807C68C0.mChara, base, 1, -1, -1.0f, 0.0f, 9999.0f)) <= 0) {
        point = base;
    }
    return point;
}

// inferred: distance used by skill id (0 without skill or character)
static inline int SkillDist_unk(int id, CharaTask* chara) {
    if (id <= 0 || chara == 0) {
        return 0;
    }
    return fn_8001ADE8(id, chara);
}

// inferred: approaches the target (command 3) to range, 30 when range is 0
static inline void ApproachTo_unk(int range) {
    Command_unk(3, (int)lbl_807C68C0.mTarget, range, 0, 0);
}
static inline void ApproachRange_unk(int range) {
    if (lbl_807C68C0.mTarget != 0) {
        if (range != 0) {
            ApproachTo_unk(range);
        } else {
            ApproachTo_unk(30);
        }
    }
}

// inferred: picks the target (out of the candidate list in lbl_807C6B30)
static inline bool PickTarget_unk() {
    fn_8001A464(lbl_807C6B30.m08);
    CharaTask** list = lbl_807C6B30.m08;
    fn_8001A65C(list);
    fn_8001A788(list);
    if (list[0] != 0) {
        lbl_807C6B30.m04 = list[0];
        return true;
    }
    lbl_807C6B30.m04 = 0;
    return false;
}

// inferred: result of AI_sword_leaderguard03::fn_8003BEB0 (8 when it issued a command)
static inline int Finish8_unk(int next) {
    if (next == 8) {
        lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
        return 8;
    }
    return next;
}

static inline int Done8_unk(int next) {
    if (next == 8) {
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return next;
}

static inline int Done8Count_unk(int next) {
    if (next == 8) {
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
        return 8;
    }
    return next;
}

static inline int Done8Count2_unk(int next) {
    if (next == 8) {
        lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return next;
}

// inferred: skill out.m1C on the target (command 8, 10)
static inline void UseSkill_unk() {
    Command_unk(8, lbl_807C6A40.mLocal[2], 10, 0, 0);
}

// inferred: command 5
static inline void Special5_unk() {
    Command_unk(5, 1, 0, 0, 0);
}

// inferred: attacks the target (command 4)
static inline void Attack_unk() {
    Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
}

// inferred: command 6 (n) when the target is in range (returns 4)
static inline int ShootN_unk(int n) {
    if (lbl_807C68C0.mDone != 0) {
        if (InRange_unk(9999.0f)) {
            Command_unk(6, n, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

// inferred: as CanUseItem_unk with the third item selection (fn_8001B714)
static inline bool CanUseItem3_unk() {
    if (InRange_unk(9999.0f)) {
        int item = fn_8001B714(lbl_807C68C0.mChara);
        if (item > 0) {
            lbl_807C68C0.m60[1] = item;
            return true;
        }
    }
    return false;
}

// inferred: attacks the target when it is closer than in.m30
static inline int AttackIfNear_unk() {
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

// inferred: waits a random time around in.m48 (in.m4C wide) when in.m08 is set
static inline int WaitRandom_unk() {
    if (lbl_807C68C0.mDone != 0) {
        Command_unk(0, RandRange_unk(lbl_807C68C0.m48[0], lbl_807C68C0.m48[1]), 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

// inferred: attacks the target when it is closer than in.m30 (in.m1C: distance), otherwise waits
// inferred: Command_unk(0) through one more inline level: used where the random wait is nested in
// another step (the inline depth decides the stack order of the command arguments)
static inline void Wait_unk(int frames) {
    Command_unk(0, frames, 0, 0, 0);
}

// inferred: same as WaitRandom_unk with the command through Wait_unk
static inline int WaitRandom2_unk() {
    if (lbl_807C68C0.mDone != 0) {
        Wait_unk(RandRange_unk(lbl_807C68C0.m48[0], lbl_807C68C0.m48[1]));
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

static inline int AttackNear_unk() {
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return WaitRandom2_unk();
}

// inferred: AttackNear_unk with the random wait one inline level deeper (used by em_type103/104)
static inline int WaitRandom3_unk() {
    if (lbl_807C68C0.mDone != 0) {
        Wait_unk(WaitDelay_unk());
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}
static inline int AttackNear3_unk() {
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return WaitRandom3_unk();
}

// inferred: command 6 (n) when in.m08 is set and the target is in range (returns 9)
static inline int Shoot9_unk(int n) {
    if (lbl_807C68C0.mDone != 0 && InRange_unk(9999.0f)) {
        Command_unk(6, n, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    return -1;
}

// inferred: uses an item when fn_8003D084 asks for it (4), waits 15 frames when it asks to (1)
static inline int PickItem_unk() {
    int pick = fn_8003D084(lbl_807C68C0.mTarget);
    if (pick == 4) {
        Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    if (pick == 1) {
        Command_unk(0, 15, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

// inferred: PickItem_unk for the target in out.mWork[1]
static inline int PickItemFor_unk() {
    int pick = fn_8003D084((CharaTask*)lbl_807C6A40.mWork[1]);
    if (pick == 4) {
        Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    if (pick == 1) {
        Command_unk(0, 15, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

// inferred: first candidate of the list as the selected target (lbl_807C6B30.m04)
static inline bool TakeFirst_unk(CharaTask** list) {
    if (list[0] != 0) {
        lbl_807C6B30.m04 = list[0];
        return true;
    }
    lbl_807C6B30.m04 = 0;
    return false;
}

// inferred: casts (command 7) on a valid target (returns 9), otherwise stops
static inline int CastValid_unk() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(7, 0, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    Command_unk(0, 0, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

// inferred: approaches the target when it is farther than in.m44, otherwise casts (command 7)
static inline int ApproachOrCast_unk() {
    if (lbl_807C68C0.mDone != 0) {
        if (lbl_807C68C0.mTargetDist > lbl_807C68C0.m3C[2]) {
            if (lbl_807C68C0.mTarget != 0) {
                Command_unk(3, (int)lbl_807C68C0.mTarget, 30, 0, 0);
            }
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        Command_unk(7, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    return -1;
}

extern "C" void fn_8001C088();
extern "C" void fn_8001C1C0(unsigned char* script);

// inferred: this global sentinel is registered with the destructor for its three linked buckets.
extern "C" void* fn_8003E6B8(void* object, int freeObject);
extern "C" void fn_8003E688();

// inferred: three-word MSL string header; the high bit selects the heap-buffer representation.
// inferred: words of the MSL std::string (__msl_size_t, so the layout also holds on LP64)
struct AIString_unk {
    __msl_size_t mFlags;
    __msl_size_t mSize;
    char* mData;
};

// inferred: operator< of the map's key compare (std::less<std::string>)
static inline bool StrLess_unk(const std::string& a, const std::string& b) {
    return a.compare(b) < 0;
}

// inferred: map value (script name, factory) stored in the node at +0xC; node size 0x1C (fn_8003DD50)
struct AIScriptMapValue_unk {
    std::string first;
    void* second;
};

// inferred: the registry uses an rb-tree node header followed by a string key at +0xC.
struct AIScriptMapNode_unk {
    AIScriptMapNode_unk* mLeft;
    AIScriptMapNode_unk* mRight;
    __msl_size_t mParentColor; // inferred: parent pointer, bit 0 = red (fn_8003E120)
    AIScriptMapValue_unk mValue;

    AIScriptMapNode_unk* Parent() const { return (AIScriptMapNode_unk*)(mParentColor & ~1); }
    bool IsRed() const { return (mParentColor & 1) == 1; }
    void SetRed() { mParentColor |= 1; }
    void SetBlack() { mParentColor &= ~1; }
    void SetParent(AIScriptMapNode_unk* parent) { mParentColor = (__msl_size_t)parent | (mParentColor & 1); }
};

// inferred: the script map (std::map<std::string, factory>, MSL <tree>) at 0x807C6B84: size, root (the
// end node is at &mRoot) and first node, as ScriptTreeData_unk of game/GameEventScript.h; the nodes are
// freed by the recursive Destroy_unk (0x8003DEE0)
struct AIScriptMap_unk {
    unsigned long mSize;
    AIScriptMapNode_unk* mRoot;
    AIScriptMapNode_unk* mFirst;

    AIScriptMapNode_unk* End_unk() { return (AIScriptMapNode_unk*)&mRoot; }
    AIScriptMapNode_unk* InsertNode_unk(AIScriptMapNode_unk* parent, bool left, bool leftmost,
                                        const AIScriptMapValue_unk& value); // 0x8003DD50
    void Destroy_unk(AIScriptMapNode_unk* node);                            // 0x8003DEE0
    // inferred: MSL __tree::find (lower bound, then the key test), inlined in fn_8001EA18
    // inferred: MSL __tree::iterator (the node alone)
    struct iterator {
        AIScriptMapNode_unk* mNode;
        iterator(AIScriptMapNode_unk* node) : mNode(node) {}
    };
    iterator Find_unk(const std::string& key) {
        iterator result(End_unk());
        AIScriptMapNode_unk* x = mRoot;
        while (x != 0) {
            if (x->mValue.first.compare(key) >= 0) {
                result.mNode = x;
                x = x->mLeft;
            } else {
                x = x->mRight;
            }
        }
        if (result.mNode == End_unk() || StrLess_unk(key, result.mNode->mValue.first)) {
            result.mNode = End_unk();
        }
        return result;
    }
    static AIScriptMapNode_unk* Allocate_unk() {
        AIScriptMapNode_unk* p = (AIScriptMapNode_unk*)::operator new(sizeof(AIScriptMapNode_unk));
        if (p == 0) {
            __msl_error("Memory allocation failure");
        }
        return p;
    }
    // inferred: frees the node if the construction does not finish (as ScriptTreeData_unk::NodeHolder_unk)
    struct NodeHolder_unk {
        NodeHolder_unk(void* alloc, AIScriptMapNode_unk* node) : mAlloc(alloc), mNode(node) {}
        ~NodeHolder_unk() {
            if (mNode != 0) {
                operator delete(mNode);
            }
        }
        AIScriptMapNode_unk* release() {
            AIScriptMapNode_unk* node = mNode;
            mNode = 0;
            return node;
        }
        void* mAlloc;
        AIScriptMapNode_unk* mNode;
    };
    // inferred: MSL __tree::clear (inlined in fn_8001E730)
    void clear() {
        if (mRoot != 0) {
            Destroy_unk(mRoot);
            mSize = 0;
            mRoot = 0;
            mFirst = End_unk();
        }
    }
};

// inferred: the layers of std::map over the tree (the destructor 0x8003E6B8 tests the object five times: once
// for the delete and once per layer, as the ScriptTree layers of game/GameEventScript.h)
struct AIScriptMapTree_unk : public AIScriptMap_unk {
    ~AIScriptMapTree_unk() {
        if (mRoot != 0) {
            Destroy_unk(mRoot);
        }
    }
};
struct AIScriptMapL3_unk : public AIScriptMapTree_unk {
    ~AIScriptMapL3_unk() {}
};
struct AIScriptMapL2_unk : public AIScriptMapL3_unk {
    ~AIScriptMapL2_unk() {}
};
struct AIScriptMapL1_unk : public AIScriptMapL2_unk {
    ~AIScriptMapL1_unk() {}
};

unsigned char lbl_807C6B78[0xC]; // inferred: node of the global destructor chain (fn_8003E688)
// inferred: the script map; without the destructor in its type because fn_8003E688 registers it by hand
AIScriptMap_unk lbl_807C6B84;

extern "C" int memcmp(const void*, const void*, unsigned long);
extern "C" AIScriptMapNode_unk* fn_8003E530(void* tree, const std::string* key, AIScriptMapNode_unk** parent, bool* insertLeft, bool* insertFirst);

void operator delete(void* ptr);
extern "C" void* fn_8001E168(AIString_unk* str, int freeObject);

// inferred: 0x8001E0B8 copies the 12-byte string followed by the allocator word.
struct AIStringWithAllocator_unk {
    AIString_unk mString;
    void* mAllocator;
};
extern "C" AIStringWithAllocator_unk* fn_8001E0B8(AIStringWithAllocator_unk* dst, const AIStringWithAllocator_unk* src, const unsigned int* allocator);


extern "C" void fn_8001E1D0(void* result, void* tree, const AIStringWithAllocator_unk* value);
extern "C" void fn_8001C068(CharaTask* chara, const char* name);

// inferred: copies the script's variable blocks from the input to the output state and resets the
// target list (leader = head of the player manager)
extern "C" void fn_8001C088() {
    AiScriptInput_unk* in = fn_8001C260();
    AiScriptOutput_unk* out = fn_8001C26C();
    out->mValid = 0;
    out->mState = in->mState;
    out->m08 = in->m60[1];
    out->mPart = in->m60[2];
    out->mC0 = in->m60[3];
    for (int i = 0; i < sizeof(out->mLocal) / sizeof(out->mLocal[0]); i++) {
        out->mLocal[i] = in->mLocal[i];
    }
    for (int i = 0; i < sizeof(out->mGlobal) / sizeof(out->mGlobal[0]); i++) {
        out->mGlobal[i] = in->mGlobal[i];
    }
    for (int i = 0; i < sizeof(out->mWork) / sizeof(out->mWork[0]); i++) {
        out->mWork[i] = in->mWork[i];
    }
    AiTargets_unk* targets = fn_8001C278();
    CharaManager<PlayerTask>* manager = lbl_8087F8A0;
    CharaTask* leader = 0;
    if (manager != 0) {
        leader = manager->mHead;
    }
    targets->m00 = leader;
    targets->m04 = 0;
}

extern "C" void fn_8001C1B4() {
    fn_8001C284();
}

extern "C" void fn_8001C1B8() {
    fn_8001E730();
}

extern "C" void fn_8001C1BC() {}

// inferred: applies the selected script's two indexed parameter values to global state.
extern "C" void fn_8001C1C0(unsigned char* script) {
    fn_8001C088();
    unsigned char* result = (unsigned char*)fn_8001EA18((const char*)script);
    if (result != 0) {
        AiScriptInput_unk* in = fn_8001C260();
        AiScriptOutput_unk* out = fn_8001C26C();
        if (in->mState != 0) {
            int value = fn_8001ECD0(result, 0xE);
            if (value >= 0) {
                in->mState = value;
                out->mState = value;
            }
        }
        int value = fn_8001ECD0(result, in->mState);
        if (value >= 0) {
            out->mState = value;
        }
    }
}
extern "C" void fn_8001C284();

// inferred: accessors of the global AI state; fn_8001C088 calls them (noinline as in MP/CryptMP)
extern "C" __declspec(noinline) AiScriptInput_unk* fn_8001C260() {
    return &lbl_807C68C0;
}

extern "C" __declspec(noinline) AiScriptOutput_unk* fn_8001C26C() {
    return &lbl_807C6A40;
}

extern "C" __declspec(noinline) AiTargets_unk* fn_8001C278() {
    return &lbl_807C6B30;
}

// inferred: registers each script name with a heap-3 instance in the global AI script tree.
extern "C" void fn_8001C284() {
    // inferred: a macro and not an inline: 64 inline candidates exceed MWCC's per-caller inline budget
    // (docs/inlining.md R3) and none would be inlined; macro approved 2026-11-20
#define REGISTER_AI_SCRIPT(NAME, CLASS) do { \
        std::string key(NAME); \
        AIStringWithAllocator_unk value; \
        void* obj; \
        unsigned char result[8]; \
        obj = new ((MemoryTag)3, "", "", 0) AI::Script::CLASS(); \
        fn_8001E0B8(&value, (const AIStringWithAllocator_unk*)&key, (const unsigned int*)&obj); \
        fn_8001E1D0(result, &lbl_807C6B84, &value); \
        fn_8001E168(&value.mString, -1); \
    } while (0)
    REGISTER_AI_SCRIPT("archer_attack01", AI_archer_attack01);
    REGISTER_AI_SCRIPT("archer_guard01", AI_archer_guard01);
    REGISTER_AI_SCRIPT("arganan01", AI_arganan01);
    REGISTER_AI_SCRIPT("buffer_attackstable01", AI_buffer_attackstable01);
    REGISTER_AI_SCRIPT("buffer_guard01", AI_buffer_guard01);
    REGISTER_AI_SCRIPT("buffer_guard02", AI_buffer_guard02);
    REGISTER_AI_SCRIPT("buffer_pointguard01", AI_buffer_pointguard01);
    REGISTER_AI_SCRIPT("em_archer_attack02", AI_em_archer_attack02);
    REGISTER_AI_SCRIPT("em_bridge_archer", AI_em_bridge_archer);
    REGISTER_AI_SCRIPT("em_monster_attack01", AI_em_monster_attack01);
    REGISTER_AI_SCRIPT("em_scout", AI_em_scout);
    REGISTER_AI_SCRIPT("em_sword_attack01", AI_em_sword_attack01);
    REGISTER_AI_SCRIPT("em_sword_attack02", AI_em_sword_attack02);
    REGISTER_AI_SCRIPT("em_sword_pointguard01", AI_em_sword_pointguard01);
    REGISTER_AI_SCRIPT("em_type003", AI_em_type003);
    REGISTER_AI_SCRIPT("em_type010", AI_em_type010);
    REGISTER_AI_SCRIPT("em_type102", AI_em_type102);
    REGISTER_AI_SCRIPT("em_type103", AI_em_type103);
    REGISTER_AI_SCRIPT("em_type104", AI_em_type104);
    REGISTER_AI_SCRIPT("em_type105", AI_em_type105);
    REGISTER_AI_SCRIPT("em_type106", AI_em_type106);
    REGISTER_AI_SCRIPT("fr_archer_pick01", AI_fr_archer_pick01);
    REGISTER_AI_SCRIPT("fr_buffer_pick01", AI_fr_buffer_pick01);
    REGISTER_AI_SCRIPT("fr_follow_player", AI_fr_follow_player);
    REGISTER_AI_SCRIPT("fr_magic_pick01", AI_fr_magic_pick01);
    REGISTER_AI_SCRIPT("fr_magic_pick02", AI_fr_magic_pick02);
    REGISTER_AI_SCRIPT("fr_runaway", AI_fr_runaway);
    REGISTER_AI_SCRIPT("fr_sword_attack01", AI_fr_sword_attack01);
    REGISTER_AI_SCRIPT("fr_sword_pick01", AI_fr_sword_pick01);
    REGISTER_AI_SCRIPT("fr_sword_pointguard", AI_fr_sword_pointguard);
    REGISTER_AI_SCRIPT("fr_sword_pointguard01", AI_fr_sword_pointguard01);
    REGISTER_AI_SCRIPT("fr_type005", AI_fr_type005);
    REGISTER_AI_SCRIPT("fr_warppointescape", AI_fr_warppointescape);
    REGISTER_AI_SCRIPT("jackal01", AI_jackal01);
    REGISTER_AI_SCRIPT("magic_attack01", AI_magic_attack01);
    REGISTER_AI_SCRIPT("magic_attack01_2", AI_magic_attack01_2);
    REGISTER_AI_SCRIPT("magic_attack02", AI_magic_attack02);
    REGISTER_AI_SCRIPT("magic_attackstable01", AI_magic_attackstable01);
    REGISTER_AI_SCRIPT("magic_cure01", AI_magic_cure01);
    REGISTER_AI_SCRIPT("magic_guard01", AI_magic_guard01);
    REGISTER_AI_SCRIPT("magic_guard01_2", AI_magic_guard01_2);
    REGISTER_AI_SCRIPT("magic_guard02", AI_magic_guard02);
    REGISTER_AI_SCRIPT("np_approach", AI_np_approach);
    REGISTER_AI_SCRIPT("np_approach_plus", AI_np_approach_plus);
    REGISTER_AI_SCRIPT("np_follow_player", AI_np_follow_player);
    REGISTER_AI_SCRIPT("np_tagger_random", AI_np_tagger_random);
    REGISTER_AI_SCRIPT("np_type001", AI_np_type001);
    REGISTER_AI_SCRIPT("np_type002", AI_np_type002);
    REGISTER_AI_SCRIPT("np_type003", AI_np_type003);
    REGISTER_AI_SCRIPT("np_type004", AI_np_type004);
    REGISTER_AI_SCRIPT("np_type005", AI_np_type005);
    REGISTER_AI_SCRIPT("np_wait_reaction", AI_np_wait_reaction);
    REGISTER_AI_SCRIPT("np_wait_reaction_minus", AI_np_wait_reaction_minus);
    REGISTER_AI_SCRIPT("np_wait_reaction_minus2", AI_np_wait_reaction_minus2);
    REGISTER_AI_SCRIPT("np_wait_reaction_plus", AI_np_wait_reaction_plus);
    REGISTER_AI_SCRIPT("quark01", AI_quark01);
    REGISTER_AI_SCRIPT("quark02", AI_quark02);
    REGISTER_AI_SCRIPT("silence_guard01", AI_silence_guard01);
    REGISTER_AI_SCRIPT("sword_guard01", AI_sword_guard01);
    REGISTER_AI_SCRIPT("sword_leaderguard01", AI_sword_leaderguard01);
    REGISTER_AI_SCRIPT("sword_leaderguard02", AI_sword_leaderguard02);
    REGISTER_AI_SCRIPT("sword_leaderguard03", AI_sword_leaderguard03);
    REGISTER_AI_SCRIPT("sword_pointguard01", AI_sword_pointguard01);
    REGISTER_AI_SCRIPT("return_guard01", AI_return_guard01);
#undef REGISTER_AI_SCRIPT
}

namespace AI {

namespace Script {

AI_archer_attack01::AI_archer_attack01() {} // 0x8001E0A8
} // namespace Script
} // namespace AI

extern "C" AIStringWithAllocator_unk* fn_8001E0B8(AIStringWithAllocator_unk* dst,
                                                   const AIStringWithAllocator_unk* src,
                                                   const unsigned int* allocator) {
    if ((src->mString.mFlags >> 31) == 0) {
        dst->mString = src->mString;
    } else {
        dst->mString.mFlags = 0;
        dst->mString.mSize = 0;
        dst->mString.mData = 0;
        std::string* str = (std::string*)&dst->mString;
        str->reserve(src->mString.mSize);
        std::random_access_iterator_tag tag;
        str->do_replace(0, 0, src->mString.mData,
                           src->mString.mData + src->mString.mSize,
                           tag);
    }
    dst->mAllocator = (void*)*allocator;
    return dst;
}

extern "C" void* fn_8001E168(AIString_unk* str, int freeObject) {
    if (str != 0) {
        if (str != 0) {
            if ((str->mFlags >> 31) != 0) {
                operator delete(str->mData);
            }
        }
        if (freeObject > 0) {
            operator delete(str);
        }
    }
    return str;
}

// inferred: std::map::insert(value) on the script map: the insert position, then a new node unless the
// predecessor has the same key; the result is the pair<iterator, bool> (the two flags are bools of .sdata;
// the iterator is a struct, so the pair stays in the frame and is copied to the result)
// inferred: iterator of the script map (the node pointer)
struct AIScriptMapIter_unk {
    AIScriptMapNode_unk* mNode;
};
struct AIScriptInsertResult_unk {
    AIScriptMapIter_unk first;
    bool second;
};

static inline void InsertValue_unk(void* result, void* tree, const AIStringWithAllocator_unk* value) {
    const AIScriptMapValue_unk& v = *(const AIScriptMapValue_unk*)value;
    AIScriptMapNode_unk* pred;
    bool left;
    bool leftmost;
    AIScriptMapNode_unk* parent = fn_8003E530(tree, (const std::string*)&value->mString, &pred, &left, &leftmost);
    AIScriptInsertResult_unk r;
    if (pred == 0 || StrLess_unk(pred->mValue.first, v.first)) {
        r.first.mNode = ((AIScriptMap_unk*)tree)->InsertNode_unk(parent, left, leftmost, v);
        r.second = lbl_8087D6F0;
    } else {
        r.first.mNode = pred;
        r.second = lbl_8087D6F1;
    }
    *(AIScriptInsertResult_unk*)result = r;
}

extern "C" void fn_8001E1D0(void* result, void* tree, const AIStringWithAllocator_unk* value) {
    InsertValue_unk(result, tree, value);
}

namespace AI {

namespace Script {

AI_archer_guard01::AI_archer_guard01() {} // 0x8001E340

AI_arganan01::AI_arganan01() {} // 0x8001E350

AI_buffer_attackstable01::AI_buffer_attackstable01() {} // 0x8001E360

AI_buffer_guard01::AI_buffer_guard01() {} // 0x8001E370

AI_buffer_guard02::AI_buffer_guard02() {} // 0x8001E380

AI_buffer_pointguard01::AI_buffer_pointguard01() {} // 0x8001E390

AI_em_archer_attack02::AI_em_archer_attack02() {} // 0x8001E3A0

AI_em_bridge_archer::AI_em_bridge_archer() {} // 0x8001E3B0

AI_em_monster_attack01::AI_em_monster_attack01() {} // 0x8001E3C0

AI_em_scout::AI_em_scout() {} // 0x8001E3D0

AI_em_sword_attack01::AI_em_sword_attack01() {} // 0x8001E3E0

AI_em_sword_attack02::AI_em_sword_attack02() {} // 0x8001E3F0

AI_em_sword_pointguard01::AI_em_sword_pointguard01() {} // 0x8001E400

AI_em_type003::AI_em_type003() {} // 0x8001E410

AI_em_type010::AI_em_type010() {} // 0x8001E420

AI_em_type102::AI_em_type102() {} // 0x8001E430

AI_em_type103::AI_em_type103() {} // 0x8001E440

AI_em_type104::AI_em_type104() {} // 0x8001E450

AI_em_type105::AI_em_type105() {} // 0x8001E460

AI_em_type106::AI_em_type106() {} // 0x8001E470

AI_fr_archer_pick01::AI_fr_archer_pick01() {} // 0x8001E480

AI_fr_buffer_pick01::AI_fr_buffer_pick01() {} // 0x8001E490

AI_fr_follow_player::AI_fr_follow_player() {} // 0x8001E4A0

AI_fr_magic_pick01::AI_fr_magic_pick01() {} // 0x8001E4B0

AI_fr_magic_pick02::AI_fr_magic_pick02() {} // 0x8001E4C0

AI_fr_runaway::AI_fr_runaway() {} // 0x8001E4D0

AI_fr_sword_attack01::AI_fr_sword_attack01() {} // 0x8001E4E0

AI_fr_sword_pick01::AI_fr_sword_pick01() {} // 0x8001E4F0

AI_fr_sword_pointguard::AI_fr_sword_pointguard() {} // 0x8001E500

AI_fr_sword_pointguard01::AI_fr_sword_pointguard01() {} // 0x8001E510

AI_fr_type005::AI_fr_type005() {} // 0x8001E520

AI_fr_warppointescape::AI_fr_warppointescape() {} // 0x8001E530

AI_jackal01::AI_jackal01() {} // 0x8001E540

AI_magic_attack01::AI_magic_attack01() {} // 0x8001E550

AI_magic_attack01_2::AI_magic_attack01_2() {} // 0x8001E560

AI_magic_attack02::AI_magic_attack02() {} // 0x8001E570

AI_magic_attackstable01::AI_magic_attackstable01() {} // 0x8001E580

AI_magic_cure01::AI_magic_cure01() {} // 0x8001E590

AI_magic_guard01::AI_magic_guard01() {} // 0x8001E5A0

AI_magic_guard01_2::AI_magic_guard01_2() {} // 0x8001E5B0

AI_magic_guard02::AI_magic_guard02() {} // 0x8001E5C0

AI_np_approach::AI_np_approach() {} // 0x8001E5D0

AI_np_approach_plus::AI_np_approach_plus() {} // 0x8001E5E0

AI_np_follow_player::AI_np_follow_player() {} // 0x8001E5F0

AI_np_tagger_random::AI_np_tagger_random() {} // 0x8001E600

AI_np_type001::AI_np_type001() {} // 0x8001E610

AI_np_type002::AI_np_type002() {} // 0x8001E620

AI_np_type003::AI_np_type003() {} // 0x8001E630

AI_np_type004::AI_np_type004() {} // 0x8001E640

AI_np_type005::AI_np_type005() {} // 0x8001E650

AI_np_wait_reaction::AI_np_wait_reaction() {} // 0x8001E660

AI_np_wait_reaction_minus::AI_np_wait_reaction_minus() {} // 0x8001E670

AI_np_wait_reaction_minus2::AI_np_wait_reaction_minus2() {} // 0x8001E680

AI_np_wait_reaction_plus::AI_np_wait_reaction_plus() {} // 0x8001E690

AI_quark01::AI_quark01() {} // 0x8001E6A0

AI_quark02::AI_quark02() {} // 0x8001E6B0

AI_silence_guard01::AI_silence_guard01() {} // 0x8001E6C0

AI_sword_guard01::AI_sword_guard01() {} // 0x8001E6D0

AI_sword_leaderguard01::AI_sword_leaderguard01() {} // 0x8001E6E0

AI_sword_leaderguard02::AI_sword_leaderguard02() {} // 0x8001E6F0

AI_sword_leaderguard03::AI_sword_leaderguard03() {} // 0x8001E700

AI_sword_pointguard01::AI_sword_pointguard01() {} // 0x8001E710

AI_return_guard01::AI_return_guard01() {} // 0x8001E720
} // namespace Script
} // namespace AI

// inferred: deletes the factories of the map in key order (std::map iteration up to end)
static inline void DeleteFactories_unk(AIScriptMap_unk& m, AIScriptMapNode_unk* end) {
    for (AIScriptMapNode_unk* x = m.mFirst; x != end;) {
        operator delete(x->mValue.second);
        if (x->mRight != 0) {
            AIScriptMapNode_unk* y = x->mRight;
            while (y->mLeft != 0) {
                y = y->mLeft;
            }
            x = y;
        } else {
            AIScriptMapNode_unk* p;
            while (x != (p = x->Parent())->mLeft) {
                x = p;
            }
            x = p;
        }
    }
}

// inferred: empties the script map: deletes the factories in key order, then the nodes
// noinline: fn_8001C1B8 is only a branch to it
extern "C" __declspec(noinline) void fn_8001E730() {
    AIScriptMapNode_unk* end = lbl_807C6B84.End_unk();
    DeleteFactories_unk(lbl_807C6B84, end);
    lbl_807C6B84.clear();
}

// inferred: called with bl by fn_8001C1C0 (MWCC would inline it: noinline as in fn_8003DBA4)
// inferred: std::map<std::string, factory>::find on the script map (0x807C6B84, end node at +0x04 whose
// left link is the root): the factory of the named script, 0 if there is none
extern "C" __declspec(noinline) void* fn_8001EA18(const char* name) {
    AIScriptMapNode_unk* it;
    {
        const std::string& key = std::string(name);
        it = lbl_807C6B84.Find_unk(key).mNode;
    }
    return it != lbl_807C6B84.End_unk() ? it->mValue.second : 0;
}

extern "C" int fn_8001ECD0(void* object, int type) {
    AIValue_unk* value = (AIValue_unk*)object;
    switch ((unsigned int)type) {
    case 0: return value->vf08();
    case 1: return value->vf0C();
    case 2: return value->vf10();
    case 3: return value->vf14();
    case 4: return value->vf18();
    case 5: return value->vf1C();
    case 6: return value->vf20();
    case 7: return value->vf24();
    case 8: return value->vf28();
    case 9: return value->vf2C();
    case 10: return value->vf30();
    case 11: return value->vf34();
    case 12: return value->vf38();
    case 13: return value->vf3C();
    case 14: return value->vf40();
    default: return -1;
    }
}

int AI::Script::CharaAi::vf0C() { return -1; }

int AI::Script::CharaAi::vf10() { return -1; }

int AI::Script::CharaAi::vf14() { return -1; }

int AI::Script::CharaAi::vf18() { return -1; }

int AI::Script::CharaAi::vf1C() { return -1; }

int AI::Script::CharaAi::vf20() { return -1; }

int AI::Script::CharaAi::vf24() { return -1; }

int AI::Script::CharaAi::vf28() { return -1; }

int AI::Script::CharaAi::vf2C() { return -1; }

int AI::Script::CharaAi::vf30() { return -1; }

int AI::Script::CharaAi::vf34() { return -1; }

int AI::Script::CharaAi::vf38() { return -1; }

int AI::Script::CharaAi::vf3C() { return -1; }

int AI::Script::CharaAi::vf40() { return -1; }

int AI::Script::AI_archer_attack01::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m30[0];
    lbl_807C6A40.mLocal[3] = 0x5A;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_archer_attack01::vf20() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = Special_unk();
        if (result == 6) {
            int next = fn_8003CDB0();
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        if (result == 1) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        if (result == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (result == 6) {
        if (lbl_807C68C0.mFrame < lbl_807C6A40.mLocal[3]) {
            return -1;
        }
        if (CanUseItem_unk()) {
            Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_archer_attack01::vf18() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = WaitRandom_unk();
        if (result == 7) {
            lbl_807C6A40.mValid = 1;
            return 7;
        }
        return -1;
    }
    int result = AttackNear_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_archer_attack01::vf24() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = ApproachOrSpecial_unk();
        if (result == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (result == 6) {
            int next = fn_8003CDB0();
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            return -1;
        }
        return -1;
    }
    int result = Ready_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_archer_attack01::vf40() {
    if (fn_8001FB08() == 0) {
        lbl_807C6A40.mValid = 1;
        return 0;
    }
    int result;
    if (lbl_807C6A40.mC0 >= 1) {
        result = -1;
    } else {
        lbl_807C6A40.mValid = 1;
        result = 1;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_archer_attack01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mLocal[1] == 0) {
            int next = fn_8003CDB0();
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        int next = fn_8003DBA4();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_archer_attack01::vf1C() {
    int result = FarOrSpecial_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    if (result == 8) {
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return -1;
}

int AI::Script::AI_archer_attack01::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_archer_attack01::vf2C() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

static inline int IsBusy_unk(CharaTask* chara, int next) {
    if (next == 0) {
        return fn_8001BC80(chara, 0);
    }
    return fn_8001BC80(chara, next - 1);
}
static inline void Combo7_unk(int step) {
    Command_unk(7, step, (int)lbl_807C68C0.mChara, 0, 0);
}
static inline int ComboStep1_unk() {
    CharaTask* chara = lbl_807C68C0.mChara;
    if (fn_8001BCB4(chara, 1)) {
        if (fn_8001BC80(chara, 1)) {
            return -1;
        }
        if (fn_8001BC38(chara, 1)) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    return -1;
}
static inline void FollowTo_unk(CharaTask* target, int range) {
    Command_unk(18, (int)target, range, 0, 0);
}
static inline void Follow_unk(CharaTask* target, int range) {
    if (target != 0) {
        if (range != 0) {
            FollowTo_unk(target, range);
        } else {
            FollowTo_unk(target, 30);
        }
    }
}
static inline void MoveTo_unk(int point) {
    Command_unk(1, point, 0, 0, 0);
}
static inline void ApproachChara_unk(CharaTask* target, int range) {
    Command_unk(3, (int)target, range, 0, 0);
}
static inline void ApproachCharaRange_unk(CharaTask* target, int range) {
    if (target != 0) {
        if (range != 0) {
            ApproachChara_unk(target, range);
        } else {
            ApproachChara_unk(target, 30);
        }
    }
}
static inline int MovePick_unk() {
    if (lbl_807C68C0.mDone != 0) {
        int base = fn_8001B5B4(lbl_807C68C0.mPos, 0);
        Command_unk(1, PickPoint_unk(base), 0, 0, 0);
        return 3;
    }
    return -1;
}
static inline int Stamina_unk() {
    CharaTask* chara = lbl_807C68C0.mChara;
    if (fn_8001BF64(chara) > 0) {
        if (fn_8001BF58(chara)) {
            lbl_807C6A40.mValid = 1;
            return 10;
        }
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}
static inline void Return_unk() {
    Command_unk(17, lbl_807C6A40.mLocal[2], 0, 0, 0);
}
static inline bool CanUseItem4_unk() {
    if (InRange_unk(9999.0f)) {
        int item = fn_8001B984(lbl_807C68C0.mChara);
        if (item > 0) {
            lbl_807C68C0.m60[1] = item;
            return true;
        }
    }
    return false;
}
static inline int Combo_unk() {
    if (IsBusy_unk(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[1] + 1)) {
        return -1;
    }
    Combo7_unk(lbl_807C6A40.mLocal[1]);
    lbl_807C6A40.mValid = 1;
    lbl_807C6A40.mLocal[1] += 1;
    if (fn_8001BCB4(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[1])) {
        return 9;
    }
    lbl_807C6A40.mLocal[1] = 0;
    return 9;
}

// inferred: never inlined into vf40, its only caller (noinline as in MP/CryptMP)
__declspec(noinline) int AI::Script::AI_archer_attack01::fn_8001FB08() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        if (lbl_807C68C0.mTargetDist < lbl_807C6A40.mLocal[2]) {
            lbl_807C6A40.mLocal[1] = 1;
            lbl_807C6A40.mPart = 1;
            lbl_807C6A40.mValid = 1;
            Command_unk(0, 0, 0, 0, 0);
            return 0;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDist >= lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mPart = 0;
        lbl_807C6A40.mValid = 1;
        Command_unk(0, 0, 0, 0, 0);
        return 0;
    }
    return -1;
}

int AI::Script::AI_archer_guard01::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m30[0];
    lbl_807C6A40.mLocal[3] = 0x5A;
    lbl_807C6A40.mLocal[4] = 0x3C;
    lbl_807C6A40.mLocal[5] = 0x64;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_archer_guard01::vf20() {
    int check = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (check == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (check == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = Special_unk();
        if (result == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (result == 6) {
            int next = fn_8003CDB0();
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            if (next == 6) {
                return -1;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        if (result == 1) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        return -1;
    }
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (result == 6) {
        if (lbl_807C68C0.mFrame < lbl_807C6A40.mLocal[3]) {
            return -1;
        }
        if (CanUseItem_unk()) {
            Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_archer_guard01::vf18() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = WaitRandom_unk();
        if (result == 7) {
            lbl_807C6A40.mValid = 1;
            return 7;
        }
        return -1;
    }
    int result = AttackNear_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_archer_guard01::vf24() {
    int check = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (check == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (check == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = ApproachOrSpecial_unk();
        if (result == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (result == 6) {
            int next = fn_8003CDB0();
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        return -1;
    }
    int result = Ready_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_archer_guard01::vf40() {
    if (fn_800209F0() == 0) {
        lbl_807C6A40.mValid = 1;
        return 0;
    }
    int result;
    if (lbl_807C6A40.mC0 >= 1) {
        result = -1;
    } else {
        lbl_807C6A40.mValid = 1;
        result = 1;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_archer_guard01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int check = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
            if (check == 1) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (check == 10) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (lbl_807C6A40.mLocal[1] == 0) {
                int next = fn_8003CDB0();
                if (next == 6) {
                    lbl_807C6A40.mValid = 1;
                    return 6;
                }
                if (next == 4) {
                    lbl_807C6A40.mValid = 1;
                    return 4;
                }
                return -1;
            }
            int next = fn_8003DBA4();
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_archer_guard01::vf1C() {
    int check = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (check == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (check == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = FarOrSpecial_unk();
    if (result == 8) {
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_archer_guard01::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_archer_guard01::vf2C() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

// inferred: never inlined into vf40, its only caller (noinline as in MP/CryptMP)
__declspec(noinline) int AI::Script::AI_archer_guard01::fn_800209F0() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        if (lbl_807C68C0.mTargetDist < lbl_807C6A40.mLocal[2]) {
            lbl_807C6A40.mLocal[1] = 1;
            lbl_807C6A40.mPart = 1;
            lbl_807C6A40.mValid = 1;
            Command_unk(0, 0, 0, 0, 0);
            return 0;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDist >= lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mPart = 0;
        lbl_807C6A40.mValid = 1;
        Command_unk(0, 0, 0, 0, 0);
        return 0;
    }
    return -1;
}

int AI::Script::AI_arganan01::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[4] = 0x50;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_arganan01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            if (fn_8001BF4C(lbl_807C68C0.mChara)) {
                Command_unk(16, 0, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                fn_8001BADC(lbl_807C68C0.mChara, 1);
                return 6;
            }
            if (lbl_807C68C0.mLife > lbl_807C6A40.mLocal[4]) {
                if (fn_8001BEB0(lbl_807C68C0.mChara)) {
                    Command_unk(0, 30, 0, 0, 0);
                    lbl_807C6A40.mValid = 1;
                    return 1;
                }
                if (CanUseItem2_unk()) {
                    Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
                    lbl_807C6A40.mValid = 1;
                    return 4;
                }
                Command_unk(0, 30, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            return Combo_unk();
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_arganan01::vf18() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_arganan01::vf24() {
    if (fn_8001BF4C(lbl_807C68C0.mChara)) {
        Command_unk(16, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        fn_8001BADC(lbl_807C68C0.mChara, 1);
        return 6;
    }
    int result = Stop_unk();
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_arganan01::vf2C() {
    if (lbl_807C68C0.mDone != 0) {
        int d = 0;
        int c = 0;
        int b = 0;
        int a = 0;
        fn_8001AEDC(0, &a, &b, &c, &d);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_arganan01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_arganan01::vf20() {
    if (lbl_807C68C0.mDone != 0) {
        int d = 0;
        int c = 0;
        int b = 0;
        int a = 0;
        fn_8001AEDC(0, &a, &b, &c, &d);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_buffer_attackstable01::vf08() {
    lbl_807C6A40.mLocal[4] = 0x3C;
    lbl_807C6A40.mLocal[5] = 0x50;
    lbl_807C6A40.mValid = 1;
    int d = 0;
    int c = 0;
    int b = 0;
    int a = 0;
    fn_8001AEDC(0, &a, &b, &c, &d);
    return 1;
}

int AI::Script::AI_buffer_attackstable01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            if (IsBusy_unk(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[1] + 1)) {
                Command_unk(0, 30, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (fn_8001BC38(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[1])) {
                Command_unk(7, lbl_807C6A40.mLocal[1], (int)lbl_807C68C0.mChara, 0, 0);
                lbl_807C6A40.mValid = 1;
                lbl_807C6A40.mLocal[1] += 1;
                if (fn_8001BCB4(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[1])) {
                    return 9;
                }
                lbl_807C6A40.mLocal[1] = 0;
                return 9;
            }
            Command_unk(0, 30, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_buffer_attackstable01::vf2C() {
    if (lbl_807C68C0.mDone != 0) {
        int d = 0;
        int c = 0;
        int b = 0;
        int a = 0;
        fn_8001AEDC(0, &a, &b, &c, &d);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_buffer_attackstable01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_buffer_guard01::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[4] = 0x3C;
    lbl_807C6A40.mLocal[5] = 0x50;
    lbl_807C6A40.mValid = 1;
    int d = 0;
    int c = 0;
    int b = 0;
    int a = 0;
    fn_8001AEDC(0, &a, &b, &c, &d);
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_buffer_guard01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            if (fn_8001BF4C(lbl_807C68C0.mChara)) {
                Command_unk(16, 0, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                fn_8001BADC(lbl_807C68C0.mChara, 1);
                return 6;
            }
            if (IsBusy_unk(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[1] + 1)) {
                int check = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
                if (check == 1) {
                    lbl_807C6A40.mValid = 1;
                    return 1;
                }
                if (check == 10) {
                    lbl_807C6A40.mValid = 1;
                    return 1;
                }
                if (fn_8001BEB0(lbl_807C68C0.mChara)) {
                    Command_unk(0, 30, 0, 0, 0);
                    lbl_807C6A40.mValid = 1;
                    return 1;
                }
                if (CanUseItem2_unk()) {
                    Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
                    lbl_807C6A40.mValid = 1;
                    return 4;
                }
                Command_unk(0, 30, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (fn_8001BC38(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[1])) {
                Command_unk(7, lbl_807C6A40.mLocal[1], (int)lbl_807C68C0.mChara, 0, 0);
                lbl_807C6A40.mValid = 1;
                lbl_807C6A40.mLocal[1] += 1;
                if (fn_8001BCB4(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[1])) {
                    return 9;
                }
                lbl_807C6A40.mLocal[1] = 0;
                return 9;
            }
            int check = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
            if (check == 1) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (check == 10) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (fn_8001BEB0(lbl_807C68C0.mChara)) {
                Command_unk(0, 30, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (CanUseItem2_unk()) {
                Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            Command_unk(0, 30, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_buffer_guard01::vf18() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_buffer_guard01::vf24() {
    if (fn_8001BF4C(lbl_807C68C0.mChara)) {
        Command_unk(16, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        fn_8001BADC(lbl_807C68C0.mChara, 1);
        return 6;
    }
    int check = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (check == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (check == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = Stop_unk();
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_buffer_guard01::vf2C() {
    if (lbl_807C68C0.mDone != 0) {
        int d = 0;
        int c = 0;
        int b = 0;
        int a = 0;
        fn_8001AEDC(0, &a, &b, &c, &d);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_buffer_guard01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_buffer_guard01::vf20() {
    if (lbl_807C68C0.mDone != 0) {
        int d = 0;
        int c = 0;
        int b = 0;
        int a = 0;
        fn_8001AEDC(0, &a, &b, &c, &d);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_buffer_guard02::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[4] = 0x3C;
    lbl_807C6A40.mLocal[5] = 0x50;
    lbl_807C6A40.mValid = 1;
    int d = 0;
    int c = 0;
    int b = 0;
    int a = 0;
    fn_8001AEDC(0, &a, &b, &c, &d);
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_buffer_guard02::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            if (fn_8001BF4C(lbl_807C68C0.mChara)) {
                Command_unk(16, 0, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                fn_8001BADC(lbl_807C68C0.mChara, 1);
                return 6;
            }
            if (lbl_807C6A40.mLocal[1] > 0 && !fn_8001BC80(lbl_807C68C0.mChara, 0)) {
                lbl_807C6A40.mLocal[1] = 0;
                lbl_807C6A40.mValid = 1;
            }
            if (IsBusy_unk(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[1] + 1)) {
                int check = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
                if (check == 1) {
                    lbl_807C6A40.mValid = 1;
                    return 1;
                }
                if (check == 10) {
                    lbl_807C6A40.mValid = 1;
                    return 1;
                }
                if (fn_8001BEB0(lbl_807C68C0.mChara)) {
                    Command_unk(0, 30, 0, 0, 0);
                    lbl_807C6A40.mValid = 1;
                    return 1;
                }
                if (CanUseItem2_unk()) {
                    Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
                    lbl_807C6A40.mValid = 1;
                    return 4;
                }
                Command_unk(0, 30, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (fn_8001BC38(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[1])) {
                Command_unk(7, lbl_807C6A40.mLocal[1], (int)lbl_807C68C0.mChara, 0, 0);
                lbl_807C6A40.mValid = 1;
                lbl_807C6A40.mLocal[1] += 1;
                if (fn_8001BCB4(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[1])) {
                    return 9;
                }
                lbl_807C6A40.mLocal[1] = 0;
                return 9;
            }
            int check = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
            if (check == 1) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (check == 10) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (fn_8001BEB0(lbl_807C68C0.mChara)) {
                Command_unk(0, 30, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (CanUseItem2_unk()) {
                Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            Command_unk(0, 30, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_buffer_guard02::vf18() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_buffer_guard02::vf24() {
    if (fn_8001BF4C(lbl_807C68C0.mChara)) {
        Command_unk(16, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        fn_8001BADC(lbl_807C68C0.mChara, 1);
        return 6;
    }
    int check = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (check == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (check == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = Stop_unk();
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_buffer_guard02::vf2C() {
    if (lbl_807C68C0.mDone != 0) {
        int d = 0;
        int c = 0;
        int b = 0;
        int a = 0;
        fn_8001AEDC(0, &a, &b, &c, &d);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_buffer_guard02::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_buffer_guard02::vf20() {
    if (lbl_807C68C0.mDone != 0) {
        int d = 0;
        int c = 0;
        int b = 0;
        int a = 0;
        fn_8001AEDC(0, &a, &b, &c, &d);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_buffer_pointguard01::vf08() {
    lbl_807C6A40.mLocal[1] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[2];
    lbl_807C6A40.mLocal[4] = lbl_807C68C0.m7C[3];
    lbl_807C6A40.mLocal[15] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_buffer_pointguard01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        if (lbl_807C6A40.mLocal[15] == 0) {
            return -1;
        }
        lbl_807C6A40.mLocal[15] = 0;
        lbl_807C6A40.mValid = 1;
        Command_unk(0, 0, 0, 0, 0);
        return 1;
    }
    if (fn_8001BC38(lbl_807C68C0.mChara, 0)) {
        if (fn_8001BC80(lbl_807C68C0.mChara, 0)) {
            int dist = SkillDist_unk(lbl_807C6A40.mLocal[1], lbl_807C68C0.mTarget);
            if (dist < lbl_807C6A40.mLocal[2]) {
                lbl_807C6A40.mPart = 1;
                lbl_807C6A40.mValid = 1;
                lbl_807C6A40.mLocal[15] = 0;
                Command_unk(4, (int)lbl_807C68C0.mTarget, AttackDelay_unk(), 0, 0);
                return 5;
            }
            if (lbl_807C6A40.mLocal[15] == 0) {
                lbl_807C6A40.mLocal[15] = 1;
                lbl_807C6A40.mValid = 1;
                Command_unk(8, lbl_807C6A40.mLocal[1], lbl_807C6A40.mLocal[2], 0, 0);
                return 1;
            }
            return -1;
        }
        if (lbl_807C6A40.mLocal[10] <= 0) {
            Command_unk(7, 0, (int)lbl_807C68C0.mChara, 0, 0);
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[3];
            return 9;
        }
        int dist = SkillDist_unk(lbl_807C6A40.mLocal[1], lbl_807C68C0.mTarget);
        if (dist < lbl_807C6A40.mLocal[2]) {
            lbl_807C6A40.mPart = 1;
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[15] = 0;
            Command_unk(4, (int)lbl_807C68C0.mTarget, AttackDelay_unk(), 0, 0);
            return 5;
        }
        if (lbl_807C6A40.mLocal[15] == 0) {
            lbl_807C6A40.mLocal[15] = 1;
            lbl_807C6A40.mValid = 1;
            Command_unk(8, lbl_807C6A40.mLocal[1], lbl_807C6A40.mLocal[2], 0, 0);
            return 1;
        }
        return -1;
    }
    int dist = SkillDist_unk(lbl_807C6A40.mLocal[1], lbl_807C68C0.mTarget);
    if (dist < lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mPart = 1;
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[15] = 0;
        Command_unk(4, (int)lbl_807C68C0.mTarget, AttackDelay_unk(), 0, 0);
        return 5;
    }
    if (lbl_807C6A40.mLocal[15] == 0) {
        lbl_807C6A40.mLocal[15] = 1;
        lbl_807C6A40.mValid = 1;
        Command_unk(8, lbl_807C6A40.mLocal[1], lbl_807C6A40.mLocal[2], 0, 0);
        return 1;
    }
    return -1;
}

int AI::Script::AI_buffer_pointguard01::vf2C() {
    if (lbl_807C68C0.mDone != 0) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_buffer_pointguard01::vf1C() {
    int dist = SkillDist_unk(lbl_807C6A40.mLocal[1], lbl_807C68C0.mTarget);
    if (dist < lbl_807C6A40.mLocal[2]) {
        if (fn_8001BC80(lbl_807C68C0.mChara, 0)) {
            if (lbl_807C68C0.mDone != 0 && lbl_807C6A40.mLocal[4] == 1) {
                if (fn_8001BE00(lbl_807C68C0.mTarget)) {
                    Command_unk(5, 1, 0, 0, 0);
                    lbl_807C6A40.mValid = 1;
                    return 8;
                }
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            return -1;
        }
        if (lbl_807C6A40.mLocal[10] <= 0) {
            lbl_807C6A40.mPart = 0;
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        if (lbl_807C68C0.mDone != 0 && lbl_807C6A40.mLocal[4] == 1) {
            if (fn_8001BE00(lbl_807C68C0.mTarget)) {
                Command_unk(5, 1, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 8;
            }
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        return -1;
    }
    lbl_807C6A40.mPart = 0;
    lbl_807C6A40.mValid = 1;
    if (lbl_807C6A40.mLocal[15] == 0) {
        lbl_807C6A40.mLocal[15] = 1;
        Command_unk(8, lbl_807C6A40.mLocal[1], lbl_807C6A40.mLocal[2], 0, 0);
        return 1;
    }
    return 1;
}

int AI::Script::AI_buffer_pointguard01::vf40() {
    if (lbl_807C6A40.mLocal[10] > 0) {
        if (fn_8001BC80(lbl_807C68C0.mChara, 0)) {
            int result = CheckCount_unk();
            if (result == 1) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            return -1;
        }
        lbl_807C6A40.mLocal[10] -= 1;
        lbl_807C6A40.mValid = 1;
        int result = CheckCount_unk();
        if (result == 1) {
            return 1;
        }
        return -1;
    }
    int result = CheckCount_unk();
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_buffer_pointguard01::vf28() {
    if (lbl_807C68C0.mDone != 0) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_archer_attack02::vf08() {
    lbl_807C6A40.mLocal[2] = 0x1E;
    lbl_807C6A40.mLocal[3] = 0x5A;
    lbl_807C6A40.mLocal[4] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_em_archer_attack02::vf20() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = Special_unk();
        if (result == 1) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        if (result == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (result == 6) {
            int next = fn_8003CDB0();
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            return -1;
        }
        return -1;
    }
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (result == 6) {
        if (lbl_807C68C0.mFrame < lbl_807C6A40.mLocal[3]) {
            return -1;
        }
        if (CanUseItem_unk()) {
            Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_em_archer_attack02::vf18() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = WaitRandom_unk();
        if (result == 7) {
            lbl_807C6A40.mValid = 1;
            return 7;
        }
        return -1;
    }
    int result = AttackNear_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_em_archer_attack02::vf24() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = ApproachOrSpecial_unk();
        if (result == 6) {
            int next = fn_8003CDB0();
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        if (result == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    int result = Ready_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_archer_attack02::vf40() {
    if (fn_80023C84() == 0) {
        lbl_807C6A40.mValid = 1;
        return 0;
    }
    int result;
    if (lbl_807C6A40.mC0 >= 1) {
        result = -1;
    } else {
        lbl_807C6A40.mValid = 1;
        result = 1;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_archer_attack02::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mLocal[5] == 0) {
            return Turn_unk();
        }
        if (lbl_807C6A40.mLocal[1] == 0) {
            int next = fn_8003CDB0();
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            return -1;
        }
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_archer_attack02::vf1C() {
    int result = FarOrSpecial_unk();
    if (result == 8) {
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_archer_attack02::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_em_archer_attack02::vf2C() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_em_archer_attack02::vf14() {
    if (lbl_807C68C0.mDone != 0) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

// inferred: never inlined into vf40, its only caller (noinline as in MP/CryptMP)
__declspec(noinline) int AI::Script::AI_em_archer_attack02::fn_80023C84() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        if (lbl_807C68C0.mTargetDist < lbl_807C6A40.mLocal[2]) {
            lbl_807C6A40.mLocal[1] = 1;
            lbl_807C6A40.mPart = 1;
            lbl_807C6A40.mValid = 1;
            Command_unk(0, 0, 0, 0, 0);
            return 0;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDist >= lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mPart = 0;
        lbl_807C6A40.mValid = 1;
        Command_unk(0, 0, 0, 0, 0);
        return 0;
    }
    return -1;
}

int AI::Script::AI_em_bridge_archer::vf08() {
    lbl_807C6A40.mLocal[1] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_em_bridge_archer::vf2C() {
    return ShootInRange_unk();
}

int AI::Script::AI_em_bridge_archer::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (CanUseItem2_unk()) {
        vf18();
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    Command_unk(0, lbl_807C6A40.mLocal[2], 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 9;
}

int AI::Script::AI_em_bridge_archer::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_bridge_archer::vf18() {
    if (lbl_807C68C0.mDone != 0) {
        int d = 0;
        int c = 0;
        int b = 0;
        int a = lbl_807C6A40.mLocal[2];
        fn_8001AEDC(0, &a, &b, &c, &d);
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    return -1;
}

int AI::Script::AI_em_bridge_archer::vf24() {
    if (lbl_807C68C0.mDone != 0) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_monster_attack01::vf08() {
    lbl_807C6A40.mLocal[2] = 0xF;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_em_monster_attack01::vf1C() {
    int result = FarOrSpecial_unk();
    if (result == 6) {
        if (lbl_807C68C0.mTarget != 0) {
            Command_unk(3, (int)lbl_807C68C0.mTarget, 30, 0, 0);
        }
        lbl_807C6A40.mValid = 1;
        return 6;
    }
    if (result == 8) {
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return -1;
}

int AI::Script::AI_em_monster_attack01::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_em_monster_attack01::vf20() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(4, (int)lbl_807C68C0.mTarget, lbl_807C6A40.mLocal[2], 0, 0);
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        if (lbl_807C68C0.mFrame < lbl_807C6A40.mLocal[1]) {
            if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
                Command_unk(4, (int)lbl_807C68C0.mTarget, lbl_807C6A40.mLocal[2], 0, 0);
                lbl_807C6A40.mValid = 1;
                return 5;
            }
            return -1;
        }
        return -1;
    }
    Command_unk(0, 0, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_em_monster_attack01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_monster_attack01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mTarget != 0) {
            Command_unk(3, (int)lbl_807C68C0.mTarget, 30, 0, 0);
        }
        lbl_807C6A40.mValid = 1;
        return 6;
    }
    return -1;
}

int AI::Script::AI_em_scout::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (InRange_unk(9999.0f)) {
        int next = fn_80024BC0();
        if (next == 3) {
            lbl_807C6A40.mValid = 1;
            return 3;
        }
        if (next == 7) {
            lbl_807C6A40.mValid = 1;
            return 7;
        }
        if (next == 5) {
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        if (next == 8) {
            lbl_807C6A40.mValid = 1;
            return 8;
        }
        if (next == 1) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_scout::vf08() {
    lbl_807C6A40.mLocal[1] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[2];
    lbl_807C6A40.mLocal[4] = 0;
    lbl_807C6A40.mLocal[5] = 0;
    lbl_807C6A40.mLocal[6] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_em_scout::vf40() {
    lbl_807C6A40.mLocal[10] = Distance_unk(lbl_807C68C0.mChara, lbl_807C68C0.mTarget);
    lbl_807C6A40.mValid = 1;
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        return 1;
    }
    return -1;
}

// inferred: reports that no hiding point was found (shared by the vf24 of em_scout, em_type106 and
// fr_runaway). Not inline: MWCC inlines it into them and the linker removes its own copy; compiled
// here, its message comes after the script names and before the one of em_scout::vf2C in the string
// pool, as in the original (name invented)
void NoHidePoint_unk() {
    const char* msg = "隠れるポイント未発見";
    fn_8001C068(lbl_807C68C0.mChara, msg);
}

int AI::Script::AI_em_scout::vf2C() {
    if (lbl_807C68C0.mDone != 0) {
        Command_unk(6, 1, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[4] = 2;
        return 1;
    }
    fn_8001C068(lbl_807C68C0.mChara, "まだ隠れられていない");
    lbl_807C6A40.mValid = 1;
    return -1;
}

int AI::Script::AI_em_scout::vf24() {
    if (CanUseItem2_unk()) {
        Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[4] = 1;
        return 9;
    }
    NoHidePoint_unk();
    lbl_807C6A40.mValid = 1;
    Command_unk(6, 1, 0, 0, 0);
    lbl_807C6A40.mLocal[4] = 3;
    return 1;
}

int AI::Script::AI_em_scout::vf28() {
    const char* name = "CH_PSN_MEET04C";
    Command_unk(20, (int)name, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    lbl_807C6A40.mLocal[4] = 5;
    return 1;
}

int AI::Script::AI_em_scout::vf14() {
    int base = fn_8001B5B4(lbl_807C68C0.mPos, 0);
    Command_unk(1, PickPoint_unk(base), 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    lbl_807C6A40.mLocal[5] = 1;
    return 1;
}

int AI::Script::AI_em_scout::vf1C() {
    int d = 0;
    int c = 0;
    int b = (int)lbl_807C68C0.mTarget;
    int a = 0;
    fn_8001AEDC(7, &a, &b, &c, &d);
    lbl_807C6A40.mValid = 1;
    lbl_807C6A40.mLocal[4] = 6;
    return 1;
}

// inferred: never inlined into vf0C, its only caller (noinline as in MP/CryptMP)
__declspec(noinline) int AI::Script::AI_em_scout::fn_80024BC0() {
    lbl_807C6A40.mValid = 1;
    lbl_807C6A40.mLocal[11] += 1;
    if (lbl_807C6A40.mLocal[5] >= 1) {
        lbl_807C6A40.mLocal[5] += 1;
        if (lbl_807C6A40.mLocal[5] >= 90) {
            lbl_807C6A40.mLocal[5] = 0;
            return 1;
        }
        return 1;
    }
    lbl_807C6A40.mLocal[12] += 1;
    if (lbl_807C6A40.mLocal[4] >= 1) {
        if (lbl_807C68C0.mDone != 0) {
            lbl_807C6A40.mLocal[13] += 1;
            if (lbl_807C6A40.mLocal[4] < 5) {
                lbl_807C6A40.mLocal[4] = 0;
                int roll = rand() % 8 + 1;
                lbl_807C6A40.mLocal[6] = roll;
                int result = 5;
                if (roll <= 4) {
                    result = 3;
                }
                return result;
            }
            lbl_807C6A40.mLocal[4] = 0;
            if (Distance_unk(lbl_807C68C0.mChara, lbl_807C68C0.mTarget) <= lbl_807C6A40.mLocal[2]) {
                return 7;
            }
            return 3;
        }
        return 1;
    }
    if (Distance_unk(lbl_807C68C0.mChara, lbl_807C68C0.mTarget) <= lbl_807C6A40.mLocal[2]) {
        return 7;
    }
    return 3;
}

int AI::Script::AI_em_sword_attack01::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[1] = 0x5A;
    lbl_807C6A40.mLocal[2] = 0xF;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_em_sword_attack01::vf24() {
    int result = Ready_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_sword_attack01::vf18() {
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, lbl_807C6A40.mLocal[2], 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (lbl_807C68C0.mDone != 0) {
        Command_unk(0, WaitDelay_unk(), 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_em_sword_attack01::vf1C() {
    int result = FarOrSpecial_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    if (result == 8) {
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return -1;
}

int AI::Script::AI_em_sword_attack01::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_em_sword_attack01::vf20() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(4, (int)lbl_807C68C0.mTarget, lbl_807C6A40.mLocal[2], 0, 0);
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        if (lbl_807C68C0.mFrame < lbl_807C6A40.mLocal[1]) {
            if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
                Command_unk(4, (int)lbl_807C68C0.mTarget, lbl_807C6A40.mLocal[2], 0, 0);
                lbl_807C6A40.mValid = 1;
                return 5;
            }
            return -1;
        }
        if (lbl_807C68C0.mTargetDist > lbl_807C68C0.m30[1] && CanUseItem_unk()) {
            Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    Command_unk(0, 0, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_em_sword_attack01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_sword_attack01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        int next = fn_8003DBA4();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_sword_attack02::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[1] = 0x5A;
    lbl_807C6A40.mLocal[2] = 0xF;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_em_sword_attack02::vf24() {
    int result = Ready_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_sword_attack02::vf18() {
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, lbl_807C6A40.mLocal[2], 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (lbl_807C68C0.mDone != 0) {
        Command_unk(0, WaitDelay_unk(), 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_em_sword_attack02::vf1C() {
    int result = FarOrSpecial_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    if (result == 8) {
        if (rand() % 2 == 0) {
            if (fn_8001BCB4(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[10])) {
                if (fn_8001BC38(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[10])) {
                    Command_unk(7, lbl_807C6A40.mLocal[10], (int)lbl_807C68C0.mTarget, 0, 0);
                    lbl_807C6A40.mValid = 1;
                    lbl_807C6A40.mLocal[10] += 1;
                    if (fn_8001BCB4(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[10])) {
                        return 8;
                    }
                    lbl_807C6A40.mLocal[10] = 0;
                    return 8;
                }
                lbl_807C6A40.mValid = 1;
                return 8;
            }
            lbl_807C6A40.mValid = 1;
            return 8;
        }
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return -1;
}

int AI::Script::AI_em_sword_attack02::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_em_sword_attack02::vf20() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(4, (int)lbl_807C68C0.mTarget, lbl_807C6A40.mLocal[2], 0, 0);
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        if (lbl_807C68C0.mFrame < lbl_807C6A40.mLocal[1]) {
            if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
                Command_unk(4, (int)lbl_807C68C0.mTarget, lbl_807C6A40.mLocal[2], 0, 0);
                lbl_807C6A40.mValid = 1;
                return 5;
            }
            return -1;
        }
        if (lbl_807C68C0.mTargetDist > lbl_807C68C0.m30[1] && CanUseItem_unk()) {
            Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    Command_unk(0, 0, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_em_sword_attack02::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_sword_attack02::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        int next = fn_8003DBA4();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_sword_pointguard01::vf08() {
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[4] = lbl_807C68C0.m7C[2];
    lbl_807C6A40.mLocal[5] = lbl_807C68C0.m7C[3];
    lbl_807C6A40.mGlobal[5] = lbl_807C68C0.m7C[4];
    lbl_807C6A40.mLocal[10] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_em_sword_pointguard01::vf1C() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mLocal[1] == 4) {
            int result = FarOrSpecial_unk();
            if (result == 6) {
                int range = 0.8f * lbl_807C68C0.m30[0];
                ApproachRange_unk(range);
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (result == 8) {
                lbl_807C6A40.mValid = 1;
                return 8;
            }
            return -1;
        }
        int dist = SkillDist_unk(lbl_807C6A40.mGlobal[5], lbl_807C68C0.mChara);
        if (dist >= lbl_807C6A40.mLocal[4]) {
            lbl_807C6A40.mLocal[1] = 0;
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        if (Distance_unk(lbl_807C68C0.mTarget, lbl_807C68C0.mChara) < 0.5f * lbl_807C68C0.m30[0]) {
            Command_unk(5, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
            return 8;
        }
        if (lbl_807C6A40.mLocal[10] <= 0) {
            Command_unk(5, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
            return 8;
        }
        lbl_807C6A40.mLocal[10] -= 1;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    lbl_807C6A40.mLocal[1] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_em_sword_pointguard01::vf28() {
    int dist = SkillDist_unk(lbl_807C6A40.mGlobal[5], lbl_807C68C0.mChara);
    if (dist >= lbl_807C6A40.mLocal[4]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_em_sword_pointguard01::vf20() {
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, AttackDelay_unk(), 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_em_sword_pointguard01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_sword_pointguard01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C6A40.mLocal[20] == 0) {
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[20] = lbl_807C68C0.mLife;
        if (lbl_807C6A40.mLocal[20] - lbl_807C68C0.mLife > 0) {
            lbl_807C6A40.mLocal[20] = lbl_807C68C0.mLife;
            lbl_807C6A40.mLocal[1] = 3;
        }
    } else if (lbl_807C6A40.mLocal[20] - lbl_807C68C0.mLife > 0) {
        lbl_807C6A40.mLocal[20] = lbl_807C68C0.mLife;
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[1] = 3;
    }
    int state = lbl_807C6A40.mLocal[1];
    if (state == 0) {
        lbl_807C6A40.mLocal[1] = 1;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (state == 1) {
        Command_unk(8, lbl_807C6A40.mGlobal[5], lbl_807C6A40.mLocal[2], 0, 0);
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[1] = 2;
        return -1;
    }
    if (state == 2) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            if (SkillDist_unk(lbl_807C6A40.mGlobal[5], lbl_807C68C0.mTarget) < lbl_807C6A40.mLocal[3]) {
                lbl_807C6A40.mLocal[1] = 3;
                lbl_807C6A40.mValid = 1;
                Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
                return 5;
            }
            if (Distance_unk(lbl_807C68C0.mTarget, lbl_807C68C0.mChara) < 0.75 * lbl_807C68C0.m30[0]) {
                Command_unk(5, 1, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                lbl_807C6A40.mLocal[1] = 3;
                lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
                return 8;
            }
            return -1;
        }
        return -1;
    }
    if (state == 3) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int range = 0.8f * lbl_807C68C0.m30[0];
            ApproachRange_unk(range);
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            int range = 0.8f * lbl_807C68C0.m30[0];
            ApproachRange_unk(range);
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_type003::vf08() {
    lbl_807C6A40.mLocal[1] = 0x28;
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mValid = 1;
    CommandR_unk(8, lbl_807C6A40.mLocal[2], 0xA, 0, 0);
    return 1;
}

int AI::Script::AI_em_type003::vf1C() {
    if (SkillDist_unk(lbl_807C6A40.mLocal[2], lbl_807C68C0.mTarget) > lbl_807C6A40.mLocal[1]) {
        UseSkill_unk();
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BAA4(lbl_807C68C0.mChara, 2)) {
            return -1;
        }
        Special5_unk();
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return -1;
}

int AI::Script::AI_em_type003::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_em_type003::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        UseSkill_unk();
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_type003::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (InRange_unk(9999.0f)) {
        if (SkillDist_unk(lbl_807C6A40.mLocal[2], lbl_807C68C0.mTarget) < lbl_807C6A40.mLocal[1]) {
            Attack_unk();
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_type010::vf08() {
    lbl_807C6A40.mLocal[1] = 0x28;
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[4] = 0;
    lbl_807C6A40.mLocal[5] = lbl_807C68C0.m7C[2];
    lbl_807C6A40.mValid = 1;
    CommandR_unk(8, lbl_807C6A40.mLocal[2], 0xA, 0, 0);
    return 1;
}

int AI::Script::AI_em_type010::vf0C() {
    if (lbl_807C6A40.mLocal[4] == 1) {
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(8, lbl_807C6A40.mLocal[3], 5, 0, 0);
            lbl_807C6A40.mValid = 1;
            return -1;
        }
        return -1;
    }
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (InRange_unk(9999.0f)) {
        if (SkillDist_unk(lbl_807C6A40.mLocal[2], lbl_807C68C0.mTarget) < lbl_807C6A40.mLocal[1]) {
            Attack_unk();
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_type010::vf1C() {
    if (SkillDist_unk(lbl_807C6A40.mLocal[2], lbl_807C68C0.mTarget) > lbl_807C6A40.mLocal[1]) {
        UseSkill_unk();
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BAA4(lbl_807C68C0.mChara, 2)) {
            return -1;
        }
        Special5_unk();
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return -1;
}

int AI::Script::AI_em_type010::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_em_type010::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C6A40.mLocal[4] == 1) {
        if (lbl_807C68C0.mLife == 100) {
            lbl_807C6A40.mLocal[4] = 0;
            lbl_807C6A40.mValid = 1;
            UseSkill_unk();
            return 1;
        }
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C68C0.mLife < lbl_807C6A40.mLocal[5]) {
        lbl_807C6A40.mLocal[4] = 1;
        lbl_807C6A40.mValid = 1;
        Command_unk(12, lbl_807C6A40.mLocal[3], 5, 0, 0);
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_type102::vf08() {
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_em_type102::vf2C() {
    return ShootN_unk(10);
}

int AI::Script::AI_em_type102::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (CanUseItem2_unk()) {
        vf18();
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    return -1;
}

int AI::Script::AI_em_type102::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_type102::vf18() {
    if (lbl_807C68C0.mDone != 0) {
        int d = 0;
        int c = 0;
        int b = 0;
        int a = 0xD2;
        fn_8001AEDC(0, &a, &b, &c, &d);
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    return -1;
}

int AI::Script::AI_em_type102::vf24() {
    if (lbl_807C68C0.mDone != 0) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_type103::vf2C() {
    return ShootN_unk(3);
}

int AI::Script::AI_em_type103::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (InRange_unk(9999.0f)) {
        if (lbl_807C6A40.mLocal[1] == 0) {
            if (CanUseItem3_unk()) {
                vf18();
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            if (CanUseItem2_unk()) {
                vf18();
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            return -1;
        }
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_type103::vf18() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(0, 180, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    int result = AttackNear3_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_em_type103::vf40() {
    if (fn_800281A0() == 0) {
        lbl_807C6A40.mValid = 1;
        return 0;
    }
    int result;
    if (lbl_807C6A40.mC0 >= 1) {
        result = -1;
    } else {
        lbl_807C6A40.mValid = 1;
        result = 1;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_type103::vf20() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(0, 150, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 6) {
        if (lbl_807C68C0.mFrame < lbl_807C6A40.mLocal[3]) {
            return -1;
        }
        if (CanUseItem_unk()) {
            vf18();
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return AttackIfNear_unk();
}

int AI::Script::AI_em_type103::vf1C() {
    int result = FarOrSpecial_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    if (result == 8) {
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return -1;
}

int AI::Script::AI_em_type103::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_em_type103::vf24() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(0, 180, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    int result = Ready_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_type103::vf08() {
    lbl_807C6A40.mLocal[2] = 0x1E;
    lbl_807C6A40.mLocal[3] = 0x5A;
    lbl_807C6A40.mValid = 1;
    return 1;
}

// inferred: never inlined into vf40, its only caller (noinline as in MP/CryptMP)
__declspec(noinline) int AI::Script::AI_em_type103::fn_800281A0() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        if (lbl_807C68C0.mTargetDist < lbl_807C6A40.mLocal[2]) {
            lbl_807C6A40.mLocal[1] = 1;
            lbl_807C6A40.mPart = 1;
            lbl_807C6A40.mValid = 1;
            Command_unk(0, 0, 0, 0, 0);
            return 0;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDist > lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mPart = 0;
        lbl_807C6A40.mValid = 1;
        Command_unk(0, 0, 0, 0, 0);
        return 0;
    }
    return -1;
}

int AI::Script::AI_em_type104::vf2C() {
    return ShootN_unk(3);
}

int AI::Script::AI_em_type104::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (InRange_unk(9999.0f)) {
        if (lbl_807C6A40.mLocal[1] == 0) {
            if (CanUseItem2_unk()) {
                vf18();
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            return -1;
        }
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_type104::vf18() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(0, 90, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    int result = AttackNear3_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_em_type104::vf40() {
    if (fn_80028D00() == 0) {
        lbl_807C6A40.mValid = 1;
        return 0;
    }
    int result;
    if (lbl_807C6A40.mC0 >= 1) {
        result = -1;
    } else {
        lbl_807C6A40.mValid = 1;
        result = 1;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_type104::vf20() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(0, 90, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 6) {
        if (lbl_807C68C0.mFrame < lbl_807C6A40.mLocal[3]) {
            return -1;
        }
        if (CanUseItem_unk()) {
            vf18();
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return AttackIfNear_unk();
}

int AI::Script::AI_em_type104::vf1C() {
    int result = FarOrSpecial_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    if (result == 8) {
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return -1;
}

int AI::Script::AI_em_type104::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_em_type104::vf24() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(0, 90, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    int result = Ready_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_type104::vf08() {
    lbl_807C6A40.mLocal[2] = 0x1E;
    lbl_807C6A40.mLocal[3] = 0x5A;
    lbl_807C6A40.mValid = 1;
    return 1;
}

// inferred: never inlined into vf40, its only caller (noinline as in MP/CryptMP)
__declspec(noinline) int AI::Script::AI_em_type104::fn_80028D00() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        if (lbl_807C68C0.mTargetDist < lbl_807C6A40.mLocal[2]) {
            lbl_807C6A40.mLocal[1] = 1;
            lbl_807C6A40.mPart = 1;
            lbl_807C6A40.mValid = 1;
            Command_unk(0, 0, 0, 0, 0);
            return 0;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDist > lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mPart = 0;
        lbl_807C6A40.mValid = 1;
        Command_unk(0, 0, 0, 0, 0);
        return 0;
    }
    return -1;
}

int AI::Script::AI_em_type105::vf08() {
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m30[0];
    lbl_807C6A40.mLocal[3] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_em_type105::vf20() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    int result = Shoot9_unk(3);
    if (result == 9) {
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    return -1;
}

int AI::Script::AI_em_type105::vf18() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_em_type105::vf24() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = ApproachOrSpecial_unk();
        if (result == 6) {
            int next = fn_8003CDB0();
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            return -1;
        }
        if (result == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    int result = Shoot9_unk(3);
    if (result == 9) {
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    return -1;
}

int AI::Script::AI_em_type105::vf40() {
    if (fn_80029500() == 0) {
        lbl_807C6A40.mValid = 1;
        return 0;
    }
    int result;
    if (lbl_807C6A40.mC0 >= 1) {
        result = -1;
    } else {
        lbl_807C6A40.mValid = 1;
        result = 1;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_type105::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mLocal[1] == 0) {
            int next = fn_8003CDB0();
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            return -1;
        }
        int next = Shoot9_unk(3);
        if (next == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_type105::vf2C() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

// inferred: never inlined into its caller (noinline as in MP/CryptMP)
__declspec(noinline) int AI::Script::AI_em_type105::fn_80029500() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        if (lbl_807C68C0.mTargetDist < lbl_807C6A40.mLocal[2]) {
            lbl_807C6A40.mLocal[1] = 1;
            lbl_807C6A40.mValid = 1;
            Command_unk(0, 0, 0, 0, 0);
            return 0;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDist > lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        Command_unk(0, 0, 0, 0, 0);
        return 0;
    }
    return -1;
}

int AI::Script::AI_em_type106::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (InRange_unk(9999.0f)) {
        int next = fn_80029B68();
        if (next == 3) {
            lbl_807C6A40.mValid = 1;
            return 3;
        }
        if (next == 7) {
            lbl_807C6A40.mValid = 1;
            return 7;
        }
        if (next == 5) {
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        if (next == 8) {
            lbl_807C6A40.mValid = 1;
            return 8;
        }
        if (next == 1) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_em_type106::vf08() {
    lbl_807C6A40.mLocal[1] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[2];
    lbl_807C6A40.mLocal[4] = 0;
    lbl_807C6A40.mLocal[5] = 0;
    lbl_807C6A40.mLocal[6] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_em_type106::vf40() {
    lbl_807C6A40.mLocal[10] = Distance_unk(lbl_807C68C0.mChara, lbl_807C68C0.mTarget);
    lbl_807C6A40.mValid = 1;
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        return 1;
    }
    return -1;
}

int AI::Script::AI_em_type106::vf2C() {
    if (lbl_807C68C0.mDone != 0) {
        Command_unk(6, 2, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[4] = 2;
        return 1;
    }
    fn_8001C068(lbl_807C68C0.mChara, "まだ隠れられていない");
    lbl_807C6A40.mValid = 1;
    return -1;
}

int AI::Script::AI_em_type106::vf24() {
    if (CanUseItem2_unk()) {
        Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[4] = 1;
        return 9;
    }
    NoHidePoint_unk();
    lbl_807C6A40.mValid = 1;
    Command_unk(6, 2, 0, 0, 0);
    lbl_807C6A40.mLocal[4] = 3;
    return 1;
}

int AI::Script::AI_em_type106::vf28() {
    const char* name = "CH_PSN_MEET04C";
    Command_unk(20, (int)name, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    lbl_807C6A40.mLocal[4] = 5;
    return 1;
}

int AI::Script::AI_em_type106::vf14() {
    int d = 0;
    int c = 0;
    int b = 5;
    int a = lbl_807C6A40.mLocal[1];
    fn_8001AEDC(0xC, &a, &b, &c, &d);
    lbl_807C6A40.mValid = 1;
    lbl_807C6A40.mLocal[5] = 1;
    return 1;
}

int AI::Script::AI_em_type106::vf1C() {
    int d = 0;
    int c = 0;
    int b = (*(int*)&lbl_807C68C0.mChara);
    int a = 0;
    fn_8001AEDC(7, &a, &b, &c, &d);
    lbl_807C6A40.mValid = 1;
    lbl_807C6A40.mLocal[4] = 6;
    return 1;
}

// inferred: never inlined into vf0C, its only caller (noinline as in MP/CryptMP)
__declspec(noinline) int AI::Script::AI_em_type106::fn_80029B68() {
    if (lbl_807C6A40.mLocal[5] >= 1) {
        lbl_807C6A40.mLocal[5] += 1;
        lbl_807C6A40.mValid = 1;
        if (lbl_807C6A40.mLocal[5] >= 80) {
            lbl_807C6A40.mLocal[5] = 0;
            return 1;
        }
        return 1;
    }
    if (lbl_807C6A40.mLocal[4] >= 1) {
        if (lbl_807C68C0.mDone != 0) {
            if (lbl_807C6A40.mLocal[4] < 5) {
                lbl_807C6A40.mLocal[4] = 0;
                lbl_807C6A40.mValid = 1;
                int roll = rand() % 8 + 1;
                lbl_807C6A40.mLocal[6] = roll;
                int result = 8;
                if (roll <= 6) {
                    result = 3;
                }
                return result;
            }
            lbl_807C6A40.mLocal[4] = 0;
            lbl_807C6A40.mValid = 1;
            if (Distance_unk(lbl_807C68C0.mChara, lbl_807C68C0.mTarget) <= lbl_807C6A40.mLocal[2]) {
                return 7;
            }
            return 3;
        }
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (Distance_unk(lbl_807C68C0.mChara, lbl_807C68C0.mTarget) <= lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    lbl_807C6A40.mValid = 1;
    return 3;
}

int AI::Script::AI_fr_archer_pick01::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m30[0];
    lbl_807C6A40.mLocal[3] = 0x5A;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_fr_archer_pick01::vf20() {
    int pick = PickItem_unk();
    if (pick == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (pick == 4) {
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = Special_unk();
        if (result == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (result == 6) {
            int next = fn_8003CDB0();
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            if (next == 6) {
                return -1;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        if (result == 1) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        return -1;
    }
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (result == 6) {
        if (lbl_807C68C0.mFrame < lbl_807C6A40.mLocal[3]) {
            return -1;
        }
        if (CanUseItem_unk()) {
            Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_fr_archer_pick01::vf18() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = WaitRandom_unk();
        if (result == 7) {
            lbl_807C6A40.mValid = 1;
            return 7;
        }
        return -1;
    }
    int result = AttackNear_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_fr_archer_pick01::vf24() {
    int pick = PickItem_unk();
    if (pick == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (pick == 4) {
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = ApproachOrSpecial_unk();
        if (result == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (result == 6) {
            int next = fn_8003CDB0();
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        return -1;
    }
    int result = Ready_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_fr_archer_pick01::vf40() {
    if (fn_8002AD40() == 0) {
        lbl_807C6A40.mValid = 1;
        return 0;
    }
    int result;
    if (lbl_807C6A40.mC0 >= 1) {
        result = -1;
    } else {
        lbl_807C6A40.mValid = 1;
        result = 1;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_archer_pick01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int pick = PickItem_unk();
            if (pick == 1) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (pick == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            if (lbl_807C6A40.mLocal[1] == 0) {
                int next = fn_8003CDB0();
                if (next == 6) {
                    lbl_807C6A40.mValid = 1;
                    return 6;
                }
                if (next == 4) {
                    lbl_807C6A40.mValid = 1;
                    return 4;
                }
                return -1;
            }
            int next = fn_8003DBA4();
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_fr_archer_pick01::vf1C() {
    int pick = PickItem_unk();
    if (pick == 4) {
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    if (pick == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = FarOrSpecial_unk();
    if (result == 8) {
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_fr_archer_pick01::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_fr_archer_pick01::vf2C() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

// inferred: never inlined into vf40, its only caller (noinline as in MP/CryptMP)
__declspec(noinline) int AI::Script::AI_fr_archer_pick01::fn_8002AD40() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        if (lbl_807C68C0.mTargetDist < lbl_807C6A40.mLocal[2]) {
            lbl_807C6A40.mLocal[1] = 1;
            lbl_807C6A40.mPart = 1;
            lbl_807C6A40.mValid = 1;
            Command_unk(0, 0, 0, 0, 0);
            return 0;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDist >= lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mPart = 0;
        lbl_807C6A40.mValid = 1;
        Command_unk(0, 0, 0, 0, 0);
        return 0;
    }
    return -1;
}

int AI::Script::AI_fr_buffer_pick01::vf08() {
    lbl_807C6A40.mWork[1] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_fr_buffer_pick01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            if (fn_8001BC80(lbl_807C68C0.mChara, 0)) {
                return -1;
            }
            if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
                int pick = PickItemFor_unk();
                if (pick == 4) {
                    lbl_807C6A40.mValid = 1;
                    return 4;
                }
                if (pick == 1) {
                    lbl_807C6A40.mValid = 1;
                    return 1;
                }
                if (lbl_807C6A40.mWork[1] != 0) {
                    Command_unk(3, lbl_807C6A40.mWork[1], 30, 0, 0);
                }
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            fn_8001A510(lbl_807C6B30.m08);
            CharaTask** list = lbl_807C6B30.m08;
            fn_8001A65C(list);
            fn_8001A8A4(0, 0, list);
            if (fn_8001AC54(list) < 90) {
                fn_8001A510(list);
                fn_8001A65C(list);
                fn_8001A8A4(0, 0, list);
                if (TakeFirst_unk(list)) {
                    lbl_807C6A40.mWork[1] = (int)lbl_807C6B30.m04;
                    lbl_807C6A40.mValid = 1;
                    return -1;
                }
                if (fn_8001BEB0(lbl_807C68C0.mChara)) {
                    Command_unk(0, 30, 0, 0, 0);
                    lbl_807C6A40.mValid = 1;
                    return 1;
                }
                if (CanUseItem2_unk()) {
                    Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
                    lbl_807C6A40.mValid = 1;
                    return 4;
                }
                Command_unk(0, 30, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (fn_8001BEB0(lbl_807C68C0.mChara)) {
                Command_unk(0, 30, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (CanUseItem2_unk()) {
                Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            Command_unk(0, 30, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_fr_buffer_pick01::vf18() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_fr_buffer_pick01::vf24() {
    int result;
    if (lbl_807C68C0.mDone != 0) {
        // inferred: these four zeroed outputs occupy one consecutive stack aggregate.
        struct Results_unk {
            int d;
            int c;
            int b;
            int a;
        } results = {0, 0, 0, 0};
        fn_8001AEDC(0, &results.a, &results.b, &results.c, &results.d);
        lbl_807C6A40.mValid = 1;
        result = 1;
    } else {
        result = -1;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_buffer_pick01::vf2C() {
    if (lbl_807C68C0.mDone != 0) {
        int d = 0;
        int c = 0;
        int b = 0;
        int a = 0;
        fn_8001AEDC(0, &a, &b, &c, &d);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_buffer_pick01::vf20() {
    if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
        int pick = PickItemFor_unk();
        if (pick == 1) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        if (pick == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (fn_8001BB04(lbl_807C68C0.mChara, 0, (CharaTask*)lbl_807C6A40.mWork[1])) {
            if (fn_8001BC38(lbl_807C68C0.mChara, 0)) {
                Command_unk(7, 0, lbl_807C6A40.mWork[1], 0, 0);
                lbl_807C6A40.mValid = 1;
                lbl_807C6A40.mWork[1] = 0;
                return 9;
            }
            return -1;
        }
        if (lbl_807C68C0.mDone != 0) {
            if (lbl_807C6A40.mWork[1] != 0) {
                Command_unk(3, lbl_807C6A40.mWork[1], 30, 0, 0);
            }
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    Command_unk(0, 0, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_fr_buffer_pick01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_follow_player::vf08() {
    lbl_807C6A40.mLocal[1] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[2] = 1;
    lbl_807C6A40.mValid = 1;
    Command_unk(0, lbl_807C68C0.m7C[1], 0, 0, 0);
    return 3;
}

int AI::Script::AI_fr_follow_player::vf14() {
    int d = 0;
    int c = 0;
    int b = lbl_807C6A40.mLocal[1];
    int a = (int)lbl_807C6B30.m00;
    fn_8001AEDC(0xD, &a, &b, &c, &d);
    lbl_807C6A40.mValid = 1;
    return 6;
}

int AI::Script::AI_fr_follow_player::vf20() {
    int result = -1;
    if (lbl_807C68C0.mDone != 0) {
        if (Distance_unk(lbl_807C6B30.m00, lbl_807C68C0.mChara) > 1.2f * lbl_807C68C0.m7C[0]) {
            lbl_807C6A40.mValid = 1;
            result = 3;
        }
    }
    return result;
}

int AI::Script::AI_fr_magic_pick01::vf08() {
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_fr_magic_pick01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int pick = PickItem_unk();
            if (pick == 1) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (pick == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            int next = fn_8003D3F8();
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_fr_magic_pick01::vf18() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_fr_magic_pick01::vf24() {
    int pick = PickItem_unk();
    if (pick == 4) {
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    if (pick == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = ApproachOrCast_unk();
    if (result == 9) {
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    if (result == 6) {
        int next = fn_8003D3F8();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_fr_magic_pick01::vf2C() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_fr_magic_pick01::vf20() {
    int pick = PickItem_unk();
    if (pick == 4) {
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    if (pick == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = CastValid_unk();
    if (result == 6) {
        int next = fn_8003D3F8();
        if (next == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    if (result == 9) {
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_magic_pick01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_magic_pick02::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[1] = 0;
    lbl_807C6A40.mLocal[2] = 0x46;
    lbl_807C6A40.mWork[1] = 0;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_fr_magic_pick02::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (lbl_807C6A40.mLocal[1] == 0) {
            if (fn_8001BE00(lbl_807C68C0.mTarget)) {
                int pick = PickItem_unk();
                if (pick == 4) {
                    lbl_807C6A40.mValid = 1;
                    return 4;
                }
                if (pick == 1) {
                    lbl_807C6A40.mValid = 1;
                    return 1;
                }
                int next = fn_8003D3F8();
                if (next == 6) {
                    lbl_807C6A40.mValid = 1;
                    return 6;
                }
                if (next == 9) {
                    lbl_807C6A40.mValid = 1;
                    return 9;
                }
                if (next == 4) {
                    lbl_807C6A40.mValid = 1;
                    return 4;
                }
                return -1;
            }
            return -1;
        }
        if (fn_8001BC80(lbl_807C68C0.mChara, 0)) {
            return -1;
        }
        int pick = PickItemFor_unk();
        if (pick == 1) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        if (pick == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (lbl_807C6A40.mWork[1] != 0) {
            Command_unk(3, lbl_807C6A40.mWork[1], 30, 0, 0);
        }
        lbl_807C6A40.mValid = 1;
        return 6;
    }
    return -1;
}

int AI::Script::AI_fr_magic_pick02::vf2C() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = WaitRandom_unk();
        if (result == 7) {
            lbl_807C6A40.mValid = 1;
            return 7;
        }
        return -1;
    }
    if (lbl_807C68C0.mDone != 0) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mWork[1] = 0;
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_magic_pick02::vf20() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        int pick = PickItem_unk();
        if (pick == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (pick == 1) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        int result = CastValid_unk();
        if (result == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (result == 1) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        if (result == 6) {
            int next = fn_8003D3F8();
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            return -1;
        }
        return -1;
    }
    if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
        int pick = PickItemFor_unk();
        if (pick == 1) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        if (pick == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (fn_8001BB04(lbl_807C68C0.mChara, 0, (CharaTask*)lbl_807C6A40.mWork[1])) {
            if (fn_8001BC38(lbl_807C68C0.mChara, 0)) {
                Command_unk(7, 1, lbl_807C6A40.mWork[1], 0, 0);
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            return -1;
        }
        if (lbl_807C68C0.mDone != 0) {
            if (lbl_807C6A40.mWork[1] != 0) {
                Command_unk(3, lbl_807C6A40.mWork[1], 30, 0, 0);
            }
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    Command_unk(0, 0, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_fr_magic_pick02::vf18() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_fr_magic_pick02::vf24() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        int pick = PickItem_unk();
        if (pick == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (pick == 1) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        int result = ApproachOrCast_unk();
        if (result == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (result == 6) {
            int next = fn_8003D3F8();
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            return -1;
        }
        return -1;
    }
    int pick = PickItemFor_unk();
    if (pick == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (pick == 4) {
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    int result = Stop_unk();
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_magic_pick02::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
        return -1;
    }
    fn_8001A510(lbl_807C6B30.m08);
    CharaTask** list = lbl_807C6B30.m08;
    fn_8001A65C(list);
    fn_8001A8A4(0, 0, list);
    if (TakeFirst_unk(list)) {
        if (fn_8001BEE0(lbl_807C6B30.m04) < lbl_807C6A40.mLocal[2]) {
            lbl_807C6A40.mWork[1] = (int)lbl_807C6B30.m04;
            lbl_807C6A40.mLocal[1] = 1;
            lbl_807C6A40.mValid = 1;
            Command_unk(0, 0, 0, 0, 0);
            return 1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_fr_runaway::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (InRange_unk(9999.0f)) {
        if (Distance_unk(lbl_807C68C0.mChara, lbl_807C68C0.mTarget) < 200) {
            lbl_807C6A40.mValid = 1;
            return 3;
        }
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_fr_runaway::vf08() {
    lbl_807C6A40.mLocal[1] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[2];
    lbl_807C6A40.mLocal[4] = 0;
    lbl_807C6A40.mLocal[5] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_fr_runaway::vf40() {
    lbl_807C6A40.mLocal[9] = Distance_unk(lbl_807C68C0.mChara, lbl_807C68C0.mTarget);
    lbl_807C6A40.mValid = 1;
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_runaway::vf24() {
    if (CanUseItem_unk()) {
        Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    NoHidePoint_unk();
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_fr_runaway::vf14() {
    int base = fn_8001B5B4(lbl_807C68C0.mPos, 0);
    Command_unk(1, PickPoint_unk(base), 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    lbl_807C6A40.mLocal[5] = 1;
    return 4;
}

int AI::Script::AI_fr_runaway::vf18() {
    if (lbl_807C68C0.mDone != 0) {
        Command_unk(0, WaitDelay_unk(), 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_sword_attack01::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[1] = 0x5A;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_fr_sword_attack01::vf24() {
    int result = Ready_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_fr_sword_attack01::vf18() {
    int result = AttackNear3_unk();

    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_fr_sword_attack01::vf1C() {
    int result = FarOrSpecial_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    if (result == 8) {
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return -1;
}

int AI::Script::AI_fr_sword_attack01::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_fr_sword_attack01::vf20() {
    int result = AttackValid_unk();
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (lbl_807C68C0.mFrame < lbl_807C6A40.mLocal[1]) {
        if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
            Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        return -1;
    }

    if (lbl_807C68C0.mTargetDist > lbl_807C68C0.m30[1]) {
        if (CanUseItem_unk()) {
            Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
    }
    return -1;
}

int AI::Script::AI_fr_sword_attack01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_sword_attack01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        int next = fn_8003DBA4();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_fr_sword_pick01::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[1] = 0x5A;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_fr_sword_pick01::vf24() {
    int result = Ready_unk();
    if (result == 6) {
        int pick = PickItem_unk();
        if (pick == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (pick == 1) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        int next = fn_8003DBA4();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_fr_sword_pick01::vf18() {
    int result = AttackNear3_unk();

    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_fr_sword_pick01::vf1C() {
    int pick = PickItem_unk();
    if (pick == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (pick == 4) {
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    int result = FarOrSpecial_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    if (result == 8) {
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return -1;
}

int AI::Script::AI_fr_sword_pick01::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_fr_sword_pick01::vf20() {
    int pick = PickItem_unk();
    if (pick == 4) {
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    if (pick == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C68C0.mFrame < lbl_807C6A40.mLocal[1]) {
        if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
            Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDist > lbl_807C68C0.m30[1]) {
        if (CanUseItem_unk()) {
            Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
    }
    return -1;
}

int AI::Script::AI_fr_sword_pick01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_sword_pick01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[2]) {
                int pick = PickItem_unk();
                if (pick == 1) {
                    lbl_807C6A40.mValid = 1;
                    return 1;
                }
                if (pick == 4) {
                    lbl_807C6A40.mValid = 1;
                    return 4;
                }
                int next = fn_8003DBA4();
                if (next == 6) {
                    lbl_807C6A40.mValid = 1;
                    return 6;
                }
                if (next == 4) {
                    lbl_807C6A40.mValid = 1;
                    return 4;
                }
                return -1;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_fr_sword_pointguard::vf08() {
    lbl_807C6A40.mLocal[1] = 0x3C;
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mValid = 1;
    CommandR_unk(8, lbl_807C6A40.mLocal[2], 0x1E, 0, 0);
    return 1;
}

int AI::Script::AI_fr_sword_pointguard::vf1C() {
    if (SkillDist_unk(lbl_807C6A40.mLocal[2], lbl_807C68C0.mTarget) > lbl_807C6A40.mLocal[1]) {
        UseSkill_unk();
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BAA4(lbl_807C68C0.mChara, 2)) {
            return -1;
        }
        Special5_unk();
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return -1;
}

int AI::Script::AI_fr_sword_pointguard::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_fr_sword_pointguard::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        UseSkill_unk();
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_sword_pointguard::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (InRange_unk(9999.0f)) {
        if (SkillDist_unk(lbl_807C6A40.mLocal[2], lbl_807C68C0.mTarget) < lbl_807C6A40.mLocal[1]) {
            Attack_unk();
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_fr_sword_pointguard01::vf08() {
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[4] = lbl_807C68C0.m7C[2];
    lbl_807C6A40.mLocal[5] = lbl_807C68C0.m7C[3];
    lbl_807C6A40.mGlobal[5] = lbl_807C68C0.m7C[4];
    lbl_807C6A40.mLocal[10] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_fr_sword_pointguard01::vf1C() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mLocal[1] == 4) {
            int result = FarOrSpecial_unk();
            if (result == 6) {
                int range = 0.8f * lbl_807C68C0.m30[0];
                ApproachRange_unk(range);
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (result == 8) {
                lbl_807C6A40.mValid = 1;
                return 8;
            }
            return -1;
        }
        int dist = SkillDist_unk(lbl_807C6A40.mGlobal[5], lbl_807C68C0.mChara);
        if (dist >= lbl_807C6A40.mLocal[4]) {
            lbl_807C6A40.mLocal[1] = 0;
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        if (Distance_unk(lbl_807C68C0.mTarget, lbl_807C68C0.mChara) < 0.5f * lbl_807C68C0.m30[0]) {
            Command_unk(5, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
            return 8;
        }
        if (lbl_807C6A40.mLocal[10] <= 0) {
            Command_unk(5, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
            return 8;
        }
        lbl_807C6A40.mLocal[10] -= 1;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    lbl_807C6A40.mLocal[1] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_fr_sword_pointguard01::vf28() {
    int dist = SkillDist_unk(lbl_807C6A40.mGlobal[5], lbl_807C68C0.mChara);
    if (dist >= lbl_807C6A40.mLocal[4]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_fr_sword_pointguard01::vf20() {
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, AttackDelay_unk(), 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_fr_sword_pointguard01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_sword_pointguard01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C6A40.mLocal[20] == 0) {
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[20] = lbl_807C68C0.mLife;
        if (lbl_807C6A40.mLocal[20] - lbl_807C68C0.mLife > 0) {
            lbl_807C6A40.mLocal[20] = lbl_807C68C0.mLife;
            lbl_807C6A40.mLocal[1] = 3;
        }
    } else if (lbl_807C6A40.mLocal[20] - lbl_807C68C0.mLife > 0) {
        lbl_807C6A40.mLocal[20] = lbl_807C68C0.mLife;
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[1] = 3;
    }
    int state = lbl_807C6A40.mLocal[1];
    if (state == 0) {
        lbl_807C6A40.mLocal[1] = 1;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (state == 1) {
        Command_unk(8, lbl_807C6A40.mGlobal[5], lbl_807C6A40.mLocal[2], 0, 0);
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[1] = 2;
        return -1;
    }
    if (state == 2) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            if (SkillDist_unk(lbl_807C6A40.mGlobal[5], lbl_807C68C0.mTarget) < lbl_807C6A40.mLocal[3]) {
                lbl_807C6A40.mLocal[1] = 3;
                lbl_807C6A40.mValid = 1;
                Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
                return 5;
            }
            if (Distance_unk(lbl_807C68C0.mTarget, lbl_807C68C0.mChara) < 0.75 * lbl_807C68C0.m30[0]) {
                Command_unk(5, 1, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                lbl_807C6A40.mLocal[1] = 3;
                lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
                return 8;
            }
            return -1;
        }
        return -1;
    }
    if (state == 3) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int range = 0.8f * lbl_807C68C0.m30[0];
            ApproachRange_unk(range);
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            int range = 0.8f * lbl_807C68C0.m30[0];
            ApproachRange_unk(range);
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_fr_type005::vf08() {
    lbl_807C6A40.mLocal[1] = 0x2711;
    lbl_807C6A40.mLocal[2] = 0x32;
    lbl_807C6A40.mValid = 1;
    int d = 0;
    int c = 0;
    int b = 0x32;
    int a = 0x2711;
    fn_8001AEDC(8, &a, &b, &c, &d);
    return 1;
}

int AI::Script::AI_fr_type005::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (SkillDist_unk(lbl_807C6A40.mLocal[1], lbl_807C68C0.mTarget) < lbl_807C6A40.mLocal[2]) {
            Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_fr_type005::vf28() {
    if (SkillDist_unk(lbl_807C6A40.mLocal[1], lbl_807C68C0.mChara) < lbl_807C6A40.mLocal[2]) {
        int result = AttackRandom_unk();
        if (result == 5) {
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        return -1;
    }
    Command_unk(8, lbl_807C6A40.mLocal[1], lbl_807C6A40.mLocal[2], 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_fr_type005::vf1C() {
    if (SkillDist_unk(lbl_807C6A40.mLocal[1], lbl_807C68C0.mTarget) < lbl_807C6A40.mLocal[2]) {
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(5, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 8;
        }
        return -1;
    }
    Command_unk(8, lbl_807C6A40.mLocal[1], lbl_807C6A40.mLocal[2], 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_fr_type005::vf40() {
    int result;
    if (lbl_807C6A40.mC0 >= 1) {
        result = -1;
    } else {
        lbl_807C6A40.mValid = 1;
        result = 1;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_warppointescape::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (InRange_unk(9999.0f)) {
        if (fn_80030494() == 3) {
            lbl_807C6A40.mValid = 1;
            return 3;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_fr_warppointescape::vf08() {
    lbl_807C6A40.mLocal[1] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[2];
    lbl_807C6A40.mLocal[4] = lbl_807C68C0.m7C[3];
    lbl_807C6A40.mLocal[5] = lbl_807C68C0.m7C[4];
    lbl_807C6A40.mLocal[6] = lbl_807C68C0.m7C[5];
    lbl_807C6A40.mLocal[7] = lbl_807C68C0.m7C[6];
    lbl_807C6A40.mLocal[8] = lbl_807C68C0.m7C[7];
    lbl_807C6A40.mLocal[9] = lbl_807C68C0.m7C[8];
    lbl_807C6A40.mLocal[10] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_fr_warppointescape::vf40() {
    lbl_807C6A40.mLocal[15] = Distance_unk(lbl_807C68C0.mChara, lbl_807C68C0.mTarget);
    lbl_807C6A40.mValid = 1;
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        return 1;
    }
    return -1;
}

int AI::Script::AI_fr_warppointescape::vf14() {
    int d = 0;
    int c = 0;
    int b = 0xA;
    int a = lbl_807C6A40.mLocal[10];
    fn_8001AEDC(0xC, &a, &b, &c, &d);
    lbl_807C6A40.mValid = 1;
    ++lbl_807C6A40.mLocal[11];
    return 6;
}

int AI::Script::AI_fr_warppointescape::vf20() {
    if (lbl_807C68C0.mDone != 0) {
        if (lbl_807C6A40.mLocal[15] >= 0xC8) {
            lbl_807C6A40.mValid = 1;
            return 7;
        } else {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
    }
    return -1;
}

int AI::Script::AI_fr_warppointescape::vf24() {
    if (CanUseItem2_unk()) {
        Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        fn_8001C068(lbl_807C68C0.mChara, "どこかに隠れる");
        return 4;
    }
    return -1;
}

int AI::Script::AI_fr_warppointescape::vf18() {
    if (lbl_807C68C0.mDone != 0) {
        Command_unk(0, WaitDelay_unk(), 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        const char* msg = "隠れて待機";
        fn_8001C068(lbl_807C68C0.mChara, msg);
        return 1;
    }
    return -1;
}

// inferred: picks the next warp point slot (m18..m38) after the current index m40
__declspec(noinline) int AI::Script::AI_fr_warppointescape::fn_80030494() {
    if (lbl_807C68C0.mDone != 0) {
        int n = lbl_807C6A40.mLocal[11];
        if (n < 1 && lbl_807C6A40.mLocal[1] != 0) {
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[1];
            lbl_807C6A40.mValid = 1;
            return 3;
        }
        if (n < 2 && lbl_807C6A40.mLocal[2] != 0) {
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[2];
            lbl_807C6A40.mValid = 1;
            return 3;
        }
        if (n < 3 && lbl_807C6A40.mLocal[3] != 0) {
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[3];
            lbl_807C6A40.mValid = 1;
            return 3;
        }
        if (n < 4 && lbl_807C6A40.mLocal[4] != 0) {
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[4];
            lbl_807C6A40.mValid = 1;
            return 3;
        }
        if (n < 5 && lbl_807C6A40.mLocal[5] != 0) {
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
            lbl_807C6A40.mValid = 1;
            return 3;
        }
        if (n < 6 && lbl_807C6A40.mLocal[6] != 0) {
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[6];
            lbl_807C6A40.mValid = 1;
            return 3;
        }
        if (n < 7 && lbl_807C6A40.mLocal[7] != 0) {
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[7];
            lbl_807C6A40.mValid = 1;
            return 3;
        }
        if (n < 8 && lbl_807C6A40.mLocal[8] != 0) {
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[8];
            lbl_807C6A40.mValid = 1;
            return 3;
        }
        if (n < 9 && lbl_807C6A40.mLocal[9] != 0) {
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[9];
            lbl_807C6A40.mValid = 1;
            return 3;
        }
        lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[1];
        lbl_807C6A40.mLocal[11] = 0;
        lbl_807C6A40.mValid = 1;
        return 3;
    }
    return -1;
}

int AI::Script::AI_jackal01::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m30[0];
    lbl_807C6A40.mLocal[3] = 0x5A;
    lbl_807C6A40.mLocal[4] = 0x3C;
    lbl_807C6A40.mLocal[5] = 0x64;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_jackal01::vf20() {
    int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (state == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (state == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = ApproachOrCast_unk();
        if (result == 6) {
            int next = fn_8003D3F8();
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            return -1;
        }
        if (result == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (result == 6) {
        if (lbl_807C68C0.mFrame < lbl_807C6A40.mLocal[3]) {
            return -1;
        }
        if (CanUseItem_unk()) {
            Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_jackal01::vf18() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = WaitRandom_unk();
        if (result == 7) {
            lbl_807C6A40.mValid = 1;
            return 7;
        }
        return -1;
    }
    int result = AttackNear_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_jackal01::vf24() {
    int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (state == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (state == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C6A40.mLocal[1] == 0) {
        int result = ApproachOrCast_unk();
        if (result == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (result == 6) {
            int next = fn_8003D3F8();
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        return -1;
    }
    int result = Ready_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_jackal01::vf40() {
    if (fn_800314B0() == 0) {
        lbl_807C6A40.mValid = 1;
        return 0;
    }
    int result = CheckCount_unk();
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_jackal01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
            if (state == 1) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (state == 10) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (lbl_807C6A40.mLocal[1] == 0) {
                int next = fn_8003D3F8();
                if (next == 6) {
                    lbl_807C6A40.mValid = 1;
                    return 6;
                }
                if (next == 9) {
                    lbl_807C6A40.mValid = 1;
                    return 9;
                }
                if (next == 4) {
                    lbl_807C6A40.mValid = 1;
                    return 4;
                }
                return -1;
            }
            int next = fn_8003DBA4();
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_jackal01::vf1C() {
    int check = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (check == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (check == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = FarOrSpecial_unk();
    if (result == 8) {
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_jackal01::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_jackal01::vf2C() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

// inferred: never inlined into vf40, its only caller (noinline as in MP/CryptMP)
__declspec(noinline) int AI::Script::AI_jackal01::fn_800314B0() {
    if (lbl_807C6A40.mLocal[1] == 0) {
        if (fn_8001C01C(lbl_807C68C0.mChara) == 0 && fn_8001C038(lbl_807C68C0.mChara) == 0) {
            if (lbl_807C68C0.mTargetDist < lbl_807C6A40.mLocal[2]) {
                lbl_807C6A40.mLocal[1] = 1;
                lbl_807C6A40.mValid = 1;
                Command_unk(0, 0, 0, 0, 0);
                return 0;
            }
            return -1;
        }
        return -1;
    }
    if (fn_8001C01C(lbl_807C68C0.mChara) != 0 || fn_8001C038(lbl_807C68C0.mChara) != 0) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        Command_unk(0, 0, 0, 0, 0);
        return 0;
    }
    if (lbl_807C68C0.mTargetDist >= lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        Command_unk(0, 0, 0, 0, 0);
        return 0;
    }
    return -1;
}

int AI::Script::AI_magic_attack01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        int next = fn_8003D3F8();
        if (next == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_magic_attack01::vf08() {
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_magic_attack01::vf20() {
    int result = CastValid_unk();
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (result == 6) {
        int next = fn_8003D3F8();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    if (result == 9) {
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    return -1;
}

int AI::Script::AI_magic_attack01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_magic_attack01::vf24() {
    int result = ApproachOrCast_unk();
    if (result == 6) {
        int next = fn_8003D3F8();
        if (next == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    if (result == 9) {
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    return -1;
}

int AI::Script::AI_magic_attack01::vf2C() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_magic_attack01::vf18() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_magic_attack01_2::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        int next = fn_8003D3F8();
        if (next == 9) {
            Command_unk(7, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_magic_attack01_2::vf08() {
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_magic_attack01_2::vf20() {
    int result = CastValid_unk();
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (result == 6) {
        int next = fn_8003D3F8();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 9) {
            Command_unk(7, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    if (result == 9) {
        Command_unk(7, 1, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    return -1;
}

int AI::Script::AI_magic_attack01_2::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_magic_attack01_2::vf24() {
    int result = ApproachOrCast_unk();
    if (result == 6) {
        int next = fn_8003D3F8();
        if (next == 9) {
            Command_unk(7, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    if (result == 9) {
        Command_unk(7, 1, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    return -1;
}

int AI::Script::AI_magic_attack01_2::vf2C() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_magic_attack01_2::vf18() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_magic_attack02::vf08() {
    int result = 1;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_magic_attack02::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            int step = ComboStep1_unk();
            if (step == 9) {
                if (lbl_807C68C0.mHasGimmick != 0) {
                    int next = fn_8003D3F8();
                    if (next == 6) {
                        lbl_807C6A40.mValid = 1;
                        return 6;
                    }
                    if (next == 4) {
                        lbl_807C6A40.mValid = 1;
                        return 4;
                    }
                    if (next == 9) {
                        lbl_807C6A40.mValid = 1;
                        return 9;
                    }
                    return -1;
                }
                Command_unk(7, 1, (int)lbl_807C68C0.mChara, 0, 0);

                lbl_807C6A40.mValid = 1;
                return 9;
            }
            int next = fn_8003D3F8();
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_magic_attack02::vf2C() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_magic_attack02::vf20() {
    int result = CastValid_unk();
    if (result == 9) {
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (result == 6) {
        int next = fn_8003D3F8();
        if (next == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_magic_attack02::vf18() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_magic_attack02::vf24() {
    int step = ComboStep1_unk();
    if (step == 9) {
        if (lbl_807C68C0.mHasGimmick != 0) {
            int result = ApproachOrCast_unk();
            if (result == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            if (result == 6) {
                int next = fn_8003D3F8();
                if (next == 4) {
                    lbl_807C6A40.mValid = 1;
                    return 4;
                }
                if (next == 6) {
                    lbl_807C6A40.mValid = 1;
                    return 6;
                }
                if (next == 9) {
                    lbl_807C6A40.mValid = 1;
                    return 9;
                }
                return -1;
            }
            return -1;
        }
        Command_unk(7, 1, (int)lbl_807C68C0.mChara, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    int result = ApproachOrCast_unk();
    if (result == 9) {
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    if (result == 6) {
        int next = fn_8003D3F8();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_magic_attack02::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_magic_attackstable01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m3C[2]) {
            if (fn_8001BC38(lbl_807C68C0.mChara, 0)) {
                Command_unk(7, 0, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_magic_attackstable01::vf08() {
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_magic_attackstable01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_magic_attackstable01::vf2C() {
    if (lbl_807C68C0.mDone != 0) {
        int d = 0;
        int c = 0;
        int b = 0;
        int a = 0xF;
        fn_8001AEDC(0, &a, &b, &c, &d);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_magic_cure01::vf08() {
    lbl_807C6A40.mWork[1] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_magic_cure01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BC80(lbl_807C68C0.mChara, 0)) {
            return -1;
        }
        if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
            if (lbl_807C6A40.mWork[1] != 0) {
                Command_unk(3, lbl_807C6A40.mWork[1], 30, 0, 0);
            }
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        fn_8001A510(lbl_807C6B30.m08);
        CharaTask** list = lbl_807C6B30.m08;
        fn_8001A65C(list);
        fn_8001A8A4(0, 0, list);
        if (fn_8001AC54(list) < 90) {
            fn_8001A510(list);
            fn_8001A65C(list);
            fn_8001A8A4(0, 0, list);
            if (TakeFirst_unk(list)) {
                lbl_807C6A40.mWork[1] = (int)lbl_807C6B30.m04;
                lbl_807C6A40.mValid = 1;
                return -1;
            }
            if (fn_8001BEB0(lbl_807C68C0.mChara)) {
                Command_unk(0, 30, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (CanUseItem2_unk()) {
                Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            Command_unk(0, 30, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        if (fn_8001BEB0(lbl_807C68C0.mChara)) {
            Command_unk(0, 30, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        if (CanUseItem2_unk()) {
            Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        Command_unk(0, 30, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_magic_cure01::vf18() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_magic_cure01::vf24() {
    int result;
    if (lbl_807C68C0.mDone != 0) {
        // inferred: these four zeroed outputs occupy one consecutive stack aggregate.
        struct Results_unk {
            int d;
            int c;
            int b;
            int a;
        } results = {0, 0, 0, 0};
        fn_8001AEDC(0, &results.a, &results.b, &results.c, &results.d);
        lbl_807C6A40.mValid = 1;
        result = 1;
    } else {
        result = -1;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_magic_cure01::vf2C() {
    if (lbl_807C68C0.mDone != 0) {
        int d = 0;
        int c = 0;
        int b = 0;
        int a = 0;
        fn_8001AEDC(0, &a, &b, &c, &d);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_magic_cure01::vf20() {
    if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
        if (fn_8001BB04(lbl_807C68C0.mChara, 0, (CharaTask*)lbl_807C6A40.mWork[1])) {
            if (fn_8001BC38(lbl_807C68C0.mChara, 0)) {
                Command_unk(7, 0, lbl_807C6A40.mWork[1], 0, 0);
                lbl_807C6A40.mValid = 1;
                lbl_807C6A40.mWork[1] = 0;
                return 9;
            }
            return -1;
        }
        if (lbl_807C68C0.mDone != 0) {
            if (lbl_807C6A40.mWork[1] != 0) {
                Command_unk(3, lbl_807C6A40.mWork[1], 30, 0, 0);
            }
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    Command_unk(0, 0, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_magic_cure01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_magic_guard01::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[4] = 0x3C;
    lbl_807C6A40.mLocal[5] = 0x64;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_magic_guard01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
            if (state == 1) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (state == 10) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            int next = fn_8003D3F8();
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_magic_guard01::vf18() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_magic_guard01::vf24() {
    int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (state == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (state == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = ApproachOrCast_unk();
    if (result == 9) {
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    if (result == 6) {
        int next = fn_8003D3F8();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_magic_guard01::vf2C() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_magic_guard01::vf20() {
    int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (state == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (state == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = CastValid_unk();
    if (result == 6) {
        int next = fn_8003D3F8();
        if (next == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    if (result == 9) {
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_magic_guard01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_magic_guard01_2::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[4] = 0x3C;
    lbl_807C6A40.mLocal[5] = 0x64;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_magic_guard01_2::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
            if (state == 10) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (state == 1) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            int next = fn_8003D3F8();
            if (next == 9) {
                Command_unk(7, 1, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_magic_guard01_2::vf18() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_magic_guard01_2::vf24() {
    int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (state == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (state == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = ApproachOrCast_unk();
    if (result == 9) {
        Command_unk(7, 1, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    if (result == 6) {
        int next = fn_8003D3F8();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 9) {
            Command_unk(7, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_magic_guard01_2::vf2C() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_magic_guard01_2::vf20() {
    int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (state == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (state == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = CastValid_unk();
    if (result == 9) {
        Command_unk(7, 1, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    if (result == 6) {
        int next = fn_8003D3F8();
        if (next == 9) {
            Command_unk(7, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_magic_guard01_2::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_magic_guard02::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[4] = 0x3C;
    lbl_807C6A40.mLocal[5] = 0x64;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_magic_guard02::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int step = ComboStep1_unk();
            if (step == 9) {
                if (lbl_807C68C0.mHasGimmick != 0) {
                    int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
                    if (state == 10) {
                        lbl_807C6A40.mValid = 1;
                        return 1;
                    }
                    if (state == 1) {
                        lbl_807C6A40.mValid = 1;
                        return 1;
                    }
                    int next = fn_8003D3F8();
                    if (next == 9) {
                        lbl_807C6A40.mValid = 1;
                        return 9;
                    }
                    if (next == 6) {
                        lbl_807C6A40.mValid = 1;
                        return 6;
                    }
                    if (next == 4) {
                        lbl_807C6A40.mValid = 1;
                        return 4;
                    }
                    return -1;
                }
                Command_unk(7, 1, (int)lbl_807C68C0.mChara, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
            if (state == 10) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (state == 1) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            int next = fn_8003D3F8();
            if (next == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_magic_guard02::vf18() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_magic_guard02::vf24() {
    int step = ComboStep1_unk();
    if (step == 9) {
        if (lbl_807C68C0.mHasGimmick != 0) {
            int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
            if (state == 1) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (state == 10) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            int result = ApproachOrCast_unk();
            if (result == 9) {
                lbl_807C6A40.mValid = 1;
                return 9;
            }
            if (result == 6) {
                int next = fn_8003D3F8();
                if (next == 4) {
                    lbl_807C6A40.mValid = 1;
                    return 4;
                }
                if (next == 9) {
                    lbl_807C6A40.mValid = 1;
                    return 9;
                }
                if (next == 6) {
                    lbl_807C6A40.mValid = 1;
                    return 6;
                }
                return -1;
            }
            return -1;
        }
        Command_unk(7, 1, (int)lbl_807C68C0.mChara, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (state == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (state == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = ApproachOrCast_unk();
    if (result == 9) {
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    if (result == 6) {
        int next = fn_8003D3F8();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_magic_guard02::vf2C() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_magic_guard02::vf20() {
    int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (state == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (state == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = CastValid_unk();
    if (result == 9) {
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    if (result == 6) {
        int next = fn_8003D3F8();
        if (next == 9) {
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_magic_guard02::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_np_approach::vf08() {
    lbl_807C6A40.mLocal[1] = 0x4B;
    lbl_807C6A40.mLocal[2] = 0x4B;
    lbl_807C6A40.mLocal[3] = 0x64;
    lbl_807C6A40.mLocal[4] = 0xA;
    lbl_807C6A40.mLocal[5] = 0;
    lbl_807C6A40.mLocal[6] = fn_8001B4A4();
    lbl_807C6A40.mLocal[7] = 0x12C;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_np_approach::vf0C() {
    int result = -1;
    if (lbl_807C6A40.mLocal[1] < lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1]++;
        lbl_807C6A40.mValid = 1;
    } else if (fn_8001A444(2) >= lbl_807C6A40.mLocal[5]) {
        if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3]) {
            Follow_unk(lbl_807C6B30.m00, lbl_807C6A40.mLocal[4]);
            lbl_807C6A40.mValid = 1;
            result = 6;
            fn_8001B4CC(80);
            lbl_807C6A40.mLocal[1] = 0;
        }
    }
    return result;
}

int AI::Script::AI_np_approach::vf14() {
    int result = -1;
    if (lbl_807C68C0.mDone != 0) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        result = 1;
        Command_unk(0, 1, 0, 0, 0);
    }
    return result;
}

int AI::Script::AI_np_approach::vf20() {
    int result = -1;
    if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3] + 20) {
        lbl_807C6A40.mLocal[1]++;
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(0, 1, 0, 0, 0);
            fn_8001B508("CH_AI03", lbl_807C6B30.m00);
            lbl_807C6A40.mValid = 1;
            result = 11;
        }
    } else {
        lbl_807C6A40.mValid = 1;
        Command_unk(19, lbl_807C6A40.mLocal[4], 0, 0, 0);
        result = 3;
        fn_8001B4CC(lbl_807C6A40.mLocal[6]);
    }
    return result;
}

int AI::Script::AI_np_approach::vf34() {
    int result;
    if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3]) {
        lbl_807C6A40.mLocal[1]++;
        Follow_unk(lbl_807C6B30.m00, lbl_807C6A40.mLocal[4]);
        lbl_807C6A40.mValid = 1;
        result = 6;
    } else {
        lbl_807C6A40.mValid = 1;
        Command_unk(19, lbl_807C6A40.mLocal[4], 0, 0, 0);
        result = 3;
        fn_8001B4CC(lbl_807C6A40.mLocal[6]);
    }
    return result;
}

int AI::Script::AI_np_approach_plus::vf08() {
    lbl_807C6A40.mLocal[1] = 0x4B;
    lbl_807C6A40.mLocal[2] = 0;
    lbl_807C6A40.mLocal[3] = 0x4B;
    lbl_807C6A40.mLocal[4] = 0xA;
    lbl_807C6A40.mLocal[5] = 0;
    lbl_807C6A40.mLocal[6] = fn_8001B4A4();
    lbl_807C6A40.mLocal[7] = 0x12C;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_np_approach_plus::vf0C() {
    int result = -1;
    if (lbl_807C6A40.mLocal[1] < lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1]++;
        lbl_807C6A40.mValid = 1;
    } else if (fn_8001A444(2) >= lbl_807C6A40.mLocal[5]) {
        if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3]) {
            Follow_unk(lbl_807C6B30.m00, lbl_807C6A40.mLocal[4]);
            lbl_807C6A40.mValid = 1;
            result = 6;
            fn_8001B4CC(50);
            lbl_807C6A40.mLocal[1] = 0;
        }
    }
    return result;
}

int AI::Script::AI_np_approach_plus::vf14() {
    int result = -1;
    if (lbl_807C68C0.mDone != 0) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        result = 1;
        Command_unk(0, 1, 0, 0, 0);
    }
    return result;
}

int AI::Script::AI_np_approach_plus::vf20() {
    int result = -1;
    if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3] + 20) {
        lbl_807C6A40.mLocal[1]++;
        if (lbl_807C68C0.mDone != 0) {
            Command_unk(0, 1, 0, 0, 0);
            fn_8001B508("CH_AI03", lbl_807C6B30.m00);
            lbl_807C6A40.mValid = 1;
            result = 11;
        }
    } else {
        lbl_807C6A40.mValid = 1;
        Command_unk(19, lbl_807C6A40.mLocal[4], 0, 0, 0);
        result = 3;
        fn_8001B4CC(lbl_807C6A40.mLocal[6]);
    }
    return result;
}

int AI::Script::AI_np_approach_plus::vf34() {
    int result;
    if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3]) {
        lbl_807C6A40.mLocal[1]++;
        Follow_unk(lbl_807C6B30.m00, lbl_807C6A40.mLocal[4]);
        lbl_807C6A40.mValid = 1;
        result = 6;
    } else {
        lbl_807C6A40.mValid = 1;
        Command_unk(19, lbl_807C6A40.mLocal[4], 0, 0, 0);
        result = 3;
        fn_8001B4CC(lbl_807C6A40.mLocal[6]);
    }
    return result;
}

// inferred: duplicate script stub of fn_8002B818 at a second address.
int AI::Script::AI_np_follow_player::vf08() {
    lbl_807C6A40.mLocal[1] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[2] = 1;
    lbl_807C6A40.mValid = 1;
    Command_unk(0, lbl_807C68C0.m7C[1], 0, 0, 0);
    return 3;
}

int AI::Script::AI_np_follow_player::vf14() {
    int d = 0;
    int c = 0;
    int b = lbl_807C6A40.mLocal[1];
    int a = (int)lbl_807C6B30.m00;
    fn_8001AEDC(0xD, &a, &b, &c, &d);
    lbl_807C6A40.mValid = 1;
    return 6;
}

int AI::Script::AI_np_follow_player::vf20() {
    lbl_807C6A40.mValid = 1;
    return 3;
}

int AI::Script::AI_np_tagger_random::vf08() {
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_np_tagger_random::vf0C() {
    int r = rand() % 3 + 1;
    lbl_807C6A40.mValid = 1;
    lbl_807C6A40.mLocal[1] = r;
    if (lbl_807C6A40.mLocal[1] == 1) {
        lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[0];
        Command_unk(12, lbl_807C6A40.mLocal[2], 10, 0, 0);
        return 3;
    }
    if (lbl_807C6A40.mLocal[1] == 2) {
        lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[1];
        Command_unk(12, lbl_807C6A40.mLocal[2], 10, 0, 0);
        return 3;
    }
    if (lbl_807C6A40.mLocal[1] == 3) {
        lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[2];
        Command_unk(12, lbl_807C6A40.mLocal[2], 10, 0, 0);
        return 3;
    }
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[3];
    Command_unk(12, lbl_807C6A40.mLocal[2], 10, 0, 0);
    return 3;
}

int AI::Script::AI_np_tagger_random::vf14() {
    if (lbl_807C68C0.mDone != 0) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

// inferred: picks a target near the current position (first within 120, then anywhere)
int AI::Script::AI_np_type001::vf08() {
    int base = fn_8001B5B4(lbl_807C68C0.mPos, 0);
    int a;
    if ((a = fn_8001BA88(lbl_807C68C0.mChara, base, 1, -1, 120.0f, 100.0f, 9999.0f)) <= 0 &&
        (a = fn_8001BA88(lbl_807C68C0.mChara, base, 1, -1, -1.0f, 0.0f, 9999.0f)) <= 0) {
        a = base;
    }
    CommandR_unk(1, a, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 3;
}

int AI::Script::AI_np_type001::vf14() {
    if (lbl_807C68C0.mDone != 0) {
        int d = 0;
        int c = 0;
        int b = 0;
        int a = 0x5A;
        fn_8001AEDC(0, &a, &b, &c, &d);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_np_type001::vf0C() {
    if (lbl_807C68C0.mDone != 0) {
        int base = fn_8001B5B4(lbl_807C68C0.mPos, 0);
        MoveTo_unk(PickPoint_unk(base));
        lbl_807C6A40.mValid = 1;
        return 3;
    }
    return -1;
}

// inferred: waits 30-599 frames before the first action
int AI::Script::AI_np_type002::vf08() {
    lbl_807C6A40.mLocal[1] = rand() % 570 + 30;
    lbl_807C6A40.mLocal[2] = 200;
    lbl_807C6A40.mLocal[3] = 100;
    lbl_807C6A40.mLocal[4] = 15;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_np_type002::vf0C() {
    if (lbl_807C68C0.mDone != 0) {
        int base = fn_8001B5B4(lbl_807C68C0.mPos, 0);
        Command_unk(1, PickPoint_unk(base), 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 3;
    }
    return -1;
}

int AI::Script::AI_np_type002::vf14() {
    if (lbl_807C6A40.mLocal[1] < lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1]++;
        lbl_807C6A40.mValid = 1;
        int done = lbl_807C68C0.mDone;
        if (done != 0) {
            int base = fn_8001B5B4(lbl_807C68C0.mPos, 0);
            Command_unk(1, PickPoint_unk(base), 0, 0, 0);
            return 3;
        }
        return -1;
    }
    if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        ApproachCharaRange_unk(lbl_807C6B30.m00, lbl_807C6A40.mLocal[4]);
        return 6;
    }
    lbl_807C6A40.mLocal[1] -= 90;
    lbl_807C6A40.mValid = 1;
    int done = lbl_807C68C0.mDone;
    if (done != 0) {
        int base = fn_8001B5B4(lbl_807C68C0.mPos, 0);
        Command_unk(1, PickPoint_unk(base), 0, 0, 0);
        return 3;
    }
    return -1;
}

int AI::Script::AI_np_type002::vf20() {
    if (lbl_807C68C0.mDone != 0) {
        const char* name = "CH_ITA01";
        Command_unk(20, (int)name, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

// inferred: same as AI_np_type002::vf08, with two more parameters
int AI::Script::AI_np_type003::vf08() {
    lbl_807C6A40.mLocal[1] = rand() % 570 + 30;
    lbl_807C6A40.mLocal[2] = 200;
    lbl_807C6A40.mLocal[3] = 100;
    lbl_807C6A40.mLocal[4] = 15;
    lbl_807C6A40.mLocal[5] = 0;
    lbl_807C6A40.mLocal[6] = 300;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_np_type003::vf0C() {
    if (lbl_807C68C0.mDone != 0) {
        int base = fn_8001B5B4(lbl_807C68C0.mPos, 0);
        Command_unk(1, PickPoint_unk(base), 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 3;
    }
    return -1;
}

int AI::Script::AI_np_type003::vf14() {
    if (lbl_807C6A40.mLocal[1] < lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1]++;
        lbl_807C6A40.mValid = 1;
        int done = lbl_807C68C0.mDone;
        if (done != 0) {
            int base = fn_8001B5B4(lbl_807C68C0.mPos, 0);
            Command_unk(1, PickPoint_unk(base), 0, 0, 0);
            return 3;
        }
        return -1;
    }
    if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        Command_unk(13, (int)lbl_807C6B30.m00, lbl_807C6A40.mLocal[4], 0, 0);
        return 6;
    }
    lbl_807C6A40.mLocal[1] -= 90;
    lbl_807C6A40.mValid = 1;
    int done = lbl_807C68C0.mDone;
    if (done != 0) {
        int base = fn_8001B5B4(lbl_807C68C0.mPos, 0);
        Command_unk(1, PickPoint_unk(base), 0, 0, 0);
        return 3;
    }
    return -1;
}

int AI::Script::AI_np_type003::vf20() {
    lbl_807C6A40.mValid = 1;
    if (++lbl_807C6A40.mLocal[5] < lbl_807C6A40.mLocal[6]) {
        return -1;
    }
    Command_unk(0, 5, 0, 0, 0);
    return 1;
}

int AI::Script::AI_np_type004::vf08() {
    lbl_807C6A40.mLocal[1] = 0;
    lbl_807C6A40.mValid = 1;
    return 3;
}

// inferred: the first word of the order is the NPC with id 0x12
int AI::Script::AI_np_type004::vf14() {
    int b = lbl_807C6A40.mLocal[1];
    Command_unk(0xD, (int)fn_8001AEBC(0x12), b, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 6;
}

int AI::Script::AI_np_type004::vf20() {
    lbl_807C6A40.mValid = 1;
    return 3;
}

int AI::Script::AI_np_type005::vf14() {
    if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[2]) {
        Command_unk(13, (int)lbl_807C6B30.m00, lbl_807C6A40.mLocal[1], 0, 0);
        lbl_807C6A40.mValid = 1;
        return 6;
    }
    return -1;
}

int AI::Script::AI_np_type005::vf20() {
    if (SkillDist_unk(2, lbl_807C68C0.mChara) > lbl_807C6A40.mLocal[3]) {
        Command_unk(12, 2, 10, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 3;
    }
    return -1;
}

int AI::Script::AI_np_type005::vf08() {
    lbl_807C6A40.mLocal[1] = 0x1E;
    lbl_807C6A40.mLocal[2] = 0x64;
    lbl_807C6A40.mLocal[3] = 0x190;
    lbl_807C6A40.mValid = 1;
    return 3;
}

int AI::Script::AI_np_wait_reaction::vf08() {
    lbl_807C6A40.mLocal[1] = 0;
    lbl_807C6A40.mLocal[2] = 0;
    lbl_807C6A40.mLocal[3] = 0x64;
    lbl_807C6A40.mLocal[4] = 0;
    lbl_807C6A40.mLocal[5] = 1;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_np_wait_reaction::vf0C() {
    int result = -1;
    if (lbl_807C6A40.mLocal[1] < lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1]++;
        lbl_807C6A40.mValid = 1;
    } else if (fn_8001A444(2) >= lbl_807C6A40.mLocal[5]) {
        if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3]) {
            lbl_807C6A40.mLocal[1] = 0;
            Command_unk(0, 2, 0, 0, 0);
            if (lbl_807C6A40.mLocal[4] == 0) {
                fn_8001B508("CH_AI01", lbl_807C6B30.m00);
                lbl_807C6A40.mLocal[4] = 1;
            } else {
                fn_8001B508("CH_AI02", lbl_807C6B30.m00);
                lbl_807C6A40.mLocal[4] = 0;
            }
            lbl_807C6A40.mValid = 1;
            result = 11;
        }
    }
    return result;
}

int AI::Script::AI_np_wait_reaction::vf34() {
    if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3] && fn_8001A444(2) >= lbl_807C6A40.mLocal[5]) {
        Command_unk(0, 2, 0, 0, 0);
        if (lbl_807C6A40.mLocal[4] == 0) {
            fn_8001B508("CH_AI01", lbl_807C6B30.m00);
            lbl_807C6A40.mLocal[4] = 1;
        } else {
            fn_8001B508("CH_AI02", lbl_807C6B30.m00);
            lbl_807C6A40.mLocal[4] = 0;
        }
        lbl_807C6A40.mValid = 1;
        return 11;
    }
    Command_unk(0, 2, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_np_wait_reaction_minus::vf08() {
    lbl_807C6A40.mLocal[1] = 0;
    lbl_807C6A40.mLocal[2] = 0;
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[4] = 0;
    lbl_807C6A40.mLocal[5] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_np_wait_reaction_minus::vf0C() {
    int result = -1;
    if (lbl_807C6A40.mLocal[1] < lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1]++;
        lbl_807C6A40.mValid = 1;
    } else if (fn_8001A444(2) <= lbl_807C6A40.mLocal[5]) {
        if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3]) {
            lbl_807C6A40.mLocal[1] = 0;
            const char* name = "CH_AI01";
            Command_unk(20, (int)name, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            result = 11;
        }
    }
    return result;
}

int AI::Script::AI_np_wait_reaction_minus::vf34() {
    if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3] && fn_8001A444(2) <= lbl_807C6A40.mLocal[5]) {
        const char* name = "CH_AI01";
        Command_unk(20, (int)name, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 11;
    }
    Command_unk(0, 2, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_np_wait_reaction_minus2::vf08() {
    lbl_807C6A40.mLocal[1] = 0;
    lbl_807C6A40.mLocal[2] = 0;
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[4] = 0;
    lbl_807C6A40.mLocal[5] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_np_wait_reaction_minus2::vf0C() {
    int result = -1;
    if (lbl_807C6A40.mLocal[1] < lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1]++;
        lbl_807C6A40.mValid = 1;
    } else if (fn_8001A444(2) <= lbl_807C6A40.mLocal[5]) {
        if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3]) {
            lbl_807C6A40.mLocal[1] = 0;
            Command_unk(0, 2, 0, 0, 0);
            if (lbl_807C6A40.mLocal[4] == 0) {
                fn_8001B508("CH_AI01", lbl_807C6B30.m00);
                lbl_807C6A40.mLocal[4] = 1;
            } else {
                fn_8001B508("CH_AI02", lbl_807C6B30.m00);
                lbl_807C6A40.mLocal[4] = 0;
            }
            lbl_807C6A40.mValid = 1;
            result = 11;
        }
    }
    return result;
}

int AI::Script::AI_np_wait_reaction_minus2::vf34() {
    if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3] && fn_8001A444(2) <= lbl_807C6A40.mLocal[5]) {
        Command_unk(0, 2, 0, 0, 0);
        if (lbl_807C6A40.mLocal[4] == 0) {
            fn_8001B508("CH_AI01", lbl_807C6B30.m00);
            lbl_807C6A40.mLocal[4] = 1;
        } else {
            fn_8001B508("CH_AI02", lbl_807C6B30.m00);
            lbl_807C6A40.mLocal[4] = 0;
        }
        lbl_807C6A40.mValid = 1;
        return 11;
    }
    Command_unk(0, 2, 0, 0, 0);
    Command_unk(19, 10, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_np_wait_reaction_plus::vf08() {
    lbl_807C6A40.mLocal[1] = 0;
    lbl_807C6A40.mLocal[2] = 0;
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[4] = 0;
    lbl_807C6A40.mLocal[5] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_np_wait_reaction_plus::vf0C() {
    int result = -1;
    if (lbl_807C6A40.mLocal[1] < lbl_807C6A40.mLocal[2]) {
        lbl_807C6A40.mLocal[1]++;
        lbl_807C6A40.mValid = 1;
    } else if (fn_8001A444(2) >= lbl_807C6A40.mLocal[5]) {
        if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3]) {
            lbl_807C6A40.mLocal[1] = 0;
            Command_unk(0, 2, 0, 0, 0);
            if (lbl_807C6A40.mLocal[4] == 0) {
                fn_8001B508("CH_AI01", lbl_807C6B30.m00);
                lbl_807C6A40.mLocal[4] = 1;
            } else {
                fn_8001B508("CH_AI02", lbl_807C6B30.m00);
                lbl_807C6A40.mLocal[4] = 0;
            }
            lbl_807C6A40.mValid = 1;
            result = 11;
        }
    }
    return result;
}

int AI::Script::AI_np_wait_reaction_plus::vf34() {
    if (Distance_unk(lbl_807C68C0.mChara, lbl_807C6B30.m00) < lbl_807C6A40.mLocal[3] && fn_8001A444(2) >= lbl_807C6A40.mLocal[5]) {
        if (lbl_807C6A40.mLocal[4] == 0) {
            fn_8001B508("CH_AI01", lbl_807C6B30.m00);
            lbl_807C6A40.mLocal[4] = 1;
        } else {
            fn_8001B508("CH_AI02", lbl_807C6B30.m00);
            lbl_807C6A40.mLocal[4] = 0;
        }
        lbl_807C6A40.mValid = 1;
        return 11;
    }
    Command_unk(0, 2, 0, 0, 0);
    Command_unk(19, 10, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_quark01::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[1] = 240;
    lbl_807C6A40.mLocal[2] = 1.5f * lbl_807C68C0.m30[0];
    lbl_807C6A40.mLocal[4] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[5] = 100;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_quark01::vf24() {
    int result = Ready_unk();
    if (result == 6) {
        int state = fn_800384DC();
        if (state == 12) {
            lbl_807C6A40.mValid = 1;
            return 12;
        }
        if (state == 13) {
            lbl_807C6A40.mValid = 1;
            return 13;
        }
        if (state == 1) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        int next = fn_8003DBA4();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_quark01::vf18() {
    int result = AttackNear3_unk();

    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_quark01::vf1C() {
    int state = fn_800384DC();
    if (state == 12) {
        lbl_807C6A40.mValid = 1;
        return 12;
    }
    if (state == 13) {
        lbl_807C6A40.mValid = 1;
        return 13;
    }
    if (state == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = FarOrSpecial_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    if (result == 8) {
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return -1;
}

int AI::Script::AI_quark01::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_quark01::vf20() {
    int state = fn_800384DC();
    if (state == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (state == 12) {
        lbl_807C6A40.mValid = 1;
        return 12;
    }
    if (state == 13) {
        lbl_807C6A40.mValid = 1;
        return 13;
    }
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C68C0.mFrame < lbl_807C6A40.mLocal[1]) {
        if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
            Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDist > lbl_807C68C0.m30[1]) {
        if (CanUseItem_unk()) {
            Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
    }
    return -1;
}

int AI::Script::AI_quark01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_quark01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int state = fn_800384DC();
            if (state == 1) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (state == 13) {
                lbl_807C6A40.mValid = 1;
                return 13;
            }
            if (state == 12) {
                lbl_807C6A40.mValid = 1;
                return 12;
            }
            int next = fn_8003DBA4();
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_quark01::vf38() {
    if (lbl_807C68C0.mLife >= lbl_807C6A40.mLocal[5]) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = Stamina_unk();
    if (result == 1) {
        if (lbl_807C68C0.mFrame >= 30) {
            if (lbl_807C68C0.mTargetDist <= lbl_807C68C0.m30[0]) {
                Command_unk(5, 1, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 8;
            }
            return -1;
        }
        return -1;
    }
    Command_unk(0, 0, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_quark01::vf3C() {
    if (fn_8001C01C(lbl_807C68C0.mChara)) {
        if (Distance_unk(lbl_807C68C0.mFollow, lbl_807C68C0.mChara) < lbl_807C6A40.mLocal[2]) {
            if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
                Command_unk(4, (int)lbl_807C68C0.mTarget, AttackDelay_unk() / 3, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 5;
            }
            return -1;
        }
        return -1;
    }
    Command_unk(0, 0, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

// inferred: never inlined into its callers (noinline as in MP/CryptMP)
__declspec(noinline) int AI::Script::AI_quark01::fn_800384DC() {
    int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (state == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (state == 1) {
        Command_unk(15, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 12;
    }
    if (fn_8001C01C(lbl_807C68C0.mChara)) {
        if (!fn_8001BE90(lbl_807C68C0.mFollow) ||
            Distance_unk(lbl_807C68C0.mFollow, lbl_807C68C0.mChara) >= 1.5 * lbl_807C6A40.mLocal[2]) {
            Command_unk(17, lbl_807C6A40.mLocal[2], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 13;
        }
    }
    return -1;
}

int AI::Script::AI_quark02::vf08() {
    lbl_807C6A40.mLocal[1] = 0;
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[4] = lbl_807C68C0.m7C[2];
    lbl_807C6A40.mLocal[5] = lbl_807C68C0.m7C[3];
    lbl_807C6A40.mLocal[10] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_quark02::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_quark02::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C6A40.mLocal[1] == 0) {
        lbl_807C6A40.mWork[1] = (int)lbl_807C68C0.mChara;
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[1] = 1;
        return -1;
    }
    if (lbl_807C6A40.mLocal[1] == 1) {
        if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
            CharaTask* target = ((CharaTask*)lbl_807C6A40.mWork[1]);
            Command_unk(9, (int)target, lbl_807C6A40.mLocal[2], 0, 0);
            lbl_807C68C0.mFollow = target;
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[1] = 2;
            return -1;
        }
        lbl_807C6A40.mLocal[1] = 4;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (lbl_807C6A40.mLocal[1] == 2) {
        if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
            fn_8001BE00(lbl_807C68C0.mTarget);
            return -1;
        }
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    return -1;
}

int AI::Script::AI_silence_guard01::vf08() {
    int result = 1;
    lbl_807C6A40.mLocal[4] = 0x3C;
    lbl_807C6A40.mLocal[5] = 0x64;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_silence_guard01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
            if (state == 1) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (state == 10) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            int next = fn_8003D6E8();
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            if (next == 5) {
                lbl_807C6A40.mValid = 1;
                return 5;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_silence_guard01::vf18() {
    int result = WaitRandom_unk();
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_silence_guard01::vf24() {
    int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (state == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (state == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = Stop_unk();
    if (result == 1) {
        int next = fn_8003D6E8();
        if (next == 5) {
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_silence_guard01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_silence_guard01::vf1C() {
    int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (state == 1) {
        Command_unk(15, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 12;
    }
    if (state == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C68C0.mDone != 0) {
        int next = fn_8003D6E8();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 5) {
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_sword_guard01::vf08() {
    int result;
    lbl_807C6A40.mLocal[1] = 0x5A;
    lbl_807C6A40.mLocal[4] = 0x3C;
    lbl_807C6A40.mLocal[5] = 0x64;
    result = 1;
    lbl_807C6A40.mValid = 1;
    if (fn_8001BEB0(lbl_807C68C0.mChara)) {
        result = 7;
    }
    return result;
}

int AI::Script::AI_sword_guard01::vf24() {
    int result = Ready_unk();
    if (result == 6) {
        int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
        if (state == 10) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        if (state == 1) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        int next = fn_8003DBA4();
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_sword_guard01::vf18() {
    int result = AttackNear3_unk();

    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 7) {
        lbl_807C6A40.mValid = 1;
        return 7;
    }
    return -1;
}

int AI::Script::AI_sword_guard01::vf1C() {
    int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (state == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (state == 1) {
        Command_unk(15, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 12;
    }
    int result = FarOrSpecial_unk();
    if (result == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (next == 6) {
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    if (result == 8) {
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    return -1;
}

int AI::Script::AI_sword_guard01::vf28() {
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_sword_guard01::vf20() {
    int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
    if (state == 1) {
        Command_unk(15, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 12;
    }
    if (state == 10) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C68C0.mFrame < lbl_807C6A40.mLocal[1]) {
        if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
            Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDist > lbl_807C68C0.m30[1]) {
        if (CanUseItem_unk()) {
            Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
    }
    return -1;
}

int AI::Script::AI_sword_guard01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_sword_guard01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int state = fn_8003D298(lbl_807C6A40.mLocal[4], lbl_807C6A40.mLocal[5]);
            if (state == 1) {
                Command_unk(15, 0, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 12;
            }
            if (state == 10) {
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            int next = fn_8003DBA4();
            if (next == 6) {
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (next == 4) {
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_sword_guard01::vf38() {
    if (lbl_807C68C0.mLife >= lbl_807C6A40.mLocal[5]) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = Stamina_unk();
    if (result == 1) {
        if (lbl_807C68C0.mFrame >= 30) {
            if (lbl_807C68C0.mTargetDist <= lbl_807C68C0.m30[0]) {
                Command_unk(5, 1, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 8;
            }
            return -1;
        }
        return -1;
    }
    Command_unk(0, 0, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_sword_leaderguard01::vf08() {
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[4] = lbl_807C68C0.m7C[2];
    lbl_807C6A40.mLocal[5] = lbl_807C68C0.m7C[3];
    lbl_807C6A40.mLocal[10] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_sword_leaderguard01::vf1C() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mLocal[1] == 4) {
            int result = FarOrSpecial_unk();
            if (result == 6) {
                int range = 0.8f * lbl_807C68C0.m30[0];
                ApproachRange_unk(range);
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (result == 8) {
                lbl_807C6A40.mValid = 1;
                return 8;
            }
            return -1;
        }
        if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
            if (Distance_unk(lbl_807C68C0.mChara, (CharaTask*)lbl_807C6A40.mWork[1]) >= lbl_807C6A40.mLocal[4] && lbl_807C68C0.mFrame > 30) {
                lbl_807C6A40.mLocal[1] = 0;
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (Distance_unk(lbl_807C68C0.mTarget, lbl_807C68C0.mChara) < 0.5f * lbl_807C68C0.m30[0]) {
                Command_unk(5, 1, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
                return 8;
            }
            if (lbl_807C6A40.mLocal[10] <= 0) {
                Command_unk(5, 1, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
                return 8;
            }
            lbl_807C6A40.mLocal[10] -= 1;
            lbl_807C6A40.mValid = 1;
            return -1;
        }
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    lbl_807C6A40.mLocal[1] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_sword_leaderguard01::vf28() {
    int dist = Distance_unk(lbl_807C68C0.mChara, (CharaTask*)lbl_807C6A40.mWork[1]);
    if (dist >= lbl_807C6A40.mLocal[4]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_sword_leaderguard01::vf20() {
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, AttackDelay_unk(), 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_sword_leaderguard01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_sword_leaderguard01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    int state = lbl_807C6A40.mLocal[1];
    if (state == 0) {
        if (PickTarget_unk()) {
            lbl_807C6A40.mWork[1] = (int)lbl_807C6B30.m04;
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[1] = 1;
            return -1;
        }
        lbl_807C6A40.mLocal[1] = 4;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (state == 1) {
        if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
            CharaTask* target = ((CharaTask*)lbl_807C6A40.mWork[1]);
            Command_unk(9, (int)target, lbl_807C6A40.mLocal[2], 0, 0);
            lbl_807C68C0.mFollow = target;
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[1] = 2;
            return -1;
        }
        lbl_807C6A40.mLocal[1] = 4;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (state == 2) {
        if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
            if (fn_8001BE00(lbl_807C68C0.mTarget)) {
                if (Distance_unk(lbl_807C68C0.mTarget, (CharaTask*)lbl_807C6A40.mWork[1]) < lbl_807C6A40.mLocal[3] && lbl_807C68C0.mFrame > 30) {
                    lbl_807C6A40.mLocal[1] = 3;
                    lbl_807C6A40.mValid = 1;
                    Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
                    return 5;
                }
                if (Distance_unk(lbl_807C68C0.mTarget, lbl_807C68C0.mChara) < 0.75 * lbl_807C68C0.m30[0]) {
                    Command_unk(5, 1, 0, 0, 0);
                    lbl_807C6A40.mValid = 1;
                    lbl_807C6A40.mLocal[1] = 3;
                    lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
                    return 8;
                }
                return -1;
            }
            return -1;
        }
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (state == 3) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            int range = 0.8f * lbl_807C68C0.m30[0];
            ApproachRange_unk(range);
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_sword_leaderguard02::vf08() {
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[4] = lbl_807C68C0.m7C[2];
    lbl_807C6A40.mLocal[5] = lbl_807C68C0.m7C[3];
    lbl_807C6A40.mLocal[10] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_sword_leaderguard02::vf1C() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mLocal[1] == 4) {
            int result = FarOrSpecial_unk();
            if (result == 6) {
                int range = 0.8f * lbl_807C68C0.m30[0];
                ApproachRange_unk(range);
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (result == 8) {
                lbl_807C6A40.mValid = 1;
                return 8;
            }
            return -1;
        }
        if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
            if (Distance_unk(lbl_807C68C0.mChara, (CharaTask*)lbl_807C6A40.mWork[1]) >= lbl_807C6A40.mLocal[4]) {
                lbl_807C6A40.mLocal[1] = 0;
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (Distance_unk(lbl_807C68C0.mTarget, lbl_807C68C0.mChara) < 0.5f * lbl_807C68C0.m30[0]) {
                Command_unk(5, 1, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
                return 8;
            }
            if (lbl_807C6A40.mLocal[10] <= 0) {
                Command_unk(5, 1, 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
                return 8;
            }
            lbl_807C6A40.mLocal[10] -= 1;
            lbl_807C6A40.mValid = 1;
            return -1;
        }
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    lbl_807C6A40.mLocal[1] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_sword_leaderguard02::vf28() {
    int dist = Distance_unk(lbl_807C68C0.mChara, (CharaTask*)lbl_807C6A40.mWork[1]);
    if (dist >= lbl_807C6A40.mLocal[4]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_sword_leaderguard02::vf20() {
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, AttackDelay_unk(), 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_sword_leaderguard02::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_sword_leaderguard02::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C6A40.mLocal[20] == 0) {
        lbl_807C6A40.mLocal[20] = lbl_807C68C0.mLife;
        lbl_807C6A40.mValid = 1;
        if (lbl_807C6A40.mLocal[20] - lbl_807C68C0.mLife > 0) {
            lbl_807C6A40.mLocal[20] = lbl_807C68C0.mLife;
            lbl_807C6A40.mLocal[1] = 3;
        }
    } else if (lbl_807C6A40.mLocal[20] - lbl_807C68C0.mLife > 0) {
        lbl_807C6A40.mLocal[20] = lbl_807C68C0.mLife;
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[1] = 3;
    }
    int state = lbl_807C6A40.mLocal[1];
    if (state == 0) {
        if (PickTarget_unk()) {
            lbl_807C6A40.mWork[1] = (int)lbl_807C6B30.m04;
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[1] = 1;
            return -1;
        }
        lbl_807C6A40.mLocal[1] = 4;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (state == 1) {
        if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
            CharaTask* target = ((CharaTask*)lbl_807C6A40.mWork[1]);
            Command_unk(9, (int)target, lbl_807C6A40.mLocal[2], 0, 0);
            lbl_807C68C0.mFollow = target;
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[1] = 2;
            return -1;
        }
        lbl_807C6A40.mLocal[1] = 4;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (state == 2) {
        if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
            if (fn_8001BE00(lbl_807C68C0.mTarget)) {
                if (Distance_unk(lbl_807C68C0.mTarget, (CharaTask*)lbl_807C6A40.mWork[1]) < lbl_807C6A40.mLocal[3]) {
                    lbl_807C6A40.mLocal[1] = 3;
                    lbl_807C6A40.mValid = 1;
                    Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
                    return 5;
                }
                if (Distance_unk(lbl_807C68C0.mTarget, lbl_807C68C0.mChara) < 0.75 * lbl_807C68C0.m30[0]) {
                    Command_unk(5, 1, 0, 0, 0);
                    lbl_807C6A40.mValid = 1;
                    lbl_807C6A40.mLocal[1] = 3;
                    lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
                    return 8;
                }
                return -1;
            }
            return -1;
        }
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (state == 3) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int range = 0.8f * lbl_807C68C0.m30[0];
            ApproachRange_unk(range);
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            int range = 0.8f * lbl_807C68C0.m30[0];
            ApproachRange_unk(range);
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_sword_leaderguard03::vf08() {
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[4] = lbl_807C68C0.m7C[2];
    lbl_807C6A40.mLocal[5] = lbl_807C68C0.m7C[3];
    lbl_807C6A40.mLocal[7] = lbl_807C68C0.m7C[5];
    lbl_807C6A40.mLocal[10] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_sword_leaderguard03::vf1C() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mLocal[1] == 4) {
            int result = FarOrSpecial_unk();
            if (result == 6) {
                int range = 0.8f * lbl_807C68C0.m30[0];
                ApproachRange_unk(range);
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (result == 8) {
                return Done8_unk(fn_8003BEB0());
            }
            return -1;
        }
        if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
            if (Distance_unk(lbl_807C68C0.mChara, (CharaTask*)lbl_807C6A40.mWork[1]) >= lbl_807C6A40.mLocal[4]) {
                lbl_807C6A40.mLocal[1] = 0;
                lbl_807C6A40.mValid = 1;
                return 1;
            }
            if (Distance_unk(lbl_807C68C0.mTarget, lbl_807C68C0.mChara) < 0.5f * lbl_807C68C0.m30[0]) {
                return Done8Count_unk(fn_8003BEB0());
            }
            if (lbl_807C6A40.mLocal[10] <= 0) {
                return Done8Count2_unk(fn_8003BEB0());
            }
            lbl_807C6A40.mLocal[10] -= 1;
            lbl_807C6A40.mValid = 1;
            return -1;
        }
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    lbl_807C6A40.mLocal[1] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_sword_leaderguard03::vf28() {
    int dist = Distance_unk(lbl_807C68C0.mChara, (CharaTask*)lbl_807C6A40.mWork[1]);
    if (dist >= lbl_807C6A40.mLocal[4]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_sword_leaderguard03::vf20() {
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, AttackDelay_unk(), 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_sword_leaderguard03::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_sword_leaderguard03::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    int state = lbl_807C6A40.mLocal[1];
    if (state == 0) {
        if (PickTarget_unk()) {
            lbl_807C6A40.mWork[1] = (int)lbl_807C6B30.m04;
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[1] = 1;
            return -1;
        }
        lbl_807C6A40.mLocal[1] = 4;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (state == 1) {
        if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
            CharaTask* target = ((CharaTask*)lbl_807C6A40.mWork[1]);
            Command_unk(9, (int)target, lbl_807C6A40.mLocal[2], 0, 0);
            lbl_807C68C0.mFollow = target;
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[1] = 2;
            return -1;
        }
        lbl_807C6A40.mLocal[1] = 4;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (state == 2) {
        if (fn_8001BE00((CharaTask*)lbl_807C6A40.mWork[1])) {
            if (fn_8001BE00(lbl_807C68C0.mTarget)) {
                if (Distance_unk(lbl_807C68C0.mTarget, (CharaTask*)lbl_807C6A40.mWork[1]) < lbl_807C6A40.mLocal[3]) {
                    lbl_807C6A40.mLocal[1] = 3;
                    lbl_807C6A40.mValid = 1;
                    Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
                    return 5;
                }
                if (Distance_unk(lbl_807C68C0.mTarget, lbl_807C68C0.mChara) < 0.75 * lbl_807C68C0.m30[0]) {
                    lbl_807C6A40.mLocal[1] = 3;
                    lbl_807C6A40.mValid = 1;
                    return Finish8_unk(fn_8003BEB0());
                }
                return -1;
            }
            return -1;
        }
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (state == 3) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            int range = 0.8f * lbl_807C68C0.m30[0];
            ApproachRange_unk(range);
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

// inferred: never inlined into vf1C, its only caller (noinline as in MP/CryptMP)
__declspec(noinline) int AI::Script::AI_sword_leaderguard03::fn_8003BEB0() {
    if (rand() % 99 < lbl_807C6A40.mLocal[7]) {
        if (fn_8001BCB4(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[20])) {
            if (fn_8001BC38(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[20])) {
                Command_unk(7, lbl_807C6A40.mLocal[20], (int)lbl_807C68C0.mTarget, 0, 0);
                lbl_807C6A40.mValid = 1;
                lbl_807C6A40.mLocal[20] += 1;
                if (fn_8001BCB4(lbl_807C68C0.mChara, lbl_807C6A40.mLocal[20])) {
                    return 8;
                }
                lbl_807C6A40.mLocal[20] = 0;
                return 8;
            }
            Command_unk(5, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 8;
        }
        Command_unk(5, 1, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 8;
    }
    Command_unk(5, 1, 0, 0, 0);
    lbl_807C6A40.mValid = 1;
    return 8;
}

int AI::Script::AI_sword_pointguard01::vf08() {
    lbl_807C6A40.mLocal[2] = lbl_807C68C0.m7C[0];
    lbl_807C6A40.mLocal[3] = lbl_807C68C0.m7C[1];
    lbl_807C6A40.mLocal[4] = lbl_807C68C0.m7C[2];
    lbl_807C6A40.mLocal[5] = lbl_807C68C0.m7C[3];
    lbl_807C6A40.mLocal[6] = lbl_807C68C0.m7C[4];
    lbl_807C6A40.mLocal[10] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_sword_pointguard01::vf1C() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mLocal[1] == 4) {
            int result = FarOrSpecial_unk();
            if (result == 6) {
                int range = 0.8f * lbl_807C68C0.m30[0];
                ApproachRange_unk(range);
                lbl_807C6A40.mValid = 1;
                return 6;
            }
            if (result == 8) {
                lbl_807C6A40.mValid = 1;
                return 8;
            }
            return -1;
        }
        int dist = SkillDist_unk(lbl_807C6A40.mLocal[6], lbl_807C68C0.mChara);
        if (dist >= lbl_807C6A40.mLocal[4]) {
            lbl_807C6A40.mLocal[1] = 0;
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        if (Distance_unk(lbl_807C68C0.mTarget, lbl_807C68C0.mChara) < 0.5f * lbl_807C68C0.m30[0]) {
            Command_unk(5, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
            return 8;
        }
        if (lbl_807C6A40.mLocal[10] <= 0) {
            Command_unk(5, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
            return 8;
        }
        lbl_807C6A40.mLocal[10] -= 1;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    lbl_807C6A40.mLocal[1] = 0;
    lbl_807C6A40.mValid = 1;
    return 1;
}

int AI::Script::AI_sword_pointguard01::vf28() {
    int dist = SkillDist_unk(lbl_807C6A40.mLocal[6], lbl_807C68C0.mChara);
    if (dist >= lbl_807C6A40.mLocal[4]) {
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    int result = AttackRandom_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_sword_pointguard01::vf20() {
    int result = AttackValid_unk();
    if (result == 5) {
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (result == 1) {
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[0]) {
        Command_unk(4, (int)lbl_807C68C0.mTarget, AttackDelay_unk(), 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    return -1;
}

int AI::Script::AI_sword_pointguard01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_sword_pointguard01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    int state = lbl_807C6A40.mLocal[1];
    if (state == 0) {
        lbl_807C6A40.mLocal[1] = 1;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (state == 1) {
        Command_unk(8, lbl_807C6A40.mLocal[6], lbl_807C6A40.mLocal[2], 0, 0);
        lbl_807C6A40.mValid = 1;
        lbl_807C6A40.mLocal[1] = 2;
        return -1;
    }
    if (state == 2) {
        if (SkillDist_unk(lbl_807C6A40.mLocal[6], lbl_807C68C0.mTarget) < lbl_807C6A40.mLocal[3]) {
            lbl_807C6A40.mLocal[1] = 3;
            lbl_807C6A40.mValid = 1;
            Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
            return 5;
        }
        if (Distance_unk(lbl_807C68C0.mTarget, lbl_807C68C0.mChara) < 0.75 * lbl_807C68C0.m30[0]) {
            Command_unk(5, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            lbl_807C6A40.mLocal[1] = 3;
            lbl_807C6A40.mLocal[10] = lbl_807C6A40.mLocal[5];
            return 8;
        }
        return -1;
    }
    if (state == 3) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            Command_unk(4, (int)lbl_807C68C0.mTarget, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        lbl_807C6A40.mLocal[1] = 0;
        lbl_807C6A40.mValid = 1;
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mDone != 0) {
            int range = 0.8f * lbl_807C68C0.m30[0];
            ApproachRange_unk(range);
            lbl_807C6A40.mValid = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_return_guard01::vf08() {
    float f = lbl_807C68C0.m30[0];
    lbl_807C6A40.mValid = 1;
    lbl_807C6A40.mLocal[2] = 1.5f * f;
    return 1;
}

int AI::Script::AI_return_guard01::vf40() {
    int result = CheckCount_unk();
    if (result == 1) {
        Command_unk(0, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

int AI::Script::AI_return_guard01::vf0C() {
    int result = CheckCount_unk();
    if (result == 1) {
        return -1;
    }
    if (lbl_807C68C0.mDone != 0) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            Return_unk();
            lbl_807C6A40.mValid = 1;
            return 13;
        }
        return -1;
    }
    return -1;
}

int AI::Script::AI_return_guard01::vf3C() { return -1; }

// inferred: shared by many scripts and never inlined into them (noinline as in MP/CryptMP)
extern "C" __declspec(noinline) int fn_8003CDB0() {
    if (lbl_807C68C0.mTargetDist < fn_8001BD14(lbl_807C68C0.mChara)) {
        if (fn_8001BEB0(lbl_807C68C0.mChara)) {
            Command_unk(6, 1, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (CanUseItem3_unk()) {
            Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (CanUseItem2_unk()) {
            Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        Command_unk(6, 1, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    if (CanUseItem_unk()) {
        Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    if (lbl_807C68C0.mTarget != 0) {
        Command_unk(3, (int)lbl_807C68C0.mTarget, 30, 0, 0);
    }
    lbl_807C6A40.mValid = 1;
    return 6;
}

// inferred: shared by many scripts and never inlined into them (noinline as in MP/CryptMP)
extern "C" __declspec(noinline) int fn_8003D084(CharaTask* target) {
    if (fn_8001BF44(lbl_807C68C0.mChara, lbl_807C68C0.mChara)) {
        if (CanUseItem2_unk()) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (CanUseItem3_unk()) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    if (fn_8001BF44(lbl_807C68C0.mChara, target)) {
        if (fn_8001BEB0(lbl_807C68C0.mChara)) {
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        if (CanUseItem2_unk()) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        if (CanUseItem3_unk()) {
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        lbl_807C6A40.mValid = 1;
        return 1;
    }
    return -1;
}

// inferred: shared by many scripts and never inlined into them (noinline as in MP/CryptMP)
extern "C" __declspec(noinline) int fn_8003D298(int a, int b) {
    int result = Stamina_unk();
    if (result == 10) {
        if (lbl_807C68C0.mLife < a) {
            Command_unk(14, 0, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 10;
        }
        return -1;
    }
    if (result == 1) {
        if (lbl_807C68C0.mLife < b) {
            Command_unk(0, 15, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 1;
        }
        return -1;
    }
    return -1;
}

// inferred: shared by many scripts and never inlined into them (noinline as in MP/CryptMP)
extern "C" __declspec(noinline) int fn_8003D3F8() {
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m3C[2]) {
        if (fn_8001BEB0(lbl_807C68C0.mChara)) {
            Command_unk(7, 0, 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 9;
        }
        if (CanUseItem2_unk()) {
            Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 4;
        }
        Command_unk(7, 0, 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 9;
    }
    if (CanUseItem_unk()) {
        Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    if (CanUseItem3_unk()) {
        Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    if (lbl_807C68C0.mTarget != 0) {
        Command_unk(3, (int)lbl_807C68C0.mTarget, 30, 0, 0);
    }
    lbl_807C6A40.mValid = 1;
    return 6;
}

// inferred: shared by many scripts and never inlined into them (noinline as in MP/CryptMP)
extern "C" __declspec(noinline) int fn_8003D6E8() {
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m3C[2]) {
        if (lbl_807C68C0.mTargetDist >= lbl_807C68C0.m30[0] * 2) {
            if (fn_8001BEB0(lbl_807C68C0.mChara)) {
                return -1;
            }
            if (CanUseItem2_unk()) {
                Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            return -1;
        }
        if (lbl_807C68C0.mTargetDist >= lbl_807C68C0.m30[0]) {
            if (CanUseItem4_unk()) {
                Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            if (CanUseItem3_unk()) {
                Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
                lbl_807C6A40.mValid = 1;
                return 4;
            }
            Command_unk(4, (int)lbl_807C68C0.mTarget, AttackDelay_unk() / 2, 0, 0);
            lbl_807C6A40.mValid = 1;
            return 5;
        }
        Command_unk(4, (int)lbl_807C68C0.mTarget, AttackDelay_unk() / 2, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 5;
    }
    if (CanUseItem_unk()) {
        Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    if (CanUseItem3_unk()) {
        Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    return -1;
}

// inferred: shared by many scripts and never inlined into them (noinline as in MP/CryptMP)
extern "C" __declspec(noinline) int fn_8003DBA4() {
    if (lbl_807C68C0.mTargetDist < lbl_807C68C0.m30[1] || fn_8001BEB0(lbl_807C68C0.mChara)) {
        if (lbl_807C68C0.mTarget != 0) {
            Command_unk(3, (int)lbl_807C68C0.mTarget, 30, 0, 0);
        }
        lbl_807C6A40.mValid = 1;
        return 6;
    }
    if (CanUseItem_unk()) {
        Command_unk(2, lbl_807C68C0.m60[1], 0, 0, 0);
        lbl_807C6A40.mValid = 1;
        return 4;
    }
    if (lbl_807C68C0.mTarget != 0) {
        Command_unk(3, (int)lbl_807C68C0.mTarget, 30, 0, 0);
    }
    lbl_807C6A40.mValid = 1;
    return 6;
}

// inferred: allocator<value_type>::construct of MSL (placement copy of the pair)
static inline void ConstructValue_unk(AIScriptMapValue_unk* p, const AIScriptMapValue_unk& value) {
    ::new (p) AIScriptMapValue_unk(value);
}

// inferred: MSL __tree::insert_node (as ScriptTreeData_unk::InsertNode_unk of game/GameEventScript.h); the
// value is copied through ConstructValue_unk (allocator::construct): without that level the two
// iterator tag slots of the string copy are swapped
AIScriptMapNode_unk* AIScriptMap_unk::InsertNode_unk(AIScriptMapNode_unk* parent, bool left, bool leftmost,
                                                     const AIScriptMapValue_unk& value) {
    if (mSize == 0xFFFFFFFF) {
        __msl_error("tree::insert length error");
    }
    NodeHolder_unk holder(&mRoot, Allocate_unk());
    ConstructValue_unk(&holder.mNode->mValue, value);
    AIScriptMapNode_unk* node = holder.release();
    node->mRight = 0;
    node->mLeft = 0;
    ::new (&node->mParentColor) __msl_size_t((__msl_size_t)parent);
    if (left) {
        parent->mLeft = node;
    } else {
        parent->mRight = node;
    }
    mSize++;
    std::__red_black_tree_void::balance_insert((std::__tree_node_base_void*)node, (std::__tree_node_base_void*)mRoot);
    if (leftmost) {
        mFirst = node;
    }
    return node;
}

// inferred: frees a subtree; the release asserts of the parents are evaluated (as
// AudioMap_unk::Destroy of atn/AudioDevice.cpp: without them MWCC expands three levels)
void AIScriptMap_unk::Destroy_unk(AIScriptMapNode_unk* node) {
    if (node->mLeft != 0) {
        (void)((AIScriptMapNode_unk*)node->mLeft->mParentColor == node);
        Destroy_unk(node->mLeft);
    }
    if (node->mRight != 0) {
        (void)((AIScriptMapNode_unk*)node->mRight->mParentColor == node);
        Destroy_unk(node->mRight);
    }
    // inferred: allocator destroy and deallocate (no null test of the node)
    (&node->mValue)->~AIScriptMapValue_unk();
    operator delete(node);
}

// inferred: finds the insertion position for a string key and returns the last visited node.
namespace std {

// red-black tree rebalance after an insert (weak copy; first user in the DOL is the script name map)
template <class NodePtr>
void __red_black_tree<NodePtr>::balance_insert(NodePtr x, NodePtr root) {
    x->set_red();
    while (x != root && x->parent()->is_red()) {
        NodePtr xp = x->parent();
        if (xp == xp->parent()->left_) {
            NodePtr y = xp->parent()->right_;
            if (y != 0 && y->is_red()) {
                xp->set_black();
                y->set_black();
                x = x->parent()->parent();
                x->set_red();
            } else {
                if (x == xp->right_) {
                    x = xp;
                    rotate_left(x, root);
                }
                x->parent()->set_black();
                x->parent()->parent()->set_red();
                rotate_right(x->parent()->parent(), root);
            }
        } else {
            NodePtr y = xp->parent()->left_;
            if (y != 0 && y->is_red()) {
                xp->set_black();
                y->set_black();
                x = x->parent()->parent();
                x->set_red();
            } else {
                if (x == xp->left_) {
                    x = xp;
                    rotate_right(x, root);
                }
                x->parent()->set_black();
                x->parent()->parent()->set_red();
                rotate_left(x->parent()->parent(), root);
            }
        }
    }
    root->set_black();
}

template void __red_black_tree<__tree_node_base_void*>::balance_insert(__tree_node_base_void*, __tree_node_base_void*);

} // namespace std

extern "C" AIScriptMapNode_unk* fn_8003E530(void* tree, const std::string* key,
                                            AIScriptMapNode_unk** parent,
                                            bool* insertLeft,
                                            bool* insertFirst) {
    AIScriptMap_unk* map = (AIScriptMap_unk*)tree;
    AIScriptMapNode_unk* candidate = map->End_unk();
    *parent = 0;
    AIScriptMapNode_unk* node = map->mRoot;
    *insertLeft = 1;
    *insertFirst = 1;
    while (node != 0) {
        candidate = node;
        if (StrLess_unk(*key, node->mValue.first)) {
            node = node->mLeft;
            *insertLeft = 1;
        } else {
            *parent = node;
            node = node->mRight;
            *insertLeft = 0;
            *insertFirst = 0;
        }
    }
    return candidate;
}

extern "C" void fn_8003E688() {
    struct ListHead_unk {
        void* first;
        void* last;
        void* end;
    };
    ListHead_unk* head = (ListHead_unk*)&lbl_807C6B84;
    head->first = 0;
    head->last = 0;
    head->end = &head->last;
    __register_global_object(head, (void (*)(void*, int))fn_8003E6B8, lbl_807C6B78);
}

// inferred: the destructor of the script map registered by fn_8003E688 (the deleting destructor of the
// std::map layers; written here because the registration above is written by hand: a global object
// gives the same code but addresses the first store through the symbol, 67.5% for fn_8003E688)
extern "C" void* fn_8003E6B8(void* object, int freeObject) {
    if (object != 0) {
        ((AIScriptMapL1_unk*)object)->~AIScriptMapL1_unk();
        if (freeObject > 0) {
            operator delete(object);
        }
    }
    return object;
}
