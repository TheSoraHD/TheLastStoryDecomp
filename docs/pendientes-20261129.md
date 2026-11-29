# pendientes-20261129: los pendientes de vistas-20261129 (regla 10)

Inicio: Sun Nov 29 17:57:03 CET 2026. Secuencial, sin agentes. Prompt: `claude/prompt-12h-pendientes.md` (proyecto).

## Inventario (fase 0)

Base: main e7882a21. 16422 / 18113, lost 0. Referencia (mkref): 1077 unidades, labelcheck 15 lineas, rep100 6.
- viewscan: 175 vistas en 89 unidades, 7 nombres en varias (ArenaEquip_unk, Control1C_unk, GameState_unk, MpArena_unk, NandFileInfo_unk, NandStatus_unk, QuarkLook_unk).
- Port (sync-decomp8-20261129 cbef2dc1): views.txt 1 entrada (lbl_8087F0A8 GameConfig_unk vs Settings_unk); `PORT_OFF(` en src/ 29.

Objetivos (se tachan al arreglarse):
1. HitInfo_unk = SkillParam_unk (fn_80219E6C); despues CrossbowPlayer_unk = PlayerTask, fn_80211480.
2. TeamAI (TeamData_unk, TeamChara_unk, TeamTable_unk/TeamField_unk); BattleCharaTask 0x1470 = PlayerState_unk (BigMulueChara_unk, DoppelChara_unk, Player_unk); chr::CharaData_unk vs CharaParamEntry_unk.
3. Prefijo de parametros: ArmsData_unk, CharaPartData_unk, ArenaEquip_unk, AccessoryData_unk, ShopParams_unk/ShopSkill_unk.
4. Settings_unk/SettingsOpt_unk; Manager2 m69C = MpRewardTable_unk; POD Kraken/Quark; lbl_8087F1E4/lbl_8087EF10; fn_804F5B08.

## Decisiones

- `BattleCharaTask::SetState_unk` copia campo a campo: con `m1470 = state` (operator= implicito) GameTask fn_8036CC90 y em005 vf40 bajan (registros de la copia del Vector3); la weak 0x801511C4 sale igual de las dos formas.

- TeamAI_unk fn_805B1918: con `mMembers[i]` directo baja de 100 a 98,71 (registros del bucle); queda una inline de paso `Chara_unk(CharaTask*)` local, solo ahi (como la que habia).

- `HitInfo_unk` y `SkillParam_unk` eran la misma fila (skill_param.csv, 0xD0): queda `HitInfo_unk` (177 nombres mangled lo usan; el de `SkillParam_unk` solo era el ctor, renombrado a `__ct__11HitInfo_unkFv`) en `db/SkillParam_unk.h`, derivada de `BulletParam_unk` (nueva `db/BulletParam_unk.h`, base tambien de `ItemParamEntry_unk`). Miembros con los nombres de BulletParam (`mKind`, `mId`, `mName`, `mText`) y los tipos de HitInfo donde los habia (`m03` signed, `m48` long, `m90` `db::SkillBase::Condition`); `m74` `float[7]` (antes `HitRange_unk`, eliminado) y `m98[4]`. Renombrado de los accesos guiado por los errores del compilador (scripts en scratch: errs.py/fixhit.py); los usos escalares de `m98` se buscaron con un tipo de prueba con `operator[]`.
- `vf3C`/`vf40`/`vf118` de CharaTask/SpecialEnemyBase: el parametro era el mensaje de golpe (`HitMsg_unk`) declarado como `HitInfo_unk`; ahora `HitMsg_unk*` (118 + 1 nombres mangled renombrados).
- Re-emparejado: refmap2 sobre las unidades con labelcheck peor (el codigo no cambia).

## Vistas unificadas

| commit | vistas | unidades | nota |
|---|---|---|---|
| 0c256c8 | HitInfo_unk = SkillParam_unk (cabecera) | 57 | ctor renombrado; refmap2 en 13 unidades |
| 275ba8c | vf3C/vf40/vf118 con HitMsg_unk | 71 | 119 nombres mangled; refmap2 en 55 |
| ff9ce6c | CrossbowPlayer_unk/Info/Manager = PlayerTask/CharaManager; GameChoiceItemData_unk; fn_80211480 | 7 | viewscan 175 -> 172 |
| 695bd0e | TeamData_unk/CharaLinkTarget_unk = gs::SceneGroup_unk; TeamChara_unk = CharaTask; CharaLink_unk = TeamAI_unk (CharaTask::mC58.mD4, lbl_8087EE64); TeamTable_unk/TeamField_unk/TeamTarget(s)_unk = GameScene/GameTask | 13 | +2 funciones (TeamAI_unk fn_805AEB34, fn_805AED74); viewscan 172 -> 169; refmap2 en todas; ControlAppear @enum$7507 |
| 72116b9 | BattleCharaTask 0x1470 = PlayerState_unk; Player_unk (CharaTask, BattleTask, TacView), BigMulueChara/State_unk, DoppelChara/State_unk, LabelPlayer/State_unk | 9 | SetState_unk/GetM146C_unk de BattleCharaTask (renombrados); SetState_unk campo a campo; viewscan 169 -> 165; ControlAppear @enum$7517 |
| 5a87164 | CharaParamEntry_unk/CharaParamLists_unk/CharaParamPair_unk (db/CharaParam_unk) = chr::CharaData_unk/CharaParam_unk/CharaStatusPair_unk | 12 | +2 funciones (GameUI fn_803DD160, fn_803E6D4C); ctor y weak de la pareja renombrados; ControlAppear @enum$7531 |

## Fuera y por que

- `fn_80211480` en BattleCharaTask (pocion 400) y PacketPack (tipo 11): el objeto es la fila de objeto (`ItemParamEntry_unk`) y se pasa a `fn_8003F1E4` como `HitInfo_unk*`. La cadena de dano (DamageCalc_unk `fn_8003EA3C`..`fn_80040B44`, `BattleTask::fn_800FB1BC`, `CharaStatus::fn_8012DF7C`, `fn_8059B66C`/SkillEffect, que copia `*(BulletParam_unk*)skill`) lee solo la parte `BulletParam_unk`: retiparla a `BulletParam_unk*` cambia nombres mangled de miembros en cadena; probado en DamageCalc y revertido por alcance. Queda la declaracion `HitInfo_unk* fn_80211480` en esas dos unidades.
- Declaraciones de `fn_8020A81C`/`fn_8020A888` con otros tipos que quedan: NewCampPartsStatus (`int`, pasa el puntero a `fn_803DD160(task, int)`), Em302Kraken (`void*`, `m16B0`), CharaStatus (`fn_8020A888(int)`, la real recibe el miembro como `void*`): no son vistas con relleno; para otra pasada de sigcheck.
