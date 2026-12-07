# estructura-20261206

Inicio: 2026-12-06 22:17:01 CET (`date`). Base: main b1a973d. Secuencial, sin agentes.

Objetivo: las 411 funciones por debajo del 95 % (lista en `/home/claude/scratch/bajo95.txt`), corrigiendo estructura (tipos, vistas, miembros especiales, forma del bucle), no registros.

## Fase 0

- Build limpio de main con `main.dol: OK`; `mkref.sh`: 1078 unidades, labelcheck 11 lineas, rep100 6.
- Cifras de partida: funciones 16584 / 18114, codigo 68,72 %, datos 77,19 %, 770 unidades; <50 % 61, 50-80 % 48, 80-90 % 103, 90-95 % 199 (411).

## Escaneos

Scripts nuevos: `tools/decomp/estructscan.py <lista> bl|esp|forma` (destinos `bl` alineados por LCS, miembros especiales, recuento de saltos; cachea el diff de objdiff en `$OD`) y `tools/decomp/formscan.py <lista>` (envoltorios y vistas en el cuerpo de cada funcion). Resultados en `/home/claude/scratch/scan_*.txt` y `motivos.txt` (motivo del NONMATCHING de cada una).

1. **bl (llamadas a debiles con otro nombre o tipo):** 136 funciones con alguna diferencia; quitando `_savegpr` y MSL/SDK quedan ~35. Ninguna `TIPO` real (mismo numero de llamadas con otro mangling) fuera de MSL: las diferencias son niveles de inline (FALTA/SOBRA). Falsas alarmas: los cambios de `_savegpr_N` (registros), los `NOMBRE fn_...=mangled` (copias sin nombre en symbols.txt). Bloqueos ya documentados: Event/Manager `~Curve` (4), SmallAllocator_8 (3), MapTask, LastCocoonChrysalis, LayerShadow, Em316LaserSphere, GimmickManager LoadSeTableTask (presupuesto de inline, R3).
2. **Envoltorios:** `WrapAngle_unk` (7 funciones) es la inline real del motor (falsa alarma); `Assign_unk`/`VecAssign_unk` en 4 por encima del 87 %.
3. **Miembros especiales (esp):** 18 fuera de MSL; reales solo en las de presupuesto de inline (Event/Manager `~scoped_ptr<Curve>`, Em316LaserSphere `ColorF_unk(const GXColor&)`, PacketPack fn_804E7AC0). Ninguna clase con constructor copia/asignacion implicito frente a escrito en la lista.
4. **Vistas:** 6 funciones con struct local con relleno o `(char*)p + N` (ModelDraw_unk, LayerOcclusionCPU, EffectRes/EffectLoader, MpRewardTable); viewscan general 56.
5. **Forma (saltos):** 113 con distinto numero de `b`/`bc`/`blr`. Los mas claros: GameEventScript fn_8039CCD0 (`blr` -4: returns separados en el original) y las tres que la inlinean (b -8/-4); HColliData_unk (bucles de intercambio de bytes).
6. **Tipos (nuevo, `estructscan.py ... tipos`):** recuento de mnemonicos que delatan el tipo (lbz/lha/lhz, stb/sth, extsb/extsh, clrlwi, lfd/stfd, frsp, xoris, cntlzw, stwbrx, mulhwu...). 244 funciones con alguna diferencia; utiles: `frsp` de menos en las nuestras (calculo en double del original: GameCamera, Light, Em302Kraken...), `extsh`/`extsb` (ActionCameraMode: argumentos short sin extsh), el par resultado de `map::insert` en TeamAI Move_unk (lbz/stb de menos).

7. **Recuento de mnemonicos (`tools/decomp/opscan.py <report> [--min] [--max] [--unit]`):** compara el multiconjunto de mnemonicos del original y el nuestro de cada funcion por debajo del 100 %; si son iguales solo cambian registros u orden, si no, hay estructura. 705 funciones con diferencias (de ~1500). Los utiles: `fmadds`/`fmsubs` de mas (nuestra suma de productos escrita por componentes se contrae; el original usa operadores de Vector3 o un local con nombre), `fdivs`/`xoris` de mas (expresion copiada en los tres usos de un `operator*=(float)` inline, o conversiones de mas), `fcmpo`/`cror` de mas en el original (conversiones a 0-255 muertas), `frsp`. Falsas alarmas: `_savegpr`/`_restgpr` (un registro mas o menos), factor de desenrollado distinto (AiTarget fn_80017128: 6 frente a 8, mismas operaciones).
8. **Comparaciones sin salto** (`/home/claude/scratch/deadcmp.py`): `cror` seguido de algo que no es un salto en el original: DropItem vf14 (4), EnemyQuarkFirst vf108, Event/Path fn_801157DC (el `tgtDiv` que se calcula y no se usa).

9. **Cola de mutsweep** (`/home/claude/scratch/sweepq.sh`, worktree aparte): primero las 54 funciones del 92,5-95 %, luego ~25 del 93,5-95 % y ~60 del 86-93,5 %. Las pistas que se traducen a forma natural: `swap` (orden de sentencias), `ld` (valor en un local), `Val_unk` (un accesor `const` que ya existe), `callrev` con el objeto al final (el objeto global en un local), `callrev` + `wrapc` sobre `push_back` (inline de un nivel con el vector por `* const&`), quitar una inline local (prueba escrita en el bucle). Las de `wrapc`/`callref` sin otra lectura y `unsigned` sin base en el asm no se aplican. Error de la cola: el tercer campo tiene que ser `Clase::metodo` (con solo la clase mutsweep barre el constructor); corregido a las 02:42.
10. **Objeto global en un local** (`/home/claude/scratch/tools/glocal.py`): en las funciones del 80-95 %, cada llamada miembro sobre un global (`lbl_*`, `X::instance_`, `X::sInstance`) con argumentos que llaman pasa a `T* obj = global; obj->f(...)`. 74 sitios: sube MotionCommand_unk fn_8012133C (pasa de 95) y GameSaveFlags_unk fn_803B9D78 (+1,2).
11. **Inlines locales escritas a mano** (`/home/claude/scratch/tools/unin.py`): las inlines de una sola expresion (`return ...;`) de cada `.cpp` sustituidas en las funciones de menos del 95 % que las llaman. 74 casos: solo LensFlare vf10 sube (+2,3 con `LensClamp_unk` a mano, y baja fn_8007786C); el resto baja: las inlines son del original.
13. **Declaracion y asignacion separadas** (`/home/claude/scratch/tools/vsplit.py`): `atn::Vector3 v = f();` como `atn::Vector3 v; v = f();` en 81 sitios del 80-95 %: ninguna sube (Chain fn_8043C508, que si sube, salio del barrido).
14. **Miembro en un local** (`mlocal.py`, como glocal para `this->mX->f(...)`): 55 sitios, ninguno sube.
15. **Parametros de las inlines locales por `const&`** (`/home/claude/scratch/tools/cref.py`, tras LensFlare): 70 inlines usadas en funciones del 85-95 %; ninguna mas sube (muchas modifican sus parametros y no compilan).
12. **Parejas de `if` complementarios** (`if (a > b) ...; if (a <= b) ...` seguidos): 24 en el arbol; como `if/else` solo sube Loader fn_8046F5CC.

## Arreglos

### Intercambio de bytes: expresion C frente a `__stwbrx` (HColliData_unk, XsfParser_unk, Xsca_unk)

- La nota vieja decia "Wii/1.3 nunca desenrolla un bucle con `__stwbrx`". El original no usa el intrinseco: escribe la expresion `(v << 24) | (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000)` y MWCC convierte su store en `stwbrx` (solo con ese orden de terminos; con otros sale con `rlwinm`/`rlwimi`) y si desenrolla los bucles de alrededor. Donde el valor intercambiado tambien se usa (o queda vivo hasta la conversion) queda la rotacion muerta (`slwi` + tres `rlwimi`) que se ve en el original.
- Algunas funciones del original siguen con el intrinseco (bucles sin desenrollar: fn_8044058C al 100 %, los hijos de fn_80440184): dos formas en el mismo fichero.
- Floats: el original guarda cada float intercambiado en un local del llamador por puntero (`*(u32*)&dst = expr(*(u32*)&src)`): resultados arriba en la pila, entradas debajo, y los locales se releen para la llamada (XsfParser fn_805BE8FC).
- Cuenta de elementos fuera del bucle (`n = mSize / sizeof(entry)`, `mulhwu` antes del bucle) y entrada tipada (`ColliFace_unk`, 0x44).
- Subidas: HColliData_unk fn_8043F694 38,4 -> 94,1; fn_8043F908 72,7 -> 82,9; ColliTreeData_unk ctor 49,3 -> 59,0; fn_8043FEE8 60,2 -> 90,0; fn_80440184 44,9 -> 77,8; fn_80440280 62,0 -> 85,3; fn_80440360 56,3 -> 68,1; XsfParser fn_805BE8FC 50,4 -> 83,6; Xsca fn_805BE37C 97,0 -> 99,86 (reserva, para cierres).

### GameEventScript fn_8039CCD0 (return propio para 7/8)

- Original: `if (cmd - 7 <= 1) return 1; return m0B8 != 0 && cmd == 15;` (blr propio). Con tres returns separados el compilador deja de desenrollar el bucle de la cuenta (49 %). Suben las tres que la inlinean: fn_8039EBB8 93,4 -> 95,4 (pasa del 95), fn_8039DB2C 91,3 -> 93,1, fn_8039E328 91,9 -> 93,7. Re-emparejado de la unidad con `relabel.sh` (la inline cambia los `@N` de toda la unidad).

### GameCamera::mOffset como un objeto (regla 10)

- Los desplazamientos de la camara de render (m93C/m948/m954) son un objeto de 0x1C bytes: Event::Actor fn_8000FAE8 lo copia entero desde un temporal (`addi r3, field, 0x9a8` y offsets 0..0x18) y los comandos de temblor de GameEventScript lo copian de un local (antes `ScriptShake_unk` en el .cpp). `GameCameraOffset_unk` en `game/GameCamera.h` (`mPos`, `mTarget`, `mFovy`) con constructor a cero; el constructor se define inline en cada unidad que lo usa (con el cuerpo en la cabecera los literales renumeran los `@N` de las ~200 unidades que la incluyen: labelcheck peor). GameEventScript ya no pone a cero los siete campos a mano (lo hace el constructor). Subidas: GameEventScript fn_803A914C 94,82 -> 96,12 (pasa del 95), fn_803A956C 97,91 -> 98,86, Actor fn_8000FAE8 93,16 -> 94,48 (`GameCameraOffset_unk offset; offset.mPos.y = 10.0f;`).

### EnemyQuarkStand fn_8034C714: sumas de Vector3

- Original: `atn::Vector3 at = mPos + off; at.y += 30.0f;` (dos sitios), `pos += atn::Vector3(dx, dy, dz)` con dz y dy en locales antes, `atn::Vector3 from = at + dir * len;`. Con los componentes escritos a mano MWCC contrae en `fmadds` y no guarda los temporales del original. 90,74 -> 95,41.

### GimmickCommonB0_unk fn_803F0764, ActionActorEyes vf08, TeamAI SelectPoint x3

- GimmickStateCommand fn_803F0764: `atn::Vector3 d = pos - camera;` en vez de tres restas por componente (el original carga los tres componentes antes; hallado con mutsweep, tipo `ld`). 94,80 -> 95,53.
- ActionActorEyes vf08: la rama `else` termina con su propio `return 0;` (el original tiene dos `li r3, 0` + `b` al epilogo). 94,98 -> 95,79.
- TeamAI_unk SelectPoint_unk x3 (reserva, 95-99): `default: return -1;` dentro del switch ademas del `return -1;` final (dos `li r3, -1`). 96,59 -> 97,97. El pool de `.sdata2` de TeamAI_unk ya tenia 32767 y FLT_MAX en orden inverso al original; el re-emparejado deja fn_805B1E5C 97,44 -> 97,39 (solo la etiqueta de FLT_MAX).
- Patron para buscar: `opscan.py` con `-1b -1li` (return repetido en el original).

### GameEventScript fn_803AC708: error de logica (grupo de la escena)

- El original lee el guion del grupo `scene->mEC[group].m18[script]`; el nuestro leia `sphere.m18[script]` (otro objeto). Hallado con `offscan.py` (desplazamiento de mas y de menos). 93,79 -> 95,39. Para el port.

### PostFxBloom vf10, LayerShadow vf20, Model fn_80097E80, CampSaveLoad fn_8011B570

- PostFxBloom vf10: referencia local `BloomParam_unk& bloom = lbl_8087EFA8->m054;` antes del bucle de brillo, y seno/coseno en locales `float` en el orden del original (`s`, `c`; luego `c2`, `s2`). 90,56 -> 95,67.
- LayerShadow vf20: la matriz de profundidad de la camara de la luz pasa por una inline con todos los argumentos `const&` (`LightDepthMtx_unk`, dos niveles, tipo `refinl` de mutsweep). 93,95 -> 95,46.
- Model fn_80097E80: `mLods[m50].m10.GetData_unk()` (accesor de SimpleArray) en vez de leer `mData`. 94,82 -> 95,39.
- CampSaveLoad fn_8011B570: en el paso de pagina `m134 = ...` antes de `m12C = 0`, y la prueba final escrita (`mMode == 1 && m134 == 2`) en vez de la inline `IsSinglePage_unk` (que si vale en la rama de pagina anterior). 93,35 -> 96,58 (barrido mutsweep, tipo swap + forma escrita).

### ControlAttack vf0C x2, CharaTask fn_80141674, Loader fn_8046F5CC, LastCocoonImago fn_8045CB24 y tres del barrido

- ControlAttack/ControlAttackNext vf0C: el id de la motion por el accesor debil real `fn_80139F2C(0)` (el original compara 0x157 y 0x156 una a una; con el miembro MWCC hace una prueba de rango). 94,60 -> 95,50. Probado en otras 6 funciones con `mTracks[n].m00 ==`: nada.
- CharaTask fn_80141674: `int id = mFlag29 ? m484[11] : m484[12];` en un local antes de la llamada. 94,59 -> 95,06 (re-emparejado de CharaTask).
- Loader fn_8046F5CC: la busqueda binaria es `if (hash > x) lo = mid + 1; else hi = mid - 1;`: MWCC repite la prueba (y la carga de m48[mid]) tras la rama del `if`; con dos `if` complementarios la carga se reutiliza. 94,96 -> 97,56. Probado en las otras 24 parejas de `if` complementarios del arbol: ninguna sube.
- LastCocoonImago fn_8045CB24: los tres canales salen de `b` (`b = glow; g = b; r = b;`, tambien en los casos 7/8/12/14): asi MWCC guarda tres registros y multiplica cada uno; con `g = r; b = r;` multiplica uno y copia. 94,92 -> 97,01.
- Del barrido (cola mutsweep 92,5-95): Em101LittleZesya fn_8025EAE4 (`mTime` antes de `mTurn`) 94,47 -> 95,03; EffectDesc fn_80235BF8 (el paso radial antes de `GXTexCoord2f32`) 94,74 -> 96,81; EffectLoader fn_80239030 (puntero de la curva declarado fuera del bucle interior) 94,95 -> 97,13; CampSaveLoad fn_8011B570 (arriba).

### Em301LShade fn_802D4628, Em202MothersSpider vf0C, GameTextMessageWindow vf10, TutorialTask fn_805BB654

- Em301LShade fn_802D4628: la altura inicial en un local (`float startY = m15AC[i].m10.y;`) antes de la mezcla (pista `ld` del barrido). 93,79 -> 95,34.
- Em202MothersSpider vf0C: `m1538[i].m8C.IsLoading() || m1538[i].m98...` en vez de un puntero `t = &m1538[i]`: el original lleva un puntero de induccion por miembro (8 `addi` antes del bucle), como ya hacia Em202ForestSpider vf0C. 94,85 -> 97,76.
- GameTextMessageWindow vf10: `GetCount_unk() == 0` (accesor `const` ya en la cabecera) en vez de `mCount == 0` (pista `Val_unk(mCount)` del barrido). 93,98 -> 95,46.
- D2AMpMenuMessageList fn_804C50C0: `float y = pos.y;` justo antes de la llamada a fn_80061AE4 (pista `ld` del barrido). 94,58 -> 95,54.
- TutorialTask fn_805BB654: la extension como temporal (`fn_8006AD24(name, std::string("d2b"))`): se destruye antes de construir `layout` (pista: bloque `{}` del barrido). 94,77 -> 95,44.

### Inline de cabecera, objeto global en un local, pruebas escritas

- D2ACommonDialog fn_804AD1EC y MenuCommonTask fn_804A3C24: `AddLine_unk(line, &lines)` (inline nueva en `atn/WordWrap_unk.h`, el vector por `* const&`) para rellenar las lineas partidas: el original evalua el vector despues de la cadena (pista `callrev` + dos `wrapc` del barrido). 94,28 -> 96,14 y 94,01 -> 95,61. Re-emparejadas las 8 unidades que incluyen la cabecera (los parametros con nombre de la inline consumen `@N`). En GameChoiceWindow fn_803B4C38 y GameUI fn_803D2A6C baja: no aplicada alli.
- fn_80506D94 (MpRewardTable_unk): `csv.SetData` antes de `pos = 0` y la fuente en un local (`atn::Font_unk* font = lbl_8087EEC8; font->fn_8006F420(...)`, como LibraryTask): el original carga la fuente antes del nombre. 93,79 -> 95,51.
- MotionCommand_unk fn_8012133C: el gestor de efectos en un local antes de la segunda llamada a fn_8023A8B4. 94,70 -> 95,02. Hallado con `/home/claude/scratch/tools/glocal.py` (prueba el objeto global en un local antes de cada llamada miembro con argumentos que llaman, en las funciones del 80-95 %: 74 sitios, solo esta pasa; GameSaveFlags_unk fn_803B9D78 +1,2 con `ChaseManager* chase`).
- NewCampPartsOption vf20: las pruebas de carga escritas en los bucles (`m50[i].mAnime != 0 && m50[i].mAnime->mState == 1`) en vez de la inline `IsLoading_unk` (pista del barrido). 93,43 -> 97,22. Quitar la inline, ya sin uso, cambia el pool de fn_80525498: se queda.

### GameCamera fn_80384188, EnemyTrista fn_8035D294, EnemyJill fn_80330D74, EnemyQuarkFirst vf108

- GameCamera fn_80384188: `float upX = up.x;` antes del vector opuesto (pista `ld` del barrido). 94,84 -> 95,19. La misma forma en fn_80385B48 baja: solo aqui.
- EnemyTrista fn_8035D294: la copia de los parametros de camara (`GameCameraParam_unk param = field->mCamera.m51C;`) antes de `field->mCamera.m834 = this;` (pista `swap`). 91,28 -> 96,65.
- EnemyJill fn_80330D74: el mismo orden y el miembro real `GameCamera::fn_8026610C(look, 0.0f, 0)` en vez de la inline local `SetLook_unk` (regla 10: era una copia del metodo debil 0x8026610C). 90,92 -> 97,54. Re-emparejada.
- EnemyQuarkFirst vf108: `fn_8026610C` en vez de `SetLook_unk` en sus dos usos (la inline local se quita). 94,58 -> 95,60. Re-emparejada. En EnemyQuarkSecond fn_803412AC (99,0, vista `QuarkField_unk` que se mantiene) baja: no aplicada.

- Chain fn_8043C508: `atn::Vector3 to; to = mtx.GetTrans_unk();` (declarado y luego asignado, pista del barrido). 90,64 -> 97,38. Re-emparejada.

- ControlHighJumpAttack vf0C: `pos = Blend_unk(m14, m08, t)` antes de `s = 2t - 1` (pista `swap`). 90,48 -> 99,65 (reserva para cierres: f4/f5 cambiados entre la constante y m2C; cuatro formas de la parabola probadas).

- GameEventScript fn_803A7124 (sube 5,7 sin pasar de 95): `SetCameraTarget_unk` llama al miembro real `GameCamera::fn_8026610C` en vez de copiar su cuerpo (dos niveles de inline; pista del barrido). 88,98 -> 94,66. Antes, el miembro directo daba +0,02.
- LensFlare vf10: `LensClamp_unk` con los tres argumentos por `const&` y el area antes de leer el tamano de pantalla (pista `callref` + `swap`). 90,20 -> 98,81.

- Em203GreaterDaemonRed fn_8029BE7C (sube 6 sin pasar de 95): `atn::Model* model = &mMotion;` para el nodo "spine" y el paso angular antes de girar `dir` (pistas `callref` y `swap`). 86,02 -> 92,04. Re-emparejada.

- **ColliCapsule vf1C al 100 %** (0x80057474): `Vector3 a = m3C - grid->mMin;` antes de `float inv = 1.0f / size;` (pista `swap` del barrido del 78-90 %). 84,74 -> 100. Funciones 16584 -> 16585.

- Em308ParmCrab vf80 (sube 8,9 sin pasar de 95): `m15DC = (int)mMotion.fn_80097D7C(0);` sin el local `frames` y la resta de la gravedad justo despues de la velocidad (como Em308InvertCrab). 82,05 -> 90,95.
- XsfParser fn_805BE8FC: el barrido da 97,4 con `__SwapF_unk` envuelta en otra inline de los mismos argumentos; una inline de intercambio de u32 por debajo, o los argumentos por `const&`, no: fuera (envoltorio sin forma natural).

### Partes no aplicadas (por debajo de 5 puntos)

- DropItem vf14 84,5 -> 97,2 con una conversion del color a 0-255 cuyo resultado no se usa (`ColorToU8_unk` de los cuatro canales de `mColor`: el original deja solo las comparaciones): regla 2, parche `docs/estructura-20261206-DropItem.patch`. Sin ella 89,2 (ayudantes que recorren `mLayouts` con el valor por parametro: el original guarda `screen.x` y el nombre del panel en un registro; `||` unico en la salida; `if` que envuelve el resto; `L"?\0"` y `L"\0"` por el pool de 0xC bytes).
- TeamAI Move_unk x3 88,2 -> 90,6: `center *= 1.0f / members` con `operator*=(float)` inline divide tres veces (MWCC copia la expresion del argumento en cada uso); el original divide una vez (local). `operator*=(const float&)` en `Vec.h`: -59 funciones al 100 (descartado).
- EfpHandle fn_802371BC 74,7 -> 78,9: orden del intercambio de 64 bits (R8 R56 R40 R24 L8 L24 L56 L40); el de 16 bits sigue con `lhzu`.
- LastCocoonEgg fn_804562E4 87,3 -> 89,7 (`from = mPos; from.y += 10.0f;` en lugar de `mPos + Vector3(0, 10, 0)`: sin sumas de ceros; componentes en EggShoot_unk).
- Event/Path fn_801157DC 86,0 -> 88,5 (`pos *= d1; pos += target;`, ternarios en d1/angB/y). RandomItem fn_804348C4 93,5 -> 94,2 (locales para `ui`/`scene` antes de `rand()`). Puppeteer fn_80011E98 94,3 -> 94,5 (if anidado). GameCamera fn_80384188 +0,13 (`fovy` local contra `fmsubs`). CharaTask fn_8013CB68 +0,07 (fmadds del giro). GameEventScript ApproachCharas x3 +0,1 (`size.x += 12.0f` como en RandomItem).

### Probados sin fruto (fuera)

- offscan: Em203GreaterDaemonRedMp fn_8029FD34 (-0x1604 +0x1600: solo una recarga, no un miembro equivocado); Em301LShade fn_802D4628 (-0x3c +0xec: el original lee el modelo por un puntero guardado; inline `NodePosOf_unk` no cambia); EnemyTasha fn_8035AB78 (referencia a la entrada: 90,8 -> 88,9); Event::EffectLists_unk GetPos_unk (solo orden de cargas).
- Em316LaserSphere fn_80317EF8: `int wait = m1C88; wait += rand() % m1C88;` (el original relee m1C88 tras rand) 92,85 -> 94,14, por debajo de 5; falta un registro flotante (f30) y 0x10 de pila.
- GameEventScript fn_803A7124: el miembro real `GameCamera::fn_8026610C` en vez de la inline local `SetCameraTarget_unk`: +0,02 y labelcheck peor; fuera.
- Manager2 fn_804E4B44: `m08[i - 1U]` da 95,30 (el original no reduce `(i - 1) * 0xD5C`), pero el `1U` no es natural; `operator[](unsigned int)` en FixedArray_unk baja PacketPack: fuera.
- GameSaveInventory_unk fn_803BB584: el barrido da 96,8 con `Val_unk(inv)->mMoney`; `Inventory::Order()`, un accesor `const`, `const Inventory*` o un local no cambian nada: fuera.
- Em202 vf14 (Spider, SpiderBase, BSpider, ForestSpider, 93,0): ni `operator-`/`operator*` con otra forma de constructor ni la mezcla con otros nombres cambian los huecos de pila del color: fuera.
- GameTextMessageWindow fn_803B6E04 (91,0): `IsFree_unk(time)` baja; `m58` antes de `m54` en Start_unk sube esta (92,1) pero baja fn_803B6970 (-1,1): fuera.
- Escaneos sin fruto: 24 parejas de `if` complementarios convertidas en `if/else` (solo Loader sube), `mTracks[n].m00` por `fn_80139F2C` en otras 6 funciones, `std::string` con nombre de un solo uso (solo la familia `dir` de los Em*, al 100 %).
- Em203GreaterDaemon fn_8028CFE0: escribir el giro al centro en vez de `FaceCenter_unk()` da 95,04 (y `GetMotionFrame(0)` 95,43), pero cambia el orden del pool de `.sdata2` y vfD4 baja de 100 a 97,5 (el re-emparejado no lo arregla): fuera.
- Event::Manager fn_80488E00: el barrido da 95,6 con `FindCutByIndex_unk` por `const&`; con la firma `const int&` en las cuatro copias baja Manager (fn_80488B5C 99,5 -> 97,7) y la propia funcion: fuera.
- GimmickCommon vf54 (copia debil de 20 bytes, 60 %): el original guarda xy antes que z como los `GetTacViewPosition() const`; ni accesores `const`, ni copias locales, ni `const atn::Vector3` de retorno lo cambian (el nombre no admite `const`): fuera.
- Em203GreaterDaemonRedMp fn_8029FD34: el barrido da 95,0 con `unsigned int x`, pero el original convierte x con `xoris` (int con signo) y cambia el pool: fuera.
- GameSoundControl vf10 (93,0): el macro `FADE_ENDING` como inline (por valor o `* const&`) baja a 75,6: fuera.
- BattleTask fn_8010CF28: mutsweep da 96,6 con `Val_unk(chara)->mType`; `!chara->IsPlayer()` no cambia nada; sin forma natural.

- Puppeteer `Actor::fn_8001122C` (casos vacios 2 y 4): una inline vacia no conserva las comparaciones.
- CosEditProtector fn_801D80BC (casos 0 y 1 sin rango): local para el estado, `slot = 0; if (==1)`, `if (== 0)`: igual o peor.
- `ctype<wchar_t>` (`__range_map_unk::find` con `found`): -6 en las siete.
- TeamAI `Move_unk` x3: el par de `insert` (iterador struct, `bool()`, par convertido): el original lo guarda y nosotros lo quitamos; sin cambio.
- Model fn_800909B0 (operadores `*`/`+` de matriz: 17 %; temporal con nombre: 35 %).
- MessageList `SetTexts_unk` (tres formas del texto del panel): -1 a -5.
- TextureCompositeCopy ctor (`m08(color)`): sin cambio (el original copia par a par; nuestro compilador agrupa las cargas).
- LayerOcclusionCPU fn_800B5528 (`__fsel` frente al ternario): peor.
- Light fn_80079994: `-mDir.x` sube a 85,2 pero cambia el orden del pool de `.sdata2` (fn_80079BC8 baja del 100); `mDir * -1.0f` 79,0. No subido.
- LastCocoonImago fn_8045CB24 (canales en un struct): 94,9 -> 82,5.
- Em202Spider vf14 (operadores del color): peor.
- Font_unk fn_8006F684 (tres formas del if): peor.
- GameUI fn_803D83A8: `GameUIColor_unk` derivada de `atn::Color` (+0,95, el constructor de GameUI -2,3; 56 unidades); fn_803E3468: puntero local a la disposicion (+0,6).
- GameSaveData_unk fn_803BE590 / fn_803BC2D4, Em203GreaterDaemon (spline y cinco mas), Em314Ivy vf14, EnemyJill fn_80331898 (matriz de color), ColliAttrManager fn_80183FFC, XsfParser fn_805BE8FC (paso antes del puntero), PostFxGamma fn_800AD340, ActionMusicPlay vf0C, HealPoint, CharaPathMove: registros u orden; mutsweep en segundo plano sobre ocho de ellas sin subidas.
- Em203GreaterDaemon fn_8028CFE0: el original calcula `400 / frames` y lo guarda en un local que no usa (mas dos ceros): codigo muerto, no tocado.

## Cifras finales

Build limpio con `main.dol: OK` (rama, 2026-12-07 ~08:10):

- Funciones 16584 -> **16585** / 18114 (ColliCapsule vf1C); codigo 68,718 -> **68,722 %**; datos 77,19 % (sin cambio); unidades 770 (sin cambio).
- Por debajo del 95 %: **411 -> 372** (-39). Por tramos: <50 % 61 -> 58; 50-80 % 48 -> 46; 80-90 % 103 -> 103 (entran y salen); 90-95 % 199 -> 165.
- Funciones que pasan de 95 en el lote: 39 (ninguna baja por debajo de 95); subidas de 5 puntos o mas sin pasar de 95: 11 (HColliData_unk x7, XsfParser fn_805BE8FC, GameEventScript fn_803A7124, Em203GreaterDaemonRed fn_8029BE7C, Em308ParmCrab vf80).
- lost 0 frente a la referencia de partida, fuzzdrop 0, labelcheck (11 lineas) y rep100 (6) iguales, avisos 367 (el aviso nuevo del constructor de GameCameraOffset_unk dentro de `namespace Event` se arreglo), poolcheck sin avisos nuevos en las unidades tocadas, mnemcheck limpio en atn_colli.

## Decisiones pendientes

- **Parche de DropItem vf14** (`docs/estructura-20261206-DropItem.patch`, regla 2): el original convierte `mColor` a bytes y no usa el resultado. Con la conversion muerta: 84,5 -> 97,2; sin ella el fuente queda en 89,2.

## Para el port

- Errores de logica: GameUI fn_803D2A6C (los numeros de dano no se dibujan en los estados 9 y 10) y GameEventScript fn_803AC708 (el guion del grupo es `scene->mEC[group].m18[script]`).
- Tipos: `GameCamera::mOffset` (`GameCameraOffset_unk`, en vez de m93C/m948/m954), `AddLine_unk` en `atn/WordWrap_unk.h`, `SetLook_unk` de EnemyJill/EnemyQuarkFirst sustituida por `GameCamera::fn_8026610C` (mismo efecto con `keep = 0`).
- Detalle en `claude/port-estructura-20261206.md` (proyecto).
