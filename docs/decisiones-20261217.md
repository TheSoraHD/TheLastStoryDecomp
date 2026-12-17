# decisiones-20261217

Decisiones de `causas-20261216`/`causas-20261217` contestadas por el usuario el 2026-12-17 (secuencial, sin agentes).

- **D2, aprobada y aplicada:** dos cierres que bajan unas centesimas otra funcion que ya estaba sin cerrar.

  | unidad | funcion | bytes | que baja |
  |---|---|---|---|
  | atn/WordWrap_unk | fn_800E0000 | 2312 | constructor de subcadena de `std::wstring` (0x800E0908) 98,36 -> 98,34 |
  | atn/PacketPack | Manager2::fn_804DB1C4 | 496 | fn_804EB934 97,01 -> 96,95 |

  Funciones 16970 -> 16972 / 18114, codigo 75,36 -> 75,40 %, lost 0, solo esas dos bajadas, labelcheck/rep100
  iguales, `main.dol: OK`. Nueva cabecera `include/std/vector_wstring_push_unk.h` (la mitad ancha de
  `vector_string_push_unk.h`). 71 `@N` re-emparejados con `refmap2.py`.
- **D1 (dos formas de la regla 2):** sin decidir; siguen en parche.
- **D3 (`atn::Model::m384/m388` como un solo `FixedArray_unk`):** aprobada, para una sesion nueva. Parche:
  `docs/causas-20261216-parches/pendiente-atn_Model_unk-m384-FixedArray.patch` (renumera 69 unidades).

El port no se ha sincronizado: no cambia la logica y entra en la sincronizacion siguiente.
