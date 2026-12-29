# Formas raras que hay en el fuente

Las que están solo para que el compilador dé el mismo código: comentarios `// codegen:`, por fichero y escalón (escala en `CLAUDE.md`). Todas están aprobadas **donde están y solo ahí**; no se añaden nuevas (regla 2).

**Generado, no se edita a mano:** este fichero son la cabecera y la salida de `python3 tools/decomp/raras.py --md`. Una a una, con su motivo: `raras.py --lista <ruta>`. Cómo se han quitado otras, y cuáles se han probado a fondo sin éxito: principio de `docs/formas-mwcc.md`. Las aprobaciones, con sus fechas, estaban en la regla 2 del `CLAUDE.md` anterior: `git show 1712148e:CLAUDE.md`.

Las que tienen un equivalente en C en el port de PC (`#if TARGET_PC` allí): el `asm` de `atn/LH_BinaryLoader_unk`, `atn/LayerOcclusionCPU`, `atn/ModelSkin_unk`, `atn/ModelDraw_unk`, `atn/Model` y `atn/D2A_Manager`.

Fuera de `src/` e `include/`: el `asm` y los `#pragma` de `libs/` (Boost, NW4R, MetroTRK, DWC) son de esas librerías.

Formas codegen por escalon: 5: 11, 4: 316, 3: 775, 2: 495 | total 1597.

| Fichero | 5 | 4 | 3 | 2 |
|---|---|---|---|---|
| `include/Event/Actor.h` |  | 1 | 1 |  |
| `include/Event/CopyRange_unk.h` |  |  | 1 |  |
| `include/Event/EventSpVector_unk.h` |  | 2 |  | 2 |
| `include/Event/EventVector_unk.h` |  | 4 | 1 |  |
| `include/Event/Manager.h` |  | 1 |  | 1 |
| `include/Event/PathPointAlloc_unk.h` |  | 1 |  | 1 |
| `include/Event/PathVectors_unk.h` |  |  | 1 | 1 |
| `include/Event/Sequence.h` |  | 5 | 2 | 2 |
| `include/Event/StringCopy_unk.h` |  |  | 1 |  |
| `include/MP/D2AMpMenuCockpit.h` |  |  | 1 |  |
| `include/MP/D2AMpMenuFriend.h` |  |  | 1 |  |
| `include/MP/D2AMpMenuFriendRoom.h` |  |  | 2 |  |
| `include/MP/D2AMpMenuSetRule.h` |  |  | 2 |  |
| `include/MP/D2AMpMenu_unk.h` |  |  | 2 |  |
| `include/MP/Manager2.h` |  | 1 | 3 | 1 |
| `include/MP/MpMessage_unk.h` |  |  | 1 |  |
| `include/MP/SaveLoad.h` |  |  |  | 1 |
| `include/MP/SessionRef_unk.h` |  |  | 1 |  |
| `include/atn/AABBTree.h` |  |  |  | 1 |
| `include/atn/Array_unk.h` |  | 1 | 2 | 3 |
| `include/atn/AudioDevice.h` |  |  |  | 2 |
| `include/atn/AudioMap_unk.h` |  | 1 |  | 1 |
| `include/atn/CameraVectorAssign_unk.h` |  |  | 2 |  |
| `include/atn/CameraVector_unk.h` |  |  | 1 |  |
| `include/atn/ColliBase.h` |  |  | 1 | 2 |
| `include/atn/ColliFlags_unk.h` |  |  | 1 |  |
| `include/atn/Color.h` |  |  | 1 | 2 |
| `include/atn/ColorMatrixParam_unk.h` |  |  |  | 1 |
| `include/atn/ColorU32_unk.h` |  |  | 1 |  |
| `include/atn/Copy_unk.h` |  |  | 1 |  |
| `include/atn/Csv.h` |  | 1 | 1 |  |
| `include/atn/Curve.h` |  |  | 1 |  |
| `include/atn/D2A_Data.h` |  |  |  | 1 |
| `include/atn/D2A_MsgPiece_unk.h` |  |  | 1 |  |
| `include/atn/D2A_TaskInstance.h` |  | 1 |  |  |
| `include/atn/D2A_Texture.h` |  |  |  | 1 |
| `include/atn/D3AnimeHelpers_unk.h` |  |  | 1 |  |
| `include/atn/D3AnimeInstance.h` |  |  |  | 1 |
| `include/atn/DrawCommand_unk.h` |  |  | 1 |  |
| `include/atn/DrawEntry_unk.h` |  |  |  | 1 |
| `include/atn/DrawHelper.h` |  |  | 2 | 2 |
| `include/atn/EffectSystem_unk.h` |  |  |  | 2 |
| `include/atn/EfpData_unk.h` |  |  | 1 |  |
| `include/atn/FileList.h` |  |  |  | 1 |
| `include/atn/FixedArrayBase_unk.h` |  |  | 1 |  |
| `include/atn/Font_unk.h` |  |  |  | 2 |
| `include/atn/FrameCallbacks_unk.h` |  |  | 1 |  |
| `include/atn/Helpers_unk.h` |  |  | 1 |  |
| `include/atn/Keyboard.h` |  |  |  | 1 |
| `include/atn/LH_Motion.h` |  |  | 1 |  |
| `include/atn/LipSync_unk.h` |  |  | 2 |  |
| `include/atn/LoadManager.h` |  |  | 1 | 1 |
| `include/atn/LoaderFind_unk.h` |  |  |  | 1 |
| `include/atn/Loader_unk.h` |  |  |  | 1 |
| `include/atn/ModelPose_unk.h` |  |  | 1 |  |
| `include/atn/Model_unk.h` |  |  | 1 | 1 |
| `include/atn/MotionSlot_unk.h` |  |  | 1 |  |
| `include/atn/NandManager.h` |  |  |  | 1 |
| `include/atn/QuantS16_unk.h` |  |  |  | 1 |
| `include/atn/ReleaseAssert_unk.h` |  | 1 |  |  |
| `include/atn/RenderManager.h` |  |  | 1 |  |
| `include/atn/RenderSetting_unk.h` |  |  |  | 2 |
| `include/atn/SequenceHolder.h` |  |  | 1 |  |
| `include/atn/SoundCore.h` |  |  |  | 1 |
| `include/atn/SoundManager.h` |  |  | 1 | 1 |
| `include/atn/SoundRef.h` |  |  |  | 1 |
| `include/atn/String_unk.h` |  |  | 1 |  |
| `include/atn/TextTable_unk.h` |  |  | 2 | 1 |
| `include/atn/WordWrap_unk.h` |  |  |  | 1 |
| `include/atn/net/Manager.h` |  |  |  | 1 |
| `include/atn/net/PPDATA.h` |  |  |  | 1 |
| `include/atn/net/PacketPack.h` |  |  |  | 1 |
| `include/chr/ControlCdn.h` |  | 2 |  |  |
| `include/chr/ControlHelpers_unk.h` |  |  | 2 |  |
| `include/chr/ControlMoveCursor.h` |  |  | 1 | 1 |
| `include/chr/control_appear_headers_unk.h` |  | 1 |  |  |
| `include/db/BulletParam_unk.h` |  |  |  | 1 |
| `include/db/EventIdTable_unk.h` |  |  |  | 1 |
| `include/db/HateParam_unk.h` |  |  | 1 |  |
| `include/db/MapIdTable_unk.h` |  |  | 1 |  |
| `include/db/MemberList_unk.h` |  |  | 1 |  |
| `include/db/SkillGrowth_unk.h` |  |  | 1 |  |
| `include/db/TreasureBoxTable_unk.h` |  |  | 2 |  |
| `include/db/TutorialTable_unk.h` |  |  | 1 |  |
| `include/game/AiScriptIO_unk.h` |  |  | 1 |  |
| `include/game/AimResult_unk.h` |  | 1 |  |  |
| `include/game/AreaEffConfig.h` |  |  |  | 1 |
| `include/game/Arms.h` |  |  | 1 |  |
| `include/game/BattleCharaTask.h` |  |  | 1 |  |
| `include/game/BattleResult.h` |  |  |  | 1 |
| `include/game/BattleTarget_unk.h` |  |  |  | 1 |
| `include/game/BattleTask.h` |  |  |  | 1 |
| `include/game/BurstHelpers_unk.h` |  |  | 2 |  |
| `include/game/CharaStatus.h` |  |  | 4 |  |
| `include/game/CharaTask.h` |  | 1 | 9 | 7 |
| `include/game/CosEditBase.h` |  |  | 1 | 1 |
| `include/game/DaemonHelpers_unk.h` |  |  | 1 |  |
| `include/game/Em003LesserDaemon.h` |  |  |  | 1 |
| `include/game/Em005DoppelGanger.h` |  | 1 |  |  |
| `include/game/Em201ZanGurg.h` |  | 1 |  |  |
| `include/game/Em203GreaterDaemonRed.h` |  | 2 |  |  |
| `include/game/Em203GreaterDaemonRedMp.h` |  | 1 |  |  |
| `include/game/Em204Mulue.h` |  | 1 |  |  |
| `include/game/Em305Vampire.h` |  | 1 | 2 |  |
| `include/game/Em312DarkServant.h` |  |  |  | 1 |
| `include/game/Em401_01_WhiteLeoPard.h` |  | 1 |  |  |
| `include/game/Em403WarLion.h` |  | 1 |  | 2 |
| `include/game/EnemyCsv_unk.h` |  |  | 1 |  |
| `include/game/EnemySteps_unk.h` |  |  |  | 1 |
| `include/game/EnvSeBase.h` |  |  | 1 |  |
| `include/game/FieldHelpers_unk.h` |  |  | 2 |  |
| `include/game/GameBgm.h` |  | 1 |  | 1 |
| `include/game/GameChoiceWindow.h` |  | 2 |  |  |
| `include/game/GameConfig_unk.h` |  |  | 1 |  |
| `include/game/GameEventScript.h` |  | 1 |  |  |
| `include/game/GameLoadTask.h` |  |  |  | 2 |
| `include/game/GameUI.h` |  |  | 2 |  |
| `include/game/GameVoice.h` |  | 3 | 1 |  |
| `include/game/GimmickCommon.h` |  |  | 3 | 1 |
| `include/game/HitUtil_unk.h` |  |  | 1 |  |
| `include/game/InventoryEquip_unk.h` |  |  | 1 |  |
| `include/game/LastCocoonEgg.h` |  |  | 1 |  |
| `include/game/ListClear_unk.h` |  |  |  | 1 |
| `include/game/ListGrowAt_unk.h` |  |  | 1 |  |
| `include/game/ListGrowSize_unk.h` |  | 1 |  |  |
| `include/game/MapManager.h` |  |  |  | 1 |
| `include/game/MapPartsModel.h` |  |  |  | 1 |
| `include/game/MapTask.h` |  |  |  | 1 |
| `include/game/MatColor_unk.h` |  |  |  | 1 |
| `include/game/MenuHelpers_unk.h` |  |  | 2 |  |
| `include/game/MslSort_unk.h` |  |  | 3 | 1 |
| `include/game/NewCampPartsBase.h` |  | 1 |  | 1 |
| `include/game/NewCampPartsMapSelect.h` |  |  | 1 |  |
| `include/game/NewCampPartsOption.h` |  | 2 |  |  |
| `include/game/NewCampPartsStatus.h` |  |  | 1 |  |
| `include/game/NewTitleTask.h` |  |  | 1 |  |
| `include/game/PlayEffect_unk.h` |  |  | 3 |  |
| `include/game/PlayerManager.h` |  |  | 1 |  |
| `include/game/PopupTask.h` |  | 1 |  |  |
| `include/game/QuarkHelpers_unk.h` |  |  | 3 |  |
| `include/game/ResHandle.h` |  | 1 |  |  |
| `include/game/ShopUpGrade.h` |  |  |  | 1 |
| `include/game/SkillEffectManager.h` |  |  | 1 |  |
| `include/game/SongManager.h` |  |  |  | 1 |
| `include/game/SpecialEnemyBase.h` |  | 1 |  |  |
| `include/game/StartMotion_unk.h` |  |  | 2 |  |
| `include/game/TacView.h` |  |  |  | 1 |
| `include/game/TeamAIManager.h` |  |  |  | 1 |
| `include/game/ThreadMatrix_unk.h` |  |  | 1 |  |
| `include/game/TransMtx_unk.h` |  | 1 |  |  |
| `include/game/VecHelpers_unk.h` |  |  | 2 |  |
| `include/gmk/Bat.h` |  |  | 1 |  |
| `include/gmk/CharaPathMove.h` |  |  | 1 |  |
| `include/gmk/DropItem.h` |  |  | 1 | 1 |
| `include/gmk/FlamingArrow.h` |  |  | 1 |  |
| `include/gmk/FlyObjManager.h` |  |  | 1 |  |
| `include/gmk/GimmickHelpers_unk.h` |  |  | 1 | 1 |
| `include/gmk/GimmickMath_unk.h` |  |  | 1 |  |
| `include/gmk/ItemPickup_unk.h` |  |  | 1 |  |
| `include/gmk/SeTable.h` |  | 1 |  | 1 |
| `include/gmk/SwingObject.h` |  |  |  | 1 |
| `include/gmk/WaitObject.h` |  |  |  | 1 |
| `include/math/Vec.h` | 1 |  | 5 | 2 |
| `include/math/VecAssign_unk.h` |  |  | 1 |  |
| `include/math/VecNegate_unk.h` |  |  | 1 |  |
| `include/std/ios_base.h` |  |  |  | 1 |
| `include/std/ios_init.h` |  |  |  | 1 |
| `include/std/list.h` |  | 1 | 1 | 3 |
| `include/std/locale_facets_unk.h` |  |  | 2 | 2 |
| `include/std/ostream_sentry_unk.h` |  |  | 1 |  |
| `include/std/stdexcept.h` |  | 1 | 1 |  |
| `include/std/string.h` |  | 1 | 4 | 3 |
| `include/std/string_find_last_of.h` |  |  | 1 |  |
| `include/std/string_members.h` |  |  |  | 1 |
| `include/std/string_substr.h` |  |  |  | 1 |
| `include/std/vector.h` |  | 6 | 11 | 5 |
| `include/std/vector_assign.h` |  |  | 1 |  |
| `include/std/vector_object_cap_unk.h` |  |  |  | 2 |
| `include/std/vector_object_unk.h` |  | 2 |  | 1 |
| `include/std/vector_podbuf_unk.h` |  |  | 1 |  |
| `include/std/vector_vec3_unk.h` |  | 2 | 1 |  |
| `src/AI/AI_archer_attack01.cpp` |  | 1 | 19 | 2 |
| `src/AI/AiCommon_unk.cpp` |  |  | 1 | 2 |
| `src/Event/ActionActorBehavior.cpp` |  |  |  | 2 |
| `src/Event/ActionActorPosition.cpp` |  | 3 | 2 | 3 |
| `src/Event/ActionCameraMode.cpp` |  |  | 2 | 1 |
| `src/Event/ActionEffectPlay.cpp` |  | 2 | 3 | 3 |
| `src/Event/Channel.cpp` |  | 1 |  |  |
| `src/Event/Cut.cpp` |  | 3 |  |  |
| `src/Event/DebugInfo_unk.cpp` |  | 5 | 7 | 1 |
| `src/Event/Dialog.cpp` |  |  | 1 | 3 |
| `src/Event/DialogHead.cpp` |  | 2 | 2 | 1 |
| `src/Event/EventCommandDef_unk.cpp` |  |  |  | 1 |
| `src/Event/EventLoader_unk.cpp` |  |  |  | 1 |
| `src/Event/EventParser_unk.cpp` |  | 1 | 6 | 2 |
| `src/Event/Manager.cpp` |  | 7 | 9 | 3 |
| `src/Event/MotionData.cpp` |  |  | 2 |  |
| `src/Event/Node.cpp` |  | 2 | 3 | 1 |
| `src/Event/Path.cpp` |  | 3 |  |  |
| `src/Event/Puppeteer_CharaTask.cpp` |  | 3 | 3 | 6 |
| `src/Event/Section.cpp` |  | 1 |  |  |
| `src/Event/Sequence.cpp` |  | 10 | 7 | 7 |
| `src/MP/CryptMP.cpp` |  |  | 2 |  |
| `src/MP/D2ACommonDialog.cpp` |  |  | 1 |  |
| `src/MP/D2AMpMenu.cpp` |  |  | 4 | 1 |
| `src/MP/D2AMpMenuCockpit.cpp` |  |  | 2 | 2 |
| `src/MP/D2AMpMenuFriend.cpp` |  |  | 2 | 1 |
| `src/MP/D2AMpMenuFriendRoom.cpp` |  |  | 3 | 1 |
| `src/MP/D2AMpMenuLobby.cpp` |  |  | 2 |  |
| `src/MP/D2AMpMenuMessageList.cpp` |  |  | 1 | 1 |
| `src/MP/D2AMpMenuResult.cpp` |  |  | 1 | 1 |
| `src/MP/D2AMpMenuSetMessage.cpp` |  |  | 1 |  |
| `src/MP/D2AMpMenuSetRule.cpp` |  |  | 1 | 1 |
| `src/MP/MpRewardTable_unk.cpp` |  | 2 |  |  |
| `src/RecycleBuffer_gmk/ItemSlotAnime.cpp` |  |  | 1 | 2 |
| `src/atn/AABBTree.cpp` |  |  | 1 | 1 |
| `src/atn/AudioDevice.cpp` |  |  | 2 |  |
| `src/atn/Bezier_unk.cpp` |  |  | 1 | 2 |
| `src/atn/BoneCalc_unk.cpp` |  | 1 |  |  |
| `src/atn/Camera_unk.cpp` |  |  | 1 |  |
| `src/atn/ColliCalc_unk.cpp` |  |  | 1 | 1 |
| `src/atn/ColliTest_unk.cpp` |  | 1 | 1 | 1 |
| `src/atn/CompositeIntensityTintMulti.cpp` |  | 1 | 1 |  |
| `src/atn/CsvBase_char_124_13_34.cpp` |  |  |  | 1 |
| `src/atn/D2A_Common.cpp` |  |  | 1 |  |
| `src/atn/D2A_Data.cpp` |  | 1 |  |  |
| `src/atn/D2A_Manager.cpp` |  |  | 1 | 1 |
| `src/atn/D2A_Message.cpp` |  | 2 | 1 |  |
| `src/atn/D2A_MessageTable_unk.cpp` |  | 2 |  |  |
| `src/atn/D2A_ParamTable_unk.cpp` |  |  | 1 |  |
| `src/atn/D2A_Reference.cpp` |  | 1 |  |  |
| `src/atn/D2A_Task.cpp` |  | 1 |  | 1 |
| `src/atn/D2A_TaskInstanceBase_64_8.cpp` |  | 1 | 1 |  |
| `src/atn/D2A_Texture.cpp` |  | 1 | 3 | 3 |
| `src/atn/D2A_Window.cpp` |  |  | 1 |  |
| `src/atn/D2Anime_unk.cpp` |  |  | 1 | 4 |
| `src/atn/D3Anime.cpp` |  |  |  | 1 |
| `src/atn/D3AnimeInstance.cpp` |  |  |  | 1 |
| `src/atn/DebugMessages_unk.cpp` |  |  |  | 3 |
| `src/atn/EffectDesc_unk.cpp` |  | 2 | 3 | 1 |
| `src/atn/EffectLoader_unk.cpp` |  |  | 2 | 1 |
| `src/atn/EffectManager.cpp` |  | 1 | 1 | 4 |
| `src/atn/EffectRes_unk.cpp` |  |  |  | 1 |
| `src/atn/EffectSystem_unk.cpp` |  |  | 5 | 3 |
| `src/atn/EfpHandle_unk.cpp` |  | 1 |  |  |
| `src/atn/FadeCommon.cpp` |  |  | 1 |  |
| `src/atn/FileList.cpp` |  |  |  | 3 |
| `src/atn/FileSystem_unk.cpp` |  |  |  | 3 |
| `src/atn/FileUtil_unk.cpp` |  | 1 |  | 1 |
| `src/atn/Font_unk.cpp` |  | 1 | 1 | 2 |
| `src/atn/Geometry_unk.cpp` |  |  | 1 |  |
| `src/atn/GraphicsDevice.cpp` |  | 1 | 2 | 1 |
| `src/atn/LH_BinaryLoader_unk.cpp` |  |  | 7 |  |
| `src/atn/LH_Effect.cpp` |  |  | 1 | 1 |
| `src/atn/LH_Model.cpp` |  |  | 1 | 1 |
| `src/atn/LH_MotionSet.cpp` |  |  | 1 |  |
| `src/atn/LH_Motion_cont.cpp` |  |  |  | 1 |
| `src/atn/Layer3D.cpp` |  |  |  | 2 |
| `src/atn/LayerOcclusionCPU.cpp` | 2 | 1 | 2 | 1 |
| `src/atn/LayerPostFx.cpp` |  |  |  | 1 |
| `src/atn/LayerShadow.cpp` |  |  | 2 |  |
| `src/atn/LensFlare.cpp` |  | 2 | 1 |  |
| `src/atn/LightUtil_unk.cpp` |  |  | 1 |  |
| `src/atn/Light_unk.cpp` |  |  | 1 | 1 |
| `src/atn/LoadManager_unk.cpp` |  | 2 | 1 | 2 |
| `src/atn/Loader.cpp` |  | 1 | 3 | 1 |
| `src/atn/MaterialParser_unk.cpp` |  | 2 | 3 | 1 |
| `src/atn/MindowsCommon.cpp` |  |  |  | 1 |
| `src/atn/Model.cpp` | 1 | 5 | 12 | 5 |
| `src/atn/ModelDraw_unk.cpp` | 1 |  | 4 | 2 |
| `src/atn/ModelInstance.cpp` |  |  | 4 |  |
| `src/atn/ModelSkin_unk.cpp` |  |  |  | 2 |
| `src/atn/MotionBank_unk.cpp` |  |  | 1 |  |
| `src/atn/Motion_unk.cpp` |  |  | 2 | 2 |
| `src/atn/NandManager.cpp` |  |  | 2 | 1 |
| `src/atn/NetFriend_unk.cpp` |  |  | 2 | 1 |
| `src/atn/NetManager.cpp` |  | 1 | 5 |  |
| `src/atn/NumberFormat_unk.cpp` |  |  |  | 1 |
| `src/atn/PBoneBasic.cpp` |  | 1 |  |  |
| `src/atn/PPDATAU.cpp` |  |  | 2 | 1 |
| `src/atn/PacketPack.cpp` |  | 6 | 26 | 6 |
| `src/atn/Pad_unk.cpp` |  |  |  | 2 |
| `src/atn/ParseTree.cpp` |  | 1 |  | 1 |
| `src/atn/PostFxColorMatrix.cpp` | 1 |  |  | 1 |
| `src/atn/PostFxDamage.cpp` |  |  | 2 | 1 |
| `src/atn/PostFxGamma.cpp` |  |  | 2 | 1 |
| `src/atn/PostFxMotionBlur.cpp` |  |  | 1 | 1 |
| `src/atn/PostFxRain.cpp` |  | 1 | 1 | 1 |
| `src/atn/Rain.cpp` |  |  |  | 1 |
| `src/atn/RenderSetting_unk.cpp` |  |  | 1 |  |
| `src/atn/RenderSystem_unk.cpp` |  | 1 | 3 | 2 |
| `src/atn/ResRef_unk.cpp` |  |  | 1 |  |
| `src/atn/Scene.cpp` |  |  | 1 |  |
| `src/atn/SequenceHolder.cpp` |  | 2 | 1 |  |
| `src/atn/SequenceUnitParam1_const_int.cpp` |  |  | 2 |  |
| `src/atn/ShaderManager_unk.cpp` |  | 2 |  | 1 |
| `src/atn/Shader_unk.cpp` |  |  | 1 |  |
| `src/atn/SmallAllocator_8.cpp` |  | 3 | 1 | 2 |
| `src/atn/SoftKeyboardBase_wchar_t_0.cpp` |  | 1 |  |  |
| `src/atn/SoftKeyboardU.cpp` |  |  |  | 2 |
| `src/atn/Sound3dListener.cpp` |  | 1 |  |  |
| `src/atn/SoundManager.cpp` |  |  | 2 |  |
| `src/atn/THPPlayer_unk.cpp` |  |  |  | 1 |
| `src/atn/Task.cpp` |  | 1 | 2 | 1 |
| `src/atn/TaskBase.cpp` |  |  |  | 1 |
| `src/atn/TextAnimation.cpp` |  |  | 3 | 2 |
| `src/atn/TextParser_unk.cpp` |  | 3 | 2 | 1 |
| `src/atn/TextureComposite.cpp` |  | 2 |  |  |
| `src/atn/TextureDraw_unk.cpp` |  |  | 1 |  |
| `src/atn/Texture_unk.cpp` |  |  |  | 1 |
| `src/atn/VideoTHP.cpp` |  |  |  | 1 |
| `src/atn/WPad_unk.cpp` |  |  | 1 |  |
| `src/atn/WordWrap_unk.cpp` |  |  | 4 | 1 |
| `src/atn/Xsca_unk.cpp` |  |  | 2 | 2 |
| `src/atn/XsfParser_unk.cpp` |  |  | 5 | 2 |
| `src/atn/ptr_string_base_char_0.cpp` |  | 2 |  | 4 |
| `src/atn/ptr_string_base_wchar_t_0.cpp` |  | 1 |  | 1 |
| `src/chr/CharaEquip_unk.cpp` |  | 1 |  | 2 |
| `src/chr/ControlAttackBase.cpp` |  | 3 | 1 | 1 |
| `src/chr/ControlBreakOpen.cpp` |  |  | 1 |  |
| `src/chr/ControlCdnStone.cpp` |  | 1 |  |  |
| `src/chr/ControlChant.cpp` |  |  | 1 |  |
| `src/chr/ControlCharge.cpp` |  |  | 1 | 3 |
| `src/chr/ControlChaseCaught.cpp` |  |  | 1 | 2 |
| `src/chr/ControlCliffhang.cpp` |  |  | 1 |  |
| `src/chr/ControlDamage.cpp` |  |  |  | 1 |
| `src/chr/ControlDive.cpp` |  |  |  | 1 |
| `src/chr/ControlDropDown.cpp` |  |  | 1 |  |
| `src/chr/ControlInteractionBase.cpp` |  |  |  | 1 |
| `src/chr/ControlJumpAt.cpp` |  |  |  | 1 |
| `src/chr/ControlMoveCursor.cpp` |  |  | 1 |  |
| `src/chr/ControlOneMotion.cpp` |  |  | 1 |  |
| `src/chr/ControlPushedDown.cpp` |  |  | 3 |  |
| `src/chr/ControlStagger.cpp` |  |  |  | 1 |
| `src/chr/ControlStickByQuark.cpp` | 1 | 2 | 6 | 1 |
| `src/chr/ControlTurnQuadruped.cpp` |  |  | 1 |  |
| `src/chr/ControlUseSkill.cpp` |  |  |  | 1 |
| `src/chr/control_appear.cpp` |  |  |  | 1 |
| `src/db/AiTable_unk.cpp` |  |  |  | 2 |
| `src/db/ArrowSet_unk.cpp` |  |  | 1 |  |
| `src/db/CharaIdTable_unk.cpp` |  |  | 1 |  |
| `src/db/CharaParam_unk.cpp` |  |  |  | 1 |
| `src/db/EventIdTable_unk.cpp` |  |  |  | 2 |
| `src/db/ItemParam_unk.cpp` |  |  |  | 1 |
| `src/db/ItemRare_unk.cpp` |  |  |  | 1 |
| `src/db/MapIdTable_unk.cpp` |  |  | 1 |  |
| `src/db/MapLink_unk.cpp` |  |  | 1 |  |
| `src/db/OptionParts_unk.cpp` |  |  |  | 2 |
| `src/db/PlayerParam_unk.cpp` |  |  | 3 |  |
| `src/db/SkillParam_unk.cpp` |  |  | 2 |  |
| `src/db/SpText_unk.cpp` |  | 1 |  | 2 |
| `src/db/TreasureBoxTable_unk.cpp` |  |  | 1 | 1 |
| `src/db/VoiceLengthTable_unk.cpp` |  |  |  | 1 |
| `src/game/AiTarget.cpp` |  |  |  | 2 |
| `src/game/AreaEffConfig.cpp` |  | 2 | 1 | 1 |
| `src/game/ArenaTask.cpp` |  | 1 | 1 | 1 |
| `src/game/ArmsCreate_unk.cpp` |  |  |  | 1 |
| `src/game/BattleCharaTask.cpp` |  |  | 3 | 2 |
| `src/game/BattleResult.cpp` |  |  | 1 |  |
| `src/game/BattleTask.cpp` |  | 2 | 9 | 6 |
| `src/game/Bullet.cpp` |  | 2 |  | 1 |
| `src/game/CampSaveLoad.cpp` |  | 1 | 4 | 1 |
| `src/game/CharaC58_unk.cpp` |  |  |  | 1 |
| `src/game/CharaStatus.cpp` |  |  | 5 |  |
| `src/game/CharaTask.cpp` |  | 4 | 20 | 10 |
| `src/game/ChaseManager.cpp` |  | 1 | 2 |  |
| `src/game/ChaserGuard.cpp` |  |  | 1 |  |
| `src/game/ChaserNpc.cpp` |  |  | 1 |  |
| `src/game/ColliAttrManager.cpp` |  | 1 | 2 | 2 |
| `src/game/CopyRobotTask.cpp` |  |  |  | 2 |
| `src/game/CosEditBase.cpp` |  | 2 | 2 |  |
| `src/game/CosEditItemList_unk.cpp` |  | 4 | 6 | 1 |
| `src/game/CosEditPalette_unk.cpp` |  | 1 | 1 | 1 |
| `src/game/CosEditProtector.cpp` |  | 2 |  |  |
| `src/game/CrossbowMenuTask.cpp` |  |  | 1 |  |
| `src/game/CrowdSimulation.cpp` |  | 1 | 1 |  |
| `src/game/DamageCalc_unk.cpp` |  |  | 1 |  |
| `src/game/Em001Necromancer.cpp` |  | 1 | 1 | 2 |
| `src/game/Em002_01BlackSkelton.cpp` |  | 1 |  |  |
| `src/game/Em002_02SkeltonKing.cpp` |  |  | 1 | 2 |
| `src/game/Em003LesserDaemon.cpp` |  |  | 5 | 6 |
| `src/game/Em006DarkMaster.cpp` |  |  |  | 1 |
| `src/game/Em101ElderZesya.cpp` |  |  |  | 1 |
| `src/game/Em101ElderZesyaSecond.cpp` |  |  | 1 | 1 |
| `src/game/Em101LittleZesya.cpp` |  | 3 | 11 | 2 |
| `src/game/Em101LittleZesyaSecond.cpp` |  |  | 1 | 1 |
| `src/game/Em201ZanGurg.cpp` |  | 1 |  | 2 |
| `src/game/Em201ZanGurgFinal.cpp` |  | 1 | 4 | 1 |
| `src/game/Em202ForestSpider.cpp` |  | 1 | 6 | 1 |
| `src/game/Em202Spider.cpp` |  |  | 1 | 1 |
| `src/game/Em202SpiderBase.cpp` |  |  |  | 1 |
| `src/game/Em202_01_BSpider.cpp` |  | 1 | 1 | 1 |
| `src/game/Em203GreaterDaemon.cpp` |  | 6 | 4 | 3 |
| `src/game/Em203GreaterDaemonRed.cpp` |  | 4 | 10 | 2 |
| `src/game/Em203GreaterDaemonRedMp.cpp` |  | 3 | 5 | 2 |
| `src/game/Em204BigMulue.cpp` |  | 3 |  | 2 |
| `src/game/Em204Mulue.cpp` |  |  | 1 | 1 |
| `src/game/Em204MulueMp.cpp` |  |  | 1 | 2 |
| `src/game/Em205Ogre.cpp` |  |  |  | 1 |
| `src/game/Em206CocoonMp.cpp` |  | 1 | 1 | 1 |
| `src/game/Em206EggMonster.cpp` |  |  | 3 |  |
| `src/game/Em301LShade.cpp` |  |  | 4 | 1 |
| `src/game/Em302Kraken.cpp` |  |  | 1 | 2 |
| `src/game/Em302KrakenMp.cpp` |  |  | 1 | 3 |
| `src/game/Em303KrakenFoot.cpp` |  |  | 2 | 2 |
| `src/game/Em303KrakenFootMp.cpp` |  |  | 1 |  |
| `src/game/Em305Vampire.cpp` |  |  |  | 2 |
| `src/game/Em305VampireMp.cpp` |  |  |  | 1 |
| `src/game/Em306GurgBeast.cpp` |  |  | 4 | 1 |
| `src/game/Em308InvertCrab.cpp` |  |  | 2 | 1 |
| `src/game/Em308ParmCrab.cpp` |  |  | 2 | 1 |
| `src/game/Em309Ghoul.cpp` |  |  | 1 | 1 |
| `src/game/Em309GhoulSimple.cpp` |  | 1 | 1 | 1 |
| `src/game/Em310Gargoyle.cpp` |  | 1 |  | 1 |
| `src/game/Em312DarkServant.cpp` |  |  |  | 1 |
| `src/game/Em314Ivy.cpp` |  |  | 3 |  |
| `src/game/Em315Coffin.cpp` | 1 |  |  | 2 |
| `src/game/Em316LaserSphere.cpp` | 1 | 5 | 4 | 2 |
| `src/game/Em316LastLaser.cpp` |  | 3 | 8 | 1 |
| `src/game/Em401_01_WhiteLeoPard.cpp` |  | 1 | 2 | 2 |
| `src/game/Em403WarLion.cpp` |  | 1 | 5 | 5 |
| `src/game/EnemyJill.cpp` |  |  | 2 | 3 |
| `src/game/EnemyQuarkFirst.cpp` |  | 1 | 1 |  |
| `src/game/EnemyQuarkSecond.cpp` |  | 3 | 9 | 2 |
| `src/game/EnemyQuarkStand.cpp` |  | 1 | 4 | 1 |
| `src/game/EnemySeaLizerd.cpp` |  |  | 1 |  |
| `src/game/EnemyTasha.cpp` |  | 1 | 2 | 2 |
| `src/game/EnvSeBase.cpp` |  | 1 | 1 | 1 |
| `src/game/EnvSeManager.cpp` |  |  | 3 | 3 |
| `src/game/FinishCamera_unk.cpp` |  |  | 1 | 1 |
| `src/game/GameBgm.cpp` |  |  | 2 | 1 |
| `src/game/GameCamera_unk.cpp` |  | 1 | 10 | 3 |
| `src/game/GameChoiceWindow.cpp` |  | 2 |  | 2 |
| `src/game/GameConfig_unk.cpp` |  | 1 |  |  |
| `src/game/GameEventScript.cpp` |  |  | 11 | 5 |
| `src/game/GameMessageList.cpp` |  |  |  | 1 |
| `src/game/GameOverTask.cpp` |  | 1 |  |  |
| `src/game/GameSaveBanner.cpp` |  | 1 |  |  |
| `src/game/GameSaveData_unk.cpp` |  |  | 3 |  |
| `src/game/GameSaveLoadCommon.cpp` |  |  |  | 1 |
| `src/game/GameScene.cpp` |  | 2 | 5 | 2 |
| `src/game/GameTask.cpp` |  | 1 | 6 | 5 |
| `src/game/GameUI.cpp` |  | 5 | 14 | 3 |
| `src/game/GameVoice.cpp` |  | 2 | 3 |  |
| `src/game/GimmickCommon.cpp` |  |  |  | 1 |
| `src/game/GimmickManager.cpp` |  | 1 | 1 |  |
| `src/game/GimmickStateCommand.cpp` |  | 1 | 1 | 3 |
| `src/game/HColliData_unk.cpp` |  | 1 | 5 |  |
| `src/game/HomeButton_unk.cpp` |  | 1 |  |  |
| `src/game/HomingBullet.cpp` |  |  | 2 |  |
| `src/game/IffChunkFile_unk.cpp` |  |  | 1 |  |
| `src/game/ItemManager_unk.cpp` |  | 2 | 1 | 1 |
| `src/game/LastCocoonChrysalis.cpp` |  | 1 |  |  |
| `src/game/LastCocoonImago.cpp` |  |  | 3 | 1 |
| `src/game/LastCocoonQuadruped.cpp` |  |  | 2 | 1 |
| `src/game/LibraryTask.cpp` |  | 2 | 1 | 2 |
| `src/game/LogMessageTask.cpp` |  |  | 4 |  |
| `src/game/MapManager.cpp` |  |  | 1 | 2 |
| `src/game/MapPartsArea.cpp` |  | 3 | 1 | 3 |
| `src/game/MapPartsGimmickLoc.cpp` |  |  | 2 |  |
| `src/game/MapPartsLocatorSet.cpp` |  |  |  | 1 |
| `src/game/MapPartsRain.cpp` | 1 |  |  | 1 |
| `src/game/MapTask.cpp` |  | 1 | 1 |  |
| `src/game/MenuCommonTask.cpp` |  |  |  | 2 |
| `src/game/MiniMapTask.cpp` |  | 3 |  |  |
| `src/game/MotionCommand_unk.cpp` |  |  | 1 |  |
| `src/game/NewCampPartsBase.cpp` |  | 1 | 1 |  |
| `src/game/NewCampPartsGmk.cpp` |  |  | 3 |  |
| `src/game/NewCampPartsHint.cpp` | 1 |  |  |  |
| `src/game/NewCampPartsItem.cpp` |  | 2 |  | 1 |
| `src/game/NewCampPartsMapSelect.cpp` |  | 5 | 2 |  |
| `src/game/NewCampPartsOption.cpp` |  | 4 | 2 | 2 |
| `src/game/NewCampPartsStatus.cpp` |  |  |  | 1 |
| `src/game/NewCampPartsTop.cpp` |  |  |  | 1 |
| `src/game/NewCampTask.cpp` |  | 2 | 2 | 1 |
| `src/game/NewTitleTask.cpp` |  | 2 | 2 |  |
| `src/game/Np131LivingArmor.cpp` |  |  | 1 | 1 |
| `src/game/PathData_unk.cpp` |  |  | 1 |  |
| `src/game/PickTask.cpp` |  |  | 1 |  |
| `src/game/PlayerInput_unk.cpp` |  | 2 | 1 |  |
| `src/game/PlayerManager.cpp` |  |  |  | 2 |
| `src/game/QuadrupedTask.cpp` |  | 2 | 1 | 1 |
| `src/game/ReplayBuffer.cpp` |  |  | 3 | 1 |
| `src/game/RouteWalker_unk.cpp` |  |  |  | 2 |
| `src/game/SelectMember.cpp` |  |  | 1 |  |
| `src/game/ShopBase.cpp` |  | 2 | 1 | 3 |
| `src/game/ShopBuySell.cpp` |  |  |  | 1 |
| `src/game/ShopColor.cpp` |  |  | 1 |  |
| `src/game/ShopIdentify.cpp` |  | 1 | 2 | 1 |
| `src/game/ShopUpGrade.cpp` |  | 1 | 2 | 2 |
| `src/game/SkillEffect.cpp` |  |  | 2 |  |
| `src/game/SongManager.cpp` |  |  | 1 |  |
| `src/game/SpecialEnemyBase.cpp` |  | 1 |  | 1 |
| `src/game/SpecialEnemyFactory_unk.cpp` |  |  |  | 1 |
| `src/game/StrapTask.cpp` |  | 1 |  |  |
| `src/game/SystemErrorMessage_unk.cpp` |  |  | 3 | 1 |
| `src/game/TacView.cpp` |  | 2 |  | 2 |
| `src/game/TeamAIManager.cpp` |  | 1 | 2 |  |
| `src/game/TeamAI_unk.cpp` |  | 1 | 2 | 2 |
| `src/game/TownTask.cpp` |  | 1 |  | 2 |
| `src/game/TownTpcLoader.cpp` |  |  | 1 |  |
| `src/game/TutorialTask.cpp` |  |  | 2 | 1 |
| `src/game/U16Table_unk.cpp` |  |  | 1 |  |
| `src/game/em005_doppel_ganger.cpp` |  |  | 4 | 3 |
| `src/game/enemy_trista.cpp` |  |  | 1 |  |
| `src/game/main.cpp` |  |  |  | 1 |
| `src/gmk/ArenaFloor.cpp` |  |  | 1 |  |
| `src/gmk/Augur.cpp` |  |  |  | 1 |
| `src/gmk/Bat.cpp` |  |  | 1 | 1 |
| `src/gmk/Chain.cpp` |  | 1 | 2 |  |
| `src/gmk/CharaObj.cpp` |  |  | 1 |  |
| `src/gmk/CharaPathMove.cpp` |  | 1 | 4 | 2 |
| `src/gmk/DropItem.cpp` |  | 1 | 3 | 1 |
| `src/gmk/FallingTower.cpp` |  |  | 1 |  |
| `src/gmk/Fireworks.cpp` |  |  | 1 |  |
| `src/gmk/FlamingArrow.cpp` |  |  |  | 1 |
| `src/gmk/FlyObjManager.cpp` |  | 1 |  |  |
| `src/gmk/FragileObject.cpp` |  |  | 2 |  |
| `src/gmk/InteractionSpot.cpp` |  |  | 1 |  |
| `src/gmk/LandMine.cpp` |  |  |  | 1 |
| `src/gmk/Leaf.cpp` |  |  | 1 |  |
| `src/gmk/Lemon.cpp` |  | 2 | 1 |  |
| `src/gmk/MapLift.cpp` |  |  | 1 |  |
| `src/gmk/MotionObject.cpp` |  |  | 1 |  |
| `src/gmk/Ocean.cpp` |  |  | 1 |  |
| `src/gmk/OnOff.cpp` |  |  | 1 | 1 |
| `src/gmk/PassBoard.cpp` |  |  | 1 |  |
| `src/gmk/RandomItem.cpp` |  |  | 2 | 1 |
| `src/gmk/RotaryRoom.cpp` |  |  | 1 | 1 |
| `src/gmk/SwingObject.cpp` |  |  | 2 |  |
| `src/nw4r/SoundArchive.cpp` |  |  |  | 1 |

### Escalones 5 y 4, una a una

- `include/Event/Actor.h` (4): nobody reads `none` (the compiler drops it): two more uses of -1 in front of the memset are what puts the vtable of Event::Actor in r3 and stores it before the arguments of the memset (0x8000D5B0-0x80...
- `include/Event/EventSpVector_unk.h` (4): vectors of boost::shared_ptr of the event tree (channels of Event::Section, actions of Event::Channel, labels and sections of Event::Cut, cuts of Event::Sequence). Their push_back differs from the gen...
- `include/Event/EventSpVector_unk.h` (4): fast path, then expand_by (whose growth is dead code and which always fails: the copy of the fast path after it is unreachable) and the reallocation
- `include/Event/EventVector_unk.h` (4): the assertions only count for the inlining budget (R5 of docs/inlining.md: without them the function is small enough to be inlined into the slow path)
- `include/Event/EventVector_unk.h` (4): only for DataList_unk<Path>::AddSlow_unk of Event/Sequence.cpp (a function that the linker removes): the reallocation without new elements. The assertions only count for the inlining budget (the growt...
- `include/Event/EventVector_unk.h` (4): the buffer of the reallocation of push_back<Actor> and push_back<Path> is cleared member by member (through the words of the generic constructor its address stays in a register: DataList_unk<Actor>::A...
- `include/Event/EventVector_unk.h` (4): the copies of vector<ColorF_unk> (weak copy 0x80544398) and vector<Event::ActorPair_unk> (0x80543F60): the end of the range through a reference: it takes its register (r31) in front of the start. Only...
- `include/Event/Manager.h` (4): two empty asserts each (not empty?): with them Manager::vf10 is over the inlining budget of Wii/1.5
- `include/Event/PathPointAlloc_unk.h` (4): the check of the new storage (its message is the weak string of __allocate). The callers reserve it: with one body for both, either the copy of Event::Path (0x80113128) or the growth of push_back (fn_...
- `include/Event/Sequence.h` (4): assertions compiled out (they only count for the inlining budget)
- `include/Event/Sequence.h` (4): the assertions put the destructor of Event::Sequence over the inlining budget (it calls the member destructors out of line)
- `include/Event/Sequence.h` (4): never called (the linker removes it); defined for Event::Path at the end of Event/Sequence.cpp to emit the weak copies of the reallocation of vector<Path> there. Name invented.
- `include/Event/Sequence.h` (4): clear of a list of elements without a destructor: the old size goes through a local of an enum type, which the optimizer does not propagate (0x8048A290 lwz r0, 0x8048A2A0 lwz r6). Names invented.
- `include/Event/Sequence.h` (4): storage of a vector of these entries: as the generic one of std/vector.h, but clear takes the end pointer before the count (weak copy 0x8053E588: the end in r30 and the count in r29). A partial specia...
- `include/MP/Manager2.h` (4): the result block (weak copy 0x8037308C of game/GameTask, also called by atn/PacketPack); the empty asserts put it over the inlining budget (as the original, called out of line); name invented
- `include/atn/Array_unk.h` (4): same from the given heap; the weak copies of game/MotionCommand_unk.cpp (0x801204A8, 0x80120C30, 0x80120D44, 0x80120E48) take a third argument they never read
- `include/atn/AudioMap_unk.h` (4): release assert of the maps (the expression is evaluated, the result is ignored). It makes the recursive Destroy big enough for the inliner to expand two levels, as in the original (without it MWCC exp...
- `include/atn/Csv.h` (4): three empty asserts: LoadSeTableTask::vf0C (0x803EEEDC) calls this constructor out of line from an over-budget inline helper, so it counts as more than 4 statements (R5)
- `include/atn/D2A_TaskInstance.h` (4): removed by the linker
- `include/atn/ReleaseAssert_unk.h` (4): asserts of the debug build, empty in release. They give no code, but they count for the inlining budget of the compiler (docs/inlining.md): a function with enough of them makes its caller call its inl...
- `include/chr/ControlCdn.h` (4): removed by the linker
- `include/chr/ControlCdn.h` (4): removed by the linker
- `include/chr/control_appear_headers_unk.h` (4): headers read by chr/control_appear.cpp before its anonymous enum MOTION_ID. The compiler numbers the enum by the declarations before it (named parameters and inline bodies), and its number is in the R...
- `include/game/AimResult_unk.h` (4): result of a query (28 bytes: three -1 and four 0) that Em206EggMonster::fn_802C5F5C and LastCocoonImago::fn_8045EDEC build and never read: the original keeps the seven dead stores (0x802C5FD4-0x802C5F...
- `include/game/CharaTask.h` (4): updates the parts and the equipment; every caller passes a float in f1 (squared distance to the camera, or a constant) that this function never reads
- `include/game/Em005DoppelGanger.h` (4): removed by the linker (only its strings are left)
- `include/game/Em201ZanGurg.h` (4): removed by the linker (only its strings are left)
- `include/game/Em203GreaterDaemonRed.h` (4): removed by the linker (constants only)
- `include/game/Em203GreaterDaemonRed.h` (4): removed by the linker (constants only)
- `include/game/Em203GreaterDaemonRedMp.h` (4): removed by the linker (debug menu, strings only)
- `include/game/Em204Mulue.h` (4): "Collision" line of the data file of Em204BigMulue: a capsule between two nodes and its radius (scaled by the collision radius m5B0); names invented Empty asserts (debug build only, round count): the ...
- `include/game/Em305Vampire.h` (4): one inline level less than the generic elements, as for pointers (registers and slots of the capacity)
- `include/game/Em401_01_WhiteLeoPard.h` (4): removed by the linker (only its strings are left)
- `include/game/Em403WarLion.h` (4): removed by the linker (only its strings are left)
- `include/game/GameBgm.h` (4): the third argument (area) is not read; the only caller, GameTask::vf10, loads it in r6 (0x80368800)
- `include/game/GameChoiceWindow.h` (4): removed by the linker
- `include/game/GameChoiceWindow.h` (4): inlined in fn_803B5470, removed by the linker
- `include/game/GameEventScript.h` (4): the release asserts of the parents are evaluated (as AudioMap_unk::Destroy of atn/AudioDevice.cpp): they make the body big enough for the inliner to expand two levels
- `include/game/GameVoice.h` (4): stops the prepared voice if it is not `name` (inlined in fn_803E907C and the other players, removed by the linker; name invented)
- `include/game/GameVoice.h` (4): inlined in fn_803E836C, removed by the linker
- `include/game/GameVoice.h` (4): inlined, removed by the linker
- `include/game/ListGrowSize_unk.h` (4): step of the push_back that grows a list of pointers, for the lists of Em202ForestSpider and Em202MothersSpider: the number of elements of the new buffer is read once into a local, so the address of th...
- `include/game/NewCampPartsBase.h` (4): removed by the linker
- `include/game/NewCampPartsOption.h` (4): removed by the linker
- `include/game/NewCampPartsOption.h` (4): removed by the linker
- `include/game/PopupTask.h` (4): the wide string of the popups (as in game/NewCampPartsOption.h; the copy keeps the source pointer in a register: a local in the copy assignment)
- `include/game/ResHandle.h` (4): 36 empty asserts: the LastCocoonChrysalis constructor (0x80452710) calls this constructor out of line and is over the inline budget (docs/inlining.md, R3) with 35 or more; NewTitleTask's constructor (...
- `include/game/SpecialEnemyBase.h` (4): flag reference {global flag, index} of the special enemies, read from their data file by SpecialEnemyBase::fn_805A4980 (constructor -1, 0, as Em301LShade sets them). The empty asserts (debug build onl...
- `include/game/TransMtx_unk.h` (4): translation matrix by value (defined in game/BattleTask.cpp at 0x800F80A8; the other units that use it inline it and emit a weak copy the linker drops). Formerly copied in every unit (permuta-20261207...
- `include/gmk/SeTable.h` (4): LoadSeTableTask::vf0C (0x803EEEDC) calls this constructor out of line (0x803EEB38) and its parse helper is over the inline budget (docs/inlining.md, R3/R5): the original body was larger than these mem...
- `include/math/Vec.h` (5): grows the bounds (min, max) to contain p in one block: p is loaded once and compared against both (ps_sel/fsel). Bounds of the 8 projected corners of a box, 7 times in a row, at 0x80070138 (fn_8006FEB...
- `include/std/list.h` (4): through a pointer the holder stays in memory and its destructor is folded but left as dead code after the link, as in the original (0x80472F10)
- `include/std/stdexcept.h` (4): holds the pointer while the control block is allocated (released afterwards; its destructor survives as dead code in 0x8013A40C)
- `include/std/string.h` (4): two empty asserts: under R5 of docs/inlining.md the destructors of classes with two strings (boost::char_separator, the tokenizer) count as more than 4 statements in the original (called out of line i...
- `include/std/vector.h` (4): assertions of the MSL vector compiled out (they only count for the inlining budget)
- `include/std/vector.h` (4): the release-mode assertions of the copy only count for the inlining budget (R3): without them the copy constructors of Event::Path (0x8057DC38) and Event::Actor are cheaper than in the original, push_...
- `include/std/vector.h` (4): growth without the length checks; push_back computes it once for one element and drops the result (dead code that stays when push_back is inlined into a large function, CrowdManager 0x801EB188)
- `include/std/vector.h` (4): same as __recommend_unk, reading the capacity through capacity() (dead code of resize, 0x8032B314)
- `include/std/vector.h` (4): expand_by with the capacity already read by push_back (its growth is dead code; n is taken by reference, so it keeps a stack slot in some copies, MapPartsBase push_back<atn::AABB_unk>)
- `include/std/vector.h` (4): slow path of the push_back specializations of include/Event/EventVector_unk.h and src/Event/Manager.cpp (0x805428A8; Event/Manager fn_80481B9C calls expand_by 0x8049003C, construct 0x80482400 and real...
- `include/std/vector_object_unk.h` (4): push_back of std::vector for elements with a constructor or a destructor of their own (weak copies 0x802ACD3C, 0x802AD3D4, 0x801F19D0, 0x800DAD6C; inlined in the readers of Event/EventParser_unk.cpp, ...
- `include/std/vector_object_unk.h` (4): growth of the capacity for n more elements; dead code in push_back (it stays in the elements copied with the asm of math/Vec.h: 0x802AD3D4, ParseDUID_unk)
- `include/std/vector_vec3_unk.h` (4): asserts of the debug build, empty in release (they only count for the inline budget)
- `include/std/vector_vec3_unk.h` (4): std::vector<atn::Vector3>::push_back (weak copy 0x8032AC1C, first used by game/Em403WarLion.cpp and also called by Event/Manager, gmk/CharaPathMove and game/LastCocoonQuadruped). The release-mode asse...
- `src/AI/AI_archer_attack01.cpp` (4): frees a subtree; the release asserts of the parents are evaluated (as AudioMap_unk::Destroy of atn/AudioDevice.cpp: without them MWCC expands three levels)
- `src/Event/ActionActorPosition.cpp` (4): never read (dead test in the original)
- `src/Event/ActionActorPosition.cpp` (4): target and node read and unused (as in fn_80553A74): the original keeps the dead test of the parameter count for parameter 1
- `src/Event/ActionActorPosition.cpp` (4): instantiated here: its "basic_string: out_of_range" follows "pc107" in the pool (the linker drops the copy), as in atn/FileList.cpp
- `src/Event/ActionEffectPlay.cpp` (4): the length through an unsigned int local: strlen of the literal in r27, behind the literal (r25) (ActionSoundPlay::vf0C, 0x8055F81C-0x8055F82C)
- `src/Event/ActionEffectPlay.cpp` (4): slip of the original for d2.z (0x8055E92C writes 0.0f to d1.z again, nobody reads it)
- `src/Event/Channel.cpp` (4): the elements are destroyed one inline level below (register order of the destroy loop)
- `src/Event/Cut.cpp` (4): the elements are destroyed one inline level below (register order of the destroy loop)
- `src/Event/Cut.cpp` (4): the elements are destroyed one inline level below (register order of the destroy loop)
- `src/Event/Cut.cpp` (4): the elements are destroyed one inline level below (register order of the destroy loop)
- `src/Event/DebugInfo_unk.cpp` (4): clear of the columns: the pointer is declared first and used through a reference (registers of the weak copy Event::DebugInfoTable_unk::fn_8022492C)
- `src/Event/DebugInfo_unk.cpp` (4): the assignment path returns early and the reallocation follows the if (the original lays out the assignment path between the growth and the reallocation); the growth reads the capacity again and takes...
- `src/Event/DebugInfo_unk.cpp` (4): the copy takes the range of the source through two accessors (weak copy 0x802212C4); the new storage is stored through a reference (registers of its inlined copies in 0x80220168 and 0x80220AE4)
- `src/Event/DebugInfo_unk.cpp` (4): a function without callers here that the linker drops (its first user of "" is unknown): it puts the "" after "vector length error" in @stringBase0, before the strings of the pages, as in the original...
- `src/Event/DebugInfo_unk.cpp` (4): attribute of the action by name (weak copy 0x802245C0; C name: the method name is unknown). The empty assertions put fn_80224184 over the inlining budget (R3: the original calls every inline there)
- `src/Event/DialogHead.cpp` (4): the original keeps the dead `lwz m524; cmpwi` of a first choice of the mode, overwritten below (dead stores, approved 2026-12-12)
- `src/Event/DialogHead.cpp` (4): instantiated right after its first use, as in atn/FileUtil_unk: its "basic_string: out_of_range" follows the strings of fn_80227A94 in the pool (the linker drops the copy)
- `src/Event/EventParser_unk.cpp` (4): copy of the vectors of Event::PathSpline_unk (as in Event/Sequence.cpp, 0x805455CC), with the ranges of Event/CopyRange_unk.h
- `src/Event/Manager.cpp` (4): expand_by: its growth is dead code
- `src/Event/Manager.cpp` (4): destroy of the columns of the debug tables (the count of the columns behind the registers of the strings: 0x8047E118 in ~Manager)
- `src/Event/Manager.cpp` (4): the light settings keep the push_back of std/vector.h before the change of the capacity read: their slow path stays out of line (Event::fn_80481B9C calls expand_by 0x8049003C, construct 0x80482400 and...
- `src/Event/Manager.cpp` (4): push_back of the color matrices of fn_80484088 (0x80484210): the pieces of std/vector_object_unk.h with the size read directly in the test (it stays in r0 and the buffer &buf in r31, as in the origina...
- `src/Event/Manager.cpp` (4): insertion of a curve in the buffer of a full vector, field by field: the zero of the three pointers is loaded after the size (0x8048B26C lwz r0, 0x8048B270 li r4): one of them goes through a local of ...
- `src/Event/Manager.cpp` (4): address of a light setting kept in a local of an enum type, which the optimizer does not propagate: the address goes behind the hash, the index and the configuration (r8 at 0x8048F240). Name invented.
- `src/Event/Manager.cpp` (4): reallocation of the light settings (weak copy 0x80490098): the address of the capacity kept by reference and the growth of __vec_grow_sel_unk written in place (registers of the buffer constructor)
- `src/Event/Node.cpp` (4): resize of the attributes of an action (Event::Action::fn_805377F0, 0x805377F0), specialized here because the new elements are {0x28, 0} (0x80537910: li 40; the header leaves ActionParam_unk without a ...
- `src/Event/Node.cpp` (4): expand_by of MSL (its growth is dead code)
- `src/Event/Path.cpp` (4): copies of the vectors of Event::Path (0x80113128), with the ranges of Event/CopyRange_unk.h
- `src/Event/Path.cpp` (4): the ends of the range are read again for the count (0x80113274: the end in r31, in front of the start in r30; with one read it takes r25)
- `src/Event/Path.cpp` (4): never called (the linker removes it): the weak copies of GetTarget_unk and SetTarget_unk (0x80112958, 0x80112960) come out behind fn_80112918, so a function that used them was here. Name and body inve...
- `src/Event/Puppeteer_CharaTask.cpp` (4): never called (the linker removes it): its direct uses make reserve and do_replace come out behind ~basic_string and in front of ~__vec_split_unk<int> (0x80013D60-0x800142C4). Name invented.
- `src/Event/Puppeteer_CharaTask.cpp` (4): loaded data of the first level of the model (weak copy 0x8000DD04) The empty asserts put the callers that keep it out of line over the inline budget, as in the original (Event::Actor::fn_8000DB24 and ...
- `src/Event/Puppeteer_CharaTask.cpp` (4): never called (the linker removes it): first use of `+=` (weak copy 0x80012C88, behind fn_80012AC4). Name invented.
- `src/Event/Section.cpp` (4): the elements are destroyed one inline level below (register order of the destroy loop)
- `src/Event/Sequence.cpp` (4): copy of the vectors of Event::PathSpline_unk (0x805437E4), with the ranges of Event/CopyRange_unk.h
- `src/Event/Sequence.cpp` (4): the end of the range goes through an inline function, as end() of MSL, and is read again for the count: in the copy of Event::ActorAnim_unk (0x80543C00) it takes its register (r26, 0x80543E58) behind ...
- `src/Event/Sequence.cpp` (4): copy of the points of a curve (0x80542684): the ends of the range go through inline functions, as begin() and end() of MSL, and the start is read again for the count: it takes its register (r30, 0x805...
- `src/Event/Sequence.cpp` (4): never called (the linker removes it): storage of the lists of the sequence; the messages of std::vector<T>::__allocate of the lists of data are in the .data of this file in the original (0x80794480-0x...
- `src/Event/Sequence.cpp` (4): copy of a list of equipment (0x80544294): the count is taken from the words, the bytes to move from the pointers and the new size from the bytes: the difference is computed again for memmove (0x805443...
- `src/Event/Sequence.cpp` (4): enum type: the optimizer does not propagate a local of it
- `src/Event/Sequence.cpp` (4): the start index in an enum: the first entry in r20 (0x80542EF0) and the buffer in r15 (0x80542ECC)
- `src/Event/Sequence.cpp` (4): the assertions only count for the inlining budget: Sequence::fn_8054204C calls this function
- `src/Event/Sequence.cpp` (4): never called (the linker removes it): makes room for `n` more paths; it emits here the weak copies of the reallocation of vector<Path> that the original keeps in this file (0x80544748, 0x80545290, 0x8...
- `src/Event/Sequence.cpp` (4): never called (the linker removes it): see AllocLists_unk
- `src/MP/MpRewardTable_unk.cpp` (4): the list of a category by its offset in bytes. An enum local is not propagated by the optimizer: with four of them the address is not shared by the whole push_back in the loop of fn_80506D94, as in th...
- `src/MP/MpRewardTable_unk.cpp` (4): table->mCategories[category].push_back(e) written out (see ListOffset_unk): o1 for the tests, o2 for the capacity and the size at the end, o3 for the size copied, o4 for the data. `first` and `cur` ar...
- `src/atn/BoneCalc_unk.cpp` (4): the original keeps the result of empty() in a register before each test of the callbacks (cntlzw; srwi. at 0x8009AA84, 0x8009AB24 and the four tests of fn_8009ADA4; every other unit with a boost::func...
- `src/atn/ColliTest_unk.cpp` (4): a plain function that the compiler expands in its callers and the linker drops: its constant goes in .sdata2 (0x80880950) before the 1e-5f of fn_80051684, which does not load it (name invented)
- `src/atn/CompositeIntensityTintMulti.cpp` (4): asserts of the debug build, empty in release: they only count for the inline budget (with them vf14 goes over it and calls every inline out of line, as the original; about 80 are needed)
- `src/atn/D2A_Data.cpp` (4): function of this file removed by the linker (nothing calls it; name invented). Trace in the original: the two "" of D2A_Buffer_unk<D2A_Track_unk>::Alloc are at 0x8087DAD0, just before the literals of ...
- `src/atn/D2A_Message.cpp` (4): instantiated here: its "basic_string: out_of_range" goes before the other messages of basic_string in the pool (the linker drops the copy), as in atn/FileList.cpp
- `src/atn/D2A_Message.cpp` (4): std::vector<std::wstring>::reserve. The size in an enum: the original gives the address of the list r28 (0x801F2C1C), before the count (r17, 0x801F2C54); with an integer the size is propagated and the...
- `src/atn/D2A_MessageTable_unk.cpp` (4): push_back of the lines (std/vector_object_unk.h) that moves the old ones as raw bytes, with the size in bytes in a local of its own (r22 at 0x801F3B64)
- `src/atn/D2A_MessageTable_unk.cpp` (4): instantiated here: "basic_string::reserve length_error" goes before the messages of do_replace in the pool (the linker drops the copy)
- `src/atn/D2A_Reference.cpp` (4): function of this file removed by the linker (nothing calls it; name invented). Trace in the original: the two "" of D2A_Buffer_unk<unsigned int>::Alloc are at 0x8087DAF8, between the .sdata of atn/D2A...
- `src/atn/D2A_Task.cpp` (4): removed by the linker (its format L"%f\0" is left in the wide string pool)
- `src/atn/D2A_TaskInstanceBase_64_8.cpp` (4): only <8, 2> has it; removed by the linker (its format L"%f\0" is left in the wide string pool). An explicit specialization is not forced into the link as an explicit instantiation is
- `src/atn/D2A_Texture.cpp` (4): instantiated here: its "basic_string: out_of_range" goes before the other messages of basic_string in the pool (the linker drops the copy), as in atn/FileList.cpp
- `src/atn/EffectDesc_unk.cpp` (4): a flag that nobody reads, written through a reference: the original loads instance_ again at 0x80234D7C (lwz r3, instance_ after li r28, 1) although it is still in r3; ~35 natural forms share the load
- `src/atn/EffectDesc_unk.cpp` (4): empties the sort lists; a plain function, inlined in fn_802368B0 (the linker drops the copy): its 999999.0f and -999999.0f are in the pool before the constants of fn_80235BF8; name invented
- `src/atn/EffectManager.cpp` (4): dead function (the linker removed it): what is left of the debug dump of the loaded .efp files, a CSV written through an ostream: its strings are in the pool behind "ef_mr" (0x807430CF), and the copie...
- `src/atn/EfpHandle_unk.cpp` (4): its two words stay on the stack, 0x802373B4 and 0x8023740C, although nobody reads them).
- `src/atn/FileUtil_unk.cpp` (4): squared distance between a pixel and a color of the palette (name invented). A plain function (not `static inline`): it is inlined everywhere and the linker drops its copy, but MWCC schedules the firs...
- `src/atn/Font_unk.cpp` (4): the two tables are filled in a loop of two passes: MWCC unrolls it and leaves the dead tests and stores of the original after the first store (sthx; b; blt; sth; b; sthx; b, 0x8006F6F0-0x8006F708)
- `src/atn/GraphicsDevice.cpp` (4): the device kept in a one field struct and the texture set as in fn_800763C0. In the original the device is loaded before the null test, takes r0 (its value has the priority of a temporary, not of a pa...
- `src/atn/LayerOcclusionCPU.cpp` (4): function without callers that the linker removes: in the original the .sdata2 of the file starts with 0.5f, 255.0f, 0.0f, 1.0f (before the constants of the constructor), the constants of a color conve...
- `src/atn/LayerOcclusionCPU.cpp` (5): larger of two depths; name invented. asm: `fsel f1,f1,f31,f2` writes its first argument with no frsp behind, and __fsel returns a double (0x800B5528)
- `src/atn/LayerOcclusionCPU.cpp` (5): the original keeps the zeros in .sdata, which MWCC only does with explicit_zero_data (approved exception, only around the zero definitions; without it they go to .sbss)
- `src/atn/LensFlare.cpp` (4): half size of the sun quad (name invented). An ordinary function, inlined in fn_80078938 and removed by the linker: its constant is in the pool (0x80880AF0) before those of fn_8007786C
- `src/atn/LensFlare.cpp` (4): draws the elements along the line from the screen center to the sun (`alpha`: their opacity); the quad of the sun itself is built but not drawn (dead code of the original)
- `src/atn/LoadManager_unk.cpp` (4): normal member function autoinlined in its two callers; its out-of-line copy is not in the DOL (removed by the linker) but it must come first: its "" literals open the file pool ("" before ".pk", 0x807...
- `src/atn/LoadManager_unk.cpp` (4): position of an iterator in an enum. The original loads the position twice from the stack (0x8046BFBC in r3 for the erase, 0x8046BFC0 in r5 for the request): MWCC joins both loads unless one of them go...
- `src/atn/Loader.cpp` (4): hash of a path as an enum: the original keeps the hash of the visited element in a variable of its own (r4, 0x8046DFB0) and gives the end of the search the first register (r0, 0x8046DF94); an unsigned...
- `src/atn/MaterialParser_unk.cpp` (4): values of Lighting (m4C): "OFF", "ON" or another text. An enum: MWCC keeps the branch of 2 : 3 (0x8007E1E4)
- `src/atn/MaterialParser_unk.cpp` (4): stage of a texture animation. The id is kept in a one field struct: in the original it takes r0 and the id of each stage r4, that is, it is assigned after all the temporaries of the search
- `src/atn/Model.cpp` (4): empty asserts of the release build (they keep fn_80091684 and fn_80095300 over the inline budget, as in the original); name invented
- `src/atn/Model.cpp` (4): view matrix of the camera (through the reflection matrix of the scene for the mirrored models in the reflection pass) and update of the skinning matrices with it; name invented. A plain function (expa...
- `src/atn/Model.cpp` (5): matrix copy storing the last pair first (0x80091A90). Assembly, only here: no C form gives this store order (the scheduler keeps the order of the asm stores)
- `src/atn/Model.cpp` (4): debug code without callers that the linker removes: in the original its strings stay in the pool between "LOD Node..." and "eye_L" (0x1A6-0x24C of @stringBase0: a range check of std::string, the names...
- `src/atn/Model.cpp` (4): the last strings of the pool of the original (after "spine") are the range checks of std::map and std::string instantiations that the linker removes; written as one function without callers. Name and ...
- `src/atn/Model.cpp` (4): the last object of .data of the original (0x80778910) is the literal of std::vector<std::string>::__allocate and no function left in the unit uses it: the linker removed its user. Name and body invent...
- `src/atn/ModelDraw_unk.cpp` (5): paired-single cuantizado a mano (GQR6), ejemplo 0x8009C05C; excepcion aprobada 2026-10-22 Fixed registers f2-f9 as in the original (the compiler keeps its temporaries out of them).
- `src/atn/NetManager.cpp` (4): function removed by the linker; it explains the "" of the string pool after " and "
- `src/atn/PBoneBasic.cpp` (4): not used by the original either: it keeps the three dead stores
- `src/atn/PacketPack.cpp` (4): buffer of the player slots: zeroed by member initializers (the original passes `&buf` again to every helper of resize, 0x804D7FC0-0x804D7FFC, instead of keeping it in a register), and freed without a ...
- `src/atn/PacketPack.cpp` (4): resize of the player slots (weak copy 0x804D6688, called by MP::Manager2::vf10): the new slots are copies of default constructed ones; the reallocation calls the helpers of __vec_pp_unk (out of line i...
- `src/atn/PacketPack.cpp` (4): two voices that nothing uses (the linker removed the pointers from .sdata; their names stay in .rodata, 0x80759AF0 and 0x80759B00)
- `src/atn/PacketPack.cpp` (4): field of the game mode (0 with no mode, "9" off line). Not inline: inlined by MWCC (auto inline) in fn_804DC114, fn_804DC450 and fn_804DC684, and its own copy removed by the linker; its "9" goes to @s...
- `src/atn/PacketPack.cpp` (4): debug text in two lines, without calls (the linker removes it). The pool of the original has 16.0f and 15.0f (0x80887604, 0x80887608) between the constants of fn_804DE884 and those of fn_804EAA84, whi...
- `src/atn/PacketPack.cpp` (4): the buffer of the reallocation is allocated by the member of vector, as for pointers and numbers, and the old entries are moved by the loop itself, without the dispatch of the generic member (0x804E9C...
- `src/atn/ParseTree.cpp` (4): function of this file removed by the linker (nothing calls it; name invented): compiles a tree into the buffer that fn_800A6E8C takes. Trace in the original: the two "" of D2A_Buffer_unk<unsigned char...
- `src/atn/PostFxColorMatrix.cpp` (5): clamp limits (0.0f, 1.0f) of the time and of the four components, kept as globals in .sdata. The original keeps the zeros in .sdata, which MWCC only does with explicit_zero_data (approved exception, o...
- `src/atn/PostFxRain.cpp` (4): the dead store after __construct_new_array is the folded else branch of Alloc_unk; the clearing loop is written here, not as an inline method of PostFxRainDrops_unk (that swaps its registers)
- `src/atn/RenderSystem_unk.cpp` (4): empty asserts (the original has all its candidates inlined: it needs about 12 more statements of its own to fit in the inlining budget)
- `src/atn/SequenceHolder.cpp` (4): not static and before its caller, so that its literal comes first in the pool; auto-inlined into fn_800C3990 and the out-of-line copy is removed by the linker (approved exception 2026-11-20)
- `src/atn/SequenceHolder.cpp` (4): end of the range in a struct of one field: the end is allocated before the words of the member pointer (0x800C3ED4: add r31, r27, r0; member pointer in r28-r30)
- `src/atn/ShaderManager_unk.cpp` (4): loads the shader files [i, end) and builds their shaders (name invented; removed by the linker once inlined). The counter is the parameter: the original gives it a register after those of the push_bac...
- `src/atn/ShaderManager_unk.cpp` (4): one LOD list per shader (name invented; removed by the linker once inlined)
- `src/atn/SmallAllocator_8.cpp` (4): start of the arena in a struct of one field (r28, 0x80082CD0)
- `src/atn/SmallAllocator_8.cpp` (4): addresses kept as an enum, which the optimizer does not propagate: the address goes to r4 before the heap goes to r3 (0x80082CF0, 0x80082D44)
- `src/atn/SmallAllocator_8.cpp` (4): size of MEM2, enum written through a reference (r26, 0x80082D10)
- `src/atn/SoftKeyboardBase_wchar_t_0.cpp` (4): function removed by the linker. The weak copies of boost::function0<void>::operator safe_bool and ~function<void()> are placed between fn_800C6190 and the template members, so a function of the file u...
- `src/atn/Sound3dListener.cpp` (4): function of this file removed by the linker (nothing calls it; name invented). Trace in the original: 8 zero bytes after @stringBase0 (0x8073416C, 0x14 bytes) that no unit reads: a "" at the end of th...
- `src/atn/Task.cpp` (4): release assert of the original (the expression is evaluated, the result is ignored). As a statement (`if`) and not as an `&&` expression: the expression form is bigger for the inliner and the recursiv...
- `src/atn/TextParser_unk.cpp` (4): MSL <sstream> output string stream (only used by the function that the linker removed)
- `src/atn/TextParser_unk.cpp` (4): XML writer that the linker removed (its strings start the pool of the unit, lbl_80735164; it uses the first copy of the unit, setstate 0x800E0A64)
- `src/atn/TextParser_unk.cpp` (4): another function of the XML writer that the linker removed (it leaves the copy constructor of std::string, 0x800E19AC, here)
- `src/atn/TextureComposite.cpp` (4): block counter in a struct of one field: the original gives it r7, before the terms of the destination (r8 and r9, 0x800D6CF8); a plain local goes in r29 or r30
- `src/atn/TextureComposite.cpp` (4): not inline; every use is auto-inlined and the out-of-line copy is removed by the linker, but its 255.0f stays first in .sdata2 (before the 0.25f of MaskIntensitySingle::vf0C)
- `src/atn/ptr_string_base_char_0.cpp` (4): std::pair<iterator, bool> of insert (the bool bound to a const reference: true and false are read from .sdata, 0x8021F904). With a destructor: the original keeps the stores of the result, which nobody...
- `src/atn/ptr_string_base_char_0.cpp` (4): a struct of one field (with a plain local the two registers are swapped)
- `src/atn/ptr_string_base_wchar_t_0.cpp` (4): never called, so the linker removed it; it explains why the weak destructor of ptr_string_base comes before the constructor (0x8020C07C)
- `src/chr/CharaEquip_unk.cpp` (4): instantiated here: its "basic_string: out_of_range" follows the strings of fn_80565568 in the pool (the linker drops the copy), as in atn/FileList.cpp
- `src/chr/ControlAttackBase.cpp` (4): attack level of the status (m94 / 100) in a value type of one field (the original keeps the quotient in its own variable; names invented)
- `src/chr/ControlAttackBase.cpp` (4): Bullet::GetShot_unk with its four words read into locals of an enum type, declared from the last to the first (names invented). The original numbers them backwards: r0, r4, r5, r6 for m60, m64, m68, m...
- `src/chr/ControlAttackBase.cpp` (4): copy that the original never reads (its stores are in the asm)
- `src/chr/ControlCdnStone.cpp` (4): function removed by the linker (no reference in the DOL): its constants 150.0f and 450.0f (time of the dizziness, as in the ControlCdnPiyo ctor) stay first in .sdata2. Name and body invented.
- `src/chr/ControlStickByQuark.cpp` (5): start yaw of the climb (a zero float in .sdata in the original, only read here); MWCC only keeps it in .sdata with explicit_zero_data (approved exception, only around the zero definition; without it t...
- `src/chr/ControlStickByQuark.cpp` (4): asserts of the debug build, empty in release: they only count for the inline budget (with them ControlReflectLaser::vf0C goes over it and calls every inline out of line, as the original)
- `src/chr/ControlStickByQuark.cpp` (4): local that nobody reads: its constant (0x8088210C) goes before those of the rest of the function (4.0f, 0.02f and -0.05f, 0x80882110-0x80882118), but the code loads it after them (0x8019FFC4)
- `src/db/SpText_unk.cpp` (4): function without calls removed by the linker (name and body invented). MWCC schedules the first function it emits in a file differently: fn_8021B060 is not the first one of the original file
- `src/game/AreaEffConfig.cpp` (4): the new size of the buffer is a value kept from before the swaps, in a struct of one field: the original loads the 0 into r4 before the three swaps (0x80042624) and stores it once, at the end (0x80042...
- `src/game/AreaEffConfig.cpp` (4): not called (the linker drops it): the original has the weak copies of the assignment of the color (0x80042108) and of c_str() (0x8004212C) in front of the ones of the vectors, so an inline function in...
- `src/game/ArenaTask.cpp` (4): function of this file removed by the linker (nothing calls it; name invented). Trace in the original: 8 zero bytes after @wstringBase0 (0x80777390, 0x10 bytes) that no unit reads: a L"" at the end of ...
- `src/game/BattleTask.cpp` (4): hate left after a step, and scale of the effect of a stunned character. Normal functions always inlined (the linker dropped them): their 0.8f and 5.0f are here in .sdata2 (0x80881598); names invented
- `src/game/BattleTask.cpp` (4): index of the splash effect in mSplashEfp; an enum, since MWCC turns the 0/1 of an int into mfcr and the original branches (li 0; b; li 1); names invented
- `src/game/Bullet.cpp` (4): over the inline budget as the original (empty asserts in Translate_unk), with the flag tests written out (the original does not call HasFlag_unk)
- `src/game/Bullet.cpp` (4): asserts of the debug build, empty in release: they only count for the inline budget (with them Bullet::fn_8010F4BC goes over it and calls its helpers out of line, as the original)
- `src/game/CampSaveLoad.cpp` (4): instantiated here: its "basic_string: out_of_range" goes before the other messages of basic_string in the pool (the linker drops the copy), as in atn/FileList.cpp
- `src/game/CharaTask.cpp` (4): the two heights of fn_80145334 (rising, and cut at a height); plain functions, inlined there (the linker drops the copies): their 50.0f and 60.0f are in the pool before the constants of fn_80144F4C; n...
- `src/game/CharaTask.cpp` (4): collision result that fn_8014C540 declares and never reads (name invented); the original still stores its zeros (stw r0 at 1060, 1064, 1068 and 1072(r1), 0x14CC-0x14E0) and its frame is 0x50 bytes lar...
- `src/game/CharaTask.cpp` (4): no caller is left in the game (removed by the linker); it is what emits the weak copy of ControlBase::vf20 at this position. Name invented.
- `src/game/CharaTask.cpp` (4): distance of a nearest search that nobody reads: the 1e16f of this local is in the pool (0x80881B3C) between the two dot product limits of this function (0x80881B38 and 0x80881B40)
- `src/game/ChaseManager.cpp` (4): the state in a local of the enum (0 goes to r0 and 1 to r4 here, the other way round in fn_80182874 and fn_801826E0: 0x80183970)
- `src/game/ColliAttrManager.cpp` (4): name of the effect in a struct of one field (its address is computed from r3, the value just returned, before mEntries is read, and mEff[0] is read again from data: 0x80184030, 0x80184054)
- `src/game/CosEditBase.cpp` (4): allocation of a piece of equipment for fn_801CEA98 (name invented). Not static: MWCC emits it here, so the "" of new opens the string pool as in the original, and inlines it into its caller (the linke...
- `src/game/CosEditBase.cpp` (4): the parameter `a` (not read) is reused for the inventory index (registers of the original)
- `src/game/CosEditItemList_unk.cpp` (4): equipment of a member; name invented (not static: the original emits the copies of GetEquip_unk and Order at the start of the file, 0x801D80A0; the linker drops this one)
- `src/game/CosEditItemList_unk.cpp` (4): release asserts (empty). The original is over the inlining budget (R3) in the sorts with the two predicates in the anonymous namespace below and in fn_801E07A4 (their iterator operators, vector access...
- `src/game/CosEditItemList_unk.cpp` (4): equips the equipment entry on the member (a: puts the old one back in the inventory, b: takes the new one out); a full-body piece also fills the second slot, and taking one off puts the preferred free...
- `src/game/CosEditItemList_unk.cpp` (4): builds the weapon list of the hand for the member: the weapons worn by the party (mB58, enabled when both can swap them), then the free weapons of the inventory that the member can hold (one entry per...
- `src/game/CosEditPalette_unk.cpp` (4): the slot and the list data in structs of one field: the original of 0x801D6AB0 gives r31, r30 and r29 to the slot, the list data and the level in that order; with plain locals the data loses to the le...
- `src/game/CosEditProtector.cpp` (4): reset as boost::scoped_array does it: the old array goes to a temporary pointer that deletes it at the end (0x801D0284: the old pointer in r0, moved to r3 for __destroy_new_array). Specialized for the...
- `src/game/CosEditProtector.cpp` (4): matrix that nobody reads. The original keeps its twelve stores split by component (0.0f at 0x10C, 0x138, 0x164, 0x190, 0x1B8, 0x1E4, 0x210, 0x23C, 0x364; 1.0f at 0x290, 0x2AC, 0x2C8: one slot of 0x30 ...
- `src/game/CrowdSimulation.cpp` (4): the reader of the crowd file was removed by the linker (unreferenced); only its message is left in @stringBase0, after the "" of fn_801EB93C. Reconstructed minimally so that the pool keeps its layout ...
- `src/game/Em001Necromancer.cpp` (4): small task flag helpers (weak copies 0x80244CA0, 0x80244CBC first used by vf0C). The empty asserts (debug build only) count against the inline budget of vf0C.
- `src/game/Em002_01BlackSkelton.cpp` (4): words read into locals of an enum type (names invented): m14A8 in r6 and the number of m14BC in r9, loaded before the stores of the block (0x80247854, 0x80247864); integers are propagated and the four...
- `src/game/Em101LittleZesya.cpp` (4): empty release assert (the original functions are not auto-inlined)
- `src/game/Em101LittleZesya.cpp` (4): the state functions are not inlined here in the original; with -ipa file ours were, until each got empty release asserts (ASSERT_UNK) that push it over the auto-inline threshold
- `src/game/Em101LittleZesya.cpp` (4): below half HP (used by vf40, which takes it inline; the linker drops this copy). A normal function defined here: its 0.5f goes in .sdata2 (0x44) before the constants of fn_8025EAE4, and vf40 is the on...
- `src/game/Em201ZanGurg.cpp` (4): debug menu of the enemy; removed by the linker, only its strings are left in the pool (after "rightwepoint"). The group name "em305" is the one in the pool.
- `src/game/Em201ZanGurgFinal.cpp` (4): asserts of the debug build, empty in release: they only count for the inline budget (with them vf10 goes over it and calls every helper out of line, as the original; about 1200 are needed)
- `src/game/Em202ForestSpider.cpp` (4): asserts of the debug build, empty in release: with them fn_80279280 goes over the inline budget as the original (docs/inlining.md R3)
- `src/game/Em202_01_BSpider.cpp` (4): dead function (no caller; the linker drops it). In the original the int -> float constant (0x80744938) goes in .rodata between the 90.0 of vf3C and the 2 pi of fn_802714B0 (0x80744940), and no functio...
- `src/game/Em203GreaterDaemon.cpp` (4): the empty asserts (release build) only count for the inline budget: with them fn_8028CB38 goes over it and calls every inline out of line, as the original (about 130-150 are needed; the original had s...
- `src/game/Em203GreaterDaemon.cpp` (4): the empty asserts only count for the inline budget of fn_8028B47C (the original calls all its inline functions out of line, docs/inlining.md R3)
- `src/game/Em203GreaterDaemon.cpp` (4): over the inline budget (asserts of fn_800E0AB0): every inline is called out of line, so the hit point ratio is written out (HpRate_unk would be called)
- `src/game/Em203GreaterDaemon.cpp` (4): state 10 (breath: sweeps the flames from the neck while the motion runs) over the inline budget as the original (empty asserts in fn_8028CFB8): every inline is called out of line
- `src/game/Em203GreaterDaemon.cpp` (4): not read in the original either: it has its three dead stores (0x8028D45C: 0.0f at 0xB0, 0x8028D468: 0.0f at 0x14, 0x8028D46C: 400.0f / frames at 0x24 of the stack)
- `src/game/Em203GreaterDaemon.cpp` (4): dead function (the linker removed it) with the strings of the debug menu, the last ones of the pool (0x807456B9)
- `src/game/Em203GreaterDaemonRed.cpp` (4): local that nobody reads (numbers of the array and the offset, r28/r29)
- `src/game/Em203GreaterDaemonRed.cpp` (4): function removed by the linker (no reference in the DOL): its constants 4.0f and 2.0f stay in .sdata2 between those of vf64 and fn_80296268. Name and body invented.
- `src/game/Em203GreaterDaemonRed.cpp` (4): function removed by the linker (no reference in the DOL): its constant 100.0f stays in .sdata2 between those of vfE4 and vfE0. Name and body invented.
- `src/game/Em203GreaterDaemonRed.cpp` (4): dead function (the linker removed it) with the strings of the debug menu, the last ones of the pool
- `src/game/Em203GreaterDaemonRedMp.cpp` (4): the empty asserts only count for the inline budget of fn_802A3D80 (the original calls every inline function out of line there, docs/inlining.md R3)
- `src/game/Em203GreaterDaemonRedMp.cpp` (4): over the inline budget in the original (R3 of docs/inlining.md: every helper, push_back, CanAct_unk, GetTrans_unk, DegToRad_unk... is called with bl): the asserts of fn_802A4120 put it there
- `src/game/Em203GreaterDaemonRedMp.cpp` (4): dead function (the linker removed it) with the strings of the debug menu, the last ones of the pool (0x80745D25)
- `src/game/Em204BigMulue.cpp` (4): the destroy loop of the spheres with the size in a local, as the strings of gmk/CharaPathMove.cpp: its count opens r27 (0x802B22C8) before the vector of the capsules takes its registers (r27, r28 and ...
- `src/game/Em204BigMulue.cpp` (4): shot at `to` from the hips (name invented) The two addresses of the shot go through locals of an enum type: the compiler propagates pointers, structs of one field and references, and then `&dir` and `...
- `src/game/Em204BigMulue.cpp` (4): instantiated here: "basic_string::reserve length_error" goes before the messages of do_replace in the pool (the linker drops the copy)
- `src/game/Em206CocoonMp.cpp` (4): asserts of the debug build, empty in release: with them vf104 goes over the inline budget as the original (docs/inlining.md R3)
- `src/game/Em309GhoulSimple.cpp` (4): empty release asserts (rule of the autoinline threshold, as in game/Em309Ghoul.cpp): without them vf108 is over the inlining budget and every helper is called
- `src/game/Em310Gargoyle.cpp` (4): empty release asserts (rule of the autoinline threshold, as WARLION_ASSERT_UNK in game/Em403WarLion.cpp). The original calls every inline helper of fn_8030C490 out of line, so it is over the inline bu...
- `src/game/Em315Coffin.cpp` (5): the original keeps the zero in .sdata, which MWCC only does with explicit_zero_data (approved exception, only around the zero definition; without it the variable goes to .sbss).
- `src/game/Em316LaserSphere.cpp` (5): the original keeps the zero in .sdata, which MWCC only does with explicit_zero_data (approved exception, only around the zero definition; without it the variable goes to .sbss).
- `src/game/Em316LaserSphere.cpp` (4): asserts of the debug build, empty in release: they only count for the inline budget (with them vf10 goes over it and calls fn_80316E38, fn_80316F74, fn_80316F9C... out of line, as the original)
- `src/game/Em316LaserSphere.cpp` (4): over the inlining budget as the original (the empty asserts of fn_80316F74): it calls fn_80266154, fn_80316E38, fn_80316F74, fn_80316F9C, ToGX, fn_8000DD98 and the constructors of the color and of boo...
- `src/game/Em316LaserSphere.cpp` (4): turns towards "spine1" of the target. `zero` is not read in the original either: it has its three dead stores of 0.0f (0x8031876C at 0x98, 0x8031877C at 0xC and 0x80318784 at 0x1C of the stack) and it...
- `src/game/Em316LaserSphere.cpp` (4): asserts of the debug build, empty in release: with them fn_8031958C goes over the inline budget and calls everything out of line as the original (see SPHERE_ASSERT_UNK)
- `src/game/Em316LaserSphere.cpp` (4): release-mode assertions of the engine: they only count for the inline budget (docs/inlining.md R5: DodgeSide_unk is over it, so it calls fn_80318648 and ToRotation_unk while fn_8031A670 inlines fn_803...
- `src/game/Em316LastLaser.cpp` (4): a number of points (name invented). An enum: the copy of an integer is propagated by the compiler
- `src/game/Em316LastLaser.cpp` (4): iterator of the trail passed to erase(): a struct of one field (the original reads mData into r4 at 0x8031C48C and computes `it + 1` after the end: the copy of the iterator is not propagated); name in...
- `src/game/Em316LastLaser.cpp` (4): asserts of the debug build, empty in release: with them fn_8031D350 and LaserTrace::fn_8031E8BC go over the inline budget as the original (docs/inlining.md R3)
- `src/game/Em401_01_WhiteLeoPard.cpp` (4): debug menu of the enemy; removed by the linker, only its strings are left in the pool (after "tale"), as Em403WarLion::fn_DebugMenu_unk. The calls and the ranges are guesses.
- `src/game/Em403WarLion.cpp` (4): debug menu of the enemy; removed by the linker, only its strings are left in the pool (after "waist"), as Em201ZanGurg::fn_DebugMenu_unk. The member is a guess.
- `src/game/EnemyQuarkFirst.cpp` (4): plain functions, as QuarkLerpAngle_unk above (the linker drops them): their constants come in the original .sdata2 before those of vf100, which inlines them
- `src/game/EnemyQuarkSecond.cpp` (4): asserts of the debug build, empty in release: with them fn_8033A7A0 goes over the inline budget and calls everything out of line as the original (docs/inlining.md R3)
- `src/game/EnemyQuarkSecond.cpp` (4): over the inline budget as the original (fn_8000D9E8, the Vector3 copy and operator-, fn_801C3910, fn_800E0AA8 and fn_8028B74C are called out of line): asserts of fn_800E0AA8
- `src/game/EnemyQuarkSecond.cpp` (4): same as the generic one for pointers with the number of bytes in a local: registers of the size (r18) and of the old storage (r17) of the push_back of fn_803405C0 (0x80340A50-0x80340AA8)
- `src/game/EnemyQuarkStand.cpp` (4): dead function (no caller; the linker drops it). In the original the int -> float constant (0x8074A8D8) goes in .rodata before the 2 pi of fn_80348568 (0x8074A8E0), and no function left before that one...
- `src/game/EnemyTasha.cpp` (4): radians to degrees (name invented; not static: the constant is before those of vf40 in the original pool, so the helper was defined here; the linker drops its copy)
- `src/game/EnvSeBase.cpp` (4): constructor from a literal with the string in a local: the address of the delimiters of the separator (a member of a temporary) stays in a saved register across strlen and reserve (r16, 0x80361560-0x8...
- `src/game/GameCamera_unk.cpp` (4): function without calls that the linker removed: the weak copy of the copy constructor (0x8037E964) goes after fn_8037E89C, which does not use it (name invented)
- `src/game/GameChoiceWindow.cpp` (4): creates the window, as fn_803B5470 and fn_803B612C for the other windows; unused, so removed by the linker (not in the DOL), but its literal is the first one of @stringBase0
- `src/game/GameChoiceWindow.cpp` (4): font size of the choices, in a normal function that the linker removed: its 13.0f (0x80885C38) goes before the 100000.0f (0x80885C3C) of its only user, which loads them the other way round (name inven...
- `src/game/GameConfig_unk.cpp` (4): also inlined in fn_80186520; the out-of-line copy is unused (the linker drops it), but its strings come before the ones of fn_80185AD4 in the pool
- `src/game/GameOverTask.cpp` (4): the damage fields are set zoom, colour, enabled (order of the dead stores of the original); the bloom goes through the render config itself and the colour matrix is switched off after its constructor
- `src/game/GameSaveBanner.cpp` (4): code removed by the linker (unreferenced); only its literal "banner.bin" is left in @stringBase0, after the "" of fn_803B9044. Reconstructed minimally so that the pool keeps its layout (as in Event/La...
- `src/game/GameScene.cpp` (4): specialization for int (weak copy 0x8000E18C): its "vector length error" enters the string pool before the names of the member templates below, which the generic push_back (generated after them) does ...
- `src/game/GameScene.cpp` (4): instantiated here: "basic_string::reserve length_error" and the two literals of do_replace end the string pool of the original (0x807500DC + 0x3E0; the linker drops the copies)
- `src/game/GameTask.cpp` (4): index of a word of the list (an enum: MWCC keeps it as a variable of its own; name invented)
- `src/game/GameUI.cpp` (4): a plain function, inlined in fn_803E0D84 and in the last user of the list (the linker drops the copy): the copy of clear() goes here (0x803CF78C); name invented
- `src/game/GameUI.cpp` (4): dead function (the linker drops it): the string of vector<GameUIListEntry_unk>::__allocate (0x8078C5FC) is between the ones of std::wstring and std::vector<std::wstring> (they go in the reverse order ...
- `src/game/GameUI.cpp` (4): never read (the original loads m88 and compares it with 0 without a branch, 0x803D46A8)
- `src/game/GameUI.cpp` (4): test of CharaStatus::m434 in fn_803D83A8; a plain function, inlined there (the linker drops the copy): its 180.0f is in the pool before the 1.5f of fn_803D7850; name invented
- `src/game/GameUI.cpp` (4): the atn::ColliBase hit by the cursor ray (flags at 0x08, owner at 0x0C), returned in a handle of one field: in fn_803DBD44 the original loads it (lwz of m3E2E8) before the object mF94[m1014[i]] of the...
- `src/game/GameVoice.cpp` (4): stops the prepared voice of the channel if it is not `name` (inlined in fn_803E907C and the other players, removed by the linker; name invented)
- `src/game/GameVoice.cpp` (4): stops the prepared voice of the channel if it is not `id` (inlined in fn_803E9B7C, removed by the linker; name invented)
- `src/game/GimmickManager.cpp` (4): the parse body sits in an inline helper that is over the inline budget, so only its tiny candidates are inlined into vf0C (docs/inlining.md, R5); the atn::Csv and gmk::SeTable constructors and ~basic_...
- `src/game/GimmickStateCommand.cpp` (4): reads the motion commands ("MOTCMD motion frame command resource x y z scale node", with "IF map"/"ELSE"/"ENDIF" blocks) and loads their resources The original is over the inlining budget and calls ev...
- `src/game/HColliData_unk.cpp` (4): the swapped word goes through a local of an enum type (the optimizer does not fold its copy): each one takes a neighbour from the lis of the division of chunk 0x205, which then goes after the count (r...
- `src/game/HomeButton_unk.cpp` (4): never read: the original writes the high words of the two int->float conversions (lis r0, 0x4330; stw 0x88(r1); stw 0x90(r1)) at the entry, before GXSetColorUpdate
- `src/game/ItemManager_unk.cpp` (4): normal function (neither static nor inline) that the linker removed, inlined in fn_80444EFC: its 1.0f and the table go before the constants of fn_80444C50 in the pools (0x80886AE8, 0x80754730); name i...
- `src/game/ItemManager_unk.cpp` (4): the count is not read again; the original keeps the call and its cmpwi without a branch
- `src/game/LastCocoonChrysalis.cpp` (4): over the inlining budget (R3 of docs/inlining.md): every candidate is called out of line (std::string, tokenizer and iterator members, LH_Binary and ResHandle ctors); the ResHandle constructor carries...
- `src/game/LibraryTask.cpp` (4): same as the generic member, but the buffer is freed through a pointer to it instead of by its destructor: the original keeps its address in r19 (addi r19, r1, 0x14; cmpwi r19, 0 before the free), behi...
- `src/game/LibraryTask.cpp` (4): instantiated right after its first use, as in atn/FileUtil_unk: its "basic_string: out_of_range" follows the strings of fn_8046AE7C in the pool (the linker drops the copy)
- `src/game/MapPartsArea.cpp` (4): order of the "Memory allocation failure" strings in .data (boxes, records, colors: the reverse of the instantiation); the linker drops the copy of the function
- `src/game/MapPartsArea.cpp` (4): the destroy loop of the strings with the size and the data in locals (same form as Event/DebugInfo_unk.cpp; registers r23/r24 of ~MapPartsArea, 0x80492250-0x804922B0)
- `src/game/MapPartsArea.cpp` (4): same as the generic one with the new size in a local (the area of ~MapPartsArea goes to r26, behind `this` and the delete flag: one neighbour less in the register allocation)
- `src/game/MapPartsRain.cpp` (5): minimum and maximum rain drop count (.sdata 0x8087E0D0/0x8087E0D4). The original keeps the zero in .sdata, which MWCC only does with explicit_zero_data (approved exception, only around the zero defini...
- `src/game/MapTask.cpp` (4): dead function (no caller; the linker drops it): "vector length error" of push_back is in the string pool of the original between "CMD_DELETE" and the errors of std::string, and no function of this fil...
- `src/game/MiniMapTask.cpp` (4): alpha of a material of the model (rgb kept): translucent below 0.99 (draw mode 3 and the model flag 0x10), else mode 1. A normal function that vf14 inlines three times and the linker removes: its 0.99...
- `src/game/MiniMapTask.cpp` (4): empty release assert
- `src/game/MiniMapTask.cpp` (4): the release build keeps the cost of the empty asserts of this accessor, which puts vf10 over the inlining budget (the original calls every inline of vf10 out of line); about 280 are needed
- `src/game/NewCampPartsBase.cpp` (4): creator of the base parts, removed by the linker; only its "" is left at the start of the string pool (the "" of fn_8050FB38/fn_8050FC04 is a separate "\0" right after it)
- `src/game/NewCampPartsHint.cpp` (5): target values of mOpen (0.0f and 1.0f). They are in .sdata, where MWCC does not put a variable initialized to zero (it goes to .sbss), so they stay in the automatic split.
- `src/game/NewCampPartsItem.cpp` (4): copies a name without its "+n" suffix (name invented; inlined by -ipa file, the linker drops it: its L"%s\0" goes into @wstringBase0 like in the original, an inline member would give it its own @STRIN...
- `src/game/NewCampPartsItem.cpp` (4): push_back of the items (NewCampPartsItem::fn_80517B3C, 0x80517B3C): the buffer is reserved through the member of the vector (as pointers, int and float) and the old items move from the start index (0x...
- `src/game/NewCampPartsMapSelect.cpp` (4): the original looks up the route of the destination and tests it without using the result (dead call)
- `src/game/NewCampPartsMapSelect.cpp` (4): nobody reads `ids` (name invented): a dead store of the id is what puts the load of m19A4 (r6, 0x8051F8E0) in front of the store of m19A8 (0x8051F8E4); the store itself is removed
- `src/game/NewCampPartsMapSelect.cpp` (4): address nobody reads (the array leaves no code); the original has lis/addi of the string base in one register (r29, 0x80520744 and 0x80520754), which needs one more address taken out of this loop by t...
- `src/game/NewCampPartsMapSelect.cpp` (4): distance in bytes between two routes; an enum because the original keeps the subtraction in its own register (r3 at 0x80520F64), which an int does not give
- `src/game/NewCampPartsMapSelect.cpp` (4): value nobody reads; the original keeps "open" of the loop above and the flag of the map in the same register (r31), which needs one variable live from here on (the store itself leaves no code)
- `src/game/NewCampPartsOption.cpp` (4): copies the definition of an option and shows its name; auto-inlined in vf20 and removed by the linker (its string is in the pool before "changeCZ")
- `src/game/NewCampPartsOption.cpp` (4): the text converted through a pointer in a struct of one field, in a loop of one turn: the original takes &name out of the loop of the rows (addi r25, r1, 8 at 0x80522A0C) and passes it with `mr r4, r2...
- `src/game/NewCampPartsOption.cpp` (4): shows the texts of the controller panes; auto-inlined in vf14 and removed by the linker (its string is in the pool before "reference")
- `src/game/NewCampPartsOption.cpp` (4): the index and the offset of the option are locals of an enum (the original gives r0 to the table and r3 to `mE4` and to `mE4 * 0x18`, which it reads and multiplies apart: 0x80525E40-0x80525E54); with ...
- `src/game/NewCampTask.cpp` (4): the size in bytes and the new storage share one variable: the storage takes its register (r17) behind the new capacity (r24)
- `src/game/NewCampTask.cpp` (4): not static and before fn_805303D0, so that the message of the vector comes first in the pool; without calls (fn_805305D0 pushes the element itself, one inline level less) and removed by the linker
- `src/game/NewTitleTask.cpp` (4): specialized and defined at the end of the file: "vector length error" comes after the strings of all the functions in the pool, and not with the weak copies of the assignments behind vf0C
- `src/game/NewTitleTask.cpp` (4): nobody reads it; the original has one more int to float conversion before these (its stack slots 0x2D8/0x2E0 start with the second one)
- `src/game/PlayerInput_unk.cpp` (4): keeps the previous direction (dead store; gives the ble + b of the original)
- `src/game/PlayerInput_unk.cpp` (4): results of case 44 (names invented); enum constants keep the ?: as a branch (with int constants MWCC makes it branchless)
- `src/game/QuadrupedTask.cpp` (4): debug menu of the enemy; removed by the linker, only its strings are left in the pool ("Quadruped", "DebugDisp" between "waist" and "spine"), as Em401_01_WhiteLeoPard::fn_DebugMenu_unk.
- `src/game/QuadrupedTask.cpp` (4): release-mode assertions of fn_805675FC: the original calls every inline helper and AI state out of line (over the inline budget) and these empty asserts carry the missing cost.
- `src/game/ShopBase.cpp` (4): values in a struct of one field. The original of 0x8057F280 gives r24 to the end of the first loop (0x8057F2F8) and to the counters of the two layout loops (0x8057F538, 0x8057F594) after everything el...
- `src/game/ShopBase.cpp` (4): function without calls that the linker removed: its L"" is the last string of the wide pool (the pool of the original is aligned to 4, 0x80796824: MWCC aligns it to 8 when its size, 0x18 without it, i...
- `src/game/ShopIdentify.cpp` (4): instantiated here (the linker drops the copy): the two literals of do_replace end the string pool of the original (0x80761C6B)
- `src/game/ShopUpGrade.cpp` (4): count in a struct of one field, set before mItems is emptied: the original loads the zero of members.mSize in r4 at the start (0x8058DB1C) and stores it after the size of mItems (0x8058DB3C, 0x8058DB4...
- `src/game/SpecialEnemyBase.cpp` (4): instantiated right after its first use, as in atn/FileUtil_unk (0x80069BF4): its "basic_string: out_of_range" follows the strings of fn_805A3D68 in the pool (the linker drops the copy)
- `src/game/StrapTask.cpp` (4): height of the screen, never read: the int to float conversions take the slots 0x20 and 0x18 in turn, and the original gives 0x20 to the width twice in a row (0x805A6924, 0x805A6940): one conversion be...
- `src/game/TacView.cpp` (4): index of sSkillParams_unk (names invented). An enum: with an int local fn_805ABE74 changes registers
- `src/game/TacView.cpp` (4): clears one slot (no calls: removed by the linker). The original emits the weak constructor of the slot (0x805A7600) here, between the ones used by the constructor of TacView and ~TacView; name invente...
- `src/game/TeamAIManager.cpp` (4): removed by the linker; only their literals are left in the pool, each followed by an extra zero byte as in gmk/SwingObject.cpp (names invented)
- `src/game/TeamAI_unk.cpp` (4): first value that nobody reads: the constant goes before the 32767.0f of the first case (.sdata2 0x80888374 / 0x80888378)
- `src/game/TownTask.cpp` (4): empty assert of the debug build (counts against the inlining budget, as AUDIOMAP_ASSERT of atn/AudioDevice.cpp)
- `src/gmk/Chain.cpp` (4): the growth of push_back with the allocation written here and not in __alloc_split_unk: one inline level less (registers of the capacity, r23, and of the storage, r22, 0x8043BDF4 and 0x8043BE64; stack ...
- `src/gmk/CharaPathMove.cpp` (4): function without callers that the linker removes: in the original the .sdata2 of the file has the 1.0f used by PathChara_unk::fn_8043E770 before the constants of CharaPathMove::vf6C; it recreates that...
- `src/gmk/DropItem.cpp` (4): rotation of the prompt towards the camera, never read: three dead stores of the original (0.0f in 0x38 and 0x1C, the rotation y of the camera in 0x0C of the stack; 0x8040A570-0x8040A578)
- `src/gmk/FlyObjManager.cpp` (4): a function without callers that the linker drops (its real user of 0.1f is unknown): it creates the 0.1f of the motion blend before the 1000.0f of Rand_unk in .sdata2, as in the original. Name invente...
- `src/gmk/Lemon.cpp` (4): `seg` is never read: the original fills it (0xA8 and 0xB4 of the stack, 0x80416004-0x80416030)
- `src/gmk/Lemon.cpp` (4): never read; the original keeps its three dead stores (0.0f in 0x98, 1.0f in 0x0C, 0.0f in 0x1C of the stack)
