# decisiones-20261224

Decisiones de causas6 (`docs/causas6-20261224.md`, P1-P11). El usuario aprueba el 2026-12-24 las recomendadas (P1, P4, P7, P8, P9 y P11); las demas quedan anotadas. Secuencial, sin agentes. Base: main 8906f5af.

## Resultado
Funciones 17729 -> **17734 / 18114** (+8208 B), codigo 90,06 -> **90,17 %**, codigo enlazado 50,20 -> **51,74 %**, datos 84,73 -> **85,18 %**, unidades 915 -> **919**, lost 0, sin bajadas, labelcheck igual, rep100 4 -> 1. Re-emparejadas con `pdbatch.sh`: GameScene, Em202MothersSpider, Em203GreaterDaemon y Event/ActionActorPosition.

## Aplicadas
| | Que | Resultado |
|---|---|---|
| P1 | constructores de Em302Kraken (0x802D7480) y Em302KrakenMp (0x802DDDB8), con la puesta a cero que se sobrescribe; terminador `{{0, -1}}` de `sCommands_unk` (sustituye a la D2 de auditoria-20261212) | 100 %, enlazan las dos |
| P4 | ActionActorEyes::vf08 (0x805549E8): primer valor de `left` que nadie lee | 100 % |
| P7 | Em203GreaterDaemon fn_80290AB4: primer valor de `angle` que nadie lee | 100 % |
| P8 | Em202MothersSpider vfFC: valor inicial `1.0e16f` de `dist` | enlaza |
| P9 | Em203GreaterDaemonRed fn_8029795C: `m14B8 = 0` tambien antes del `clear()` | 100 % |
| P11 | GameScene: `SimpleArray<int>::operator=` especializado en el `.cpp` | enlaza (57 KB); tres `Grow_unk` pasan de 99,92 a 100 % en objdiff |

El terminador del original no para la busqueda (`mId` vale 0): con un nombre que no este en la tabla seguiria leyendo. Segun causas6 (cola I), todos los nombres de los ficheros estan. **En el port, `{"", -1}` con `#if TARGET_PC`.**

`emu.py`, porcentaje del original ejecutado, siempre igual que lo nuestro: Em302Kraken 98, Em302KrakenMp 97, Em202MothersSpider vfFC 91, ActionActorEyes::vf08 66, Em203GreaterDaemonRed fn_8029795C 54 (100 pasadas cada una). Em203GreaterDaemon fn_80290AB4, 97 pero con una sola pasada util por semilla: con mas, el emulador falla (seno de infinito por la division entre 0).

## Anotadas, sin aplicar (los parches siguen en `docs/causas6-20261224-parches/`)
| | Que | Por que no |
|---|---|---|
| P2 | DebugInfo_unk y MotionCommand_unk: `std::vector<std::string>` entera en el `.cpp` | reescribe la clase, no un miembro. Buscar que cambia en `std/vector.h` |
| P3 | Event/Node fn_805377F0 | copia libre de `push_back` para dos llamadas; dudosa |
| P5 | EffectDesc_unk: funcion muerta para el orden de constantes | faltan formas naturales por probar |
| P6 | atn/Model vf14 | vista del formato interno; en 64 bits puede leer mal |
| P10 | GameScene `FindPlace_unk` | 72 B a cambio de renumerar unas 20 unidades |

No repetirlas sin una forma nueva.

## Comprobado
Clon limpio de la rama: `main.dol: OK`, 17734 / 18114, 919 unidades, lost 0, `fuzzdrop` 0, labelcheck igual, avisos 502 (501 en main).

## Al 100 % y sin enlazar
- `Event/ActionActorPosition`: solo cambia el orden de `.sdata2` (0x80887E50 en adelante, 26 simbolos en `linktest.py`); cadenas iguales.
- `game/Em203GreaterDaemonRed`: a `@stringBase0` le faltan 9 cadenas del original (la primera, "em203_GreaterDaemon", posicion 60).
