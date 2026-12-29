# AGENTS.md

Instrucciones para Codex y cualquier otro agente que trabaje en este repo.

**Las reglas del proyecto están en `CLAUDE.md`: léelo entero antes de empezar y síguelo igual que si estuviera escrito
aquí.** Es corto y es la única fuente de verdad (este fichero no lo repite, para que no se desincronice). Comunicación con
el usuario en español.

Lo que más importa:

- `ninja` tiene que dar `main.dol: OK` en cada commit. La decompilación está al 100 %: nada puede bajar.
- El trabajo es de legibilidad: formas naturales, un tipo en una cabecera, una función con una firma, nombres solo con
  pruebas.
- Ninguna forma rara nueva (`asm`, `#pragma`, `goto`, `volatile`, valores que nadie lee...).
- Nunca commits directos en `main`: rama propia, lista de comprobación de `CLAUDE.md` y merge después.
