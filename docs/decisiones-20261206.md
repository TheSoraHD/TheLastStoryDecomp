# decisiones-20261206

Decision de familias3-20261206 aprobada por el usuario (2026-12-06 13:45): aplicar `docs/familias3-20261206-scene-cm-flat.patch`.

- La matriz de color de `atn::Scene` pasa a bandera + valor (`mColorMatrixSet` / `mColorMatrix`, `SetColorMatrix_unk`), como el rayo de dios, la lluvia y la bruma; `TownGetE_unk` recibe la escena.
- **NewCampView_unk::fn_8052FA44** y **NewCampTask::GetState_unk** (NewCampPartsGmk) al 100 % (+2).
- Bajada aceptada: constructor de `atn::Scene` 90,05 -> 67,01 (NONMATCHING; la unidad ya no enlazaba).
- `Override_unk<T>` queda sin uso en `atn/Scene.h`: quitarlo renumera los `@N` de las unidades que incluyen la cabecera (rep100 peor en gmk/PigeonManager, DropItem...), asi que se queda con un comentario.
- Re-emparejado: `labeldiff_units.py` contra una copia de `build/SLSP01/src` de main + `relabel.sh` (190 unidades) y dos `__arraydtor$N` de Event/DebugInfo_unk a mano.

Cifras: funciones 16582 -> **16584** / 18114, codigo 68,67 -> **68,72 %**, datos 77,19 %, unidades 770, lost 0, una bajada aceptada, labelcheck/rep100 iguales, `main.dol: OK`.
