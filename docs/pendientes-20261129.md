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

- Fase 3, prefijo comun: **hay base real** para las filas de armas y equipo. Las primeras columnas de weapon_param.csv y equip_param.csv se leen en el mismo orden (m00-m14, m28, m2C, m20, m24, m18, m1C, m30, m34, las dos listas), los ctors dan los mismos valores y CharaStatus::fn_8012D628/fn_8012D714 suman solo ese prefijo: `StatusParam_unk` (0x78, db/StatusParam_unk.h) es la base de `WeaponParamEntry_unk` y `EquipParamEntry_unk`. `CharaParam_unk` (0xC0, el bloque del personaje) tiene los mismos primeros miembros pero no deriva de ella: sus copias (fn_8012B3E8) usan arrays y no la lista con operator= propio; no se ha probado derivarla (pendiente).
- Las condiciones de 0x14 bytes (armas, equipo, objetos, efectos de estado) son un solo tipo: `ArmsCond_unk` (nombre de los dos mangled de Arms) con los nombres de CharaStatusEntry_unk (mId, mValue, mSub).
- Arms: `m274->mModel.mStr` y no `c_str()` (la inline cambia los registros del ctor de Arms, 100 -> 99,68).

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
| 197a997 | CharaStatusEntry_unk/WeaponParamFive_unk/EquipParamFive_unk/ItemParamFive_unk = ArmsCond_unk (db/ArmsCond_unk.h) | 9 | casts de BattleTask fuera |
| 2ea5e33 | base StatusParam_unk de las filas de armas y equipo; ArmsData_unk, chr::CharaPartData_unk, WeaponData_unk/AccessoryData_unk, CharaEquip_unk::m414 | 14 | fn_8012D628/fn_8012D714 con StatusParam_unk (renombrados) |
| 7a8a141 | ShopWeapon/ShopArmor/ShopParams/ShopSkill_unk = filas; ArenaEquip_unk (CharaTask, CharaEquip_unk) = PPEquip_unk | 3 | viewscan 164 -> 159; ControlAppear @enum$7527 |
| 9af3e35 | Settings_unk/SettingsOpt_unk = GameConfig_unk / PlayerConfig_unk mPlayer (bloque "Player" 0x244-0x334) | 18 | views.txt del port 1 -> 0 |
| 9a5be08 | Manager2 m69C..m2A50 (PPEntry104_unk/PPEntry44_unk, PPWeightTable_unk de PacketPack) = MpRewardTable_unk (MP/MpReward_unk.h) | 2 | fila con ctor memset; fn_805061C8 93,2 -> 98,1 % |
| 230e639 | Em302Kraken KrakenBlur_unk/KrakenGame_unk = RainParamValues_unk/atn::RenderConfig; KrakenShake_unk = CameraShake_unk | 1 | RainParam_unk deriva de RainParamValues_unk (sin valores por defecto) |
| c1387e7 | fn_804F5B08: DropArenaSlot_unk/ArenaSlot_unk/int*/long long* = PPRequestData_unk (MP/PPRequestData_unk.h) | 4 | PacketPack lee la hora con un cast: con una inline `GetTime_unk` baja Manager2::vf10 |
| 0417cfa | CharaTask GameState_unk/CameraState_unk = atn::RenderConfig/ColorMatrixParam_unk (ctor nuevo) | 1 | GameState_unk ya solo en ControlStickByQuark |
| c09dad8 | GameTask TacSwitch_unk/TaskWithTac_unk = MiniMapTask (TownTask::m258), SavePosition_unk = GameSaveData_unk, ReplayHit_unk = HitInfo_unk (m55B4) | 3 | |
| b801584 | CharaGimmick_unk/Cannon_unk = gmk::Cannonball (CharaTask::m1208, ControlCannonLift::mCannon); Queen_unk = Em208Queen | 2 | |
| d2a92a9 | StatusItem_unk = ItemParamEntry_unk (fn_801342D0 renombrada), WaitHitBullet_unk = HitInfo_unk | 3 | |
| 86295a8 | Bullet CollOwner_unk = atn::ColliBase (m0C), Lemon LemonHitter_unk = CharaTask (m574) | 2 | |
| 3785d07 | Em309Ghoul: `GhoulInput_unk` -> `GameCamera` (`mShake`, como Em203) | 0 |
| cadee4b | Em316LaserSphere: `LaserCatch_unk` -> `chr::ControlReflectLaser` (estado 6/0x8C), en `chr/ControlReflectLaser.h` propia: incluir `ControlStickByQuark.h` (por `ControlCdn.h`) agranda 0x10 la pila de fn_80318AA4 | 0 |
| c39af13 | EnemyQuarkStand: `QuarkStickControl_unk` -> `chr::ControlKnockdown::m24` (control 0x17) | 0 |
| cf8f220 | SparkCube: `SparkRes_unk` -> `atn::ModelData_unk` (`GetRes_unk()->m30`/`m50`) | 0 |
| e61064d | `atn::ModelInstance` real en `atn/ModelInstance.h` (con `InstData_unk`/`InstModel_unk` de ModelInstance.cpp); fuera las vistas de `gmk/Lemon.h` (usada por 31 unidades) y de MapLift; `m74`/`m78` -> `m74.x/.y`, `mBound` -> `mSphere`, `m6C` -> `mFlags`, `mBC` -> `mModel.mScale`; MapLift recorre `MapPartsBase` con `static_cast` a `MapPartsModel`/`MapPartsLocatorSet`/`MapPartsGimmickLoc` (vf0C 96,65 -> 96,87). refmap2 empareja mal un float de `.sdata2` con `SetConfig::sInstance` (enlace roto): revisar `git diff symbols.txt | grep -v @` | 0 |
| c42f881 | Vista de `atn::ModelInstance` de `game/NewCampPartsBase.h` fuera (incluye `atn/ModelInstance.h`); `m04 + 0x10` -> `&mData->mModel`. Ojo: `relabel.sh` (refmap2 sobre todas las unidades, `timeout 590`) puede no llegar a todas: CosEditProtector necesito `refmap2.py` suelto | 0 |
| 7b3787e | `include/sdk/nand.h` con `NANDStatus`/`NANDFileInfo`/`NANDCommandBlock` del SDK: fuera `atn::NandBlock_unk`/`NandFileInfo_unk` (NandManager, 12 callbacks renombrados) y las `NandFileInfo_unk` (0xA0, el SDK dice 0x8C: mismo codigo)/`NandStatus_unk` repetidas de GameSaveLoadCommon/BackgroundCommon | 0 |
| b38dc31 | `MpArena_unk`/`MpRoom_unk`/`MpMember_unk` (GameTask, PacketPack) -> `MP::Manager2::GetResult_unk()` (copia debil 0x8037308C, 300 asserts vacios) y `PPResult_unk`/`PPRanking_unk`; renombrados la copia y `FixedArray_unk<PPPlayer_unk,8>::operator[]`. refmap2 emparejo mal dos `@STRING@` de `.sdata` (auto_09): revertidos | 0 |
| 8f32310 | MapPartsLocatorSet: `LocatorInstData_unk`/`LocatorInstRes_unk` -> `atn::ModelBase::GetRes_unk()` del modelo de `InstData_unk` (`InstModel_unk` de ModelInstance.cpp sigue siendo una vista de `atn::Model` que empieza en 0x10 de `InstData_unk`, ver Fuera) | 0 |
| 31d57f8 | SystemErrorMessage_unk: `SysSave_unk` -> `atn::NandManager::mIdle` (`fn_800A4228(atn::NandManager*, int*)`), `SysFont_unk` -> `OSFontHeader` del SDK en `include/sdk/OSFont.h` | 0 |
| 3af4d17 | `include/sdk/dvd.h` con `DVDCommandBlock`/`DVDFileInfo` del SDK: fuera las tres vistas (`DVDFileInfo_unk` de LoadManager_unk, FileList y AudioDevice.h, `DVDCommandBlock_unk`); la copia entera de AudioDevice da lo mismo. MP/Text fn_805061C8 93,21 -> 98,12 (solo por las etiquetas re-emparejadas) | 0 |
| 7742803 | `atn::D2ATask_unk` (vista en `atn/D3Anime.h`) -> `atn::D2A_Task`: `D3Anime::GetTask`/`mTask`, CosEditProtector, CosEditPalette_unk, NewCampPartsStatus; D3Anime.h incluye D2A_Task.h (67 unidades re-emparejadas); 4 nombres con `8D2A_Task` | 0 |
| 59f5a34 | NewCampPartsMapSelect/Item/Status: `NewCampMapCamp_unk`/`NewCampItemCamp_unk`/`NewCampStatusCamp_unk`/`NewCampStatusMember_unk` -> `NewCampTask` (`mOpen`, `m11F0`, `m1224` con `(int)size()`, `mCamera`, `m1350`) | 0 |
| 44406cb | Vistas d2anime de NewCampParts (`NewCampHintD2A_unk`, `NewCampMapD2A_unk`, `NewCampOptionD2A_unk`, `NewCampStatusD2A_unk`, `NewCampTopLayout_unk`) -> `atn::D2A_Task` (`mLayout` = `&mData.m10`, como D2ACommonDialog) y `D2A_TaskInstanceBase<32,8>::mFrame`; `NewCampPartsOption::m174-m17C` y `NewCampPartsStatus::mSelect` tipados | 0 |
| 8fa5475 | Em001Necromancer `NecroD2A_unk` y Em208Queen `QueenD2A_unk` -> `atn::D2A_Task` (`m15BC`/`m1540` tipados; `IsEnd_unk` el de D2A_Task) | 0 |
| 6d5e364 | MP/Popup: `PopupD2A_unk` (Popup.h), `PopupTask_unk` y la redeclaracion local de `atn::D2A_Task` -> `atn::D2A_Task` real; `PopupItem_unk` -> `gmk::DropItem::mSlot` | 0 |
| 2fd3c74 | MenuCommon_unk: `MenuItem_unk` -> `ItemParamEntry_unk` (`m04` = `mId`); `fn_8011728C`/`fn_801173A8` con la misma firma que en NewCampPartsItem y ShopBase | 0 |
| 847edf2 | db/PlayerParam_unk: `PlayerChara_unk` -> `CharaTask` (`m50` id, `mStatus.mParamA.m78` nivel, como GameUI) | 0 |
| f2c96aa | Controles 10 y 12: `ControlTimer_unk` (BattleCharaTask) y `Control1C_unk` (Em101LittleZesyaSecond) -> `chr::ControlGuardCounter::mCounter` y `chr::ControlAttackSetup::IsDone_unk()` (inline nueva con `mWait <= 0`) | 0 |
| 63f99f1 | Em209SmallGolem: `GolemMaterial_unk` -> `Material_unk` (`atn::Model::fn_80092954` ya lo devuelve) | 0 |
| 0dc0d85 | WindyItem: `WindyTarget_unk` (gimmick 11001) -> `gmk::Leaf` (`m124` objetivo y `m128` frames de la rafaga) | 0 |
| 27aee23 | EnemyJill: `JillControl_unk` -> `chr::ControlGuardCounter::mCounter` (control 10) | 0 |
| d747856 | TownTpcLoader: `Chara_unk` -> `CharaTask::m58` | 0 |
| 4a0a412 | CosEditItemList_unk: `CosEditEquip_unk` -> `EquipParamEntry_unk` (`mKind` 0x78, `mName` 0x80; la fila de arma tiene `m7C` en medio, asi que no es un prefijo comun) | 0 |
| cc34ea2 | CosEditItemList_unk: condiciones de elemento de las filas (`mC4`/`mE4`) como `ArmsCond_unk*` y no `CosEditStat_unk*` (la tabla de prioridades sigue con su tipo) | 0 |
| 1c8a71e | GameSoundControl: `SoundPosTable_unk` (vista de `this`) -> miembro `atn::FixedArray_unk<SoundPos_unk, 4> m64` en la cabecera (antes `int m64` + relleno) | 0 |
| 93e9d45 | GameCamera_unk: `TacViewTargetPos_unk` -> `SkillEffect::m10` (`TacView::m48.mTarget`), `TacViewTask_unk` -> `CharaTask::IsPlayer()` (`TacView::m15AC` es el personaje elegido, `m48.m04`; sigue como `int` en TacView.h) | 0 |
| 802e63d | `TacView::m15AC` de `int` a `CharaTask*` (sin casts en TacView y GameCamera_unk); AiTarget fn_80016C10 99,17 -> 99,22 por etiquetas | 0 |
| 91a7d1e | FlamingArrow: `SoundCfg_unk` -> `atn::SoundManager` (`mRandomPitch` 0x34CC); la copia debil 0x80417E88 es `SoundManager::fn_80417E88` (renombrada) y `GetSoundMgr_unk` devuelve `atn::SoundManager*` como en Event/Path | 0 |
| 947f604 | Fichero de localizadores de mapa: `BuildingFile_unk` (MapPartsLocatorSet) y `GimmickLocTable_unk`/`GimmickLocFile_unk` (MapPartsGimmickLoc) -> `MapLocatorFile_unk`/`MapLocatorTable_unk`/`MapChunkHeader_unk` en `game/MapInstance_unk.h`; copia debil 0x80498E7C renombrada. `BinLocs_unk` de LH_Binary (el cargador) sigue aparte | 0 |
| 0e7534d | `DVDFileInfo` definido una sola vez (`sdk/dvd.h`): fuera las vistas de `include/nw4r/ut/FileStream.h` y THPPlayer_unk | 0 |
| 3a7cd27 | Np131LivingArmor: redeclaracion local de `atn::EffectManager` -> `atn/EffectManager.h` | 0 |
| ac80508 | NewCampPartsTop: redeclaraciones locales de `EnemyManager`, `NpcManager` (`sInstance` como `atn::Task*`) y `GameBgm` -> sus cabeceras | 0 |
| 0e74460 | GameEventScript y GameTask: redeclaraciones locales de `MenuSaveTask` -> `game/CampSaveLoad.h` | 0 |
| ee297d4 | SelectMember: vista de `MenuSaveTask` (con relleno hasta `m13C`/`m4B0`) y redeclaracion de `atn::D2A_Task` -> `game/CampSaveLoad.h` y `atn/D2A_Task.h` | 0 |
| 90aec59 | game/main: redeclaracion local de `SetConfig` -> `game/SetConfig.h` | 0 |
| 173043d | Vista de `MP::Manager2` de SequenceUnitParam1_const_int (relleno hasta 0x9A88) -> `MP/Manager2.h`, con `Create_unk` (copia debil 0x80572ED8) en la clase y `lbl_8087F610` declarado alli; PacketPack lo declaraba `void*` | 0 |
| 497b1c8 | GameTask: redeclaracion de `atn::CompositeCacheEntry_unk` -> `atn/CompositeCache_unk.h` | 0 |
| 0e6c136 | FileList: vista minima de `atn::Loader` -> `atn/LoadManager.h`; su `fn_8006B404` pasa a devolver `char*` como la definicion | 0 |
| d95ce50 | D2A_Data: redeclaracion de `atn::D2A_Message` (relleno 0x12C-0x14C) -> `atn/D2A_Message.h` | 0 |
| c4591a0 | `atn::MotionBuffer` (pose de nodo): cuatro definiciones locales (CharaFaceControl, QuadrupedTask, Em403WarLion, Em401_01_WhiteLeoPard) -> `atn/MotionBuffer.h` | 0 |
| b2b9c13 | `Color4f_unk` (color de cuatro floats sin constructor de copia): 85 definiciones locales (con constructor por defecto, con el de cuatro floats o con los dos) -> una en `math/Color4f_unk.h` con los dos; quedan Em309Ghoul (con `ToU32`) y CopyRobotTask (agregado sin constructores). ~2300 etiquetas re-emparejadas | 0 |
| 48c7524 | `GimmickUvOwner_unk` (12 declaraciones locales y la vista de `game/GimmickCommon.h`) era `atn::Texture`: `fn_800D59B8` (carga pendiente) pasa a `atn::Texture::fn_800D59B8`, los casts a `atn::Texture*`, `GimmickCommon::fn_803EDB0C(atn::Texture*, ...)`; 2 renombrados | 0 |
| 92fe188 | `Segment_unk`: 5 definiciones locales (CharaTask, EnemyFieldMagician, ControlInteractionBase, ControlPushedDown, Geometry_unk) -> `atn/Segment_unk.h`; quedan GameScene (agregado) y Frustum_unk (`a`/`b`) | 0 |
| 30ac6a7 | Definiciones locales repetidas -> cabecera: `D2A_IconRect_unk` (D2A_Manager, D2A_Message), `D2APoint_unk` (MenuCommonTask, CosEditBase, Loader), `MpPoint_unk` (D2AMpMenuSetRule, D2AMpMenuResult) | 0 |
| 081ab7e | Mas definiciones repetidas -> cabecera: `CrabDamage_unk` (Em308ParmCrab/InvertCrab), `Color4_unk` (Em201ZanGurg, CharaTask), `ReverbPreset_unk` (ReverbPresetParam_unk, AudioDevice), `MemoryMode_unk` (DrawHelper, RenderSystem_unk, SmallAllocator_8), `VoiceEntry_unk` (declaracion de ControlCharge/AttractHateCharge/Chant; la clase entera sigue en ptr_string_base_char_0 y GameVoice). SmallAllocator_8 ya tenia un fuera de orden (`MemoryManager` ctor) | 0 |
| ab998f2 | `atn::D2A_Outline_unk`: 3 definiciones (D2A_Frame, D2A_Texture, D2A_Window) -> `atn/D2A_Outline_unk.h` | 0 |
| a1c3dd4 | CharaTask y AutomaticDoor: definicion local de `ModelCamera_unk` -> `atn/ModelCamera_unk.h` (ya la usaba Event/DialogHead) | 0 |
| 29aa748 | `HitParam_unk` (parametros de fn_8003EA3C): 4 definiciones (CharaTask con constructor, Em201ZanGurgFinal, Em302KrakenMp, EnemyQuarkFirst con `int m00[6]`) -> `game/HitParam_unk.h` (la de CharaTask) | 0 |
| 21cda5e | Las dos `Color4f_unk` que quedaban: Em309Ghoul (`ToU32` pasa a la inline libre `ColorU32_unk`) y CopyRobotTask (era un agregado: mismo codigo con los constructores); CopyRobotTask fn_801CCE18 99,64 -> 100 por las etiquetas | 0 |
| d28f6c9 | `WFixedString_unk<N>`: definida en dos cabeceras (`db/OptionParts_unk.h`, `db/TutorialTable_unk.h`) -> `atn/WFixedString_unk.h` | 0 |
| c55fbd3 | `ArrayPtr_unk<T>`: definida en `MP/SaveLoad.h` (`MP::`, `mPtr`/`reset`) y `game/NewCampPartsBase.h` (`mData`/`Reset_unk`) -> `atn/ArrayPtr_unk.h` con la segunda; ~6000 etiquetas re-emparejadas en ~200 unidades | 0 |
| 15c2db0 | Capsula de `atn::ColliCapsule` (`m3C`, `m48`, `m54`): `CannonCapsule_unk`, `CoffinCapsule_unk` y `GameUICapsule_unk` -> `atn::ColliCapsuleShape_unk` (`mStart`/`mEnd`/`mRadius`) devuelta por `fn_80315644` (queda el cast desde `&m3C`: los tres campos no son aun un miembro de ese tipo) | 0 |
| a82f334 | RandomMerchant `MerchantMsg_unk` -> `GameMessage` (`mText`, `mId`, `mTalker`, `m30`, `m34`); `GameScene::fn_803CC6B4` devuelve `GameMessage*` (como `GameMessageList::fn_803B3B38`) | 0 |
| 553cf6e | EnemyQuarkSecond: `MapHolder_unk` (vista sin usar) fuera | 0 |
| f6f3743 | `atn::D2A_Common::mFC` de `D2A_Owner_unk*` a `D2A_Data*` (sin casts en D2A_Common); la vista `D2A_Owner_unk` de D2A_Window -> inline `GetDrawCallback_unk(const D2A_Data*)` con `D2A_Data::mA0` (copia debil renombrada) | 0 |

## Fuera y por que

- `fn_80211480` en BattleCharaTask (pocion 400) y PacketPack (tipo 11): el objeto es la fila de objeto (`ItemParamEntry_unk`) y se pasa a `fn_8003F1E4` como `HitInfo_unk*`. La cadena de dano (DamageCalc_unk `fn_8003EA3C`..`fn_80040B44`, `BattleTask::fn_800FB1BC`, `CharaStatus::fn_8012DF7C`, `fn_8059B66C`/SkillEffect, que copia `*(BulletParam_unk*)skill`) lee solo la parte `BulletParam_unk`: retiparla a `BulletParam_unk*` cambia nombres mangled de miembros en cadena; probado en DamageCalc y revertido por alcance. Queda la declaracion `HitInfo_unk* fn_80211480` en esas dos unidades.
- Declaraciones de `fn_8020A81C`/`fn_8020A888` con otros tipos que quedan: NewCampPartsStatus (`int`, pasa el puntero a `fn_803DD160(task, int)`), Em302Kraken (`void*`, `m16B0`), CharaStatus (`fn_8020A888(int)`, la real recibe el miembro como `void*`): no son vistas con relleno; para otra pasada de sigcheck.
- PlayerInput_unk: `ControlConfig_unk`/`SetConfigDialog_unk` (antes `DialogConfig_unk`, chocaba con GameConfig_unk.h) son vistas de bloques de `SetConfig` (m24.., mShowDialog..) que devuelven `fn_80122280`/`fn_801237E8`; sin relleno (no salen en viewscan): quedan para otra pasada (bloques de SetConfig como sub-structs, como `mPlayer`).
- `chr::CharaPart_unk` (chr/Motion_unk.h) es una vista de `Arms` (el port la comprueba en view_checks.cpp y tiene su layout de PC en `#if TARGET_PC`): no estaba en la lista; para otra sesion (CharaTask::mParts, m648, fn_800457A4).
- Quark (`QuarkCamParam_unk`, `Field_unk`/`QuarkField_unk`, `QuarkLook_unk`): son `GameTask::mCamera` (`m46C` GameCameraModeParam_unk, `m51C`, `m834`, `mTarget`). Probado: (1) base POD `GameCameraParamValues_unk` de `GameCameraParam_unk` (sin el ctor fuera de linea): TacView vf10 pasa de un marco de 0x510 a 0x850 bytes (97,62 -> 97,03) aunque la copia siga campo a campo, con lista de inicializacion o en el cuerpo; (2) EnemyQuarkFirst con `GameTask`/`GameCamera` reales y una inline local que copia los 15 campos a `m46C.mParam`: vf108 94,57 -> 94,38 (registros de la copia; el original copia el POD entero). Idea que faltaria: el tipo real del temporal (quizas `GameCameraParam_unk` con el ctor por defecto inline en la cabecera, que hoy las unidades llaman fuera de linea).
- Tablas de mensajes de `lbl_8087F1E4` (11 vistas: MsgTable_unk, StrapMsgTable_unk, BattleMsg_unk...): con `TextTable_unk` real (atn/TextTable_unk.h, `mStrings` de `atn::ptr_string_base<wchar_t, 0>`) bajan incluso las unidades con el accesor ternario igual (StrapTask vf14 92,85 -> 92,64) y CharaTask con un `GetText_unk` en forma de `if` (fn_80149A30 99,19 -> 98,59): no es la forma del accesor sino el tipo (la vista lee un array de `const wchar_t*`; con el array de objetos con vtable cambia el orden de cargas). Idea que faltaria: saber si el original lee la tabla como palabras (otro tipo de la tabla, o un accesor de `TextTable_unk` que devuelva el array de punteros).
- Menu de depuracion `lbl_8087EF10` (`ResManager` de game/ResHandle.h, `DebugMenu_unk` de VideoTHP, `RsDebug_unk` de RenderSetting_unk): es `atn::Mindows_unk` (`mRoot` en 0x10), pero incluir `atn/MindowsCommon.h` choca con las declaraciones `void*` de las funciones de los menus en ~100 unidades (fn_800874C8 x70, fn_8008771C x65, fn_80087994 x73, fn_80087E9C x41, fn_8008937C x26...) y con la inline `atn::Layer3D::vf0C(void* menu)` de atn/Layer3D.h (virtual con nombre mangled `FPv`): hay que retipar antes los grupos de menu (`void*` -> `atn::MindowsFolder*`) en miembros, virtuales y llamadas. `DebugGroup_unk` (atn/VideoTHP.h) es ademas el mismo objeto que `ResHandle`.
- ControlStickByQuark `GameState_unk`/`Slow_unk`: son `RenderConfig::m240` (`MotionBlurParam_unk`); con un ctor de MotionBlurParam_unk que copia los demas campos (en la lista o en el cuerpo) ControlThrust vf0C baja (98,25 -> 96,67 / el marco de pila crece de 0xE0 a 0x200): el original copia un sub-struct de 8 campos (`SlowParam_unk`) que MotionBlurParam_unk no tiene.
- em005_doppel_ganger `Control1C_unk`/`ControlTime_unk` (son `chr::ControlGuardCounter`, control 10, y `chr::ControlAttackSetup`, control 12, como en BattleCharaTask): incluir `chr/ControlAttackBase.h` cambia los registros de `ControlCall::vf0C` (99,48 -> 99,44) aunque no la use; basta con declarar una funcion miembro no virtual en una clase de la cabecera (probado con una cabecera de una sola clase). Falta: saber por que (posible numeracion interna de MWCC).
- `InstModel_unk`/`InstLod_unk` de `atn/ModelInstance.h`: vista de `atn::Model` a 0x10 de `InstData_unk` (sus `mLods` estan 4 bytes desplazados respecto a `ModelBase::mLods` 0x164: `InstLod_unk` empieza a mitad de `ModelLod_unk`). Pasarla a `atn::Model` toca todo ModelInstance.cpp (campos 0x04-0x218, bitfields de `m20C`); no lo intente por tiempo.
- Estructuras de fichero de `atn/LH_Binary` (`Bin*_unk`), `LayerOcclusionCPU`, `ModelDraw_unk`: son formatos de fichero o datos que solo lee esa unidad; viewscan las cuenta pero no son vistas de un objeto compartido.
- CosEditItemList_unk `CosEditListTask_unk` (layout de un `atn::D2A_Task` a 0x58): con `&task->mData.m10` fn_801E714C baja 99,42 -> 89,70: el original saca `task + 0x58` del bucle a un registro guardado (`addi r26, r31, 0x58`) y con el miembro real MWCC no lo hace (probado `void*` y `D2A_Layout_unk*`). Falta: la forma que da esa subexpresion comun (quiza un accesor inline del layout en D2A_Task).
- D2AMpMenuCockpit `MpChara_unk` (vista de `CharaTask` con `vf58` y el modelo en 0xB0): con `CharaTask` real (`mMotion`, `vf58()`) el codigo es el mismo pero MWCC emite la copia debil de `CharaTask::vf58` (inline virtual) y su 20.0f queda en `.sdata2` (poolcheck y etiquetas a uno de distancia). Falta: saber como llamaba el original a `vf58` sin instanciar la inline (quiza a traves de otra clase base).
- Em101ElderZesya `Gimmick_unk`: es `gs::WarpPoint` (`GameScene::FindPlace_unk`, `m14` = giro); con el tipo real vf64 baja 100 -> 84,69: el original vuelve a leer `mDesc` despues de la prueba y la vista (con `unsigned char m00[4]` delante de `mPos`) lo reproduce por el alias de los `char`; `WarpPoint` (`PointBase_unk` con `int mId`) deja reutilizar la carga. Falta: la forma del acceso que obliga a releer (quiza `GetPos_unk` por referencia constante).
- CosEditItemList_unk `CosEditSkill_unk` (0x14 = `ArmsCond_unk`, con `mStat` delante): con `ArmsCond_unk*` fn_801E7D78/fn_801E7EA8 bajan 100 -> 93,05 (el original no saca `item + 0xC4` del bucle; la vista con relleno lo reproduce). Falta: la forma del bucle original.
- Redeclaraciones locales de `atn::EffectManager`: EnemyQuarkSecond (con la cabecera la pila de fn_8033D040 crece 0x30, 97,88 -> 97,79), EfpHandle_unk (la cabecera trae los `__msl_ios_init_unk` de los iostream y el enlace los duplica con CryptMP), gmk/Cannon (lee `mB8` = un campo de `EffectSystem_unk mSystem` sin nombre aun).
- `FixedArray_unk<T, N>` global de `game/CharaStatus.h` frente a `atn::FixedArray_unk` (`atn/FixedArray.h`): mismo papel, distinto `erase`/`insert` y distintos nombres mangled de las copias debiles (todas las de CharaTask/CharaStatus); unirlas cambia muchos simbolos y no hubo tiempo.
- `Xsca_unk` (7 declaraciones de solo `fn_805BDCBC`): la clase entera vive en atn/Xsca_unk.cpp con `XsfChunk_unk`/`XscaEntry_unk` y especializaciones de `std::vector` locales (repetidas en XsfParser_unk); pasarla a cabecera arrastra toda esa familia.
- `PBoneModel_unk` (atn/PBoneBasic, `PBone::vf1C`): es `atn::Model` (nodos en 0x3C, datos en 0x16C, `m220`), pero sus accesores fijan el orden de carga de los argumentos y la interfaz de `PBone.h` usa el nombre; queda.
- `DamageResult_unk` local de Em002Skelton/ControlUseSkill (= `CrabDamage_unk`, ahora en cabecera): el real de `game/DamageResult_unk.h` limpia los cuatro bits uno a uno y estas los limpian como un campo de 4 bits (codigo distinto); campos de bits, fuera de alcance.
- `ColorF_unk` (10 definiciones con constructores distintos: `GXColor` por valor o por referencia, `argb`, cuatro floats) frente a `atn/ColorF_unk.h` (con constructor de copia): el juego de constructores cambia el codigo; no se unificaron.
- Sound3dEngine: vistas locales de clases de nw4r::snd y de `atn::AudioDevice`/`SoundCore` (las cabeceras reales de NW4R no estan en la ruta del juego).
