# decisiones-20261225b

El usuario delego las decisiones de causas9 («toma las decisiones que recomiendes»). Partida: main 19380473, 17968 / 18114.

## Decisiones

| Que | Decision | Motivo |
|---|---|---|
| Las 14 filas de «Formas raras nuevas» de `docs/causas9-20261225.md` | aprobadas, solo ahi | cumplen la regla de las 40, menos dos que se aceptan aparte (abajo) |
| BattleTask `vf14` | no es forma rara | C++ natural; se apunto solo para que se viera |
| `lbl_808813D0` como caracter escalar | aprobada con 24 formas, no 40 | es un dato, no codigo: MWCC solo deja a cero en `.sdata2` escalares y punteros, y no cambia ninguna funcion |
| XsfParser_unk 0x805BF660 | aprobada | recuento real: unas 48 a mano mas dos barridos (`qT.md` y causas5) |
| Lemon 0x80415F6C, segundo constructor | aprobada | medido: con el cero en un local como UNICO constructor salen del 100 % 24 funciones de otras unidades. La hipotesis de que el original tuviera uno solo asi queda descartada |
| `locale::__global`, `__zero_unk` | provisional | no es la forma real (su destructor sale en `extab`) |
| LayerOcclusionCPU 0x800B5528, inline `asm` de `fsel` | NO aprobada | en la prueba no bastaba. Se reconsidera solo si es lo unico que falta |
| Plantillas inventadas de PacketPack | se revisan cuando la unidad enlace | no cierran nada todavia |
| Funcion muerta con `ostringstream` de TextParser_unk | autorizada (D4 de causas3) | hace falta para enlazar; con el rastro en el sitio de `setstate` (0x800E0A64) |
| Diferencias de `emu.py`/`emupath.py` en funciones con los bytes del original | no bloquean | mismo codigo, mismo comportamiento; es la herramienta |

## Funcion cerrada

- **atn/Model `ModelBase::fn_8008E818` (0x8008E818, 1716 B): 2/2 -> 0/0.** `sBlink_unk` (0x8087EF20) es `static` de la funcion, no del fichero: MWCC no ordena su store con los demas. Llevaba mas de 200 formas (causas6, 8 y 9). `sBlinkStep_unk` y `sBlinkDir_unk` siguen en el fichero (`.sdata`, 0x8087D798 y 0x8087D79C). `main.dol: OK`, lost 0.

## `static` locales: buscados en todas las pendientes

Globales que en el original usa una sola funcion, y pendiente (referencias `sda21`, `ha`/`l` y punteros en datos). Probados con `tools/decomp/staticlocal.py`, sin cambio: NewCampPartsMapSelect 0x80520634 (`sAreas`), TutorialTask 0x805BB654 (`sMovies`), ZanGurgFinal 0x8026DB8C, Ocean 0x804188A0, D2A_Message 0x801F2A8C y LayerOcclusionCPU 0x800B5528. Empeora: Doppel Ganger 0x80251344 (`sOffsetC_unk`). Sin probar: PacketPack 0x804EB934 (`lbl_80790FF0`), MaterialParser_unk 0x8007C46C (`sColorSrcNames`, `sDrawModeNames`, `sMaterialKeys`, `sLineDelims`), ptr_string_base 0x8021F47C (`lbl_8087DBA8`, `lbl_8087DBA9`, `lbl_8087F358`) y SmallAllocator_8 0x80082CAC (`sMem1Func`, `sMem2Func`). En NewTitleTask 0x805363F4 y SwingObject 0x803FFD10 nuestro fuente usa el global en dos funciones: la herramienta no compila.
