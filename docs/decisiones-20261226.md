# decisiones-20261226

El usuario aprobo el 2026-12-26 los tres parches de causas10 y las recomendaciones. Partida: main d2bbc794, 18038 / 18114.

| | Decision | Aplicacion |
|---|---|---|
| D1 | `volatile BOOL isValid` en `THPReadBuffer` | cierra `atn/THPPlayer_unk` 0x805B602C y 0x805B5AD4 (784 B); unidad enlazada |
| D2 | inline `asm` de un `fsel` (`MaxDepth_unk`) | cierra `atn/LayerOcclusionCPU` 0x800B5528 (1132 B); unidad enlazada |
| D3 | copia paired-single con el origen primero (`D2A_TableUV_unk`) | cierra `atn/D2A_Manager` `__sinit` 0x801F1EA0 (1272 B); unidad enlazada |
| D4 | las 21 filas de la regla de las 40 de causas10 | aprobadas solo ahi, sin cambios en el fuente |

- **18042 / 18114**, codigo 98,52 % (enlazado 88,90 %), datos 97,15 %, 1049 unidades. `main.dol: OK`, `linktest.py` 0 bytes en las tres, lost 0, sin bajadas, labelcheck y rep100 iguales, `emu.py` 100/100 en las cuatro (en 0x800B5528, 6 ejecuciones cortadas por el limite de pasos).
- **Para otro lote:** cambiar `CopyVec2_unk` de Event/Manager por su forma natural (`HazeParam_unk` con `Vec2_unk`; renumera 129 unidades).
- **Port (sincronizacion siguiente):** el `fsel` y la copia de `D2A_TableUV_unk` necesitan su C equivalente con `#if TARGET_PC`.
