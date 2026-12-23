# decisiones-20261223b

Las ocho decisiones de causas5 (`docs/causas5-20261223.md`, D1-D8), aprobadas todas por el usuario el 2026-12-23. Base: main 638d93c8.

## Resultado
Funciones 17553 -> **17571 / 18114**, codigo 85,54 -> **85,97 %**, codigo enlazado 42,29 -> 45,29 %, datos 82,16 -> **83,11 %**, unidades 873 -> **878**, build limpio `main.dol: OK`, lost 0, sin bajadas, labelcheck y rep100 iguales, avisos 451 -> 453. `emu.py` igual en las que cierran; ejecutado menos del 90 %: Em203GreaterDaemonRed vf10 (46), CharaEquip_unk fn_80564340 (61), Em301LShade fn_802D67F8 (81), Em302Kraken fn_802DD1B4 (83) y fn_802DCA34 (85).

## D1. Local que nadie lee: aplicada
ActionActorEyes vf0C (0x80554DEC), Em203GreaterDaemonRed vf10 (0x802946BC) y fn_80296268, EnemyQuarkStand fn_803494AC, EnemyQuarkSecond fn_8033D040, constructor de Em206EggMonster (10.444 B). El parche de las dos de Quark no bastaba: el original tiene en `.sdata` cuatro floats a cero (`sSonicTo_unk`, `sSonicEndTo_unk`, `sRiseTo_unk`, `sFallTo_unk`) y MWCC los llevaba a `.sbss`; con `explicit_zero_data` (excepcion ya aprobada; cuatro usos) objdiff da 100 %. `report.json` ya daba 100 sin eso: lo vio `rep100.py`.

## D2. `__push_front_unk` especializada: aplicada
Em301LShade fn_802D67F8, Em302Kraken fn_802DCA34 y fn_802DD1B4 (6.332 B). Enlaza Em301LShade.

## D3. Funciones muertas fuera de D4: aplicada
SpText fn_8021B060 (664 B, `fn_SpTextDead_unk`). Enlazan LastCocoonQuadruped (`LastCocoonQuadrupedEye_unk`) y CompositeIntensityTintMulti (`CompositeSingle_unk`).

## D4. `std::string(const char*)` fuera de la clase: aplicada
`STD_STRING_CTOR_OUT_UNK` en `std/string.h`, definido solo en `AI/AI_archer_attack01.cpp`. Enlaza la unidad (141.456 B).

## D5. Vista de `std::string`: aplicada
CharaEquip_unk fn_80564340 (3.320 B). Enlaza la unidad. **El port no puede usar esta forma**: al sincronizar, `StringText_unk` tiene que devolver `s.c_str()` con `#if TARGET_PC`.

## D6. Formas ya en el fuente: aceptadas
Especializaciones de miembros de `std::vector` en un `.cpp` y valor devuelto en un struct de un campo (ControlAttack ctor, CharaStatus fn_8012B3E8, CharaTask fn_80178668). Sin cambios en el codigo.

## D7. Event/Manager con Wii/1.5: aplicada, sin cortar la unidad
- El bloqueo anotado (con 1.5 se pierden 17 funciones «por todo el fichero») era falso. Se perdian `vf10` y diez copias debiles que **solo llama `vf10`**: con 1.5 entraba en el presupuesto de inline. Dos asserts vacios en `Ring_unk::front` y otros dos en `pop_front` lo dejan fuera, y vuelven las once.
- Cortar no servia: la cola del fichero comparte constantes y cadenas con el principio.
- fn_8048D3A4 y fn_8048DE54 al 100 % sin tocar el cuerpo y ya sin `__declspec(noinline)`.
- fn_8048BD64 y fn_8048C884 (97,58): llaman a las de borrar por indice, y `erase(v.begin() + i)`. 100 %.
- fn_8048E904, `size` y `clear` de `vector<Curve_unk>`: salen solos al quitar los `noinline`. `~Manager` llama a fn_8048E904 (R5 de `inlining.md`); sigue en 97,60, solo registros.
- En total 7 funciones y 11.336 B. `clear` tenia mal el nombre en `symbols.txt` (`std33`, es `std37`).

## D8. `add_relocations`: aplicada
`config.yml`: 16 entradas, los `lis`/`addi` de las dos vtables en BoneCalc_unk fn_8009A5CC y fn_8009ADA4 y, en atn/Model fn_800991D0, tambien `__ptmf_null` y `@27636`. dtk no las une porque la mitad alta pasa por la pila. No cierra nada por si sola: quedan 92, 263 y 66 instrucciones distintas. En Model son solo registros y pila.

## Para el port (sincronizacion 39)
- CharaEquip_unk: ver D5.
- EnemyQuarkSecond fn_8033D040: `&(m1598 + atn::Vector3(...))` toma la direccion de un temporal; clang lo rechaza: usar un local.
- Event/Manager: solo cambia quien llama a quien; hace lo mismo.
