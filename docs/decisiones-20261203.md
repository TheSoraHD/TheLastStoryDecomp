# decisiones-20261203

Sesion corta (2026-12-03 03:07 - ), secuencial, decisiones pedidas por el usuario sobre bajas-20261202.

## Decision 2 (aplicada)

Em202ForestSpider fn_80278218: `center = lbl_807C7030;` (puesta a cero que el original sobrescribe), aprobada por el usuario (regla 2). Cierra fn_80278218 y vf170 (que la inlinea): funciones **16511 -> 16513 / 18113**, lost 0, sin bajadas frente al report anterior, poolcheck igual que main, mnemcheck limpio.

## Decision 1: medicion de compiladores (SinusCurve)

Las 92 unidades del bloque 0x800081C0-0x800DE000 compiladas con MWCC Wii/1.3, 1.5, 1.6 y 1.7 (copia aparte con el parche qA1-sinus: `mw_version` por unidad en game_units.json; el resto del arbol igual). Funciones al 100 % del bloque: 1.3 **2070**, 1.5 **2072**, 1.6 2031, 1.7 2030 (de 2296). Puppeteer_CharaTask no compila con 1.6/1.7. Unidades que cambian (al 100 % / total y % ponderado por bytes):

```
8001C088 AI/AI_archer_attack01           506/510   99.77   504/510   99.12   503/510   99.08   503/510   99.08
80046220 atn/AudioDevice                  56/56   100.00    56/56   100.00    42/56    96.89    42/56    96.89
8005B3CC atn/Csv_unk                      15/15   100.00    15/15   100.00    10/15    97.11    10/15    97.11
8005C248 atn/SinusCurve                   11/23    53.50    23/23   100.00    23/23   100.00    23/23   100.00
80068DB0 atn/FileUtil_unk                 11/16    95.92    11/16    95.92    10/16    95.57    10/16    95.57
8006A950 atn/FileList                     26/27    99.85    26/27    99.85    23/27    99.41    23/27    99.41
8006C6A0 atn/Font_unk                     15/23    95.50    15/23    95.50    15/23    94.71    15/23    94.71
8007A994 atn/MaterialParser_unk           26/35    98.07    26/35    98.07    26/35    97.65    26/35    97.65
800899DC atn/Model                       123/155   97.28   123/155   97.28   115/155   96.74   114/155   96.73
800A0A68 atn/MotionBank_unk               10/13    97.99    10/13    97.99     8/13    92.19     8/13    92.19
800A73A4 atn/PBoneBasic                   17/18    99.76    17/18    99.76    17/18    99.76    17/18    99.65
800BC468 atn/RenderSystem_unk             32/37    98.26    32/37    98.26    32/37    97.79    32/37    97.79
800C37FC atn/SequenceHolder               10/11    99.77    10/11    99.77     9/11    97.44     9/11    97.44
800C41D0 atn/Shader_unk                    9/12    88.19     9/12    88.19     9/12    87.46     9/12    87.46
800C6128 atn/SoftKeyboardBase_wchar_t_0   34/34   100.00    33/34    75.91    30/34    73.99    30/34    73.99
800D1C60 atn/Task                         23/25    99.62    16/25    82.17    16/25    82.17    16/25    82.17
800DC12C atn/Util_unk                     15/16    99.49    15/16    99.49    12/16    84.54    12/16    84.54
             (columnas: Wii/1.3, Wii/1.5, Wii/1.6, Wii/1.7)
```

- Wii/1.5 solo cambia 4 unidades: SinusCurve 11 -> 23/23 (unidad entera), y bajan atn/Task 23 -> 16, AI_archer_attack01 506 -> 504 y SoftKeyboardBase 34 -> 33. 1.6/1.7 bajan ademas AudioDevice, Csv_unk, Model, Util_unk... Las otras 75 unidades dan el mismo codigo con las cuatro versiones.
- Con Wii/1.3 ninguna opcion de la unidad lo da (.text de SinusCurve: 1.3 53,35 %; con `-inline auto,level=8`, `-inline deferred`, `-ipa function`: igual; `-O4,s` 21,4; `nopeephole` 42,7; con 1.5 100 %).
- Conclusion: el bloque del motor no se compilo entero con 1.5/1.6/1.7 (atn/Task y otras lo descartan). Si el original uso otro compilador fue solo para este fichero (o un 1.3 de otra build que no tenemos, que se comporte como 1.5 en la recursion de inlines). Pendiente de decision del usuario.

### Todo el juego con Wii/1.5 (pregunta del usuario: adaptar lo que se pierde)

Las 525 unidades de `game_units.json` compiladas con Wii/1.5 frente a 1.3: **pierden 68 funciones al 100 % y ganan 17**.
- Ganan: atn/SinusCurve +12 (23/23), Em206CocoonMp +2 (el ctor y `ResHandle::ResHandle`, bloqueados por el presupuesto de inline), Event/Manager fn_8048D3A4 y fn_8048DE54 (30,9 -> 100, recursion de `~Curve`).
- Pierden: MapPartsGimmickLoc 27, TutorialTask 12, Event/Manager 11, atn/Task 7, FlamingArrow 5, AI_archer_attack01 2 y otras 4. Casi todas son copias debiles de inlines pequenas (`operator[]`, `size`, `empty`, accesores, `Get*_unk`/`Set*_unk`) que el original emite fuera de linea y que 1.5 inlinea del todo (pasan a 0 %: el simbolo desaparece), mas las recursiones de atn/Task y AI (`Destroy_unk`).
- Dentro de una misma unidad (Event/Manager) 1.5 cierra 2 y pierde 11: ninguna de las dos versiones explica el original entero. Lo mas probable es un compilador intermedio (otra build de 1.3, o 1.3 con otro presupuesto de inline) que no tenemos.
- Adaptar las 68 perdidas a 1.5 querria decir impedir que 1.5 inlinee ~55 inlines que el original emite como copias debiles (no hay forma limpia: `__declspec(noinline)` las saca del enlace debil) y rehacer las recursiones de Task/AI: mucho trabajo y contra la evidencia de esas unidades.
- Opcion intermedia medida: 1.5 solo en las unidades donde gana sin perder nada (SinusCurve +12, Em206CocoonMp +2). Pendiente de decision del usuario.
