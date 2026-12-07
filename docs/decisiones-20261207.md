# decisiones-20261207

Base: main fbc3f8c (estructura-20261206). Rama `decisiones-20261207`, secuencial, ~20 min.

## Decision aplicada

- **Parche de DropItem vf14** (`docs/estructura-20261206-DropItem.patch`, regla 2), aprobado por el usuario el 2026-12-07: el original convierte `mColor` a 0-255 (`ColorToU8_unk`, como `atn::Color::ToU32`) y no usa el resultado, y guarda tres valores muertos (0.0f dos veces y la rotacion y de la camara). Escrito con `// inferred:`, solo ahi; anadido a las excepciones de la regla 2 de `CLAUDE.md`.
- DropItem vf14 **84,54 -> 97,18 %**. Re-emparejada la unidad (vf10 y vf40 vuelven a 94,14 y 100).

## Cifras

Funciones 16585 / 18114 (sin cambio), por debajo del 95 % 372 -> 371, lost 0, fuzzdrop 0, labelcheck/rep100 iguales, avisos iguales (el de la linea 608 de DropItem ya estaba).
