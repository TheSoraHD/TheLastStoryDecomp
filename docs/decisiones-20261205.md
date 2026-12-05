# decisiones-20261205

2026-12-05, 00:20 - ~01:00, secuencial. Las cuatro decisiones pendientes de familias2-20261204, aprobadas por el usuario ("Aplica las 4 decisiones").

Cifras: funciones **16564 / 18113** sin cambios, codigo 68,52 %, unidades 760, lost 0, sin bajadas, labelcheck/rep100 iguales, `main.dol: OK`, PRECOMMIT OK. Solo suben porcentajes parciales (ninguna funcion nueva al 100 %).

1. `docs/familias2-20261204-mslsort.patch` (`include/game/MslSort_unk.h`): Event/Node MslSort x2 94,65/94,86 -> 99,01; NewCampPartsItem BagLess x2 96,65 -> 99,44; CosEditItemList_unk x8 98,35-98,56 -> 98,88-99,08.
2. `docs/familias2-20261204-shader-sort.patch`: atn/Shader_unk `Sort_unk<ShaderTexEntry_unk>` 90,31 -> 98,26.
3. `docs/familias2-20261204-parciales.patch`: GameCamera_unk fn_8038B650 94,72 -> 99,68, gmk/Chain fn_8043CA58 98,86 -> 99,63, DamageCalc_unk fn_8003F538 99,51 -> 99,87, Em206EggMonster vf0C 99,47 -> 99,93. **Sin el trozo de MapPartsBase**: su `PushArea_unk` inlinea `std::vector<MapArea*>::push_back` (al 100 % como funcion propia, desaparecia: lost 1).
4. `docs/familias2-20261204-sequenceholder-order.patch`: `SequenceHolderCopyUnit_unk` autoinlineada (amplia la excepcion de 2026-11-20 de atn/SequenceHolder). El orden con las funciones debiles queda como el original; la unidad sigue a una funcion de enlazar (fn_800C3E84 98,07 %).

Etiquetas: `pdbatch.sh` en las unidades que incluyen `Shader_unk.h` (GraphicsDevice, Model, ModelDraw_unk, ShaderManager_unk) y renombrado por desplazamiento en la seccion para las que usan funciones parciales (Chain 2, Em206EggMonster 11, Model 2): `pd.sh` no las empareja porque la funcion que las usa no casa. `lbl_8087D6E8/EC` restauradas (pd las vuelve a renombrar a `@STRING@Resize_unk...` y rompe el enlace).
