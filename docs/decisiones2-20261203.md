# decisiones2-20261203

Sesion corta (2026-12-03 12:20 - ~12:50, secuencial) con las dos decisiones pendientes de bajas2-20261203, aprobadas por el usuario:

1. **KMPLS.c de robojumper/sdk_2009-12-11** (ya usado para `KPADGetMplsZeroDriftMode`): usado como referencia de forma para `libs/msc/src/RVL_SDK/kpad/KPADMpls_unk.c`; agradecimiento ampliado en el README.
   - fn_80658F50 76,4 -> **100** (`dpd_revise_scale`: el 0.0f de "zero" es un local, no se pliega).
   - fn_80659860 77,8 -> **100** (`calc_mpls_dir`: `a = 1.0f + a * a * 0.0001f; a *= k * b`).
   - fn_806594D0 95,8 -> **100** (`revise_dir_dpd`: copias encadenadas `w = v = m1.Z = e_dir.Z`, sin locales para las longitudes).
   - fn_8065A8B0 98,4 -> **100** (`set_calibration_data`: el final es `KMPLSStartCalibration`, que limpia la historia dentro de la peticion de reinicio).
   - Sin cerrar: fn_80659DF0 (`read_mpls`, 96,4; con el bucle de historia de KMPLS.c 97,4, solo registros: no se sube) y fn_8065AA80 (`KMPLSRead`, 99,8; el `void* kpad_p` copiado a un local deja los mismos registros y el mismo orden: no se sube).
2. **Arreglos de logica de bajas2** aplicados: ItemSlotAnime fn_8044F434 98,07 -> 99,43 (estados 3 y 4 sin mirar fn_8044EEC0) y NewCampPartsOption vf14 (`GetRect_unk` de `D2A_TaskInstanceBase<32,8>` en vez de un `fn_801F7068` inexistente).

Resultado (build completo `main.dol: OK`): funciones **16533 -> 16537 / 18113**, codigo 68,12 -> **68,15 %**, datos 77,04 %, unidades 758, <90 % 232 -> 230, lost 0, sin bajadas, labelcheck/rep100 iguales. symbols.txt: re-emparejados de KPADMpls_unk, ItemSlotAnime y NewCampPartsOption.

Para el port: ItemSlotAnime (la ruleta del objeto: los estados 3/4 siempre avanzan) y NewCampPartsOption vf14 (el simbolo inexistente ya no se usa). KPADMpls: mismo efecto.
