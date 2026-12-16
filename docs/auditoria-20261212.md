# auditoria-20261212

Inicio: 2026-12-12 21:08 UTC (sesion de 12 h, secuencial, sin agentes). Rama `auditoria-20261212` desde main 0a5252a
(mergeada en main cdd6391a) y `auditoria-20261212b` desde cdd6391a.

Objetivo: errores de logica de la decomp que objdiff no ve (codigo que casa, o casi, con el original pero no hace lo
mismo). Lo que cuenta son los errores reales encontrados y corregidos, no el porcentaje.

## Resultado

- 40 arreglos de logica (tabla de abajo; 28 en la rama a, 10 en la b, 1 en la c y 1 en la d), 33 con efecto en el juego; ningun arreglo
  baja objdiff y las funciones al 100 % siguen al 100 %. Funciones 16620 / 18114 (sin cambios), codigo 69,12 %,
  datos 77,28 %, 773 unidades, fuzzy 98,590 -> 98,593; lost 0, sin bajadas, labelcheck/rep100 iguales, 382 avisos
  (build limpio, `main.dol: OK`).
- Los que mas se ven (rama b): escudo de Zangurak final (signo del angulo y velocidad de giro), salto de Quark
  (altura del centro), persecuciones (banderas del lider), abanicos del huevo de Last Cocoon (D1), ajustes de nodos
  de los eventos, sonidos y opciones del campamento.
- Los que mas se ven (rama a): Mulue gigante (casos 7/8 de su tabla de salto), Demonio rojo derribado (case 22), Quark
  (estados 2 y 14), mapa del campamento (capitulo 401000, escala del tablero), IA de los arqueros (fn_8001BA88),
  tablas del multijugador, color del rayo de luz al cargar un mapa, ranura vacia de guardar/cargar.
- Clases de error que objdiff no ve: valores de constantes y cadenas detras de una etiqueta, entradas de las
  tablas de salto, datos de las unidades sin enlazar (tablas `const`, pools de cadenas anchas, vtables), overrides
  con otra firma o como `fn_`, argumentos que el original deja en registros (llamadas de cola), stores que faltan.
- Decisiones pendientes: D2 y D3 (abajo; D1 aplicada en la rama b y D4 en la c; `claude/decisiones-pendientes-auditoria-20261212.md`
  en el proyecto).
- Solo del PC (arreglados en el port con `#if TARGET_PC`): cadena temporal ya liberada de D2AMpMenuFriendRoom,
  `va_arg(wchar_t)` de NumberFormat, bits de las banderas de CharaTask en el paquete de PacketPack.

## Escaneres (`tools/decomp/audit/`, documentados en `tools/decomp/README.md`)

Todos comparan el asm de **nuestro** `.o` (`build/SLSP01/src`) con el del original (`build/SLSP01/obj`). Salidas en
`/home/claude/scratch/audit-<tipo>.txt`. Ninguno tarda mas de 2 min (el primero que carga los objetos llena la cache
de `symex.py` en `/home/claude/scratch/symex-cache`).

| escaner | tipo | que mira |
|---|---|---|
| `symex.py` | base | evaluador simbolico: de donde sale cada registro de argumento en cada `bl` (parametro, campo, constante leida del objeto por indice de simbolo, cadena, resultado de llamada), stores y compares; flujo hacia delante con mezcla en las etiquetas y estados de las tablas de salto |
| `variadic.py` | 1 | llamadas a funciones variadicas (`...` en las declaraciones + familia printf): argumentos del fuente frente a `%` del formato literal, y registros que el original escribe pasados los que pasamos |
| `args.py` | 2, 3 | llamadas emparejadas (mismo destino, en orden): argumentos intercambiados, que faltan o sobran, valor distinto; aridad del destino sacada de los registros que lee el original; uso de r3/f1 tras la llamada y r3/f1 al salir |
| `consts.py` | 2 | constantes de `.sdata2/.rodata` y cadenas por instruccion (orden exacto al 100 %, multiconjunto por debajo): objdiff compara etiquetas, no valores |
| `storecmp.py` | 2 | constantes guardadas en la misma direccion y comparadas con la misma expresion (`--values`: tambien valores no constantes) |
| `imms.py` | 2 | inmediatos enteros que solo usa un lado (por debajo del 100 %) |
| `callset.py` | 2 | llamadas que solo hace un lado |
| `sigarity.py` | 1/2 | firmas declaradas mas cortas que lo que lee la funcion original |
| `fieldset.py` | 2 | campos leidos o escritos por un solo lado junto a otro del otro lado (miembro equivocado) |
| `signscan.py` | 2 | comparaciones con signo frente a sin signo (solo las ordenadas) y cargas `lha`/`lhz` que solo cambian en un lado |
| `symsize.py` | 5 | tamano de los objetos de datos con nombre frente al original (tablas cortas, vtables con slots de mas) |
| `jtcmp.py` | 2 | tablas de salto de los switch de las unidades sin enlazar: destino de cada entrada (funcion, desplazamiento) frente al original; objdiff no mira las entradas |
| `callorder.py` | 2 | las mismas llamadas en otro orden (pares vecinos invertidos) |
| `preds.py` | 2 | predicados de las comparaciones (operandos + relacion del salto, canonicos) que cambian de relacion (`>` por `>=`) |
| `widths.py` | 2 | el mismo campo leido o escrito con otro ancho o tipo (lbz/lwz, lfs/lwz) |
| `secmove.py` | 5 | objetos iniciados en un lado y a cero (bss) en el otro |
| `addends.py` | 2 | desplazamiento de las reubicaciones de las funciones al 100 % (comprobacion de objdiff) |
| `ctors.py` | 5 | entradas de `.ctors`/`.dtors` (inicializadores estaticos) de las unidades sin enlazar |
| `weakodr.py` | 5 | funciones debiles con el mismo nombre y cuerpos distintos en varias unidades (en PC el enlazador se queda con una) |
| `onlystores.py [--side ours]` | 2 | stores que solo hace un lado (un miembro que la decomp no toca) |
| `ctorinit.py` | 5 | palabras de `this` que el constructor original escribe y el nuestro no (miembros sin iniciar) |
| `strextra.py` | 2 | cadenas de nuestros pools que el original no tiene (un nombre de nodo, panel o sonido escrito de otra forma) |
| `casemap.py` | 2 | switch como cadena de `cmpwi N; beq`: primera llamada del cuerpo de cada valor en los dos lados |
| `vtglobal.py` | 5 | vtables del original frente a las nuestras aunque las emita otra unidad |
| `datacmp.py` | 5 | datos y vtables de las unidades sin enlazar, simbolo a simbolo (overrides en otro slot) |
| `brdiff.py` | 5 | `b`/`blr` que solo tiene un lado en las funciones por debajo del 100 % (`break`/`return` que falta o sobra) |
| clang `-W...` (compile_commands del port) | 5 | avisos de clang en las fuentes del juego: fallthrough, uninitialized, array-bounds, tautological, self-assign |
| `vcalls.py` | 5 | slots de vtable de las llamadas virtuales de un solo lado (0 en el juego) |
| `masks.py` | 5 | mascaras y desplazamientos de un solo lado (bits de banderas) |
| `globals.py` | 5 | globales con nombre que solo usa un lado (0 reales) |
| `i2f.py` | 5 | conversiones entero -> float con signo por funcion (una de menos o de mas) |
| `opcount.py` | 5 | cuentas de operaciones aritmeticas por funcion entre 90 y 100 % |
| `inlinecopies.py` | 5 | ayudantes inline copiados con cuerpos distintos (0 reales) |
| `randorder.py` | 5 | orden y uso de los `rand()` (0 reales) |
| `callseq.py` | c | secuencia de llamadas alineada (0 reales: inline frente a llamada) |

## Errores reales

| tipo | funcion | que hacia mal | efecto en el juego | arreglo | objdiff | estado |
|---|---|---|---|---|---|---|
| 2 (constantes intercambiadas) | EnemyQuarkFirst::vf100 (0x80335988) | motion 0x36 del estado 2 con loop 1 / force 0 | Quark (1.er combate): el movimiento 0x36 en bucle y sin reiniciarse | llamada con loop 0, force 1 | 95,62 -> 95,63 | aplicado |
| 2 (constantes) | EnemyQuarkStand::fn_8034B8CC (0x8034B8CC) | al acabar la espada clavada pasaba a estado 0 con el bucle de espera (motion 2) | Quark con la espada clavada: se saltaba el estado 14 (motion 0x33 una vez) | `m58C = 14`, motion 0x33 sin bucle | 98,48 -> 99,39 | aplicado |
| 2 (float) | Em203GreaterDaemonRed::fn_80297474 (0x80297474) | blend 0.0f (el original pasa el 1.0f de m20) | Demonio rojo: transicion del vuelo tras el conjuro | blend 1.0f | 97,48 -> 98,10 | aplicado |
| 2 (float) | LastCocoonEgg::fn_804570F4 (0x804570F4) | blend 0.0f | huevo de Last Cocoon: transicion del agarre | blend 1.0f | 93,89 -> 94,37 | aplicado |
| consts | GameSaveData_unk::fn_803BDEE4 (0x803BDEE4) | m228 del tercer estado de grupo a 0.0f | modo 2 de los datos: el medidor m228 (fn_8012F034; al llegar a 1.0 dispara fn_8017AC2C) empezaba vacio | 1.0f (lbl_80885CA4) | 99,89 -> 99,90 | aplicado |
| consts (compare) | atn::LensFlare::vf10 (0x80077548) | `visible != 0.0f` | destello de lente: sin destello con el sol a la vista (oclusion 0) y con el sol tapado si | `!= 1.0f` (fraccion ocluida) | 98,81 -> 98,83 | aplicado |
| consts (argumento) | MiniMapTask::fn_804AAD68 (0x804AAD68) | escala 1.0f de la marca de personaje | minimapa: marcas de personajes al doble de tamano | 0.5f | 99,58 -> 99,61 | aplicado |
| consts (compare) | NewCampPartsMapSelect::vf14 (0x8051D864) | `m458 >= 0.1f` | mapa del campamento: "moviendo" desde el primer frame en vez de a partir de 30 | 30.0f | 96,33 -> 96,34 | aplicado |
| storecmp (compare) | NewCampPartsMapSelect::vf14, fn_805212BC (0x805212BC) | capitulo `>= 400000` | mapa del campamento: el mapa grande y su desplazamiento de camara un capitulo antes | 401000 | +0,001 / +0,002 | aplicado |
| datacmp (datos) | NewCampPartsMapSelect sBackRanges_unk (0x8075BE80) | rangos de capitulo 400000 | fondos del mapa del campamento: cambian en 400000 en vez de 401000 | 401000 | datos iguales al original | aplicado |
| datacmp (vtable) | LastCocoonImago::vfEC (0x8045D224) | el override de `BattleCharaTask::vfEC` se llamaba `fn_8045D224` (no virtual) | Last Cocoon (Imago), modo 2: corria el `vfEC` de la base en vez de el suyo (mantener la animacion del gimmick, frame 120 apaga las capsulas) | `virtual void vfEC()`; symbols.txt | 100 -> 100 | aplicado |
| datacmp (vtable) | gmk::FlamingArrow::Start (0x80417628) | la funcion vacia ocupaba el slot de `vf24` (0x24) en vez de `Start` (0x28) | flechas en llamas: `Start()` llamaba a `vf2C()` de la base y `vf24` no hacia nada | `Start()` vacia; symbols.txt | 100 -> 100 | aplicado |
| datacmp (datos) | MP SoftKeyboard sKeyChars_unk/Fr/De | espacios en filas 2 y 3, columna 9 | teclado del multijugador: esas teclas escribian un espacio (en el original no hay tecla, 0) | 0 | datos iguales | aplicado |
| consts (double) | ReplayBuffer::fn_8056DACC (0x8056DACC) | `fmod(..., 2*pi double)` | repeticion: angulo con el 2*pi del float promovido en el original (diferencia minima) | `6.2831855f` | 94,03 -> 94,04 | aplicado |
| 5 (stub del port) | atn::net::PacketPack::vf10/vf14/vf18 (0x804FC520/518/510) | definidas como `extern "C" fn_` y no como miembros | en PC eran stubs (devuelven 0, igual que el original): sin efecto, pero quita 3 stubs | miembros | 100 -> 100 | aplicado |
| storecmp --values (store) | MapPartsBase::ParseScene (0x8049248C) | no copiaba `mDebug` del rayo de luz de la escena al nuevo | rayo de luz de los mapas: la bandera de depuracion se perdia al leer la escena (solo menu de depuracion) | `godRay.mDebug = scene->mGodRay.mDebug` | 98,66 -> 98,93 | aplicado |
| storecmp --values (store) | Em201ZanGurgFinal::TakeShield_unk | escudo leido de `mParts.mData[1]` | Zangurak final: el escudo tomado del segundo slot de partes en vez del primero | `mData[0]` | 75,095 -> 75,098 | aplicado |
| datacmp/symsize (vtable) | atn::LensFlare::vf14 (0x80079038) | `vf14(void*, void*, void*)` no sobrescribia `IRender::vf14` (slot nuevo 0x20; en 0x14 quedaba la base) | ninguno (las dos devuelven 1); vtable igual al original | firma de `IRender::vf14`; symbols.txt | 100 -> 100 | aplicado |
| signscan (tipo) | Event::EventCamera_unk::fn_80112B64 (0x80112B64) | `size() > 2` sin signo | ninguno (el tamano no pasa de 2^31) | `(int)size() > 2` | 1 instruccion menos distinta | aplicado |
| jtcmp (tabla de salto) | Em204BigMulue::vf108 (0x802AF7D8) | `case 6`/`case 7` en vez de `case 7`/`case 8` (mismos cuerpos) | Mulue gigante (modo m55C == 2): el estado 7 no comprobaba su fin y el 8 no hacia su ataque periodico; el 6 terminaba antes de tiempo | etiquetas 7 y 8 | 100 -> 100 (la tabla, igual al original) | aplicado |
| jtcmp (tabla de salto) | Em203GreaterDaemonRed::vf10 (0x802946BC) | sin `case 22` (derribado): corria el `default` | Demonio rojo derribado: seguia flotando y ajustando la altura (y podia cambiar de estado con m1520 <= 0) en vez de no hacer nada | `case 22: break;` | 98,14 -> 98,14 (la tabla, igual al original) | aplicado |
| datacmp --anon (cadena ancha) | CampSaveLoad::fn_80119F0C (0x80119F0C) | `L"\0"` en el panel "time" de la ranura vacia | menu de guardar/cargar: la ranura vacia mostraba la hora en blanco en vez de "0:00" | `L"0:00"` | 100 -> 100 | aplicado |
| datacmp --anon (tabla local) | MP::D2AMpMenuLobby::fn_804C2994 (0x804C2994) | `raid[4] = 1` | sala del multijugador (incursion, entrada 4): dibujo de mapa "draw2" en vez de "draw3" | 2 | igual | aplicado |
| datacmp --anon (tabla local) | MP::Manager2::fn_804E82C4 (0x804E82C4) | tabla personaje -> categoria de mensajes con un 11 de mas (entradas 18-24 corridas) | mensajes del multijugador (categoria 20): los personajes 18-25 tomaban la categoria del siguiente | tabla del original | igual | aplicado |
| sigcheck (aridad) | fn_8001BA88 (0x8001BA88) | definida `(int, float)` y llamando a `fn_80018C80(ai, arg, angle)`: el original solo mueve r3 a r4 y deja en r5/r6/f2/f3 lo que pasan los scripts | IA de los arqueros (AI_archer_attack01): en PC fn_80018C80 recibia basura en los dos enteros y en las dos distancias (punto de ruta al azar) | firma de los llamadores `(chara, point, a, b, range, min, max)` y `fn_80018C80(ai, chara, a, b, range, min, max)` | 100 -> 100 | aplicado (el `#if TARGET_PC` del port pasaba `point` como primer entero: corrido) |
| storecmp --values (store) | fn_80068DB0 / fn_80069060 (0x80068DB0, 0x80069060) | extremos del bloque CMPR escritos con el byte alto primero | codificador CMPR por CPU (TextureComposite fn_800D6E48, texturas compuestas de los trajes en la Wii): los dos colores de cada bloque con los bytes cambiados; en PC la composicion no pasa por la CPU | byte bajo primero, como el original | 95,37 -> 95,55, 84,07 -> 84,29 | aplicado |
| onlystores (store) | MapTask::fn_8049ED90 (0x8049ED90) | no borraba el color actual del rayo de luz de los post-efectos (`PostFxManager::mGodRay.mColor`, +0x2EC) | al cargar un mapa, el rayo de luz seguia con el color del mapa anterior hasta que la escena lo volvia a fijar | cuatro stores a 0 | 95,51 -> 96,57 | aplicado |
| onlystores (store) | NewCampPartsMapSelect ctor (0x8051B984) | `m18FC` (escala del tablero del mapa) sin iniciar | mapa del campamento: en PC la escala del tablero salia con lo que hubiera en memoria hasta el primer cambio | `m18FC = 0.0f` | 92,58 -> 93,01 | aplicado |
| onlystores --loads (carga) | EnemyQuarkStand::fn_80351480 (0x80351480) | punto de aterrizaje del salto a la altura del objetivo (`mPos + dir * dist`) | Quark (segunda fase, estado 19): con el objetivo mas alto o mas bajo que el centro de la arena, el salto apuntaba a su altura; el original usa la del centro (m160C.y) | `pos = Vector3(t.x + d.x, m160C.y, t.z + d.z)` | 91,20 -> 94,20 | aplicado (rama b) |
| clang -Wimplicit-fallthrough | NewCampPartsOption::vf14 (0x805233F8) | sin `break` tras `case 0` de los sonidos de menu: tambien sonaba el 5 | menu de opciones del campamento: al mostrarse en la pagina 0 sonaba un tercer efecto (el 5) ademas del 4 y el 3 | `break;` | 92,49 -> 92,58 | aplicado (rama b) |
| brdiff (`b` solo en el original) | NewCampOptionItem_unk::fn_80526358 (0x80526358) | las opciones de barra (tipos 10/11) seguian despues de fijar "point" | opciones de barra del campamento: se escribian tambien los textos conf_before/after, flechas y "show" (con `mChoices == 0` no pasa nada) | `return;` tras "point" | 97,75 -> 98,26 | aplicado (rama b) |
| masks (bitfield) | ChaseManager::vf10 (0x801829B4) | leia `mFlag25` y `mFlag28` del lider (bits 6 y 3 contados desde el otro extremo) | persecuciones: la flecha de la meta se ocultaba con la bandera 25 en vez de la 6, y subia 5 con la 28 en vez de con la 3 (en el suelo) | `mFlag6`, `mFlag3` | 97,81 -> 97,82 | aplicado (rama b) |
| masks (bitfield) | MP::D2AMpMenuMessageList::fn_804C4530 (0x804C4530) | `mFlags.mB11` en vez de `mB12` (red desactivada) | lista de mensajes del multijugador: el numero de conectados se tomaba como 1 con la bandera 11 en vez de con la red desactivada | `mB12` | 95,29 -> 95,30 | aplicado (rama b) |
| i2f (conversion) | Event::ActionActorNode::vf08 (0x80556C04) | desvanecimiento final desde `end - fadeOut` (el original compara con `(end - start) - fadeOut`, la duracion) | eventos: los ajustes de nodos de los actores (posicion/rotacion de huesos en las escenas) empezaban a desvanecerse en otro momento | `length = end - start`, `length - fadeOut` | 96,90 -> 97,17 | aplicado (rama b) |
| consts (D1) | LastCocoonEgg::fn_804562E4 (0x804562E4) | segmento de 30 en los abanicos de balas aleatorias (el original usa 50) | huevo de Last Cocoon: el origen de las balas de los abanicos | `EggShootFan_unk` con 50.0f | 89,53 -> 89,54 (tras re-emparejar) | aplicado (rama b) |
| args (swap, depuracion) | AIManager::vf14 (0x80014A5C) | linea "Now/Old/Sub" del dibujo de depuracion con m560 y m564 cambiados | solo depuracion: el estado anterior y el subestado salian cambiados | `m55C, m564, m560` | 98,95495 -> 98,95547 | aplicado (rama b) |
| args/consts (signo) | Em201ZanGurgFinal::fn_8026DB8C (0x8026DB8C), escudo lanzado | `PSMTXRotRad(r, 'x', -2.984513f + m1664)` (el original suma +2.984513, el angulo que resta al lanzarlo) | Zangurak final: el escudo que cae giraba con 342 grados de desfase respecto a su orientacion al lanzarlo | `2.984513f + m1664` | 75,0977 -> 75,1009 | aplicado (rama b) |
| consts (valor y rama) | Em201ZanGurgFinal::fn_8026DB8C (0x8026DB8C), escudo que cae | `spin = m1668 > 0.95f ? 0.12566371f : 1.8849558f` | Zangurak final: el giro del escudo en el aire (el original gira 1,2566 rad por frame y 1,885 al final) | `m1668 > 0.95f ? 1.8849558f : 1.2566371f` | 75,1009 -> 75,1074 | aplicado (rama b) |
| args (D4) | TacView::vf10 (0x805A781C) | la orden apuntada (`AIManager::fn_800183E0`) con `m54.mChara` (el objetivo) como usuario | modo tactico: las ordenes con habilidades apuntadas (areas) se asignaban al objetivo en vez de al personaje que las recibe | `(CharaTask*)m54.mType`, el personaje que guarda fn_805A96D4 | 97,6308 -> 97,6313 | aplicado (rama c) |
| variadic (clang -Wformat-insufficient-args) | MP::Manager2::vf14 (0x804F7F54) | `sprintf("Local:%d Ctrl:%c%c0")` con dos valores para tres conversiones (el original pasa ademas la palabra de banderas de 0xB0, ya cargada en r7) | solo el dibujo de depuracion de red; en PC el segundo `%c` leia basura | union de los bitfields de `PPCharaEntry_unk` 0xB0 con la palabra `mB0`; un local `flags` (`flags >> 31` es `mActive`) | 100 -> 100 (37 unidades re-emparejadas) | aplicado (rama d) |

Pendientes y de depuracion:

- **D1** LastCocoonEgg::fn_804562E4 (0x804562E4): los seis abanicos de balas aleatorias usan un segmento de 50 (el
  original carga 50.0f; nuestro EggShoot_unk usa 30). La bajada de 89,532 a 89,511 que se midio primero era de la
  numeracion `@N` sin re-emparejar: con `precommit.sh --pd` (re-emparejado de etiquetas) sube a 89,54 y no baja nada.
  **Aplicado en la rama b** (segunda inline `EggShootFan_unk`); el `#if TARGET_PC` provisional del port sobra.
- **D2** sCommands_unk de Em302Kraken y Em302KrakenMp: el terminador del original es `{"\0\xff", 0}` (un `{ {0, -1} }`
  que ata los dos valores al nombre), no `{"", -1}`: la busqueda del original no se para ahi (todas las busquedas
  encuentran su nombre antes). Igualarlo haria que el PC se saliera de la tabla con un nombre desconocido: no aplicado.
- **D3** fn_80051B70 (segmento contra esfera) en Event::ActionCheck vf08, SpecialEnemyBase fn_805A4A54 y
  Em206EggMonster fn_802C5F5C: la decomp pasa `&eye` y cuenta con que el segundo punto (`dir`/`ray`) va justo detras
  en la pila (asi lo deja MWCC), y en ActionCheck `&sphere.mCenter` con el radio detras. Funciona en la Wii y en el
  port ya va con `#if TARGET_PC` (`PortSegmentHitsSphere_unk`). Con un `atn::Vector3 line[2]` de verdad baja:
  ActionCheck 94,05 -> 94,03 (`docs/auditoria-20261212-ActionCheck-vf08.patch`), SpecialEnemyBase 88,43 -> 87,03
  (`docs/auditoria-20261212-SpecialEnemyBase-fn_805A4A54.patch`), Em206EggMonster 91,02 -> 90,52 (rama d,
  `docs/auditoria-20261212-Em206EggMonster-fn_802C5F5C.patch`, `line[2]` con `eye`/`ray` como referencias; la esfera
  ya va como `Sphere_unk`). No aplicado.
  regperm sobre las tres versiones con `line[2]` (rama e, ~10 min): las mejoras salen de otras partes de la funcion
  (p. ej. el `mode` del case 2 de ActionCheck como `s16`) y valdrian igual sin el parche; no cambia la decision.
- **D4** TacView::vf10 (0x805A781C), modo apuntar: **aplicada en la rama c**. La palabra de `this+0x54`
  (`m54.mType`) no es el tipo en este camino: `fn_805A96D4` guarda ahi el personaje al que se da la orden
  (`m54.mType = (int)chara`, y luego lo lee como `user`); `m54.mChara` es el objetivo de la habilidad. La decomp
  daba la orden apuntada al objetivo en vez de al personaje. 97,6308 -> 97,6313.
- Real de depuracion, aplicado en la rama d (ver la tabla): `MP::Manager2::vf14` (0x804F7F54), `sprintf(text, "Local:%d Ctrl:%c%c0", ...)` con
  un argumento menos que el original (pasa ademas la palabra entera de 0xB0 de `PPCharaEntry_unk`). Solo en el
  dibujo de depuracion de red; necesitaria una union en `include/MP/Manager2.h`.

## Falsos positivos (una linea cada uno)

- clang (1857 avisos en 565 unidades): sometimes-uninitialized AiTarget `found` y Em203GreaterDaemon fn_8028AFD8 (el original igual), array-bounds PaletteTable `[32]` y GameTask `mKeyState[-2]` (anotados), bitfield 9 en 3 bits de MaterialParser fn_8007FAF0 (el original carga 9), comparacion de arrays con 0 (Em203Red m14D4, Ghoul m150C: el original compara la direccion), self-assign (FlyObj, ColliTest: originales), `mD4 = x != -1` de D2AMpMenu (el original guarda el bool), `&&` dentro de `||` de AiTarget vf14 (el original igual), atoi descartados de las tablas (originales), fallthrough de NewTitleTask vf10, ActionEffectPlay vf0C y GameUI fn_803D2A6C (el original cae igual).
- clang, solo del PC: D2AMpMenuFriendRoom fn_804BA970 compara con `wcscmp` el `.data()` de un `basic_string<wchar_t>` temporal ya liberado (el original llama a `__dl` antes; en la Wii la memoria sigue igual); NumberFormat `va_arg(args, wchar_t)`. Arreglados en el port con `#if TARGET_PC`.
- clang -Wunused-variable/-Wunused-but-set-variable (79): lecturas muertas del original (DamageCalc `cut` de 0x45, ActionEffectPlay `pos`/`range`: el original hace la llamada y no usa el valor), casi todas ya anotadas con `// inferred: unused`.
- masks (24 funciones): formas de bool (`srwi 5` de cntlzw frente a `srwi 31`), intercambios de bytes en otro orden, el `*2` recalculado en u16 (PostFxBloom/Gamma), filas de 32 floats en bytes o en elementos (LayerOcclusionCPU), `u8` frente a `int` de un `lbz` (D2AMpMenuResult), registros cruzados del hash de Model fn_8008AD4C (mismos bytes).
- globals (248 funciones, casi todas HBM/SDK): nombres (`lbl_` del original frente a nombres nuestros sin entrada en symbols.txt); MpRewardTable_unk fn_80506D94 pasa a `__construct_new_array` el destructor `__dt__15PPTableItem_unk` (0x804D1478) y el nuestro `__dt__15MpTextEntry_unk`, con el mismo cuerpo: `PPTableItem_unk` de `MP/Manager2.h` y `MpTextEntry_unk` son el mismo tipo (deuda de la regla 10, sin efecto).
- i2f (4 funciones): AiTarget fn_80017128/fn_8001794C (bucles desenrollados de otra forma, mismas conversiones), Manager2 vf10 (depuracion); real ActionActorNode vf08.
- opcount (125 funciones entre 90 y 100 %): bools materializados (`subfic/subi/or/srwi` frente a `cmplwi`), subexpresiones comunes recalculadas o no (GameScene, WaitObject), `operator-` unario llamado frente a tres `fneg` (Bullet vf10), los tres canales de LastCocoonImago fn_8045CB24 (anotado), `max(x, 0)` en dos formas (CosEdit), desenrollados.
- inlinecopies (52 grupos): formas de escribir lo mismo, o ayudantes distintos con el mismo nombre (`MulMtx_unk` de TutorialTask con los factores al reves, `__Lerp_unk` de LH_ColliObject de b a a, `InRange_unk` abierto o cerrado): las funciones que los usan estan al 100 %.
- args (segunda pasada de las 798 lineas): `vf28`/`vf40` sin argumentos con registros sobrantes (NewCampTask fn_8052CA6C, Em208Queen fn_802CA8C0), huecos de pila iguales (Inventory fn_80445130), llamadas de boost::function (Event/Manager fn_80482ED8), `GetModel_unk` inlineado frente a la direccion del array (Em316LaserSphere vf10); real de depuracion AIManager vf14; D4 TacView vf10.
- consts en funciones por debajo del 80 %: los conjuntos de constantes de Em201ZanGurgFinal fn_8026DB8C traian dos errores reales entre el ruido de las inline (signo de 2,984513 y 1,2566 frente a 0,12566); filtro nuevo de valores con signo opuesto o relacionados por un factor sencillo (x2, /10, grados/radianes) sobre la salida de consts: sin mas casos.
- Repaso de las 91 funciones del juego entre 99 y 100 % (filas de objdiff que no son solo registros): orden de cargas, bools en otra forma, constantes en registros, ceros en `r20` frente a `li 0` (DrawHelper), el `b` incondicional a `li 0` de un ternario con constante (EnemyQuarkSecond fn_803412AC: `SetLook_unk(..., false)`, mismo valor), etiquetas `lbl_` sin re-emparejar (CharaStatus fn_8012B988). Sin reales.
- onlystores --loads (segunda pasada de las 143 lineas por encima del 90 %): alias del mismo objeto (ControlThrustForCrab ctor: `chara` y `mChara`), base de un array recargada en cada vuelta (CrowdManager vf14), lecturas de la conversion muerta ya aprobada (DropItem vf14); real ya aplicado EnemyQuarkStand fn_80351480.
- vcalls: sin diferencias en el juego (solo MSL por inlining).
- brdiff (89 funciones con algun `b` de un solo lado): formas de bool (`li 1; b; li 0`), condiciones invertidas, entradas de bucle, `case` vacios con dos `b`, ternarios en otro orden; reales solo NewCampOptionItem_unk fn_80526358.

Tipo 1 (variadicas):
- D2AMpMenuLobby fn_804C2D5C: r5 es la base del jugador que queda de calcular el destino.
- SpText fn_8021C6A4 caso 0: r5 es la clave del switch.
- BattleTask fn_801092C8 (0x18), fn_8010CF28 (0x2F): r6 es el puntero nulo que sobra de la otra rama.
- CharaTask fn_80149A30 "Area: ---": el original tambien pasa `area->mName` (direccion, no lectura).
- Resto de REG con formato literal: registros que sobran de calculos previos (154 lineas, ninguna con mas `%`).

Tipo 2 (argumentos):
- BattleTask fn_800FFE68: llamada virtual de aridad desconocida (r4 sobrante).
- Event/Path fn_80112B64, GameConfig AddLight_unk, Event/Manager fn_80485028...: `fprintf(stderr, msg)` de las inline de MSL.
- ControlChant vf0C, ForestSpider vf14C, GameCamera fn_8038E540: f2 en PSMTX*/PSVEC* (no toman floats).
- PostFxColorMatrix vf10: f1 en GXSetTevKColor (el color va en r4).
- GameEventScript fn_80394C68: direccion de funcion leida como cadena.
- Task fn_800D2D7C/fn_800D32B8: otro nivel de inline de la recursion.
- CharaFaceControl fn_8011D844: desplazamientos de pila.
- EffectLoader fn_80239030: el ultimo rlwimi de un intercambio de bytes en otro orden.
- Em203GreaterDaemonRedMp fn_8029F738: `m15F8 == m14FC` en esa rama (mismo valor).
- Em203GreaterDaemon fn_8028CFE0: `rate` muerto (el original lo guarda en la pila y no lo usa).
- EnemyQuarkFirst vf100/vf108: el original compara `57.29 * diff` sin saltar (compare muerto de TurnTo_unk).
- PopupTask vf14, Em203GreaterDaemonRed fn_80296268, Quark fn_803494AC/fn_8033D040: constantes subidas a registros.
- GameCamera fn_8037F9AC: `180 - x` con x en registro (mismo valor que 150).
- LayerShadow vf20: la 256.0f de nuestro objeto es externa (no se leia).
- ColliBaseFunc fn_8004D388: la misma -0.866 como double.

Tipo 3 (retornos): Inventory fn_80445130 (compare muerto ya documentado), TutorialTask fn_805BB654 (el resultado de
fn_8006AD24 es el mismo `name`), CosEditProtector fn_801D3DF4 y ActionMusicPlay vf0C (f1 escrito antes de salir),
FileUtil fn_80069060 (r3 temporal), TeamAI Move_unk (par de InsertNode descartado), constructores (devuelven this).

Tipo 4 (regperm y similares, commits desde permuta-20261207): MotionObject vf10, CosEditBase fn_801CDA00, PacketPack
fn_804E7AC0 (pragma pack aprobado, accesores sin efectos), SpText fn_8021B060, Em316LaserSphere fn_8031A670 (`line` y
`spine` no se usan despues), EnemyJill fn_8032F828 (`i` reutilizado al final), ShopIdentify fn_80589DE0,
CrowdSimulation (indice sin signo), los `declsweep` (la asignacion se queda en su sitio), Em203GreaterDaemon
fn_80290AB4 (el constructor ya pone a cero), fn_80292DB4 (devuelve int, vector a cero sobrescrito), LastCocoonEgg
fn_80457C48/E98, MapLink FindColumn_unk, Inventory fn_80444020, Rain fn_800B257C, GameScene fn_803C1560, PathChara
fn_8043EA64, BlackSkelton vf10, EffectParticle fn_802383D8 (cuerpo inalcanzable tambien en el original), AABB
`!(a < b)`, LayerOcclusionCPU, TextParser fn_800E114C, Lemon fn_80415F6C (mismo radio). Excepciones de la regla 2:
DialogHead vf10, DropItem vf14, Em202ForestSpider fn_80278218: stores muertos de verdad.

Tipo 5 (stubs y DRAFT): 0 DRAFT y 0 funciones del juego al 0 % (las 33 al 0 % son de MSL, el asignador y copias
debiles). Los stubs del port son del SDK (HBM, NAND sincronas, red DWC/SO/SSL/NHTTP, CRC16 y AES del multijugador,
VIEnableDimming) y de MSL (iostream de floats). Para el port: `NANDSimpleSafeOpen/Close` sincronas sin implementar
(GameSaveLoadCommon::fn_803B85EC, cabeceras de las partidas en GameLoadTask con `mNext`).

Otros sin efecto: vtables de DrawHelper (nombres de destructores corridos en symbols.txt), MiniMapTask (orden de las
virtuales nuevas: solo enlace), SequenceHolder (copia debil fusionada), TacView/BattleCharaTask/NewCampPartsOption/CharaTask (switch en otra forma).

- fieldset (6): CharaTask vf48/fn_80168048, CharaEquip_unk fn_80565B98 y EffectManager fn_8023AE34 son el mismo campo por otra base (`addi` del original), Event/Manager construct de SceneSettingEntry_unk igual, PacketPack fn_804E9C64 bucle frente a desenrollado.
- args por debajo del 90 % (Event/Manager fn_8048BD64/C884/D3A4/DE54, MapTask fn_804A0F80, Em316LaserSphere, CharaFaceControl, HColliData fn_80440360, main fn_8047A4C8): profundidad de inline distinta y recursion inlineada una vez, no argumentos distintos.

- mnemcheck en las 1107 unidades: ninguna funcion al 100 % con un mnemonico distinto.
- signscan (25 brutas, 10 con comparaciones ordenadas): switch y rangos `x - a <= b` sin signo frente a dos comparaciones con signo (misma semantica), comparaciones de punteros de bucle; una sola forma de tipo (EventCamera_unk, aplicada).
- opscan con pares opuestos (fadds/fsubs, add/subf...): 3, Model fn_800991D0 (forma de la reubicacion), SkillEffect fn_80599D60 (`-3` y `+253` en u8) e IOS_IoctlvReboot (SDK).
- symsize (378 brutas, 47 fuera del relleno): tamanos de dtk hasta el siguiente simbolo con nombre (vtables seguidas de RTTI, tablas en tres simbolos, relleno de alineacion de `.bss`) y unidades enlazadas; real solo la vtable de LensFlare.

- jtcmp `--bodies` (primera llamada de cada caso, mismas tablas): solo D2AMpMenu fn_804AF520 (epilogo `_restgpr` con otro registro).
- jtcmp (5): LastCocoonImago vf10 y GameTask vf10 eran solo el orden de los cuerpos (mismos destinos; reordenados: 97,36 -> 98,20 y 95,55 -> 96,04), WPADHIDParser `__wpadGetExtType` (enlazada; tamano de dtk).

- callorder (6): getters sin efectos (FriendRoom fn_804BB2CC: leer primero el numero de miembros sube 95,38 -> 95,85), temporales de cadena (TutorialTask, Model fn_80097E80), `new` frente a PSMTXRotRad (EnemyQuarkFirst vf108), PSVECMag frente a un getter (BattleTask fn_800F8C6C), do_put de EffectManager.
- preds (3, de 869 predicados en GameTask como prueba de cobertura): solo WUD (SDK), switch en otra forma.
- widths (3): copia del par de U16Table_unk como palabra (push_back), PacketPack fn_804E9C64 (bucle).

- datacmp --anon (676): pools de cadenas con relleno distinto o en otro orden (poolcheck sin cadenas del juego que falten), floats de `.sdata2` con las etiquetas `@N` corridas (los valores por instruccion los mira consts.py), punteros `nonnull dummy` de boost::function frente al nombre de la copia fusionada, nombres de dos cadenas de ControlAttackBase cruzados, DrawHelper/MiniMapTask/SequenceHolder ya vistos; reales: CampSaveLoad, Lobby y Manager2 (arriba) y Kraken (D2).

- sigcheck (3): fn_8001BA88 (arriba); fn_8006EF48 y fn_8006F17C con flotantes y enteros en otro orden en 4 ficheros: en PowerPC y en x86-64 SysV es la misma asignacion de registros (por clase) y el port ya tiene envoltorios con `#if TARGET_PC` para Win64; igualar el orden en la decomp baja NandManager fn_800A4244 (100 -> 96,95), Loader fn_8046ECDC, MenuCommonTask fn_804A5824 y DrawHelper vf10 (orden de evaluacion): no aplicado.
- secmove (5): globales a cero en `.sdata`/`.data` del original y en `.sbss`/`.bss` aqui (EnemyQuarkSecond/Stand, CryptMP): solo enlace (`explicit_zero_data`), sin efecto.
- addends (0): objdiff ya compara el desplazamiento de las reubicaciones de las funciones al 100 %.

- ctors (0 de 101 unidades con `.ctors`): los inicializadores estaticos coinciden.

- args `valn` (871 con un valor ruidoso: phi, pila, datos anonimos): las 83 con una cadena en un lado son la de CampSaveLoad (real, arriba), gpiSetInfoi (GameSpy, enlazada: nuestras cadenas de `.data` sin resolver) y TextAnimation (double de conversion); las que apuntan a datos anonimos en los dos lados son cadenas vacias (`L""` en `.sdata` de 4 y 2 bytes).

- weakodr (71 nombres): plantillas de MSL/std y de cabeceras compartidas compiladas en otro contexto (mismo fuente), y copias equivalentes escritas dos veces (`fn_80011220` fabs, `fn_800F80B8`/`fn_800F8290` producto de matrices, `fn_8029F3AC` vida/vida maxima, `operator*(float, Vector3)` de Cannonball y de `math/VecOps_unk.h`); nw4r DvdLockedFileStream aparece en dos copias de la biblioteca (nw4r y ss_nw4r). Sin diferencias de logica.

- storecmp --values (415, revisadas todas): GameEventScript (124) y D2AMpMenuSetMessage (20) son nombres de tablas (nuestra `lbl_8074ED24`, `.rodata` anonima frente a `sDefaultIds0`, mismos bytes); `boost::function` (`assign_to`/`invoke`/`manage` en bss); fi y phi de la misma logica en ramas (CampSaveLoad fn_8011B570, GameUI fn_803E0E10, NewCampTask fn_805305D0, TacView fn_805A96D4, NewCampPartsOption vf14 con un switch 0/1/8 frente a la mascara 0x103); direcciones por otra base o por psq (CharaTask fn_80145334, GameCamera fn_80389A00, EffectRes fn_802383D8, ControlThrustForCrab con `mChara` = `chara`, Em305Vampire, ModelInstance vf10); `frsp`, operandos conmutados; Event::Action fn_805377F0 (relleno {0x28, 0} que el bucle sobrescribe); Em203 fn_80296268 (vuelve a guardar 5 en m14C4 con 5); DrawHelper (reserva 0x1C del comando, decision qK de parches-20261115). Reales: FileUtil (arriba), ParseScene y ZanGurgFinal.

- onlystores (87 del original, 53 nuestros): copias de `Vector3` por psq o por un local (EnemyQuarkSecond m1568.mDir, NewTitleTask mCamera.mUp, MothersSpider m5F4), bucles frente a desenrollados (GameSaveInventory, Chain mJoints2), stores por otra base (GameUI fn_803D83A8, BattleTask fn_800F8C6C), LayerShadow vf10 (inlines fuera de linea); reales: MapTask y NewCampPartsMapSelect (arriba).

- symex desensamblaba sin `-M broadway`: binutils lee parte de los `psq_st`/`psq_l` como instrucciones VSX (`xsaddsp`, `lq`), asi que las copias de `Vector3` por pares se perdian (de ahi muchas `lq[...]` en las listas anteriores). Corregido a las 00:00 y repetidos args, storecmp --values, onlystores, fieldset, widths, preds y consts (ficheros `v2-*`): desaparecen falsos positivos (las `Lq` de fieldset, copias psq) y solo salen 3 entradas nuevas en args (LayerShadow vf10 por las inlines y un argumento de mas a una virtual sin parametros en Em203GreaterDaemon fn_802921F8) y 2 en onlystores (MothersSpider `mColli.m48 = mPos`), todas sin efecto.
- ctorinit (0 tras la correccion; antes Event::Manager por la decodificacion): ningun constructor por debajo del 100 % deja sin escribir un miembro que el original inicia.

- onlystores --loads (143, rama b): lecturas que solo hace el original: muertas (Em309Ghoul m15C8, DropItem GameTask+0x9C), de depuracion (CrowdManager vf14, MapPartsArea vf1C), por otra via (LaserSphere vf10 con `IsState_unk`, ControlThrustForCrab con `mChara`), inlines (LayerShadow, ZanGurgFinal); real: EnemyQuarkStand fn_80351480.

- strextra (180): cadenas de MSL/boost de las copias debiles que el original no conserva en la unidad (`Memory allocation failure`, `call to empty boost::function`, `basic_string: ...`), y en NetManager las de `PacketPack` ("lw_debug" es un objeto debil emitido alli). Ninguna cadena del juego de mas.
- onlystores --loads --side ours (31): mismas lecturas por otra via (Model fn_80091684 m50, WindyItem por psq), bucles y copias; nada real.

- casemap (53): epilogos `_restgpr` con otro registro, inlines y polaridad de `beq`/`bne` (ForestSpider vf110 `continue`, GameCamera fn_80390A88 con la misma condicion de TacView mA78, CharaTask fn_8014C540); nada real.

- vtglobal (1): solo la etiqueta RTTI de HBM FrameController; ninguna vtable emitida en otra unidad con otro slot.
- storecmp --values al 100 % (256 lineas): tablas con nombre en el original y anonimas aqui (GameOverTask `sMsgTitle`...: mismos valores), boost::function y estaticos locales.
- callset (15): inlines (Task fn_800D32B8 llama a fn_800D37B8 en el original: mismo efecto; llamarla sube esa funcion y baja fn_800D2D7C, que la inlinea), copias debiles con otro nombre.

## Hallazgos

- Una decision "baja un 0,02" puede ser solo la numeracion `@N`: medir siempre con `precommit.sh --pd` (re-emparejado) antes de dejarla pendiente (D1 subia; D3 baja de verdad tras re-emparejar).

- objdiff no ve el valor de las constantes en coma flotante (compara etiquetas): blend 0.0f por 1.0f, umbrales y
  escalas. `consts.py` las lee del objeto por indice de simbolo (hay `@N` repetidos en un mismo `.o`).
- Patron del blend: `m20 = 1.0f; fn_80097C08(..., 1.0f, 0.1f)` deja el 1.0f en f1 y el original pasa ese mismo
  registro como blend.
- Un override con nombre `fn_` (LastCocoonImago) o en el slot equivocado (FlamingArrow) casa al 100 % y no enlaza;
  `datacmp.py` compara las vtables de las unidades sin enlazar con las del original.
- Los datos de las unidades sin enlazar no los comprueba `main.dol: OK`: tablas con valores distintos
  (sBackRanges_unk, teclado del multijugador).

## Rama d (2026-12-13 02:30 - ): repasos sin arreglos

- D3 medida tambien en Em206EggMonster fn_802C5F5C: `line[2]` con `eye`/`ray` como referencias baja 91,02 -> 90,52
  (con re-emparejado); parche `docs/auditoria-20261212-Em206EggMonster-fn_802C5F5C.patch`. No aplicado.
- Gemelas de los arreglos (`TWMIN=0.6 TWLEN=0.3 twins.py --func`): las hermanas de Quark (EnemyQuarkSecond
  fn_8034315C) estan al 100 %; RedMp/MulueMp sin el mismo error (jtcmp y consts no las marcan).
- Revisadas a mano: LastCocoonImago fn_8045EDEC (73,6 %: los stores muertos son el constructor de un resultado de
  colision que no se usa; la esfera pasada es la de radio x1.4 como en el original) y GameUI fn_803D83A8 /
  fn_803E3468 (89 % / 91 %: la busqueda en la tabla de textos es la misma con otra forma).
- Vuelta final sobre la main 8440096e: jtcmp, datacmp y consts solo pierden las lineas de los arreglos (LensFlare,
  PacketPack, GameSaveData, LastCocoonEgg, MapTask, MiniMapTask, ReplayBuffer); ninguna nueva.
- Port (revisado, ya cubierto): `(int)` de punteros a la pila, a datos y a codigo (pila del juego y monton bajo
  2 GB, `-no-pie`, base 0x400000 en Windows); `this == 0` (`-fno-delete-null-pointer-checks`); campos de bits de
  1 bit (MWCC tambien los trata con signo: `srawi`); punteros de vtable en las partidas (se guardan a 0);
  conversiones de iostream con floats (solo `lexical_cast<string>(int)`, por `sprintf` en PC); hilos del SDK
  sin implementar (solo red).

- clang, segunda vuelta con otros avisos (`-Wclass-varargs -Wconditional-uninitialized -Warray-bounds-pointer-arithmetic
  -Wformat-insufficient-args -Wswitch -Wpointer-to-int-cast...`, 17355 lineas): el unico real es el `sprintf` de
  Manager2 vf14 (arreglado arriba). PacketPack fn_8050E62C pasa `mStateVar` (`PPStateVar_unk`, un `int` y otro
  campo) por valor a un registro de depuracion con `%x` (solo depuracion de red, igual que el original);
  ShopIdentify `lbl_8087E690 + 3` sale de un `wchar_t[2]` declarado, pero el dato real son 0x18 bytes de su propio
  `.sdata` (L"", L"1", L"WEAPON"; en PC la tabla de datos del DOL tiene los 0x18 bytes): sin efecto, queda para
  cuando se enlace la unidad; los `conditional-uninitialized` (NewTitleTask `err`, U16Table `run`/`value`,
  Sequence/TextAnimation `px`, BattleCharaTask `link`) solo se leen en el camino que los escribe; los de `snd`
  son NW4R.

- fnaddr.py (nuevo, direcciones de funciones que no son llamadas): 6 funciones; main fn_8047A4C8 y Event/Manager
  (3) son invocadores de `boost::function` inlineados en un solo lado; MpRewardTable fn_80506D94 es el destructor del
  tipo repetido `PPTableItem_unk`/`MpTextEntry_unk` (deuda de la regla 10). Ninguno real.

- Vuelta final 2 (main 80140e3d): storecmp 19 -> 17, fieldset 6 -> 2, preds/widths iguales (solo desaparecen
  los arreglados). callset sin umbral (42 lineas; la primera vuelta se miro desde el 83 %): las de menos del 83 %
  son inline frente a llamada (MapTask fn_804A0F80 llama a los `Lerp_unk`/`operator=` que el original inlinea,
  ZanGurgFinal fn_8026D0F8, Em316LaserSphere fn_80318648; Em316 vf10 `ColorF_unk(GXColor)` = fn_8000DD14),
  y MSL/iostream, WUD, Event/Manager (recursion inlineada una vez).

## Para el port

Probar en el PC:
- Quark: segunda fase (espada clavada, estado 14 con motion 0x33) y primer combate (motion 0x36).
- Last Cocoon (Imago), modo 2; Last Cocoon (huevo): agarre y abanicos de balas (este ultimo provisional).
- Destello de lente con el sol a la vista; minimapa (tamano de las marcas de personajes).
- Campamento, mapa: cambio de fondos y camara en el capitulo 40 (401000).
- Flechas en llamas (gimmick FlamingArrow).
- Demonio rojo: vuelo tras el conjuro.
- Demonio rojo derribado (no debe flotar ni ajustar la altura); Mulue gigante (estados 7 y 8 en su modo m55C == 2).
- Guardar/cargar: la ranura vacia muestra "0:00"; sala de incursion (dibujo de la entrada 4); mensajes de MP.
- Arqueros enemigos (AI_archer_attack01): eligen bien el punto de ruta (antes basura en los argumentos).
- Mapa del campamento: escala del tablero al abrirlo; rayo de luz al entrar en un mapa (sin el color del anterior).
- Port: `NANDSimpleSafeOpen/Close` sincronas en `port/src/host/sdk_nand.cpp` (cabeceras de partidas de
  GameSaveLoadCommon fn_803B85EC).


## Correccion (2026-12-16)

La entrada de `storecmp --values` de CharaTask `fn_80145334` ("direcciones por otra base") era un error real: `m588` (0-10, separacion de una
pared al apuntar) se aplica a `mPos.z` del nodo `m524` (0x0C: `lfs/stfs 12(r3)` en 0x801470FC-0x80147104 y 0x80147178-0x80147180), no a
`mPos.y`. En el port, Zael se hundia en el suelo al apuntar con la ballesta contra una pared. 98,275 -> 98,277 %; lost 0, sin bajadas. Las otras
funciones de ese grupo se han vuelto a mirar instruccion a instruccion y no tienen errores: GameCamera fn_80389A00, EffectRes fn_802383D8,
ControlThrustForCrab, Em305Vampire fn_802EA490 y ModelInstance vf10 (mismos campos, otra base o registro).

Barrido de campos (desplazamientos de cada acceso a memoria, original frente a fuente, en las funciones por debajo del 100 %): dos errores
reales mas del mismo tipo, que objdiff solo cuenta como un argumento distinto:
- EffectManager `fn_8023AE34` (bucle de actualizacion): la secuencia .efp acaba con `EfpData_unk::mEnd` (0x10), no con `mLength`
  (0x0C). `mEnd` es el ultimo "Frame" recortado a `mLength`, asi que antes podia acabar tarde (con `mLength` a 0 los dos son 0 y no cambia nada).
- CosEditProtector `fn_801E6B10`: el nombre de un arma sin identificar es `mType + 0xEB` (0xB8), como en tiendas, campamento y combate, no
  `mKind + 0xEB` (0x78).
El resto de diferencias del barrido son la misma direccion con otra base, relecturas o inlines ya documentados.
