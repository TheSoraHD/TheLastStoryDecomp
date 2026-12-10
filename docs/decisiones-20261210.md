# decisiones-20261210

Decision D1 de bajas3-20261208 aprobada por el usuario (opcion A) el 2026-12-10.

- `atn/Light_unk` fn_80079994: 76,34 -> **85,35** con el parche `docs/bajas3-20261208-light.patch`: la negacion como `-mDir.x` (el `fneg` del original) y la funcion inventada sin llamadas `LightBackDir_unk` (`dir * -1.0f`) delante, que mantiene el -1.0f en `.sdata2` antes del 1000000.0f (sin ella fn_80079BC8 baja de 100 a 99,46). El enlazador la quita; `ordercheck.py` la da como `extra`, igual que `CharaTask::Stripped1_unk` y `FramesToSec_unk` de FallingTower.
- Queda: el prologo intercalado con la conversion del color.
- Comprobaciones: `main.dol: OK`, lost 0, fuzzdrop 0 (frente al report de main d17836c), precommit OK (labelcheck/rep100 iguales), poolcheck sin avisos.
- Excepcion anadida a la regla 2 de `CLAUDE.md`.
