# decisiones-20261225

Decisiones de causas7 (`docs/causas7-20261224.md`, P1-P4). El usuario pide el 2026-12-25 aplicar las recomendadas. Secuencial, sin agentes. Base: main 2749432c.

Funciones 17826 -> **17828 / 18114** (+3128 B), codigo 94,09 -> **94,13 %** (enlazado 54,19 -> 54,31 %), datos 85,76 -> 85,77 %, unidades 932 -> **933** (SkillEffect), lost 0, sin bajadas, labelcheck y rep100 iguales. ColliTest_unk re-emparejada con `pdbatch.sh`.

| | Que | Resultado |
|---|---|---|
| P1 | ColliTest_unk fn_8005339C (0x8005339C): `rt` alineado a 64 bytes, leido por referencia | 100 %; `emupath.py` igual, 10 de 10 aristas |
| P2 | PacketPack fn_804F50DC (0x804F50DC): color como constante de 64 bits | 100 %; `emupath.py` igual, 230 de 230 aristas |
| P3 | Em316LaserSphere fn_8031A670: 18 asertos vacios nuevos | sin aplicar (no recomendada) |
| P4 | Enlazar GameUI | sin aplicar: incompleto |

## Por que no enlazan las unidades

`tools/decomp/linkwhy.py` enlaza cada unidad sola (en /tmp) y dice, por seccion, que sobra, que falta y el primer simbolo fuera de sitio. Pasado a las 159 sin enlazar:

| Que las para | Unidades | KB de codigo |
|---|---|---|
| Solo sus funciones pendientes, sin mas (`linktest.py`) | 36 | 308 |
| Solo sus funciones pendientes, que ademas cambian de tamano (y tres con el pool cambiado) | 29 | 330 |
| Ademas, datos en otro orden o de otro tamano | 44 | 1055 |
| Ademas, copias debiles en `.text`: orden, de mas o de menos | 40 | 1284 |
| No enlaza, agota el tiempo o es un `auto_` | 10 | 365 |

Al empezar, 16 unidades (y `bte/bd`) no tenian ninguna funcion pendiente: 686 KB, 9,4 puntos de codigo enlazado. CharaTask y GameUI son mas de la mitad.

- **SkillEffect: resuelta y enlazada (corte aprobado por el usuario, 2026-12-25).** El corte con SkillEffectManager estaba 4 bytes antes de tiempo: fn_8059AB94 es el `nonnull` de `boost::function1<void, SkillEffect*>` y es de SkillEffect. Con el corte en 0x8059AB98, `linktest.py` da 0 bytes distintos y el arbol sigue en `main.dol: OK`, lost 0. fn_8059AB94 queda con su nombre, `nonnull__Q35boost48function1<v,P11SkillEffect,Q23std12allocator<v>>5dummyFv`.
- **Mismo sintoma, sin mirar:** RenderSystem_unk (sobra un `nonnull` de 4 bytes y falta fn_800C16BC, tambien de 4: parece solo el nombre) y BattleCharaTask (sobra `vf4C__13GimmickCommon`, 4 bytes).
- El aviso solo cubre lo que se ve con las funciones pendientes como estan hoy: al cerrarlas pueden aparecer o desaparecer copias.

## Regla nueva para las formas raras (usuario, 2026-12-25)

Una funcion agotada puede llevar cualquier forma sin `asm`, `#pragma`, `goto` ni `volatile`, aunque no sea de un tipo de la lista, si: llega al 100 % y `emu.py` da igual; el original muestra el rastro; se han probado antes al menos 40 formas naturales; lleva `// inferred:`; y queda en una tabla para que el usuario la revise al final.
