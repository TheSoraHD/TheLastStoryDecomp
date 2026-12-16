# mwregs: reparto de registros de MWCC Wii/1.3, resultado de la prueba (2026-12-16)

**Funciona.** El compilador se ejecuta bajo gdb sin modificarlo, se vuelca su reparto y se compara con el original. Tarda alrededor de 1 s por función.

La herramienta y los dos cierres están en `claude/mwregs-20261216.patch`: un commit sobre decomp bda825c, **** Se aplica con `git am`. Uso en `tools/decomp/mwregs/README.md`.

## Comprobado

- Los objetos salen idénticos byte a byte con el método del volcado (probado en 3 unidades).
- El simulador repite el reparto real sin un solo fallo en las 367 funciones volcadas, de las 425 con `est` 0 de `clasdiff.py`. Las otras 58 no casaron con su `.o`, sin investigar.
- **2 funciones cerradas:** constructores de LibraryTask y SelectMember. objdiff da 100 % en las dos. 16651 -> 16653, `main.dol: OK`, lost 0, sin bajadas.
- Forma que cerró las dos: la ruta de la lista pasa como argumento de una inline (`NewItem_unk(this, "ruta")`) en vez de estar en un local.

## Las 425 funciones de `est` 0

| Qué reproduciría el original | Funciones | % del código |
|---|---|---|
| Mover una sola variable en el orden | 119 | 1,21 |
| Que dos variables coincidan en vida | 11 | 0,18 |
| Más de un cambio | 214 | 3,55 |
| Sin cruces de registros (pila u otra causa) | 23 | 0,29 |
| Sin casar | 58 | 0,96 |

Que exista ese cambio no significa que haya una forma natural en C++ que lo dé. De 5 funciones trabajadas a mano cerraron 2, las dos gemelas. No cerraron EnemyJill vf10, EnemyTasha vf10 ni AreaEffConfig fn_80043014.

## Cómo reparte Wii/1.3

- Asigna de número virtual mayor a menor. Primero, el volátil libre más bajo; luego, los salvados ya abiertos; luego, uno nuevo desde r31/f31.
- Las variables con demasiados vecinos van en otra vuelta, antes que las demás.
- Orden de números visto en estas funciones, de menor a mayor prioridad: parámetros; locales con nombre (el declarado antes, mayor); temporales `@N`, incluidos los locales de las inlines (los creados antes, mayor).
- Para que un valor tome su registro **antes** que el desplazamiento de un bucle, tiene que venir de una inline y no de un local.

## Lista: funciones a un solo cambio

«mover» = posición en la prioridad (0 = primera). «anadir A - B» = A y B tienen que estar vivas a la vez. Entre paréntesis, el registro de B. Es el primer cambio encontrado; puede haber otros.

| bytes | raw | unidad | funcion | cambio que reproduce el original |
|---|---|---|---|---|
| 2836 | 4 | game/EnemyTasha | `vf104__10EnemyTashaFv` | GPR anadir v53=@10829 - v71=@10755(29) |
| 2724 | 6 | game/GameTask | `__ct__8GameTaskFPQ23atn4TaskRCQ28GameTask6Op` | GPR v99=@23292 de 283 a 284 (entre v98=@23293 y v97=@23294) |
| 1888 | 3 | MP/D2AMpMenu | `fn_804B1528__Q22MP9D2AMpMenuFv` | GPR anadir v33=pad - v38=@11525(28) |
| 1716 | 3 | game/EnemyTasha | `vf10__10EnemyTashaFv` | GPR v37=@12381 de 91 a 95 (entre v33=e y fin) |
| 1556 | 2 | game/Em204Mulue | `fn_802A8BBC__10Em204MulueFv` | FPR anadir v36=frame - v47=@13063(20) |
| 2056 | 6 | chr/ControlDamage | `vf0C__Q23chr16ControlKnockdownFv` | GPR anadir v178=@13444 - v193(28) |
| 3836 | 20 | game/DamageCalc_unk | `fn_8003F538` | GPR v51=@11699 de 2 a 0 (entre inicio y v63=@11671) |
| 2164 | 7 | MP/D2AMpMenu | `vf14__Q22MP9D2AMpMenuFv` | GPR v37=@11901 de 214 a 218 (entre v33=alpha y fin) |
| 2024 | 6 | chr/ControlCharge | `__ct__Q23chr13ControlChargeFP9CharaTaskiPCQ2` | GPR v205 de 30 a 88 (entre v146=@13659 y v145=@13660) |
| 1612 | 3 | chr/ControlCliffhang | `vf0C__Q23chr16ControlCliffhangFv` | FPR v44=speed de 136 a 148 (entre v32=frame y fin) |
| 1944 | 9 | MP/D2AMpMenuLobby | `fn_804BEDB8__Q22MP14D2AMpMenuLobbyFv` | GPR v55=@14509 de 140 a 149 (entre v41=@14579 y v40=@14581) |
| 2104 | 12 | game/GameChoiceWindow | `fn_803B4C38__16GameChoiceWindowFv` | GPR v76=@11497 de 12 a 13 (entre v75=@11501 y v40=@13697) |
| 1784 | 9 | gmk/AutomaticDoor | `fn_803F53E0__Q23gmk13AutomaticDoorFv` | GPR v197=@8382 de 38 a 200 (entre v35=@9125 y v33=field) |
| 1584 | 7 | atn/D2Anime_unk | `fn_80201794` | GPR v110 de 1 a 2 (entre v60=@2338 y v59=@2339) |
| 1644 | 8 | game/GameSaveData_unk | `fn_803BDEE4__16GameSaveData_unkFv` | GPR anadir v36=mode - v41=@13904(28) |
| 1512 | 7 | atn/LH_Effect | `vf0C__Q23atn10LoadEffectFv` | GPR v55=@5109 de 128 a 140 (entre v35=path y fin) |
| 2144 | 15 | game/Em308InvertCrab | `vf10__15Em308InvertCrabFv` | GPR v54=@12972 de 130 a 143 (entre v41=@14414 y v40=@14416) |
| 1084 | 3 | game/EnemyQuarkSecond | `fn_8033D750__16EnemyQuarkSecondFv` | FPR v33=target de 87 a 0 (entre inicio y v124) |
| 1116 | 5 | atn/PacketPack | `fn_804EAA84__Q22MP8Manager2FP9CharaTaskii` | GPR anadir v66=@56006 - v41=sel(27) |
| 1636 | 12 | atn/PacketPack | `fn_804E6DD0__Q22MP8Manager2Fv` | GPR v46=@54703 de 50 a 52 (entre v39=head y v38=data) |
| 1196 | 7 | game/LibraryTask | `fn_80469D60__11LibraryTaskFPCvUii` | GPR v58=@4942 de 11 a 13 (entre v49=@4964 y v35=unlock) |
| 1352 | 11 | game/Em101LittleZesya | `fn_8025D90C__16Em101LittleZesyaFv` | GPR v54=@11805 de 84 a 0 (entre inicio y v32=this) |
| 892 | 4 | game/NewCampPartsHint | `vf30__16NewCampPartsHintFv` | GPR v70 de 109 a 113 (entre v66 y v64) |
| 868 | 4 | game/Em403WarLion | `resize__Q23std9vector<f>FUi` | GPR v34=@25040 de 144 a 0 (entre inicio y v98) |
| 904 | 5 | game/ChaserGuard | `fn_8017E650__11ChaserGuardFv` | GPR v75 de 15 a 16 (entre v74 y v73) |
| 860 | 5 | game/EnemyJill | `vf10__9EnemyJillFv` | GPR v54 de 37 a 57 (entre v33=input y fin) |
| 1816 | 22 | game/MiniMapTask | `fn_804AA490__11MiniMapTaskFv` | GPR v92 de 1 a 5 (entre v54=@10035 y v50=@10044) |
| 864 | 6 | Event/Puppeteer_CharaTask | `fn_8000EE8C__Q25Event5ActorFv` | GPR v38=chara de 54 a 0 (entre inicio y v57=@15717) |
| 1024 | 9 | Event/ActionActorBehavior | `fn_8054FBE0__Q25Event8SequenceFi` | GPR v40=@15998 de 94 a 95 (entre v39=@16000 y v38=@16002) |
| 1552 | 19 | atn/PostFxDamage | `fn_800AB774` | FPR v82 de 59 a 60 (entre v81 y v80) |
| 852 | 6 | atn/THPPlayer_unk | `fn_805B6120` | GPR v37=i de 5 a 0 (entre inicio y v133) |
| 812 | 6 | game/CosEditBase | `fn_801CDA00__11CosEditBaseFP15CosEditList_un` | GPR v47=@13286 de 44 a 50 (entre v41=@13298 y v40=i) |
| 804 | 6 | game/GameVoice | `fn_803EAC3C__9GameVoiceFP9CharaTask` | GPR v60 de 83 a 97 (entre v40=@14255 y v39=@14257) |
| 740 | 5 | game/GameEventScript | `fn_803A68B8__15GameEventScriptFR16ScriptResu` | GPR v49=@56280 de 1 a 2 (entre v43=maps y v41=entry) |
| 708 | 5 | game/GameTask | `fn_8036DDD4__8GameTaskFv` | GPR v65 de 2 a 14 (entre v53 y v52) |
| 864 | 9 | Event/Sequence | `__ct__Q25Event13ActorAnim_unkFRCQ25Event13Ac` | GPR anadir v40=@42940 - v47=@17367(26) |
| 508 | 2 | atn/Loader | `fn_8046ECDC__Q23atn6LoaderFi` | GPR v43=@5453 de 40 a 49 (entre v33=show y fin) |
| 776 | 9 | game/MapPartsGimmickLoc | `push_back__Q23std29vector<19GimmickLocSwing_` | GPR v42=@8948 de 109 a 116 (entre v35=@11531 y v34=@11533) |
| 512 | 3 | atn/WordWrap_unk | `overflow__Q23std62basic_stringbuf<c,Q23std14` | GPR anadir v42=@5764 - v90(4) |
| 744 | 9 | AI/AI_archer_attack01 | `fn_8001E730` | GPR v33=x de 49 a 0 (entre inicio y v49=@33137) |
| 992 | 16 | gmk/RotaryRoom | `fn_80425498__Q23gmk10RotaryRoomFv` | GPR v41=areas de 48 a 43 (entre v50=@8435 y v49=@8437) |
| 648 | 7 | game/Em308InvertCrab | `vf3C__15Em308InvertCrabFP10HitMsg_unki` | GPR v59=@13066 de 30 a 51 (entre v38=@14522 y v37=@14524) |
| 640 | 7 | game/Em308ParmCrab | `vf3C__13Em308ParmCrabFP10HitMsg_unki` | GPR v59=@12405 de 23 a 44 (entre v38=@14001 y v37=@14003) |
| 464 | 3 | game/CosEditPalette_unk | `fn_801D6390__16CosEditProtectorFv` | GPR v36=@11032 de 39 a 42 (entre v33=mark y fin) |
| 632 | 8 | atn/LayerOcclusionCPU | `vf14__Q23atn17LayerOcclusionCPUFPv` | GPR v52=@5624 de 0 a 1 (entre v48=@5629 y v45=@6336) |
| 836 | 14 | chr/ControlDamage | `vf0C__Q23chr20ControlDamageLastOneFv` | GPR v85=@15187 de 9 a 57 (entre v35=model y v34=c1) |
| 692 | 10 | game/TutorialTask | `__ct__13TutorialPopupFPQ23atn4TaskiP9CharaTa` | GPR v60 de 45 a 56 (entre v49=@9911 y v48=@12243) |
| 512 | 5 | atn/D3Anime | `vf14__Q23atn7D3AnimeFv` | GPR v50=@4510 de 32 a 38 (entre v44=@4607 y v43=@4611) |
| 648 | 9 | game/PopupTask | `vf10__9PopupTaskFv` | GPR v42=@9589 de 6 a 7 (entre v35=@9603 y v33=e) |
| 408 | 2 | game/CharaTask | `fn_8015EB2C__9CharaTaskFv` | FPR v33=frame de 12 a 0 (entre inicio y v45) |
| 612 | 9 | game/MenuCommonTask | `__ct__14MenuCommonTaskFPQ23atn4Task` | GPR v54 de 45 a 53 (entre v46=@3553 y v45=@7584) |
| 520 | 7 | game/GameScene | `fn_803CB618__9GameSceneFP18GameSceneRoute_un` | GPR v101 de 29 a 63 (entre v67=@38607 y v66=@38609) |
| 1556 | 44 | game/LastCocoonImago | `fn_8045DF34__15LastCocoonImagoFv` | GPR v35=player de 191 a 184 (entre v44=@22382 y v43=@22384) |
| 1516 | 43 | game/GameEventScript | `fn_80399148__15GameEventScriptFv` | GPR v40=e de 12 a 9 (entre v100 y v67=@30358) |
| 504 | 8 | atn/Model | `vf24__Q23atn5ModelFv` | GPR v33=i de 43 a 35 (entre v43=@26627 y v42=@26632) |
| 560 | 10 | game/GameTask | `fn_8036CA60__8GameTaskFi` | GPR v63 de 11 a 34 (entre v38=@33084 y v36=enemy) |
| 696 | 15 | AI/AI_archer_attack01 | `fn_8001EA18` | GPR v40=@18821 de 1 a 2 (entre v36=@33277 y v100) |
| 612 | 12 | game/MiniMapTask | `fn_804AAD68__11MiniMapTaskFP9CharaTaskPCQ23a` | GPR v75 de 24 a 42 (entre v57=@10668 y v56=@10669) |
| 500 | 8 | atn/PacketPack | `fn_804DC858__Q22MP8Manager2Fv` | GPR v37=@51413 de 0 a 1 (entre v36=list y v35=changed) |
| 852 | 21 | game/LibraryTask | `vf14__11LibraryTaskFv` | GPR v34=l de 92 a 72 (entre v55 y v54=@5094) |
| 736 | 17 | atn/EffectSystem_unk | `fn_8022D790` | GPR v43=@10958 de 34 a 38 (entre v38=count y v37=f) |
| 2316 | 75 | game/BattleTask | `fn_800FC410__10BattleTaskFP9CharaTaskP9Chara` | GPR v68=@26505 de 197 a 198 (entre v67=@26506 y v66=@37978) |
| 1728 | 54 | game/Em302Kraken | `vf0C__11Em302KrakenFv` | GPR v138 de 57 a 128 (entre v67 y v66) |
| 620 | 13 | game/Em208Queen | `vf14__10Em208QueenFv` | GPR v38=@12972 de 59 a 51 (entre v47=@11620 y v46=@11623) |
| 984 | 27 | game/Em202ForestSpider | `fn_80277DC4__17Em202ForestSpiderFv` | FPR v59 de 0 a 31 (entre v68 y v67) |
| 552 | 11 | game/BattleTask | `fn_8010ACCC__10BattleTaskFv` | GPR v80 de 32 a 34 (entre v78 y v77) |
| 468 | 8 | game/GameEventScript | `fn_803A5FF8__15GameEventScriptFR16ScriptResu` | GPR v48=@35474 de 1 a 2 (entre v43=@56018 y v42=@56020) |
| 536 | 11 | atn/LipSync_unk | `fn_8007A530__15LipSyncData_unkFPCci` | GPR v40=@4115 de 51 a 20 (entre v75 y v74) |
| 560 | 12 | gmk/SwingObject | `__ct__13SwingPart_unkFiPvP16SwingPartPos_unk` | GPR v38=@10659 de 70 a 0 (entre inicio y v37=@10661) |
| 500 | 10 | game/Em316LaserSphere | `fn_80319384__16Em316LaserSphereFv` | FPR v46 de 20 a 32 (entre v33=rate y v32=t) |
| 396 | 6 | MP/D2ACommonDialog | `fn_804AC96C__Q22MP15D2ACommonDialogFifii` | GPR anadir v36=@3000 - v46=@2988(26) |
| 460 | 9 | Event/ActionEffectPlay | `vf0C__Q25Event19ActionAnimationPlayFPQ25Even` | GPR v44=@20315 de 36 a 43 (entre v37=repeat y v36=task) |
| 1424 | 49 | game/Em302KrakenMp | `vf0C__13Em302KrakenMpFv` | GPR v123 de 42 a 109 (entre v56 y v55) |
| 380 | 6 | MP/D2AMpMenuLobby | `fn_804C2268__Q22MP14D2AMpMenuLobbyFi` | GPR anadir v34=task - v40=@12005(25) |
| 544 | 13 | game/Em001Necromancer | `vf14__16Em001NecromancerFv` | GPR v35=@13421 de 51 a 44 (entre v43=@11922 y v42=@11925) |
| 424 | 8 | game/GameEventScript | `fn_803AADCC__15GameEventScriptFR16ScriptResu` | GPR v50=@36454 de 1 a 2 (entre v43=@57940 y v42=@57942) |
| 436 | 9 | game/CharaTask | `fn_80160170__9CharaTaskFP11HitInfo_unkP9Char` | GPR v45=@79220 de 33 a 0 (entre inicio y v34=target) |
| 1028 | 38 | game/GameUI | `fn_803E454C__6GameUIFv` | GPR v58=@36369 de 137 a 139 (entre v56=@36373 y v55=@36375) |
| 816 | 29 | chr/ControlCannonLift | `vf10__Q23chr17ControlCannonLiftCFv` | GPR v74=@11561 de 0 a 68 (entre v81 y v80) |
| 352 | 7 | Event/Node | `fn_805389B8__Q25Event6ActionCFi` | GPR v37=manager de 40 a 0 (entre inicio y v33=n) |
| 344 | 7 | game/ItemManager_unk | `fn_80444564__9InventoryFi` | GPR v42=@15150 de 20 a 21 (entre v41=@15152 y v40=count) |
| 1392 | 59 | game/Em202ForestSpider | `vf114__17Em202ForestSpiderFv` | GPR v146 de 3 a 49 (entre v98=@13885 y v97=@13889); FPR v101 de 78 a 80 (entre v99 y v98) |
| 308 | 6 | game/CampSaveLoad | `fn_80117914__12MenuLoadTaskFPQ23atn4TaskP12G` | GPR v49 de 7 a 21 (entre v34=@8645 y v33=data) |
| 276 | 5 | game/AreaEffConfig | `fn_80043014__13AreaEffConfigFiPCc` | GPR v41=@5068 de 3 a 4 (entre v39=count y v38=n) |
| 308 | 8 | Event/Sequence | `fn_80541F18__Q25Event8SequenceFv` | GPR v43=@24986 de 23 a 24 (entre v42=@24987 y v41=@24988) |
| 376 | 13 | game/CharaTask | `fn_80179D44__9CharaTaskFv` | GPR v36=@89956 de 17 a 0 (entre inicio y v53) |
| 260 | 6 | game/GameVoice | `fn_803EBAC8__9GameVoiceFii` | GPR v47 de 10 a 20 (entre v37=@14486 y v36=i) |
| 236 | 5 | game/GameSoundControl | `fn_803CDF84__16GameSoundControlFv` | GPR v44 de 2 a 13 (entre v32=cur y fin) |
| 592 | 28 | game/LastCocoonEgg | `fn_80457C48__13LastCocoonEggFv` | GPR v53=@19639 de 52 a 66 (entre v39=@19667 y v38=@19669) |
| 264 | 7 | atn/WordWrap_unk | `xsputn__Q23std41basic_streambuf<c,Q23std14ch` | GPR v50 de 9 a 22 (entre v35=current y v34=n) |
| 2424 | 150 | game/GameScene | `fn_803CB820__9GameSceneFPCQ23atn7Vector3PCQ2` | FPR v123 de 86 a 87 (entre v122 y v121) |
| 332 | 12 | atn/Loader | `fn_8046E410__Q23atn6LoaderFv` | GPR v44=@5355 de 29 a 33 (entre v39=@7332 y v38=@7334) |
| 396 | 18 | gmk/WaitObject | `__ct__Q23gmk10WaitObjectFPQ23atn4Taskii` | GPR v62 de 7 a 33 (entre v36=@8794 y v35=arg) |
| 272 | 10 | atn/CompositeCache_unk | `fn_800D8458__Q23atn23CompositeCacheEntry_unk` | GPR v78=@727'78 de 0 a 1 (entre v77=@714'77 y v76) |
| 328 | 15 | Event/ActionEffectPlay | `vf0C__Q25Event20ActionColorGradationFPQ25Eve` | GPR v37=@22800 de 17 a 18 (entre v36=on y v35=a) |
| 328 | 15 | game/SkillEffect | `fn_8059A0B4__11SkillEffectFPQ23atn7EffFile` | FPR v33=@10324 de 11 a 0 (entre inicio y v45) |
| 392 | 20 | Event/DebugInfo_unk | `__ct__Q25Event19DebugInfoColumn_unkFRCQ25Eve` | GPR v43=@10241 de 45 a 50 (entre v38=@10254 y fin) |
| 296 | 13 | db/PlayerParam_unk | `fn_8021921C` | GPR v38=@7402 de 11 a 14 (entre v35=@7598 y v34=@7600) |
| 296 | 13 | db/PlayerParam_unk | `fn_80219344` | GPR v38=@7420 de 11 a 14 (entre v35=@7615 y v34=@7617) |
| 188 | 5 | game/TeamAIManager | `OnMembers_unk__13TeamAIManagerFPC13TeamMsgIn` | GPR v43=@8755 de 5 a 13 (entre v35=type y v34=i) |
| 216 | 8 | atn/LH_Binary | `fn_804707D4__10Loader_unkFPC12BinChunk_unkP1` | GPR v42=@3575 de 15 a 16 (entre v41=@5030 y v40=@5032) |
| 180 | 7 | game/ChaseManager | `fn_80183948__12ChaseManagerFv` | GPR v40 de 5 a 7 (entre v38 y v37) |
| 252 | 14 | chr/ControlAppear | `vf40__Q23chr13ControlAppearFv` | GPR v50 de 2 a 18 (entre v34=chara y v33=e) |
| 220 | 13 | game/NewCampPartsStatus | `vf3C__18NewCampPartsStatusFi` | GPR v46 de 11 a 17 (entre v40=@13179 y v39=@13183) |
| 824 | 82 | atn/LH_Material | `vf0C__Q23atn12LoadMaterialFv` | GPR v34=start de 1 a 16 (entre v45=@4980 y v40=@5326) |
| 336 | 28 | atn/NetManager | `__ct__Q33atn3net7ManagerFv` | GPR v63 de 15 a 42 (entre v36=@2115 y v35=@2120) |
| 200 | 13 | Event/EventParser_unk | `ParseSENA_unk__5EventFUiiPCcPQ25Event15Parse` | GPR v41 de 6 a 10 (entre v37=@10986 y v36=@34660) |
| 200 | 13 | Event/EventParser_unk | `ParseCUNA_unk__5EventFUiiPCcPQ25Event15Parse` | GPR v40 de 6 a 9 (entre v37=@30658 y v36=@38404) |
| 200 | 13 | Event/EventParser_unk | `ParseLANA_unk__5EventFUiiPCcPQ25Event15Parse` | GPR v40 de 6 a 9 (entre v37=@30666 y v36=@38419) |
| 200 | 13 | Event/EventParser_unk | `ParseSCNA_unk__5EventFUiiPCcPQ25Event15Parse` | GPR v40 de 6 a 9 (entre v37=@30674 y v36=@38434) |
| 200 | 13 | Event/EventParser_unk | `ParseCHNA_unk__5EventFUiiPCcPQ25Event15Parse` | GPR v40 de 6 a 9 (entre v37=@30682 y v36=@38449) |
| 200 | 13 | Event/EventParser_unk | `ParseATNA_unk__5EventFUiiPCcPQ25Event15Parse` | GPR v40 de 6 a 9 (entre v37=@30690 y v36=@38466) |
| 236 | 18 | atn/MaterialParser_unk | `fn_80080B34__12Material_unkFPQ23atn14ShaderD` | GPR v45 de 7 a 12 (entre v40=@9970 y v39=@14601) |
| 676 | 72 | game/MenuCommonTask | `fn_804A4494` | GPR v38=first de 2 a 7 (entre v32=cursor y v100) |
| 236 | 19 | atn/Model | `fn_80091C10__Q23atn9ModelBaseFPCQ23atn9Model` | GPR v45=@24470 de 10 a 14 (entre v41=@24479 y v40=@24481) |
| 264 | 23 | game/EnemyJill | `vf0C__9EnemyJillFv` | GPR v60 de 9 a 36 (entre v33=mat y v32=this) |
| 300 | 29 | atn/SequenceHolder | `fn_800C3E84__Q23atn14SequenceHolderFUi` | GPR v39=@6790 de 63 a 0 (entre inicio y v102) |
| 92 | 3 | atn/WordWrap_unk | `underflow__Q23std62basic_stringbuf<c,Q23std1` | GPR anadir v33=end - v35=@5690(4) |
| 124 | 8 | db/MemberList_unk | `fn_80217D9C` | GPR v40 de 7 a 8 (entre v39 y v38=@1077) |
| 116 | 7 | atn/FileSystem_unk | `fn_8046F460__Q23atn6LoaderFPCc` | GPR v37=@2296 de 9 a 0 (entre inicio y v46) |
| 120 | 8 | gmk/LandMine | `Start__Q23gmk8LandMineFv` | FPR v34=@8409 de 4 a 0 (entre inicio y v38) |
| 192 | 21 | game/TeamAIManager | `OnMsg20_unk__13TeamAIManagerFPC13TeamMsgIn_u` | GPR v35=@9399 de 18 a 0 (entre inicio y v54) |
| 436 | 63 | atn/ModelDraw_unk | `fn_8009B9E8` | GPR v40=m de 18 a 10 (entre v49 y v48=@7872) |
| 112 | 9 | Event/DebugInfo_unk | `clear__Q23std86__vec_storage_unk<Q23std59bas` | GPR v34=n de 6 a 7 (entre v33=p y v32=this) |
| 92 | 6 | game/CharaTask | `fn_8016D3F8__9CharaTaskFv` | GPR v35=@48222 de 3 a 5 (entre v33=result y v32=this) |
| 116 | 13 | game/NewCampPartsItem | `vf3C__16NewCampPartsItemFi` | GPR v37=@13491 de 10 a 4 (entre v44 y v43) |
| 116 | 13 | game/NewCampPartsHint | `vf3C__16NewCampPartsHintFi` | GPR v43 de 4 a 9 (entre v38=@10921 y v37=@10925) |
| 72 | 8 | game/BattleCharaTask | `FindPlace_unk__9GameSceneFi` | GPR v37=@28615 de 3 a 6 (entre v34=i y v33=id) |
