# decisiones-20261229

Decisiones de causas12, aprobadas por el usuario el 2026-12-29 ("OK a todo").

| | Que | Hecho |
|---|---|---|
| D1 | `pad_symbol` en `ss_nw4r/src/ut/ut_TextWriterBase` | la ultima guarda (`.sbss` 0x11) mide 3 bytes en vez de 1; la `.sbss` acaba en 0x8088058C y desaparece `ut_TextWriterBase_pad_unk` (y `lbl_8088058A`) |
| D2 | comentarios `NONMATCHING` y `DRAFT` que ya no eran ciertos | fuera en 86 ficheros, con sus lineas de continuacion. Se quedan los de las lineas `inferred` y los `#if` de las librerias que usan ese nombre |
| D3 | las tres formas de la regla de las 40 (MpRewardTable_unk 0x80506D94, OptionParts_unk 0x8020CC64, NewCampPartsMapSelect 0x80520B04) | aprobadas, solo ahi |

## Resultado

- Codigo, enlazado y datos **100 %**; 18109 / 18109 funciones; **1092 / 1092 unidades**. En el enlace no entra ningun objeto sacado del original.
- Build limpio con `main.dol: OK`, lost 0, labelcheck y rep100 iguales, avisos 567 (igual), `enumcount.py` 24281.
- De todos los objetos de `build/SLSP01/src`, solo cambia `ut_TextWriterBase.o`: quitar los comentarios no toca el codigo.
- El motivo de cada `NONMATCHING` antiguo sigue en el historial de git y en las notas de los lotes.
