# CLAUDE.md — Decompilación de The Last Story (Wii, PAL `SLSP01`)

Repo `TheSoraHD/TheLastStoryDecomp` (plantilla decomp-toolkit + objdiff + ninja). El `main.dol` original (`orig/SLSP01/sys/main.dol`, SHA-1 `d4275869483fbc681f2ce6eddfbd9742e40c6b64`), los compiladores (`build/compilers/`) y `sjiswrap.exe` están en el repo privado `TheSoraHD/tls-build`: el entorno en la nube no necesita el PC. Comunicación con el usuario en español.

**Objetivo:** C++ que, compilado con el compilador original, da un `.dol` idéntico byte a byte. Una función solo cuenta si objdiff la da al **100%**.

> Este fichero se carga en cada sesión y en cada agente: **mantenerlo corto**. Nada de relatos de ramas ni listas de trucos aquí; van en `docs/` (ver abajo).

## Estado

- `causas12-20261228` (2026-12-28 21:56 - 2026-12-29 ~02:30, hasta 4 agentes, 12 tramos): **todas las funciones al 100 %**; **18085 / 18114 -> 18109 / 18109** (+24, 33 KB; el total baja en 5 por el relleno de cinco unidades, que no son funciones), codigo 99,54 -> **100 %** (enlazado 97,24 -> **100 %**), datos 99,12 -> **99,9997 %**, unidades **1074 -> 1092**, lost 0, sin bajadas. Del asm original solo sale el relleno de 4 bytes de `ut_TextWriterBase_pad_unk`. **Si cambia una cabecera y `main.dol` deja de salir, mirar primero `tools/decomp/enumcount.py`** (el numero de `@enum$24281` de `chr/control_appear`, que se alcanza con una lista de cabeceras elegida por el numero; pedido por el usuario). `tools/decomp/mwregs/planif.py` y `orden.cpp` (planificador de MWCC), `presupuesto.py` (presupuesto de inlining). Notas y decisiones pendientes: `docs/causas12-20261228.md`; formas: `docs/formas-causas12.md`.
- `causas11-20261226` (2026-12-26 11:00 - ~16:30, hasta 4 agentes, 14 tramos): undecima parte de causas; funciones **18042 -> 18085 / 18114** (+76048 B), codigo 98,52 -> **99,54 %** (enlazado 88,90 -> **97,24 %**), datos 97,15 -> **99,12 %**, unidades **1049 -> 1074** (PacketPack, atn/Model, Em201ZanGurgFinal, Em403WarLion, EffectSystem_unk, Event/Sequence, EventParser_unk...), lost 0, sin bajadas, labelcheck/rep100 mejores. Cortes: `atn/ModelSkin_unk`, `atn/DrawEntry_unk`, `game/GameMessageList`. Opcion `pad_symbol` en `libs_ref.json` (`tools/decomp/padsym.py`), solo `bte/bd` y Gecko_ExceptionPPC. `tools/decomp/mwregs/mwx.py`, `formtest.py`, `colas11.py`. Notas y decisiones pendientes: `docs/causas11-20261226.md`; formas: `docs/formas-causas11.md`; por que no enlaza lo que queda: `docs/causas11-20261226-enlace-cierre.tsv`.
- `decisiones-20261226b` (2026-12-26, solo documentacion): formas raras y cortes de causas11 aprobados; ControlAppear se queda al 100 % y sin enlazar (cambiado en causas12). Notas: `docs/decisiones-20261226b.md`.
- `decisiones-20261226` (2026-12-26, secuencial): decisiones de causas10 aprobadas (D1-D4); funciones **18038 -> 18042 / 18114**, codigo 98,48 -> **98,52 %** (enlazado 88,59 -> **88,90 %**), datos 96,58 -> **97,15 %**, unidades 1046 -> **1049** (THPPlayer_unk, LayerOcclusionCPU, D2A_Manager), lost 0, sin bajadas, labelcheck/rep100 iguales. Notas: `docs/decisiones-20261226.md`.
- `causas10-20261225` (2026-12-25 22:11 - 2026-12-26 ~07:00, hasta 4 agentes, 22 tramos): decima parte de causas, por unidades enteras; funciones **17969 -> 18038 / 18114** (+110176 B), codigo 97,00 -> **98,48 %** (enlazado 79,69 -> **88,59 %**), datos 93,57 -> **96,58 %**, unidades **1009 -> 1046** (GameEventScript, Event/Manager, GameTask, TacView, MaterialParser_unk, NewCampTask, Em204BigMulue, NewTitleTask, MSL locale, TextParser_unk...), lost 0, sin bajadas, labelcheck/rep100 iguales. Corte nuevo: `game/GameTaskTables_unk` (solo `.rodata`). `std/vector.h` (`operator=` en la clase) y `math/Vec.h` (constructor de copia de `Matrix3x4`) para todas las unidades. Lo que mas cierra: un local de tipo `enum`, que el optimizador no propaga. `tools/decomp/emunames.sh`, `shiftlabels.py`. Notas y decisiones pendientes: `docs/causas10-20261225.md`; formas: `docs/formas-causas10.md`; por que no enlaza lo que queda: `docs/causas10-20261225-enlace-cierre.tsv`.
- Lotes anteriores (hasta decisiones-20261225b, incluida): `docs/archivo/estado-hasta-causas4.md` (solo para `grep`).
- objdiff da 100% aunque cambie la condición de un salto (`beq`/`bne`): pasar `tools/decomp/mnemcheck.py <unidad>` a las funciones al 100%. Tras editar una unidad ya emparejada: `tools/decomp/pd.sh <unidad>` (un `dtk split`, ~1-2 min); varias a la vez: `tools/decomp/pdbatch.sh <unidades...>` (un solo split).
- Al cerrar un lote: sustituir estas tres líneas, añadir **una** fila a `docs/historial.md`, el resumen y las decisiones en `docs/<lote>.md`, y los hallazgos generales (una línea cada uno) en `docs/trucos-mwcc.md`.

## Dónde está cada cosa (leer solo lo que haga falta)

- `docs/formas-sintoma.md`: formas que han cerrado funciones, por sintoma del asm (300 lineas; detalle por cola en `docs/formas-causas3.md`, `-causas4.md`, `-causas5.md`, `-causas6.md`, `-causas7.md`, `-causas8.md`, `-causas9.md`, `-causas10.md`, `-causas11.md` y `-causas12.md`; leerlo antes de atacar una funcion atascada).
- `docs/trucos-mwcc.md`: trucos de MWCC, una línea cada uno. Buscar con `grep` cuando una función se atasque; no leerlo entero.
- `docs/entorno-nube.md`: montaje del entorno en la nube y receta de lotes en paralelo con agentes.
- `docs/historial.md`: lotes hechos, cifras y dónde están sus decisiones.
- `docs/mwcc-blockers.md`: bloqueos recurrentes investigados (qué **no** repetir).
- `docs/fuente-enlazable.md`: por qué un fuente con muchos 100% puede no enlazar nunca y cómo evitarlo (regla 10).
- `docs/inlining.md` (reglas R1–R5, `tools/inline_bench.py`), `docs/msl_cpp.md` (`basic_string`/`vector`/`list`), `libs/boost/README.md`, `docs/game_units.md`, `docs/classes.md`, `docs/splits-plan.md`, `tools/decomp/README.md`.
- `docs/archivo/CLAUDE_completo_2026-10-22.md`: el CLAUDE.md largo anterior (estado por unidad, hallazgos con ejemplos, notas de red/DWC). Solo para `grep`.
- **Ficheros grandes: nunca enteros, solo `grep` o rangos.** `config/SLSP01/symbols.txt` (3 MB), `splits.txt` (160 KB), `game_units.json` (60 KB), `docs/classes.md` (85 KB), `docs/game_units.md` (36 KB), las notas de lotes `docs/*-q*.md` (20–120 KB cada una), `build/SLSP01/report.json` y los `.s` de `build/SLSP01/asm` (usar `fasm.py`). Filtrar también las salidas largas de `ninja`, `regress.py` o `targets.py` (`| tail`, `grep`).

## Reglas innegociables

1. Match solo si objdiff da **100%**. Si no, `// NONMATCHING: X% - motivo` y seguir. Nunca contarla como hecha. `report.json` puede dar 100% donde `objdiff-cli diff` da 99,5–99,9%: no cuenta.
2. Prohibido `asm` inline y `#pragma` para forzar código; el C++ debe ser algo que un desarrollador habría escrito. Excepciones aprobadas (no ampliar sin permiso):
   - asm paired-single de `include/math/Vec.h` (copias, sumas, min/max `__VecMin`/`__VecMax`/`__VecMinMax`): `inline` genéricas de cabecera, con `// inferred:` y una dirección de ejemplo;
   - `#pragma explicit_zero_data on` (push/pop) solo alrededor de la definicion de un global que en el `.o` original esta a cero dentro de `.sdata` (MWCC lo manda a `.sbss` sin el pragma), con `// inferred:` y una linea en las notas por uso; aprobado para `atn/PostFxColorMatrix` y, el 2026-11-19, para cualquier unidad que lo necesite para enlazar;
   - asm de librería de `boost/detail/sp_counted_base_cw_ppc.hpp` (Boost 1.35.0 en `libs/boost`);
   - `OSInitFastCast` (`include/sdk/OSFastCast.h`, usada en `game/main`);
   - paired-single cuantizado GQR6 solo en `atn/ModelDraw_unk fn_8009BF3C` (`SetGQR6_unk`, `SetMatColor_unk`); el de `LH_Binary` **no** está aprobado;
   - asm de MetroTRK `targsupp.c`: cuatro stubs `asm` con `nofralloc` y `twi 31, r0, 0; blr` (el original es un `.s`), aprobado 2026-11-01;
   - MetroTRK `__exception.s` (`gTRKInterruptVectorTable`, `.init` 0x800043C4-0x800062F8): fichero `.s` ensamblado con el `as` de binutils (el original es un `.s`), aprobado 2026-11-03;
   - asm paired-single de `atn/ModelSkin_unk` (antes en `atn/Model`) `fn_80099F74` y `fn_8009A018` (skinning en la cache bloqueada, `nofralloc`), aprobado en `prompt-model` 2026-11-02;
   - asm inline paired-single de Nintendo en NW4R math (`ss_nw4r/src/math`: `SinCosFIdx`, `MTX34Zero`; fuente publica de NW4R), aprobado 2026-11-07;
   - `lwz` del puntero de pila (`0(r1)`) en `nw4r::db::VPanic` (`nw4r/src/db/db_assert.cpp`), aprobado 2026-11-07;
   - `#pragma ppc_iro_level 0` en `nw4r::snd::detail::AxManager::Init`; `-opt nostrength` solo en `dwc/src/base/dwc_base64.c`.
   - `goto` a la etiqueta de un caso desde un `case` adelantado en `DWC_ReportFriendData` (`dwc/src/base/dwc_account.c`: el original compara 2,3,1 y coloca 3,2,1), aprobado 2026-11-16.
   - `#pragma pack(push, 1)`/`pop` alrededor de cada struct de los mensajes de red de `atn/PacketPack` (payloads sin relleno), con `// inferred:`; solo ahi, aprobado 2026-11-16.
   - Aprobados 2026-11-20, con `// inferred:`, solo ahi: el local que nunca se lee de `atn/PBoneBasic` `vf10` (el original tiene sus tres stores muertos); el `goto` de `game/Em003LesserDaemon` `vf40` (`vf10` ya no lo necesita: el cuerpo dentro de un `if`, revision-parches-20261208); el macro `REGISTER_AI_SCRIPT` de `AI/AI_archer_attack01` `fn_8001C284` (la inline no cabe en el presupuesto de inlining con 64 llamadas).
   - Aprobados 2026-11-20 (codigo-20261120), con `// inferred:`, solo ahi: la relectura sin efecto de `D2ACommonDialog::sInstance->m4C` al final de `MP/D2AMpMenu` `fn_804B3494` (el original relee el campo); (el `goto` de `game/Em303KrakenFootMp` `vf104` ya no se usa: causas6).
   - Aprobados 2026-12-01 (decisiones-20261201), con `// inferred:`: `atn::Copy_unk` (`include/atn/Copy_unk.h`, copia de su argumento por una inline) solo donde ningun accesor con nombre da el codigo del original (Em403WarLion fn_80329ED8, GameEventScript fn_803A372C); la inline plantilla `SetText_unk` con todos los argumentos por `const&` solo en la llamada de "ampm" de `game/CampSaveLoad` `fn_80119F0C`.
   - Aprobado 2026-12-03, con `// inferred:`, solo ahi: la puesta a cero de `center` (`lbl_807C7030`) que la posicion de la cabeza sobrescribe en `game/Em202ForestSpider` `fn_80278218` (cierra tambien `vf170`, que la inlinea).
   - Aprobado 2026-12-04, solo en `libs/smg2/src/RVL_SDK/os/OSNet.c` (`smg2/src/RVL_SDK/os/OSNet.c`): `__declspec(noinline)` en las funciones debiles y estaticas del SDK (commit 1dec6b6).
   - Aprobado 2026-12-07 (decisiones-20261207), con `// inferred:`, solo ahi: la conversion muerta de `mColor` a 0-255 (`ColorToU8_unk`) y los stores muertos de `gmk/DropItem` `vf14`.
   - Aprobado 2026-12-10 (decisiones-20261210), con `// inferred:`, solo ahi: la funcion inventada sin llamadas `LightBackDir_unk` de `atn/Light_unk` (el enlazador la quita; deja el -1.0f de fn_80079994 en su sitio del pool).
   - Aprobado 2026-12-11, con `// inferred:`, solo ahi: asm paired-single de `atn/LH_Binary` (`fn_80471FD0`, funcion asm entera; desde causas5 en `atn/LH_BinaryLoader_unk`) y `atn/LayerOcclusionCPU` (`fn_800B4390`, funcion asm entera), y las inline de una instruccion de `include/atn/QuantS16_unk.h` (`mtspr` de GQR6, `psq_l` s16 por GQR5/GQR6, como `OSs16tof32` del SDK) en esas dos unidades. El port conserva el C equivalente en su copia (`#if TARGET_PC`).
   - Aprobado 2026-12-12 (enlazar5), con `// inferred:`, solo ahi: la asignacion muerta a `mode` (`int mode = 4; if (m524 != 0) mode = 1;`, sobrescrita despues) de `Event/DialogHead` `vf10` (el `lwz m524; cmpwi` muerto del original).
   - Aprobado 2026-12-13 (mixto4, D1 de mixto3), con `// inferred:`, solo ahi: la inline asm `__MtxCopyLastFirst_unk` de `atn/Model` `fn_80091A90` (las seis cargas paired-single de `__MtxCopy` y las escrituras con el ultimo par primero; ninguna forma en C da ese orden). El port conserva el C equivalente (`#if TARGET_PC`).
   - Aprobado 2026-12-05 (enlazar4), solo ahi: el `goto` que entra por la prueba en el bucle de busqueda de `Loader::Find_unk` (`include/atn/LoaderFind_unk.h`, `__find_if2_unk`).
   - Aprobados 2026-12-17 (decisiones-20261217b), con `// inferred:`, solo ahi: el `found++` que nadie relee de `game/ItemManager_unk` `Inventory::fn_80445130` (el original conserva la llamada y su `cmpwi` sin salto) (La forma provisional de `game/CharaTask` `fn_80160170` ya no se usa: causas4, 2026-12-23.)
   - Aprobado 2026-12-18 (D1 de causas2), con `// inferred:`, solo ahi: la llamada sin efecto `RouteState_unk(this, OpenOf_unk(m48));` de `game/NewCampPartsMapSelect` `vf20` (el original busca la ruta y deja un `cmpwi` sin salto).
   - Aprobados 2026-12-18 (decisiones-20261218, D1 de causas3), con `// inferred:`, solo ahi: la funcion inventada sin llamadas `fn_EfpInfoList_unk` delante de `atn/EffectManager` `fn_8023A680` (en lugar del volcado CSV de depuracion que quito el enlazador; deja "EfpInfoList" en su sitio del pool), y el `timeout` escrito por un puntero al propio local (`u32* pTimeout = &timeout;`) en `dwc/src/base/dwc_transport` `DWCi_TransportProcess` (la forma de NitroDWC, asignacion directa, no da el reparto de Wii/1.3; probadas 12 formas naturales).
   - Aprobado 2026-12-22 (D4 de causas3), con `// inferred:`: funciones muertas (sin llamadas; el enlazador las quita) con las cadenas de una funcion que quito el enlazador, en cualquier unidad, solo si la funcion que se cierra llega al 100 % con ella y el pool de cadenas del original demuestra que esas cadenas estaban ahi; una linea en las notas por uso.
   - Aprobados 2026-12-23 (decisiones-20261223), con `// inferred:`, solo ahi: `const unsigned int& step = 1;` en el bucle de `__destroy_back_unk` de `include/Event/EventSpVector_unk.h`; los diecisiete `((void)0)` de `use_facet` en `MSL_C++/msl_iostream_unk.h`; la copia `rot2` que nadie lee de `chr/ControlAttackBase` `ControlSwapAttack::vf0C`; el punto que la inline no usa en `game/CharaTask` `fn_8017A504`; `chara` por `CharaTask*&` en `FindNearest_unk` de `game/TeamAI_unk` `fn_805B1E5C`; la especializacion de `__push_front_unk` de `game/Np131LivingArmor` (la copia `PickArmorStand2_unk` ya no se usa: causas5).
   - Aprobados 2026-12-23 (decisiones-20261223b, D1-D6 de causas5), con `// inferred:`, solo ahi: el local que nadie lee de `Event/ActionActorPosition` `ActionActorEyes::vf0C`, `game/Em203GreaterDaemonRed` `SelectHover_unk`, `game/EnemyQuarkStand` `fn_803494AC`, `game/EnemyQuarkSecond` `fn_8033D040` y el constructor de `game/Em206EggMonster`; la especializacion de `__push_front_unk` de `game/Em301LShade` y `game/Em302Kraken` (x2); las funciones muertas de `db/SpText_unk`, `game/LastCocoonQuadruped` y `atn/CompositeIntensityTintMulti`; `STD_STRING_CTOR_OUT_UNK` de `std/string.h` solo en `AI/AI_archer_attack01`; la vista `StringWords_unk` de `chr/CharaEquip_unk` `fn_80564340` (en el port, `c_str()`); el valor devuelto en un struct de un campo de `ControlAttack` ctor, `CharaStatus` `fn_8012B3E8` y `CharaTask` `fn_80178668`, y las especializaciones de miembros de `std::vector` en un `.cpp` que ya estan en el fuente.
   - Integrados 2026-12-24 (causas6, con las cinco condiciones del usuario), con `// inferred:`, solo ahi: el local que nadie lee de `game/EnemyQuarkSecond` `fn_8033EF90`, `game/CosEditProtector` `fn_801D3DF4` y `atn/EffectDesc_unk` `fn_80234CD8`; la llamada cuyo resultado no se usa de `atn/Model` `ModelBase::vf10`; el segundo `d1.z = 0.0f` de `Event/ActionEffectPlay` `ActionCheck::vf08`; el valor en un struct de un campo de `game/GameEventScript` `fn_8039D4C4` y el objeto de un campo de `db/OptionParts_unk` `fn_8020C5D4`; las especializaciones de miembros de `std::vector` de `Event/DebugInfo_unk`, `Event/EventParser_unk`, `Event/Sequence`, `db/ArrowSet_unk`, `game/MapPartsArea`, `game/EnemyQuarkSecond`, `game/NewCampPartsItem`, `game/ChaserGuard`, `game/U16Table_unk` y `atn/LH_MotionSet`.
   - Aprobados 2026-12-24 (decisiones-20261224), con `// inferred:`, solo ahi: la puesta a cero sobrescrita de los constructores de `game/Em302Kraken` y `game/Em302KrakenMp` y el terminador `{{0, -1}}` de sus tablas (en el port, `{"", -1}`); la de `m14B8` en `game/Em203GreaterDaemonRed` `fn_8029795C`; el primer valor que nadie lee de `Event/ActionActorPosition` `ActionActorEyes::vf08`, `game/Em203GreaterDaemon` `fn_80290AB4` y `game/Em202MothersSpider` `vfFC`; `SimpleArray<int>::operator=` especializado en `game/GameScene`.
   - Integrados 2026-12-24 (causas7, con las cinco condiciones del usuario), con `// inferred:`, solo ahi: el local, objeto o copia que nadie lee de `Event/ActionCameraMode` `vf0C`, `game/GameUI` `fn_803D2A6C`, `game/Em206EggMonster` `fn_802C5F5C`, `game/LastCocoonImago` `fn_8045EDEC`, `game/Em316LaserSphere` `fn_80318720`, `game/Em203GreaterDaemon` `fn_8028CFE0`, `game/Em206CocoonMp` `fn_802BF5C0` y `game/CharaTask` `fn_8014C540`; la asignacion repetida de `game/Em309Ghoul` `fn_80302F94`; el valor en un struct de un campo de `game/GameUI` `fn_803DBD44`; las especializaciones de miembros de `std::vector` de `atn/PacketPack` (`PPCharaEntry_unk`, `PPPlayer_unk`) y `Event/Manager` (`ColorMatrixParam_unk`).
   - Aprobados 2026-12-25 (decisiones-20261225), con `// inferred:`, solo ahi: el local `rtAligned` alineado a 64 bytes (`__attribute__((aligned(64)))`) de `atn/ColliTest_unk` `fn_8005339C`; el color como constante de 64 bits (`0xAAFFFFAAll`) de `atn/PacketPack` `fn_804F50DC`.
   - Integrados 2026-12-25 (causas8, con las condiciones del usuario), con `// inferred:`, solo ahi: el local, valor o cuenta que nadie lee de `atn/Rain` `fn_800B28F8`, `game/CharaTask` `fn_80172EFC`, `game/Em101LittleZesya` `fn_8025EAE4`, `game/HomeButton_unk` `HBMRsoDraw`, `game/TeamAI_unk` `SelectPoint_unk` y `chr/ControlStickByQuark` `ControlReflectLaser::vf0C`; el struct de un campo de `atn/SequenceHolder` `fn_800C3E84`; `__insert_realloc_unk` especializado (`std/vector_podbuf_unk.h`) en `game/LibraryTask` y `game/CosEditItemList_unk`; las funciones muertas de `atn/FileSystem_unk`, `atn/EffectManager`, `game/GameUI`, `game/GameCamera_unk`, `game/Em202_01_BSpider`, `game/EnemyQuarkStand` y los tres `game/Em203GreaterDaemon*`. Con la regla de funciones agotadas, aprobadas 2026-12-25, solo ahi: tabla «Formas raras nuevas» de `docs/causas8-20261225.md` (Em316LaserSphere, Event/Node, atn/Model `vf14`, PostFxGamma, LH_Model, Event/Dialog, Puppeteer_CharaTask `fn_80013558`, PassBoard, Font_unk `fn_8006F684`, EffectManager `fn_8023AE34`). `STD_STRING_CTOR_OUT_UNK` ya no existe.
   - Integrados 2026-12-25 (causas9, con las condiciones del usuario), con `// inferred:`, solo ahi: tabla «Formas raras integradas» de `docs/causas9-20261225.md` (tipos ya aprobados: miembros de `std::vector`/`SimpleArray` especializados, valores en un struct de un campo, locales o asignaciones que nadie lee, funciones muertas y tablas sin uso solo para enlazar). Con la regla de funciones agotadas, aprobadas 2026-12-25 (decisiones-20261225b), solo ahi: tabla «Formas raras nuevas» del mismo documento. (`__zero_unk` de `locale::__global` ya no se usa: causas10.)
   - Integrados 2026-12-26 (causas10, con las condiciones del usuario), con `// inferred:`, solo ahi: tabla «Formas raras integradas» de `docs/causas10-20261225.md` (tipos ya aprobados) y, con la regla de funciones agotadas, aprobadas 2026-12-26 (decisiones-20261226), tabla «Formas raras nuevas» del mismo documento. (`CopyVec2_unk` de `Event/Manager` ya no se usa: causas11.)
   - Integrados 2026-12-26 (causas11, con las condiciones del usuario), con `// inferred:`, solo ahi: tabla «Formas raras integradas» de `docs/causas11-20261226.md` (tipos ya aprobados) y, aprobadas 2026-12-26 (decisiones-20261226b), sus tablas «regla de las 40» y «regla de las 20». `pad_symbol` (relleno del ultimo simbolo de una seccion), solo `bte/bd` y Gecko_ExceptionPPC.
   - Integrados 2026-12-29 (causas12, con las condiciones del usuario), con `// inferred:`, solo ahi: tabla «Formas raras integradas» de `docs/causas12-20261228.md` (tipos ya aprobados) y, **por revisar**, su tabla «regla de las 40». `#pragma explicit_zero_data`: un uso nuevo, `lbl_8087D81C` de `atn/ModelDraw_unk`. `include/chr/control_appear_headers_unk.h`: cabeceras elegidas por el numero del enum, solo en `chr/control_appear` (pedido por el usuario, 2026-12-29).
   - Aprobados 2026-12-26 (decisiones-20261226), con `// inferred:`, solo ahi: `volatile BOOL isValid` de `THPReadBuffer` (`atn/THPPlayer_unk`; lo escribe el callback de lectura del disco); la inline `asm` de un `fsel` `MaxDepth_unk` de `atn/LayerOcclusionCPU` `fn_800B5528`; la copia paired-single de `D2A_TableUV_unk` (la de `__Vec4Copy` con el origen primero) en la tabla de `atn/D2A_Manager`. En el port, su C equivalente (`#if TARGET_PC`).
   - Funciones agotadas (usuario, 2026-12-25): con al menos 40 formas naturales probadas, vale cualquier forma sin `asm`, `#pragma`, `goto` ni `volatile` que de el 100 %, con `emu.py` igual, el rastro del original en `// inferred:` y una fila en las notas del lote para que el usuario la revise.
   - Permisos generales (usuario, 2026-12-26), solo con el resto de la funcion igual, `emu.py` igual, `// inferred:`, commit propio y fila en las notas para que el usuario la revise: inline `asm` de una o dos instrucciones que el compilador no genera desde C, si es lo unico que falta (no para mover registros ni reordenar); `volatile` en un miembro o global que escribe un callback o una interrupcion; 20 formas naturales en vez de 40 en la unica funcion que impide enlazar una unidad de 10 KB o mas (`linktest.py` a 0 con ella).
   - Aceptados (no son pragma): `__declspec(noinline) inline` (`MP/CryptMP`), `__declspec(noinline)` sin `inline` en funciones fuertes que el original llama con `bl` y MWCC inlinearía (AI_archer_attack01, 2026-10-29) y asserts vacíos `((void)0)` para el umbral de autoinline. `dont_inline`/`inline_depth`/`auto_inline` no sirven con `-ipa file`.
3. Avisar y explicar antes de tocar `splits.txt`, `symbols.txt` (salvo renombrados), `configure.py`, `config.yml` o flags.
4. No tocar ni subir ficheros originales (`orig/`, `.dol`, ISO, assets).
5. Trabajar en rama, nunca en `main`; un commit por función o grupo pequeño. Mensaje: `Match Clase::metodo (0x<dirección>)` + líneas de atribución del sistema. `git push` solo con permiso explícito en la sesión.
6. Nada destructivo (`reset --hard`, `push --force`, `rm -rf` fuera de `build/`) sin confirmación. No salir del repo.
7. No inventar: tipos y nombres deducidos con `// inferred: motivo`. Comentarios de código en ASCII (sjiswrap).
8. Tras 10–15 intentos distintos sin 100%, dejar `NONMATCHING` y pasar a la siguiente.
9. No reescribir código ya matched sin necesidad; no cambiar compilador ni flags globales para forzar un match; no cambiar firmas/layouts compartidos sin comprobar que nada baja. Excepcion aprobada 2026-12-04: compilador por unidad (`mw_version` en `game_units.json`, leido por `configure.py`) solo `Wii/1.5` en `atn/SinusCurve` y `game/Em206CocoonMp`; ampliada el 2026-12-04 (familias2) a `game/MapPartsBase` (desde causas6, `game/MapPartsArea`; `game/MapPartsBase` va con Wii/1.3) y `game/GameCamera_unk`, y el 2026-12-23 a `Event/Manager`. `add_relocations` de `config.yml`: solo las 16 aprobadas el 2026-12-23 (BoneCalc_unk y atn/Model `fn_800991D0`).
10. **El fuente tiene que poder enlazar**, no solo dar porcentaje (ejemplos y motivos en `docs/fuente-enlazable.md`):
    - Orden del `.dol`: `ordercheck.py <unidad>` con 0 fuera de orden en cada commit (`reorder.py` lo arregla).
    - Prohibido declarar o definir con `extern "C"` un nombre mangled (`__ct__…`, `__dt__…`, `__vt__…`, `Func__FR…`) y escribir el puntero de vtable a mano (`*(void**)this = __vt__…`): declarar la clase (`_unk` con relleno si hace falta) o incluir su cabecera; vtable y RTTI las emite el compilador.
    - Métodos y virtuales como miembros de su clase (`vfXX`, `fn_<addr>`), no como `extern "C"` con un `self` (`extern "C"` solo para funciones sin clase); un mismo objeto, un solo tipo en una cabecera, no una vista parcial por fichero.
    - Datos del propio split (`.data/.rodata/.bss/.sdata/.sdata2`) definidos en el fuente; `extern lbl_` solo para datos de otras unidades.
    - Un commit que solo sube el fuzzy no es avance; no bajar a `NONMATCHING` funciones para "cubrir" la unidad.
11. Codex y cualquier otro agente siguen estas mismas reglas (`AGENTS.md` remite aquí): nada de commits directos en `main`; rama, checklist y merge.
12. **Trabajo secuencial por defecto: no lanzar agentes/subagentes sin preguntar antes al usuario** (aunque `docs/entorno-nube.md` tenga la receta de lotes en paralelo).

## Entorno

- Juego: `Wii/1.3`, `-ipa file`, `-func_align 4`, `-RTTI on`, `-str reuse,readonly`, `-sdata 4 -sdata2 4`, `-use_lmw_stmw on`, `-enc SJIS`. Con `-ipa file` las funciones se emiten en el orden del fuente: escribir los `.cpp` en el orden del `.dol`.
- Enlazador `GC/1.3.2` (único que da el `.dol` exacto). Runtime `GC/3.0a5.2`. SDK `Wii/1.1`; red (NCD/NET/NHTTP/NWC24/SO/SSL) `GC/3.0a5.2`; DWC y GameSpy `Wii/1.3 -func_align 16 -sdata 0 -sdata2 0`; NW4R SND `GC/3.0a5.2`.
- Unidades del juego: `config/SLSP01/game_units.json` (`name`, `classes`, `matching`), fuente en `src/<name>`. Librerías: `config/SLSP01/libs_ref.json` (escribir con `json.dumps(d, indent=1, ensure_ascii=False)` sin salto de línea final).
- `"matching": true` solo si todas sus funciones están al 100% **y** `ninja` da `main.dol: OK`. Una unidad con `matching: false` no se enlaza: `main.dol: OK` no la valida, y objdiff no compara valores de `.sdata2` ni cadenas: pasar `poolcheck.py`.
- Nombres: `<familia>/<Clase>.cpp`; `_unk` = nombre inventado; `<ruta>_cont.cpp` = continuación de una unidad enlazada (fusionar al decompilarla).
- Montaje en la nube: `docs/entorno-nube.md`.

## Comandos

```bash
python3 configure.py <flags>                       # tras tocar splits/symbols/libs_ref/game_units/configure
ninja                                              # todo + CHECK SHA-1 (main.dol: OK)
ninja build/SLSP01/src/<unidad>.o                  # una unidad (NonMatching no se recompila con ninja a secas)
build/tools/objdiff-cli diff -p . -u main/<unidad> <símbolo> -o - --format json-pretty
python3 tools/decomp/targets.py [--max-unit N] [--funcs 256]   # objetivos
python3 tools/decomp/fasm.py <unidad> <addr|nombre>            # asm objetivo compacto
python3 tools/decomp/cmp.py <unidad> [filtro] [-v]             # OK/DIFF por función (no mira destinos de salto)
python3 tools/decomp/mnemcheck.py <unidad> [-a]                # funciones al 100% con algún mnemónico distinto (beq/bne)
python3 tools/decomp/odiff2.py <unidad> <símbolo>              # instrucciones distintas
python3 tools/decomp/fnstat.py <unidad>                        # estado por función
python3 tools/decomp/xref.py <nombre>                          # referencias en todo el DOL
python3 tools/decomp/pairnames.py <unidad> [--apply]           # renombra fn_/lbl_ desde nuestro .o (revisar antes)
python3 tools/decomp/regress.py <now/report.json> <ref/report.json>   # funciones perdidas (lost: 0)
python3 tools/decomp/fuzzdrop.py <now/report.json> <ref/report.json>  # bajadas de fuzzy
python3 tools/decomp/poolcheck.py [unidad...]                  # floats de .sdata2 y cadenas frente al .o original
python3 tools/decomp/poolorder.py [--funcs] [unidad...]        # orden de @stringBase0 frente al original
python3 tools/decomp/ordercheck.py <unidad> [-v]               # orden del fuente frente al .dol (fuera de orden / faltan)
python3 tools/decomp/reorder.py <unidad> [--dry]               # reescribe el .cpp en orden del .dol (luego cmp.py)
python3 tools/decomp/autoscan.py --min 0x100 [--unit X] [--data]      # tramos auto_ (borrar antes build/SLSP01/asm)
tools/decomp/try.sh test.cpp                                   # compila un fichero suelto con flags del juego
tools/decomp/mkref.sh                                          # referencia en $REF (report, labelcheck, rep100) tras build limpio
tools/decomp/precommit.sh [--pd] <unidades...>                 # todas las comprobaciones antes de un commit: PRECOMMIT OK/FAIL
```

## Flujo por unidad/función

1. `targets.py` → objetivo. **Antes de escribir, comprobar que el split cubre el fichero real** (pool `@stringBase0`, `.sdata2`, `.sbss`, funciones vecinas): si no, casi nada llega al 100%.
2. `fasm.py` para el asm; `grep` en `symbols.txt` y `docs/classes.md` por la clase o la dirección; cabeceras de `include/` y funciones vecinas ya hechas.
3. Escribir el C++ en el orden del `.dol` (comprobar con `ordercheck.py`) con las clases reales (regla 10); compilar la unidad; `cmp.py`/`odiff2.py`; iterar.
4. Si se atasca: `grep -i <palabra> docs/trucos-mwcc.md docs/mwcc-blockers.md`.
5. Al 100%: `pairnames.py --apply` (revisar), `matching: true` si toda la unidad lo está, `configure` + `ninja`, `main.dol: OK`, `regress.py` lost: 0. Commit.

## Convenciones

- Virtuales sin nombre `vfXX` (offset en la vtable); no virtuales `fn_<addr>` dentro de su clase; externos sin clase `extern "C"` con nombre automático (`fn_8005B9CC`, `lbl_8087EF68`); clases desconocidas `<Algo>_unk` con `// inferred:`; miembros `mXX` (`m04`) o `field_0x10[4]` si no se conoce el tipo.
- Borradores: `// DRAFT: <qué falta>` encima del `// NONMATCHING` de una función que no hace lo mismo que el original (stub, partes sin escribir, sin comprobar); `tools/decomp/drafts.py [--route]` los lista. Ver `docs/fuente-enlazable.md` §6.
- `chr::Chara_unk` = `CharaTask`. Tipos reales del motor: `atn::Vector3`, `atn::Matrix3x4` (`include/math/Vec.h`), `atn::CsvBase<...>`/`Csv`/`CsvU`/`CsvTabU` (`include/atn/Csv.h`), `atn::Loader`.

## Antes de dar una tarea por terminada

- [ ] Función al 100% en objdiff; proyecto compila sin warnings nuevos; `main.dol: OK`.
- [ ] `regress.py` lost: 0 y `fuzzdrop.py` sin bajadas contra el `report.json` guardado **antes** de empezar (nunca contra uno regenerado tras el cambio); `poolcheck.py` sin avisos nuevos en lo tocado.
- [ ] `ordercheck.py` sin funciones fuera de orden; sin `extern "C"` con nombres mangled ni vtables escritas a mano (regla 10).
- [ ] Sin asm ni pragmas fuera de las excepciones; comentarios `// inferred:` puestos.
- [ ] Commit en la rama; sección "Estado" y `docs/historial.md` al día si cambió el estado.

## Mapa del `.dol` (`.text`)

| Rango | Contenido |
|---|---|
| `0x80004000–0x800062F8` | `.init`: `__start.c`, `__ppc_eabi_init.c`, `__mem.c` |
| `0x800081C0–0x800DE000` | Motor `atn::` (ficheros `atn_*.cpp` en orden alfabético) |
| `0x800DE000–0x805BFAC0` | Juego (`Event::`, `AI::`, `gmk::`, `chr::`, `MP::`…), todo partido en unidades con nombre |
| `0x805BFAC0–0x8067A034` | RVL SDK, NdevExi2A, MetroTRK |
| `0x8067AA78–0x8068B610` | MSL_C |
| `0x80695358–0x80697D34` | Runtime |
| `0x80697BB8–0x80705300` | `Gecko_ExceptionPPC.cp`, red del SDK, DWC, GameSpy |
| `0x80703F30–0x807263DC` | NW4R (snd, lyt, db, ut) |
