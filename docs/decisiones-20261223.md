# decisiones-20261223

Decisiones de causas4 (`docs/causas4-20261222.md`), aprobadas todas por el usuario el 2026-12-23. Base: main 644bc1f62 (merge de `causas4-20261222`).

## D1. Los cuatro parches, aplicados
- **Event, `push_back` de `shared_ptr`** (`include/Event/EventSpVector_unk.h`): Channel fn_8053A510, Cut fn_8053B030 y fn_8053B828, Section fn_8053C788 (7.556 B). Forma aprobada: `const unsigned int& step = 1;`. `__realloc_unk` solo se llama con n = 1, asi que `__append_copy_unk` hace lo mismo que el bucle anterior. Enlazan Event/Cut y Event/Section.
- **GameVoice**: vf10, fn_803EAC3C, fn_803EB394, fn_803EB4A8 y fn_803EBAC8 (3.368 B) con `LipDataOf_unk`. Bajada aceptada: fn_803EB7E4 99,10 -> 98,27 (solo registros).
- **ControlSwapAttack vf0C** (1.792 B): copia `rot2` que nadie lee; el original si la escribe en la pila.
- **MSL `use_facet`**: diecisiete `((void)0)` (no se sabe que sentencias eran). Cierran 17 funciones de iostream (`ios_base::Init` de `char` y `wchar_t`, constructores de `basic_ostream`/`basic_istream`/`console_outputbuf`...). Cinco de ellas con su nombre real en `symbols.txt`: 0x8068C220 `tie`, 0x8068C230 `pubsetbuf`, 0x8068C4B8, 0x8068E270 y 0x8068E6E8 (constructores de `wchar_t`). Los tres `((void)0)` del constructor de `console_inputbuf` ya no hacen falta y se quitan.

## D2. Formas ya integradas, aceptadas
CharaTask fn_8017A504, TeamAI_unk fn_805B1E5C y Np131LivingArmor (`__push_front_unk`, `PickArmorStand2_unk`). La cuarta, `console_inputbuf`, desaparece con el parche de `use_facet`. Todas en la regla 2 de `CLAUDE.md`.

## D3. DrawHelper fn_8006F17C
No habia cambio propuesto: ordenar los argumentos baja `ComDrawFontSideFade::vf10` de 100 a 98,96 y seria una funcion perdida. Se queda como esta; el port ya lo resuelve en su copia.

## Resultado
Funciones 17361 -> **17388 / 18114**, codigo 82,46 -> **82,69 %**, datos 80,23 -> **80,39 %**, unidades 836 -> **838**, build limpio `main.dol: OK`, lost 0, una bajada (la aceptada), labelcheck y rep100 iguales, avisos 420 -> 422 (`FORCEACTIVE` de Cut y Section). GameVoice y Event/Sequence re-emparejadas con `refmap2.py`. MSL_C++/iostream, MSL_C++/ios, GameVoice y Event/Channel siguen sin enlazar (linktest).

Los parches de `docs/causas4-20261222-parches/` que siguen vivos son los cuatro PISTA.
