# Reglas de los agentes de un lote

Para lotes en paralelo, siempre con permiso del usuario (regla 11 de `CLAUDE.md`). Es la plantilla del `comun.md` que lee cada agente; el prompt de cada uno solo lleva su cola, por dónde empezar y su hora tope. Montaje y scripts: `docs/entorno-nube.md`.

## Entorno

- Una copia por agente (`/home/claude/work-X`, rama `agent-X`), de la que no sale. Nada de `git push`.
- Dos núcleos para todos: `ninja -j1`, y al iterar solo la unidad. Comandos largos en primer plano.
- Un fichero, un solo agente. Las cabeceras que usan varias colas: solo si el cambio añade una declaración o mueve un tipo; lo demás, parche y aviso.
- `include/std`, `include/math`, `libs/`, `config/`, `tools/` y `docs/`: solo el coordinador.

## Comprobar

- `main.dol` sale entero del fuente, así que basta con que los objetos no cambien: mismos bytes en cada sección y las mismas reubicaciones, sin mirar el número de las etiquetas `@N` (`tools/decomp/sobra.py` tiene la comparación, función `elf`).
- Tras tocar una cabecera, todas las unidades que la leen.
- `chr/control_appear` puede cambiar solo en el número de su enum: lo ajusta el coordinador (`enumcount.py --ajusta`).
- Lo que no salga idéntico se deja como estaba y se apunta en una línea.

## Trabajo

1. Formas raras, de las peores a las mejores (escala de `CLAUDE.md`), con `raras.py --lista`. Primero la forma natural directa; si no sale, diagnóstico escrito y después la forma. 30 min por función, 10 por barrido.
2. Estructura: un tipo, una cabecera; una función, una firma; miembros en lugar de desplazamientos.
3. Lectura: comentarios que ya no son verdad y líneas largas.

- Una forma nueva que cierra algo se escribe al momento en un fichero que leen los demás.
- Un commit por función o por tipo, con qué forma se quita.
- Tope de tramo, 2 h. Un segundo tramo al mismo agente rinde tanto como el primero.

## Integrar (coordinador)

- En una copia aparte: merge, build entero, `main.dol: OK`, `enumcount.py`, `etiquetas.py` y otro build, `regress.py` con lost 0, avisos sin subir.
- Leer el diff: que cada cambio deje el código más fácil de leer, no solo distinto.
- Push verificado con `git ls-remote` y CI con `gh run list`.
