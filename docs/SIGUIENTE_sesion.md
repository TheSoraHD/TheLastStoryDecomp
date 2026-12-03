# Siguiente sesion

**Sin prompt preparado.** El usuario decide el siguiente lote a la vista de `docs/enlazar3-20261203.md`.

**Ultimo lote:** `enlazar3-20261203` (12 h, secuencial sin agentes). Datos 77,04 -> 77,06 % (+312 B), funciones 16537 / 18113 sin cambios, 758 unidades, lost 0. Ninguna candidata a 1-2 funciones cierra: la cola de casi-100 esta agotada (166 funciones barridas con `mutsweep --plateau`, las 10 mas cercanas 13 min cada una). Parches parciales del barrido: `docs/enlazar3-20261203-barrido-parciales.patch`.

Cifras: **16537 / 18113** funciones, codigo 68,15 %, datos 77,06 % (complete_data 1103550 / 1432078 B), 758 unidades completas, lost 0; <90 % 230, <50 % 70; avisos 380, labelcheck 11, rep100 6.

## Decisiones pendientes para el usuario

1. ut_TextWriterBase: unidad de relleno de `.sbss` (parche `docs/enlazar3-20261203-ut_TextWriterBase.patch`): enlaza la libreria (~76 B).
2. OSNet.c (aplicado, a revisar): `__declspec(noinline)` en funciones debiles y estaticas del SDK cuyo codigo quita el enlazador (sus cadenas son los 192 B enlazados).
3. Compilador Wii/1.5 solo en atn/SinusCurve (+12) y game/Em206CocoonMp (+2) (toca configure.py; `docs/decisiones-20261203.md`).
4. Port: sync9-sync16 sin merge en la main del port y sin probar en el PC.

## Que atacar

1. Un bloqueo de familia estudiado en fichero suelto: `SetCameraMode_unk` (6 enemigos: el original escribe por un puntero a `GameCamera::m46C`), `Loader::Get_unk<T>` (12 LH_*), push_back de `shared_ptr` de Event (Section/Cut), `NewCampParts*::vf3C`.
2. Unidades a 3 funciones (50, 38 KB) y las grandes con funciones al 0-90 % (CharaTask, AI_archer_attack01, WUD, GameEventScript, GameUI, PacketPack, iostream).
