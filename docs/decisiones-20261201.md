# decisiones-20261201

2026-12-01, tras `cierres-20261201` (main 13c239e). Las dos decisiones que el cierre dejo al usuario, aprobadas las dos con la opcion A.

## 1. Identidad `Val_unk` -> `atn::Copy_unk` (opcion A)

- `include/atn/Copy_unk.h`: `template <class T> inline T Copy_unk(const T& v) { return v; }`. Devuelve una copia (un temporal); leer un puntero o un valor a traves de ella cambia el orden de evaluacion y la numeracion de registros como en el original.
- Condicion de uso (regla 2 de CLAUDE.md): solo donde ningun accesor con nombre (`PosOf_unk`, `StateOf_unk`, puntero local...) da el codigo del original, con `// inferred:` en cada uso. La sonda `Val_unk` de mutsweep (`val`/`valb`) sigue siendo solo para buscar: cada acierto se intenta primero como accesor con nombre.
- Usos:
  - Em403WarLion fn_80329ED8: `atn::Copy_unk(c)->m560 == 4 || c->m560 == 5` -> **99,25 -> 100 %** (los accesores con nombre se quedaban en 99,69).
  - GameEventScript fn_803A372C: `leader->fn_80163B88(atn::Copy_unk(leader)->mPos, ...)` -> **97,23 -> 99,97 %**. Queda NONMATCHING: en el caso 5 el original lee `m14` por el registro del comando entrante (r5) y nosotros por r30; probado `Copy_unk` en `args`, `args->m14`, `m0C`, `m08` y `m10`: nada (o baja).

## 2. Inline plantilla con argumentos por `const&` (opcion A, solo ahi)

- CampSaveLoad fn_80119F0C: la llamada de "ampm" pasa por `SetText_unk(const Layout&, const Name&, const Text&)` (plantilla estatica del .cpp) y "time" lleva `L"\0"` -> **99,08 -> 100 %**. El nombre del texto llega como referencia a array (`const char (&)[5]`), que es lo que da los registros; ninguna inline con tipos concretos pasaba de 99,78.
- No se aplica a D2A_Manager fn_801F10E0: con dos niveles de envoltorio plantilla se queda en 99,81 % (no cierra) y no esta aprobado alli.

## Cifras

Funciones **16452 -> 16454 / 18113**, lost 0, sin bajadas de fuzzy, `main.dol: OK`, labelcheck/rep100 iguales (GameEventScript re-emparejada con `relabel.sh` + configure + ninja), poolcheck igual en las tres unidades.

## Commits

| Commit | Que | % |
|---|---|---|
| fc7f3a3 | `atn::Copy_unk`; Em403WarLion fn_80329ED8; GameEventScript fn_803A372C; etiquetas de GameEventScript | 99,25 -> 100; 97,23 -> 99,97 |
| 5310e28 | CampSaveLoad fn_80119F0C (`SetText_unk` plantilla, `L"\0"`) | 99,08 -> 100 |

Para el port: ningun cambio de firma; `include/atn/Copy_unk.h` nuevo y `SetText_unk` estatica en CampSaveLoad.cpp (entran con el proximo sync).
