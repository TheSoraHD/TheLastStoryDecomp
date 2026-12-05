# port-propuestas10-20261205: cambios del port de PC llevados a la decomp (sincronización 20)

Rama `port-propuestas10-20261205`, sacada de `main` en `63b62fc` (enlazar4-20261205). 2026-12-05, de 16:21 a 22:50, secuencial y sin agentes.

Se hizo dentro de la sesión de sincronización 20 del port (`TheSoraHD/TheLastStory-PortTest`, rama `sync-decomp20-20261205`). El objetivo era que la decomp recogiera lo que el port tenía que resolver con `#if TARGET_PC`, siempre que el cambio fuera neutro para MWCC. Hay tres tipos:

- datos del `main.dol` definidos en el fuente (regla 10);
- tipos y firmas reales en vez de vistas y casts;
- formas de C++ que clang acepta y MWCC también.

## Resultado

- **16580 / 18114** funciones, sin cambios. Código 68,64 %, unidades 769. Datos objdiff 57,437 -> 57,445 % (+120 B: .sdata de siete unidades y las tablas de WindyItem, GameUI, Em310Gargoyle, AI_archer y D2A_Texture).
- Comprobaciones tras cada commit (`precommit.sh`):
  - `main.dol: OK`;
  - `regress.py` lost 0 y `fuzzdrop.py` 0 contra el `report.json` de `63b62fc`;
  - `ordercheck.py` 0;
  - labelcheck y rep100 iguales.
- `poolcheck.py`: mismos avisos que `main` en las 99 unidades tocadas. Lo comparé con un worktree de `63b62fc`.
- Avisos del build limpio: 367 (como mucho 380).
- **Sin bajadas.** Las pruebas que bajaban se quitaron; están en «Fuera y por qué».
- `symbols.txt`:
  - un renombrado, `fn_800C0900__Q23atn13RenderManagerFiiiPCQ23atn6Sphere`;
  - el re-emparejado de `@N` de `pd.sh` y `relab13` en BattleTask, RenderSystem_unk y D2A_Task.

## Qué entró

| Commit | Qué |
|---|---|
| `d19bbd5` | Define the .sdata of seven units with the values of the original (port missing_data) |
| `449f9b2` | GameSaveBanner, CsvBase: C linkage on the two separators that atn/Csv.h declares extern "C" |
| `958ab6a` | Braces around four case bodies that declare a local (Augur, FragileObject, CharaTask, SoftKeyboardU) |
| `7f4d36e` | fn_8003EA3C: the last two arguments are the Vector3 pointers of the definition in 12 local declarations |
| `3018388` | BattleCalcParam_unk: the four flags at the top of m80 as the bitfields of DamageResult_unk |
| `b7ed309` | Parent words of the red-black tree nodes as __msl_size_t (std/tree.h and four node views) |
| `cfb722d` | BattleTask: @N labels re-paired from the original offsets after the BattleCalcParam_unk bitfields (relab13) |
| `add44ed` | RenderSystem_unk: resets PostFxManager::mAlloc.mUsed by the member instead of +0x54 |
| `cd9d8af` | RenderSystem_unk: @N re-paired after the atn/PostFxManager.h include (relab13; labelcheck equal to main) |
| `eb9e0e9` | MemoryTag: one placeholder enumerator so that the heap numbers are valid values of the enum |
| `eff25f7` | MiniMapTask fn_804ABF08: ModelBase::mFlags instead of the word at +4 (same code, labelcheck equal) |
| `b5c8166` | EnemyQuarkStand: RainSkill list advances by sizeof(HitInfo_unk*) instead of 4 |
| `586a9f7` | Wide string functions declared with the size type of MSL (unsigned long) in five declarations |
| `004a535` | CampSaveLoad: C linkage on lbl_8077A0A8, as atn/Csv.h declares it (same code) |
| `bafb691` | D2A_Texture: the element arrays of D2A_Layout_unk by member instead of this + offset (same code) |
| `78e78da` | D2A_Task fn_801F4DDC: D2A_Message::mLineSpace instead of the float at +0x130 (same code; @N re-paired with relab13) |
| `b7515f4` | Explicit instantiations of std members at namespace scope (CharaPathMove, DialogHead, Puppeteer_CharaTask) |
| `a0a5140` | WindyItem: the three sound names and their table defined in the source (.rodata of the unit) |
| `43d6c48` | GameUI: the HUD sound names, their table and the skill icon messages defined in the source (.rodata) |
| `c5f3570` | Em310Gargoyle: the per-type data table lbl_80787F68 defined in the source (.data, values of the original) |
| `c7d805a` | AI_archer_attack01: the two flags of the script map insert defined in the source (.sdata: true, false) |
| `c6a0f4b` | D2A_Texture: the degrees-to-radians constant lbl_80882CB4 defined last in the source (.sdata2) |
| `f82c4ce` | Pad_unk (x3), SpText fn_8021BE98, SoundManager (x2): defined with an int result, as most callers declare them |
| `ae845b5` | ControlCliffhang, Sequence: members of other classes defined outside the unit's namespace (closed and reopened) |
| `5fb0345` | Model: the ModelJoint_unk accessors outside namespace atn (same code, labelcheck/ordercheck equal) |
| `2937be5` | Em003LesserDaemon: the local broken of vf10 assigned after its declaration (the goto to update jumps over it) |
| `5eef16b` | GameSystem_unk: fn_800A5920/fn_800A59F0 declared with the int result of their definitions (same code) |
| `3abc8e7` | EnemyInfo_unk::m20 is the 4-byte character id of gs::NpcSetPoint (int, cast to the void* data of the constructors) |
| `71ac8d0` | Strings of PTR32 members passed to sprintf with a (const char*) cast (MapPartsLocatorSet, MaterialParser_unk, Model, Shader_unk) |
| `0527856` | IffChunkFile_unk: the self-relative offsets of the chunk table are signed ((int) in the additions) |
| `7611d5c` | LoadVtxDesc_unk m10/m14 and LoadVtxStream_unk m18 typed (attribute mask, vertex size, vertex count) |
| `b8e0a78` | fn_80206B9C declared bool (as its definition) in MpRewardTable_unk, TreasureBox and TreasureBoxTable_unk |
| `3e7ae37` | RenderManager::fn_800C0900 takes the bounds sphere as a pointer (passed on to fn_800D5F68, as atn/TextureDraw_unk.cpp declares it) |
| `7ec5e00` | Sequence: the explicit specialization DataList_unk<Actor>::Add_unk declared before its first use (unnamed parameters: no @N) |
| `a23bad3` | Em314Ivy: braces around case 8 (it declares a local); GameScene: the lexical_cast<std::string, int> specialization of GameEventScript declared |
| `94e1086` | GameChoiceWindow: without its own (const) declaration of lbl_8077A0A8 (atn/Csv.h declares it) |
| `35964d5` | TexHeader_unk in atn/LH_Texture.h with the name pointer at 0x30 (was local to LH_Texture.cpp) |
| `9705c0a` | ControlPushedDown: the voice entries compared as pointers (same code) |
| `c88459b` | CXUncompression: the Huffman tree pointer rounded through size_t (deadstripped function; the same in the .o) |

## Errores reales que salieron

- **EnemyQuarkStand «RainSkill»** (`b5c8166`): la lista avanzaba 4 bytes sobre `HitInfo_unk* m1554[2]`. Ahora avanza `sizeof(HitInfo_unk*)`; el `.o` es el mismo. En PC el segundo puntero pisaba la mitad alta del primero.
- **`MemoryTag`** (`eb9e0e9`): era un enum vacío usado con los valores 1..15, comportamiento indefinido en C++. Ahora tiene un enumerador.
- **`fn_80206B9C`** (`b8e0a78`): devuelve `bool`, pero tres unidades la declaraban `int`. En Win64 el `int` leía basura en la parte alta de EAX.
- **`fn_800C0900`** (`3e7ae37`): pasaba un puntero a esfera como `int`.

## Fuera y por qué

Cada prueba se deshizo tras ver la bajada o el riesgo.

- **`fn_8006EF48` con los argumentos en el orden de su definición** (size antes que text) en NandManager, Loader y MenuCommonTask. Bajan tres funciones:
  - NandManager `fn_800A4244`: 100 -> 96,95;
  - Loader `fn_8046ECDC`: 99,92 -> 96,77;
  - MenuCommonTask `fn_804A5824`: 98,83 -> 98,20.

  El orden de los argumentos cambia la planificación. Se queda la sobrecarga del port.
- **DrawHelper `fn_8006F17C` con el orden de la definición** (style antes que size): ComDrawFontSideFade `vf10` baja de 92,33 a 92,00 por el orden de evaluación. Se queda la envoltura del port.
- **GameEventScript `lbl_8074ED24`/`lbl_8074F0B0`** (tamaños y manejadores de los comandos) definidos en el fuente:
  - el `__sinit` crece de 0x2C a 0x108, porque la tabla de punteros a miembro se inicializa en tiempo de ejecución;
  - la tabla va a `.data` en vez de `.rodata`;
  - `fn_8039CF8C` baja de 100 a 99,88.
- **Las demás tablas de GameEventScript** (`lbl_8074EB1C`...): son cadenas de 4 bytes alineadas, sueltas en `symbols.txt` y sin `data:string`. No hay un orden seguro.
- **SwingObject: la vista `SwingPartInst_unk` cambiada por los accesores del modelo** (`GetInstModel_unk`, con un local o sin él). Cambian los registros de `fn_803FFF40` y `fn_804003E0`.
- **Dirección de un temporal** (`__VecCopy(&x.x, &f().x)`, 8 sitios en enemigos, CharaTask y CharaEquip_unk). En MWCC solo se puede con una inline más (`VecAssign_unk` o una identidad), y eso cambia los registros. Se quedan en el port.
- **GameUI `lbl_8078C638`** (`.data`): es el pool de literales anchos de la unidad, 12 literales seguidos sin alinear, con cuatro `L""` sin fusionar (+5, +13, +14 y +15) que la decomp no usa con ese nombre. Definirlo con literales no da ese pool con seguridad.
- **PacketPack**: las 20 palabras a cero de `.sdata` (`lbl_8087E174`...) no son literales `""`, que MWCC deja en `@stringBase0`; está comprobado con `try.sh`. Tampoco entra su `.sdata2`.
- **Literales anchos en `.sdata`** (MenuCommonTask `lbl_8087E0E0`, ShopIdentify `lbl_8087E690`): son pools del compilador.
- **NewCampPartsGmk `lbl_80887838`**: cadena vacía `const` en `.sdata2`, usada por NewCampPartsHint.
- **10 datos fuera de toda unidad** (`lbl_807830B8`, `lbl_8087D708`/`D710`/`D720`/`D728`/`D72C`/`D81C`, `lbl_8087DCC8`/`DCCC` y `lbl_808813D0`): están en tramos `auto_`, así que haría falta tocar `splits.txt`.
- **AudioDevice: `RemoteSpeaker::Setup`/`Shutdown` con `WPADCallback`.** La decomp declara su propia vista de `nw4r::snd::RemoteSpeaker` (`long, long`), y el PC usa la de `libs/ss_nw4r`. Unificarlo pide tocar la cabecera de AudioDevice en los dos repositorios.
- **LH_ColliTree `ColliTreeData_unk`**: la vista de la Wii (0x40 bytes) frente a la clase real de HColliData_unk.cpp. Igualarla cambia el tamaño del objeto en la pila de `LoadColliTree`. En PC la vista pequeña pisaba la dirección de retorno, así que el port sigue con su bloque.
- **CosEditItemList_unk `SetListText_unk` por `mData.m10`**: la función baja de 99,42 a 89,70. El arreglo se queda en el port.
- **`fn_8001B5B4` por valor en vez de por puntero**: cambia la copia.
- **`strtod` de un argumento**: en la Wii, r4 lleva basura. El port lo resuelve en `pc.h`.

## Hallazgos para `trucos-mwcc.md`

- Un parámetro con nombre en la declaración de una especialización explícita consume un `@N`; sin nombre no cambia nada (Sequence `DataList_unk<Actor>::Add_unk`).
- Un cast `(const char*)` de un miembro puntero pasado a `sprintf` es neutro, y en el port quita el bloque de los `PTR32`.
