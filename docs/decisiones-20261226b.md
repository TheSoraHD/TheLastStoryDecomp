# decisiones-20261226b

El usuario aprobo el 2026-12-26 las recomendaciones de causas11. Partida: main 482e5e7a, 18085 / 18114. Solo cambia documentacion: el fuente y las cifras son los mismos.

| | Decision | Aplicacion |
|---|---|---|
| D1 | las seis filas de la regla de las 40 de causas11 | aprobadas, solo ahi |
| D2 | las tres filas de la regla de las 20 | aprobadas, solo ahi |
| D3 | las formas de tipos ya aprobados | se quedan |
| D4 | cortes `game/GameMessageList`, `atn/ModelSkin_unk` y `atn/DrawEntry_unk` | aprobados |
| D5 | ControlAppear (`@enum$24281control_appear_cpp`) | se queda al 100 % y sin enlazar: no se eligen cabeceras por el numero |
| D6 | parches de NewCampPartsMapSelect 0x80520B04 y del orden de Puppeteer_CharaTask | siguen en `docs/causas11-20261226-parches/`, sin aplicar; el de `clear` de `std/vector.h`, descartado |

- **Port:** la sincronizacion 45 (rama `sync-decomp45-20261226`) lleva la decomp hasta 482e5e7a.
