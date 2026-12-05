# enlazar4-20261205: inventario de enlace (fase 0)

Generado con `linktest.py` (enlace de prueba del `.dol` con la unidad tomada de `src/` en vez de `obj/`, diferencias del `.dol` agrupadas por simbolo del original; con `-a`, alias para los nombres globales que nuestro `.o` define con otro nombre en el mismo sitio). Columnas: pendientes, unidad, datos (B), funciones pendientes con %, tamano original/nuestro, resultado del enlace, weakorder.

Resultados: **READY** = solo difieren bytes de las funciones pendientes (enlaza si llegan al 100 %); **OTHER** = difieren otros simbolos; **SHIFT** = todo se desplaza (tamano de la funcion pendiente u otra seccion distinta); **UNDEF** = el fuente no define un dato del split (regla 10); TIMEOUT = el enlazador no termina en 40 s.

| n | unidad | datos | pendientes | tam. orig/nuestro | enlace | weakorder |
|---|---|---|---|---|---|---|
| 1 | Event/Section | 1076 | fn_8053C788__Q25Event7SectionFv 99.99 | 1872/1872 | SHIFT __check_pad3,__start,__init_registers |  |
| 1 | game/Em204Mulue | 1352 | fn_802A8BBC__10Em204MulueFv 99.97 | 1556/1556 | READY |  |
| 1 | chr/ControlCliffhang | 264 | vf0C__Q23chr16ControlCliffhangFv 99.91 | 1612/1612 | READY |  |
| 1 | gmk/AutomaticDoor | 384 | fn_803F53E0__Q23gmk13AutomaticDoorFv 99.90 | 1784/1784 | OTHER lbl_8087DF50 |  |
| 1 | game/DamageCalc_unk | 188 | fn_8003F538 99.87 | 3836/3836 | OTHER fn_8003EA3C fn_8003F030 fn_8003F1E4 __sinit_\DamageCalc_unk_cpp fn_800E4278__15BattleCharaTaskFP8GameTask |  |
| 1 | atn/LH_MotionCommandData | 144 | Get_unk<Q23atn21LoadMotionCommandData>__ 99.85 | 540/540 | READY |  |
| 1 | atn/LH_ColliObject | 176 | Get_unk<Q23atn15LoadColliObject>__Q23atn 99.84 | 500/500 | OTHER __ct__Q23atn11ColliObjectFv vf0C__Q23atn15LoadColliObjectFv fn_80472424__Q23atn15LoadColliObjectFPvRCQ23atn9Matrix3x4RCQ23atn7Vector3  |  |
| 1 | atn/LH_Efp | 112 | Get_unk<Q23atn7LoadEfp>__Q23atn6LoaderFP 99.84 | 492/492 | READY |  |
| 1 | atn/LH_Scene | 144 | Get_unk<Q23atn9LoadScene>__Q23atn6Loader 99.84 | 492/492 | READY |  |
| 1 | atn/LH_ColliTree | 128 | Get_unk<Q23atn13LoadColliTree>__Q23atn6L 99.83 | 480/480 | READY |  |
| 1 | atn/LH_Xsca | 120 | Get_unk<Q23atn8LoadXsca>__Q23atn6LoaderF 99.83 | 480/480 | READY |  |
| 1 | atn/LH_Texture | 128 | Get_unk<Q23atn11LoadTexture>__Q23atn6Loa 99.83 | 472/472 | READY |  |
| 1 | game/Em303KrakenFootMp | 632 | vf104__17Em303KrakenFootMpFv 99.82 | 2272/2272 | READY |  |
| 1 | gmk/ReinforcePoint | 216 | vf10__Q23gmk14ReinforcePointFv 99.81 | 2032/2032 | READY |  |
| 1 | dwc/src/base/dwc_transport | 1256 | DWCi_TransportProcess 99.81 | 1040/1040 | READY |  |
| 1 | atn/D3Anime | 128 | vf14__Q23atn7D3AnimeFv 99.80 | 512/512 | READY |  |
| 1 | Event/ActionActorBehavior | 976 | fn_8054FBE0__Q25Event8SequenceFi 99.77 | 1024/1024 | READY |  |
| 1 | gmk/OpenBoard | 272 | vf10__Q23gmk9OpenBoardFv 99.76 | 1360/1360 | UNDEF lbl_8087DFB8 lbl_8087DFBC |  |
| 1 | game/Em209SmallGolem | 876 | vf10__15Em209SmallGolemFv 99.75 | 3312/3312 | READY |  |
| 1 | gmk/FallingTower | 304 | fn_8041044C__Q23gmk12FallingTowerFv 99.73 | 588/588 | SHIFT __set_debug_bba,__get_debug_bba,__init_registers |  |
| 1 | atn/PostFxRain | 240 | vf10__Q23atn10PostFxRainFPQ23atn13Render 99.72 | 1272/1272 | READY |  |
| 1 | game/SelectMember | 368 | __ct__12SelectMemberFPQ23atn4TaskiUc 99.64 | 336/336 | READY |  |
| 1 | game/Em309GhoulSimple | 1448 | vf108__16Em309GhoulSimpleFv 99.61 | 6480/6480 | READY |  |
| 1 | MP/D2AMpMenuCockpit | 784 | fn_804B50C0__Q22MP16D2AMpMenuCockpitFi 99.60 | 604/604 | READY |  |
| 1 | atn/LipSync_unk | 72 | fn_8007A530__15LipSyncData_unkFPCci 99.51 | 536/536 | READY |  |
| 1 | atn/SoundManager | 1232 | fn_800CECF0__Q23atn12SoundManagerFv 99.51 | 1900/1900 | UNDEF @LOCAL@assign_to<Q35boost3_bi91bind_t<v,PFRQ23atn9SoundCorei_v,Q35boost3_b i44list2<Q25boo |  |
| 1 | atn/CsvBase_char_124_13_34 | 168 | fn_802078C4 99.48 | 808/808 | UNDEF lbl_8087DB20 |  |
| 1 | gmk/PassBoard | 1552 | vf0C__Q23gmk9PassBoardFv 99.45 | 256/256 | SHIFT __init_registers,_rom_copy_info,_bss_init_info |  |
| 1 | atn/NumberFormat_unk | 16 | fn_800DD3FC 99.39 | 1196/1196 | READY |  |
| 1 | game/EnvSeManager | 384 | vf14__12EnvSeManagerFv 99.39 | 360/360 | UNDEF lbl_8087F418 | desordenada |
| 1 | db/ArrowSet_unk | 64 | fn_80207310 99.35 | 1256/1256 | READY |  |
| 1 | chr/ControlCannonLift | 844 | vf10__Q23chr17ControlCannonLiftCFv 99.26 | 816/816 | READY |  |
| 1 | game/IffChunkFile_unk | 0 | __ct__13ChunkFile_unkFPvUi 99.25 | 788/788 | READY |  |
| 1 | db/WeaponParam_unk | 400 | __pp<Q25boost168token_iterator<Q25boost4 99.23 | 3188/3204 | SHIFT __check_pad3,__start,__init_hardware |  |
| 1 | atn/FileList | 272 | fn_8006BD78__Q23atn8FileListFPCce 99.23 | 1416/1416 | READY |  |
| 1 | game/GameConfig_unk | 2952 | AddLight_unk__Q23atn5SceneFQ23atn5Light 99.22 | 1184/1184 | OTHER __ct__16DialogConfig_unkFv __ct__Q23atn5LightFRCQ23atn5Light GetAmbientLight__Q23atn5SceneFv GetLS_unk__Q23atn5SceneFv fn_8047CB74__Q2 | desordenada |
| 1 | atn/CompositeCache_unk | 48 | fn_800D8458__Q23atn23CompositeCacheEntry 99.19 | 272/272 | READY |  |
| 1 | game/GameSaveBanner | 360 | fn_803B9638__14GameSaveBannerFv 99.18 | 396/396 | UNDEF lbl_8087DD98 |  |
| 1 | atn/ShaderManager_unk | 2192 | fn_800C5644__Fv 99.12 | 2328/2328 | UNDEF lbl_8087EFE0 |  |
| 1 | atn/NetFriend_unk | 472 | fn_8050E994__16MpFriendList_unkFv 99.11 | 336/336 | READY |  |
| 1 | db/ChaseParam_unk | 480 | fn_8020A90C 99.05 | 1768/1768 | READY |  |
| 1 | atn/PBoneBasic | 424 | vf10__Q23atn10PBoneBasicFv 99.05 | 1836/1824 | OTHER __start @etb_80006B04 @etb_80006C18 @etb_80006D2C @etb_80006E78 | desordenada |
| 1 | db/TreasureBoxTable_unk | 104 | fn_8021E5A4__15TreasureBox_unkFUi 98.91 | 1376/1376 | READY |  |
| 1 | game/CostumeEditChara | 176 | vf14__16CostumeEditCharaFv 98.90 | 456/456 | READY |  |
| 1 | game/Em101LittleZesyaSecond | 784 | fn_80261DC0__22Em101LittleZesyaSecondFv 98.88 | 744/740 | OTHER __start fn_8000D8C0 fn_8000DA00 fn_8000DAF0 fn_8000DB24__Q25Event5ActorFPQ25Event8Sequenceii |  |
| 1 | game/NewCampPartsTop | 816 | __ct__15NewCampPartsTopFPQ23atn4Task 98.88 | 500/500 | READY |  |
| 1 | chr/ControlAppear | 1360 | vf40__Q23chr13ControlAppearFv 98.81 | 252/252 | OTHER lbl_80738D14 __RTTI__Q35boost3_bi186bind_t<v,Q35boost4_mfi21mf2<v,9CharaTask,i,f>,Q35boost3_bi124list3<Q35boost3_bi18value<P9CharaTask |  |
| 1 | game/Em204MulueMp | 1596 | fn_802B55B0__12Em204MulueMpFii 98.72 | 956/956 | READY |  |
| 1 | chr/ControlDropDown | 408 | vf0C__Q23chr15ControlDropDownFv 98.70 | 3544/3536 | OTHER __start @etb_80007978 fn_8000D8C0 fn_8000DA00 fn_8000DAF0 |  |
| 1 | gmk/LandMine | 240 | Start__Q23gmk8LandMineFv 98.67 | 120/120 | READY |  |
| 1 | game/ChaserNpc | 536 | fn_80181A64__9ChaserNpcFv 98.65 | 816/816 | READY |  |
| 1 | dwc/src/ranking/dwc_ranking | 64 | DWC_RnkResGetRow 98.60 | 484/488 | READY |  |
| 1 | gmk/BulletPoint | 216 | vf10__Q23gmk11BulletPointFv 98.55 | 1420/1416 | OTHER __start fn_8000DB24__Q25Event5ActorFPQ25Event8Sequenceii fn_8000E474__Q25Event5ActorFPQ25Event8Sequenceii fn_8000EE8C__Q25Event5ActorF |  |
| 1 | atn/D3AnimeInstance | 136 | SetMatrix__Q23atn15D3AnimeInstanceFRCQ23 98.45 | 548/548 | READY |  |
| 1 | db/MemberList_unk | 72 | fn_80217D9C 98.39 | 124/124 | READY |  |
| 1 | game/NewCampPartsStatus | 1392 | vf3C__18NewCampPartsStatusFi 98.36 | 220/220 | READY |  |
| 1 | atn/Geometry_unk | 48 | fn_8006FAB0__Q23atn8AABB_unkCFPfPCQ23atn 98.09 | 808/816 | SHIFT __check_pad3,__start,__init_hardware |  |
| 1 | gmk/InteractionSpot | 216 | Start__Q23gmk15InteractionSpotFv 98.07 | 384/384 | OTHER fn_8042917C__Q23gmk15InteractionSpotFP9CharaTask @8754 @8751 @8752 @8753 |  |
| 1 | atn/SequenceHolder | 212 | fn_800C3E84__Q23atn14SequenceHolderFUi 98.07 | 300/300 | READY |  |
| 1 | atn/TextureDraw_unk | 560 | fn_800D5F68 98.06 | 2352/2352 | READY |  |
| 1 | game/CharaC58_unk | 40 | fn_8011CD84__12CharaD74_unkFP9CharaTaski 98.04 | 1144/1140 | OTHER __start @etb_80007978 vf10__Q25Event21Puppeteer<9CharaTask>Fv vf14__Q25Event21Puppeteer<9CharaTask>Fv fn_8000D8C0 |  |
| 1 | atn/PostFxColorMatrix | 184 | vf10__Q23atn17PostFxColorMatrixFPQ23atn1 97.63 | 2376/2376 | READY |  |
| 1 | db/ItemParam_unk | 240 | fn_80211770 97.28 | 464/464 | READY |  |
| 1 | atn/LH_Motion_cont | 96 | Get_unk<Q23atn10LoadMotion>__Q23atn6Load 97.26 | 468/464 | SHIFT __start,__init_registers,_rom_copy_info |  |
| 1 | atn/RenderSetting_unk | 2176 | __ct__Q23atn12RenderConfigFv 97.06 | 7908/7904 | OTHER __start @etb_80006B04 @etb_80006C18 @etb_80006D2C @etb_80006E78 |  |
| 1 | game/CrowdSimulation | 160 | __ct__15CrowdSimulationFPQ23atn4TaskP13C 96.82 | 972/980 | SHIFT __check_pad3,__start,__init_hardware |  |
| 1 | game/PickTask | 184 | vf10__8PickTaskFv 96.56 | 3868/3840 | SHIFT __check_pad3,__start,__init_registers |  |
| 1 | game/FinishCamera_unk | 256 | fn_803792F0__16FinishCamera_unkFv 95.41 | 13216/13180 | SHIFT __check_pad3,__start,__init_registers |  |
| 1 | MP/CryptMP | 212 | vf0C__Q22MP7CryptMPFv 95.25 | 1136/1140 | SHIFT __check_pad3,__start,__init_registers | desordenada |
| 1 | atn/D2A_MessageTable_unk | 120 | fn_801F36C8__20D2A_MessageTable_unkFPCwi 95.09 | 1880/1860 | SHIFT __check_pad3,__start,__init_registers |  |
| 1 | atn/EffectLoader_unk | 448 | fn_80239030 94.95 | 1648/1648 | READY |  |
| 1 | Event/Label | 220 | __sinit_\Label_cpp 93.94 | 136/136 | READY |  |
| 1 | atn/ptr_string_base_char_0 | 440 | fn_8021F47C 93.82 | 1656/1628 | UNDEF lbl_8087F350 lbl_8087F354 lbl_8087F358 | desordenada |
| 1 | gmk/HealPoint | 416 | fn_8040ED00__Q23gmk9HealPointFPQ23atn4Ta 93.75 | 256/256 | READY |  |
| 1 | game/StrapTask | 208 | vf14__9StrapTaskFv 92.87 | 1136/1136 | READY |  |
| 1 | MP/Text | 136 | fn_80505FC4__Q22MP4TextFPCwUl 92.81 | 516/512 | UNDEF lbl_8087F86C |  |
| 1 | atn/Util_unk | 1176 | StrToInt_unk<w>__FPCw_i 92.74 | 168/176 | SHIFT __check_pad3,__start,__init_hardware |  |
| 1 | game/ColliAttrManager | 192 | fn_80183FFC__16ColliAttrManagerFii 92.69 | 220/220 | READY |  |
| 1 | atn/D2A_Task | 240 | SetText_unk__Q23atn8D2A_TaskFPCci 92.25 | 160/156 | OTHER __start @etb_80007978 fn_8000D8C0 fn_8000DA00 fn_8000DAF0 |  |
| 1 | atn/PostFxBloom | 216 | vf10__Q23atn11PostFxBloomFPQ23atn13Rende 90.57 | 2144/2132 | OTHER __start @etb_80006B04 @etb_80006C18 @etb_80006D2C @etb_80006E78 |  |
| 1 | game/SpecialEnemyBase | 544 | fn_805A4A54__16SpecialEnemyBaseFPC14Spec 88.43 | 1224/1208 | SHIFT __check_pad3,__start,__init_registers |  |
| 1 | game/MapPartsLocatorSet | 456 | vf24__18MapPartsLocatorSetFPQ23atn8AABBT 87.94 | 1496/1400 | SHIFT __check_pad3,__start,__init_registers |  |
| 1 | game/HomeButton_unk | 344 | HBMRsoDraw__Fv 84.54 | 444/444 | READY |  |
| 1 | RVL_SDK/src/revolution/cx/CXUncompression | 0 | CXUncompressAny 84.38 | 260/252 | SHIFT __start,__init_registers,__flush_cache |  |
| 1 | gmk/Ocean | 376 | fn_804188A0__Q23gmk5OceanFPCQ23atn7Vecto 81.15 | 804/804 | READY |  |
| 1 | atn/EfpHandle_unk | 36 | fn_802371BC 74.74 | 860/844 | SHIFT __check_pad3,__start,__init_registers |  |
| 1 | game/LastCocoonChrysalis | 520 | __ct__19LastCocoonChrysalisFPQ23atn4Task 0.00 | 504/4292 | SHIFT __check_pad3,__start,__init_registers |  |
| 1 | auto_03_806A81FC_text | 0 | pad_03_806A81FC_text 0.00 |  | UNDEF LINKFAIL 1    mwldeppc.exe Usage Error: Specified file 'build/SLSP01/src/auto_03_806A81FC_text.o' not found Errors cause |  |
| 1 | auto_03_806B315C_text | 0 | pad_03_806B315C_text 0.00 |  | UNDEF LINKFAIL 1    mwldeppc.exe Usage Error: Specified file 'build/SLSP01/src/auto_03_806B315C_text.o' not found Errors cause |  |
| 1 | auto_03_806CF02C_text | 0 | pad_03_806CF02C_text 0.00 |  | UNDEF LINKFAIL 1    mwldeppc.exe Usage Error: Specified file 'build/SLSP01/src/auto_03_806CF02C_text.o' not found Errors cause |  |
| 1 | auto_03_806D49BC_text | 0 | pad_03_806D49BC_text 0.00 |  | UNDEF LINKFAIL 1    mwldeppc.exe Usage Error: Specified file 'build/SLSP01/src/auto_03_806D49BC_text.o' not found Errors cause |  |
| 1 | auto_03_80727E4C_text | 0 | pad_03_80727E4C_text 0.00 |  | UNDEF LINKFAIL 1    mwldeppc.exe Usage Error: Specified file 'build/SLSP01/src/auto_03_80727E4C_text.o' not found Errors cause |  |
| 2 | game/ShopColor | 584 | vf38__9ShopColorFPCci 99.88 / fn_805880F0__9ShopColorFv 99.95 | 1356/1356 744/744 | READY |  |
| 2 | AI/AI_archer_attack01 | 9844 | fn_8001E730 99.76 / fn_8001EA18 99.57 | 744/744 696/696 | TIMEOUT | desordenada |
| 2 | game/Em101ElderZesyaSecond | 824 | vf0C__21Em101ElderZesyaSecondFv 99.41 / vf10__21Em101ElderZesyaSecondFv 99.94 | 1572/1572 2356/2356 | READY |  |
| 2 | gmk/OnOff | 440 | vf0C__Q23gmk5OnOffFv 99.95 / fn_803F8324__Q23gmk5OnOffFv 99.16 | 1732/1732 956/960 | SHIFT __check_pad3,__start,__init_hardware |  |
| 2 | game/Em001Necromancer | 968 | __ct__16Em001NecromancerFPQ23atn4TaskP13 99.03 / vf14__16Em001NecromancerFv 99.52 | 1100/1100 544/544 | OTHER vf0C__16Em001NecromancerFv push_back__Q23std24vector<PQ22gs9WarpPoint>FRCPQ22gs9WarpPoint push_back__Q23std19vector<P9EnemyTask>FRCP9E | desordenada |
| 2 | atn/LH_Model | 576 | fn_80474F0C__Q23atn9LoadModelFP13ModelDa 99.02 / Get_unk<Q23atn9LoadModel>__Q23atn6Loader 99.85 | 3820/3816 528/528 | OTHER __start fn_8000DB24__Q25Event5ActorFPQ25Event8Sequenceii fn_8000E474__Q25Event5ActorFPQ25Event8Sequenceii fn_8000EE8C__Q25Event5ActorF |  |
| 2 | atn/D2A_Manager | 6076 | push_back__Q23std26vector<16D2A_MsgPiece 99.23 / __sinit_\D2A_Manager_cpp 98.55 | 1196/1196 1272/1272 | OTHER fn_801F1658 __as__Q23std59basic_string<w,Q23std14char_traits<w>,Q23std12allocator<w>>FRCQ23std59basic_string<w,Q23std14char_traits<w>, | desordenada |
| 2 | atn/ColliCalc_unk | 96 | fn_80059784 98.54 / fn_8005AD7C 99.88 | 700/700 736/736 | READY |  |
| 2 | chr/ControlMountle | 1224 | vf0C__Q23chr18ControlWallMountleFv 98.46 / __ct__Q23chr11ControlJumpFP9CharaTaskRCQ 99.86 | 612/612 972/972 | READY |  |
| 2 | atn/Bezier_unk | 104 | fn_805078A4 99.34 / fn_80508458 98.33 | 792/792 960/960 | READY |  |
| 2 | game/Em312DarkServant | 904 | fn_8030E5C8__16Em312DarkServantFv 98.23 / vf100__16Em312DarkServantFi 98.43 | 248/248 792/792 | READY |  |
| 2 | atn/BoneCalc_unk | 56 | fn_8009A5CC__13ModelPose_unkFiPCQ23atn9M 99.06 / fn_8009ADA4__13ModelPose_unkFiPCQ23atn12 98.18 | 2008/2000 2964/2948 | SHIFT __check_pad3,__start,__init_registers |  |
| 2 | atn/PostFxDamage | 312 | fn_800AB774 99.84 / vf10__Q23atn12PostFxDamageFPQ23atn13Rend 98.13 | 1552/1552 2144/2140 | OTHER __start @etb_80006B04 @etb_80006C18 @etb_80006D2C @etb_80006E78 |  |
| 2 | Event/Dialog | 472 | __ct__Q25Event6DialogFPQ23atn4Task 97.95 / fn_802297AC__Q25Event6DialogFv 98.93 | 2076/2076 788/788 | TIMEOUT |  |
| 2 | atn/NetManager | 1064 | __ct__Q33atn3net7ManagerFv 97.92 / fn_8050CFC8__Q23atn3netFPv 98.47 | 336/336 1020/1024 | SHIFT __check_pad3,__start,__init_hardware |  |
| 2 | game/ChaseManager | 208 | vf10__12ChaseManagerFv 97.81 / fn_80183948__12ChaseManagerFv 99.22 | 3024/3020 180/180 | OTHER __start @etb_80007978 fn_8000D8C0 fn_8000DA00 fn_8000DAF0 | desordenada |
| 2 | gmk/MotionObject | 384 | vf10__Q23gmk12MotionObjectFv 97.79 / vf24__Q23gmk12MotionObjectFv 99.94 | 1568/1568 656/656 | READY |  |
| 2 | chr/ControlLadder | 712 | vf0C__Q23chr13ControlLadderFv 98.48 / vf14__Q23chr13ControlLadderCFv 97.77 | 3728/3724 1220/1220 | OTHER __start @etb_80007978 fn_8000D8C0 fn_8000DA00 fn_8000DAF0 | desordenada |
| 2 | game/CosEditBase | 932 | fn_801CDA00__11CosEditBaseFP15CosEditLis 99.11 / fn_801CE148__11CosEditBaseFP15NewCampPai 97.70 | 812/812 900/900 | READY |  |
| 2 | atn/LH_Material | 144 | vf0C__Q23atn12LoadMaterialFv 97.69 / Get_unk<Q23atn12LoadMaterial>__Q23atn6Lo 99.84 | 824/824 488/488 | READY |  |
| 2 | atn/Task | 72 | fn_800D2D7C__Q23atn4TaskFv 98.12 / fn_800D32B8__3atnFPQ23atn4Task 97.62 | 1340/1348 1280/1288 | SHIFT __check_pad3,__start,__init_registers |  |
| 2 | chr/ControlInteractionBase | 1464 | __ct__Q23chr20ControlDiveIntoWaterFP9Cha 97.61 / vf0C__Q23chr20ControlDiveIntoWaterFv 97.70 | 1136/1140 636/636 | SHIFT __check_pad3,__start,__init_hardware |  |
| 2 | game/ShopBuySell | 872 | fn_8058621C__11ShopBuySellFv 99.22 / fn_805866F4__11ShopBuySellFiii 97.38 | 1028/1028 1716/1712 | OTHER __ct__9AIManagerFPQ23atn4Task fn_80016888__9AIManagerFv fn_80018240__9AIManagerFP9CharaTaskPQ23atn7Vector3Pf fn_80018608__9AIManagerFP |  |
| 2 | game/ShopBase | 1360 | __ct__8ShopBaseFPQ23atn4Taskiii 97.11 / fn_805811DC__8ShopBaseFi 98.64 | 1320/1320 916/912 | SHIFT __init_registers,_rom_copy_info,_bss_init_info |  |
| 2 | atn/Xsca_unk | 144 | fn_805BD4B8__8Xsca_unkFv 99.15 / fn_805BE37C__8Xsca_unkFP13XscaEntry_unkR 97.02 | 2052/2052 1408/1408 | READY |  |
| 2 | game/Em305VampireMp | 976 | __ct__14Em305VampireMpFPQ23atn4TaskP13En 96.91 / vf0C__14Em305VampireMpFv 99.29 | 736/736 2632/2632 | READY |  |
| 2 | atn/LH_MotionSet | 200 | fn_80476ED4__Q23atn13LoadMotionSetFv 96.62 / Get_unk<Q23atn13LoadMotionSet>__Q23atn6L 99.84 | 1344/1348 504/504 | SHIFT __check_pad3,__start,__init_hardware |  |
| 2 | game/Np131LivingArmor | 552 | vf10__16Np131LivingArmorFv 99.15 / fn_80546B84__16Np131LivingArmorFv 96.60 | 1960/1960 2136/2112 | SHIFT __check_pad3,__start,__init_registers |  |
| 2 | msc/src/RVL_SDK/kpad/KPADMpls_unk | 216 | fn_80659DF0 96.41 / fn_8065AA80 99.81 | 2752/2752 1068/1068 | SHIFT __init_registers,_rom_copy_info,_bss_init_info |  |
| 2 | gmk/RotaryRoom | 996 | vf0C__Q23gmk10RotaryRoomFv 96.37 / fn_80425498__Q23gmk10RotaryRoomFv 99.74 | 1592/1604 992/992 | SHIFT __check_pad3,__start,__init_hardware |  |
| 2 | game/GameOverTask | 520 | __ct__12GameOverTaskFPQ23atn4Taski 99.59 / vf0C__12GameOverTaskFv 96.23 | 344/344 1216/1216 | UNDEF lbl_8087F440 |  |
| 2 | atn/LH_Effect | 216 | vf0C__Q23atn10LoadEffectFv 99.89 / Get_unk<Q23atn10LoadEffect>__Q23atn6Load 95.47 | 1512/1512 500/500 | READY |  |
| 2 | MP/D2AMpMenuFriendRoom | 712 | fn_804BA350__Q22MP19D2AMpMenuFriendRoomF 99.63 / fn_804BB2CC__Q22MP19D2AMpMenuFriendRoomF 95.38 | 1236/1236 2196/2192 | OTHER fn_8000EE8C__Q25Event5ActorFv __ct__9AIManagerFPQ23atn4Task vf14__9AIManagerFv fn_80016888__9AIManagerFv fn_80018240__9AIManagerFP9Cha |  |
| 2 | chr/ControlChant | 1228 | vf0C__Q23chr12ControlChantFv 99.30 / vf0C__Q23chr12ControlMagicFv 95.03 | 4384/4380 6392/6272 | SHIFT __check_pad3,__start,__init_registers |  |
| 2 | atn/EffectDesc_unk | 196 | fn_80234CD8 95.85 / fn_80235BF8 94.74 | 3216/3212 3188/3188 | OTHER __start @etb_80007978 fn_8000D8C0 fn_8000DA00 fn_8000DAF0 |  |
| 2 | game/EnemyQuarkFirst | 1144 | vf100__15EnemyQuarkFirstFi 95.62 / vf108__15EnemyQuarkFirstFv 94.59 | 2960/2892 5976/5908 | SHIFT __check_pad3,__start,__init_registers |  |
| 2 | game/Em002_01BlackSkelton | 600 | vf0C__20Em002_01BlackSkeltonFv 94.38 / vf10__20Em002_01BlackSkeltonFv 96.10 | 200/200 836/820 | SHIFT __check_pad3,__start,__init_registers |  |
| 2 | MP/D2ACommonDialog | 656 | fn_804AC96C__Q22MP15D2ACommonDialogFifii 99.70 / fn_804AD1EC__Q22MP15D2ACommonDialogFPCw 94.28 | 396/396 1356/1336 | SHIFT __check_pad3,__start,__init_registers |  |
| 2 | game/Em310Gargoyle | 1012 | vf10__13Em310GargoyleFv 99.87 / fn_8030B92C__13Em310GargoyleFv 94.12 | 1736/1736 2148/2148 | SHIFT __init_registers,_rom_copy_info,_bss_init_info |  |
| 2 | Event/Channel | 492 | fn_8053A510__Q25Event7ChannelFi 99.99 / __sinit_\Channel_cpp 93.76 | 1880/1880 132/132 | OTHER destroy__Q35boost6detail15sp_counted_baseFv what__Q23std9bad_allocCFv dispose__Q35boost6detail34sp_counted_impl_p<Q25Event6Action>Fv g | desordenada |
| 2 | game/MapInstance_unk | 24 | __ct__15MapInstance_unkFPCcP14MapLocator 94.48 / __ct__15MapInstance_unkFPCcP19MapLocator 93.09 | 648/648 732/732 | READY |  |
| 2 | game/GameSoundControl | 352 | vf10__16GameSoundControlFv 93.00 / fn_803CDF84__16GameSoundControlFv 99.58 | 740/704 236/236 | SHIFT __check_pad3,__start,__init_registers |  |
| 2 | atn/ColliBaseFunc_unk | 120 | fn_8004D388__16ColliManager_unkFPQ23atn1 92.01 / fn_8004ED34__16ColliManager_unkFPQ23atn1 93.26 | 6456/6468 1832/1796 | SHIFT __check_pad3,__start,__init_registers |  |
| 2 | game/EnemyTrista | 952 | fn_8035C8CC__11EnemyTristaFv 99.56 / fn_8035D294__11EnemyTristaFv 91.10 | 1420/1420 588/588 | OTHER lbl_8074B410 @10230 lbl_80885650 |  |
| 2 | game/Em202_01_BSpider | 868 | vf0C__16Em202_01_BSpiderFv 89.34 / vf14__16Em202_01_BSpiderFv 93.04 | 280/280 628/612 | SHIFT __check_pad3,__start,__init_registers |  |
| 2 | game/U16Table_unk | 56 | fn_803CCF68__12U16Table_unkFPCUsUi 89.72 / fn_803CD598__12U16Table_unkFPQ23atn3CsvU 88.55 | 1584/1576 896/896 | OTHER __start fn_8000DB24__Q25Event5ActorFPQ25Event8Sequenceii fn_8000E474__Q25Event5ActorFPQ25Event8Sequenceii fn_8000EE8C__Q25Event5ActorF |  |
| 2 | atn/AABBTree | 96 | vf18__Q23atn8AABBTreeFPQ23atn13RenderMan 97.37 / fn_80045D7C__Q33atn8AABBTree4NodeFPCQ23a 85.39 | 304/304 1152/1148 | OTHER __start @etb_8000679C @etb_80006B04 @etb_80006C18 @etb_80006D2C |  |
| 2 | gmk/DropItem | 496 | vf10__Q23gmk8DropItemFv 94.15 / vf14__Q23gmk8DropItemFv 84.57 | 3160/3136 1640/1460 | SHIFT __check_pad3,__start,__init_registers |  |
| 2 | game/Em314Ivy | 824 | vf0C__8Em314IvyFv 98.67 / vf14__8Em314IvyFv 83.50 | 1936/1936 160/160 | OTHER vf10__8Em314IvyFv @11294 @11231 |  |
| 2 | game/Em202SpiderBase | 1092 | vf14__15Em202SpiderBaseFv 93.04 / vf80__15Em202SpiderBaseFRCQ23atn7Vector3 83.22 | 628/612 536/536 | SHIFT __check_pad3,__start,__init_registers |  |
| 2 | gmk/Lemon | 320 | fn_80415F6C__Q23gmk5LemonFv 79.63 / fn_80416268__Q23gmk5LemonFPQ23atn15Colli 85.74 | 764/760 1072/1044 | UNDEF lbl_807C88A0 |  |
| 2 | game/main | 560 | fn_8047A4C8__Fv 76.16 / push_back__Q23atn59SimpleVector<Q25boost 99.42 | 2548/2016 1752/1752 | UNDEF lbl_8087F534 | desordenada |
| 2 | RVL_SDK/src/revolution/net/NETAES | 2800 | fn_80699610 62.39 / fn_80699888 61.29 | 632/632 1004/1012 | OTHER fn_8047A4C8__Fv fn_805089E0__Q33atn3net5CryptFiPvPUi fn_80508FAC__Q33atn3net7ManagerFv fn_80509DA0__Q33atn3net7ManagerFv fn_8050CFC8__ |  |
| 2 | msc/src/RVL_SDK/kpad/KPADMplsMath_unk | 56 | fn_8065AFB0 89.99 / fn_8065B320 53.44 | 876/892 776/800 | SHIFT __start,__flush_cache,_rom_copy_info |  |
| 2 | atn/Rain | 280 | fn_800B257C__Q23atn4RainFPQ23atn12RainDr 89.93 / fn_800B28F8__Q23atn4RainFPQ23atn4RainPQ2 26.80 | 892/892 1076/736 | READY | desordenada |
