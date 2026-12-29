# Entorno en la nube y lotes en paralelo

## Montaje (unos 5 minutos, sin el PC)

Todo lo que no se descarga está en el repo privado `TheSoraHD/tls-build` (~180 MB): `orig/SLSP01/sys/main.dol`, `build/compilers/` (todas las versiones GC/Wii; el juego usa `GC/{1.2.5n,1.3.2,3.0a3,3.0a5.2}` y `Wii/{1.0,1.0a,1.1,1.3}`) y `build/tools/sjiswrap.exe`. Sus `dtk.exe`/`objdiff-cli.exe` son de Windows: en Linux se usan las releases de GitHub. `files.decomp.dev`, Discord y decomp.me están bloqueados desde la nube; las releases de GitHub y `raw.githubusercontent.com`, no. Probado el 2026-12-29: `main.dol: OK` en unos 2 minutos.

```bash
# add_repo TheSoraHD/tls-build; add_repo TheSoraHD/TheLastStoryDecomp (con access "push" si hay que subir; clona en minúsculas)
cd /home/claude && git clone --depth 1 https://github.com/TheSoraHD/tls-build
git clone https://github.com/TheSoraHD/TheLastStoryDecomp.git
mkdir -p tools && cd tools
curl -sSLfo dtk https://github.com/encounter/decomp-toolkit/releases/download/v1.8.3/dtk-linux-x86_64
curl -sSLfo objdiff-cli https://github.com/encounter/objdiff/releases/download/v3.6.1/objdiff-cli-linux-x86_64
curl -sSLfo wibo https://github.com/decompals/wibo/releases/download/1.0.3/wibo-x86_64
chmod +x dtk objdiff-cli wibo
apt-get update -q && apt-get install -y -q binutils-powerpc-linux-gnu ninja-build
pip install -q --break-system-packages pyelftools
B=/home/claude/tls-build; R=/home/claude/TheLastStoryDecomp
mkdir -p $R/orig/SLSP01/sys && cp $B/orig/SLSP01/sys/main.dol $R/orig/SLSP01/sys/
mkdir -p /home/claude/binutils && for f in /usr/bin/powerpc-linux-gnu-*; do ln -sf $f /home/claude/binutils/powerpc-eabi-${f#/usr/bin/powerpc-linux-gnu-}; done
cd $R && mkdir -p build/tools && ln -sfn /home/claude/binutils build/binutils
for t in dtk objdiff-cli wibo; do ln -sf /home/claude/tools/$t build/tools/$t; done
ln -sf $B/build/tools/sjiswrap.exe build/tools/sjiswrap.exe     # tools/decomp/try.sh lo busca ahí
python3 configure.py --compilers $B/build/compilers --dtk /home/claude/tools/dtk --objdiff /home/claude/tools/objdiff-cli --sjiswrap $B/build/tools/sjiswrap.exe --wrapper /home/claude/tools/wibo
ninja                                                            # ~2 min, debe acabar en main.dol: OK
```

- Si `tls-build` no estuviera disponible, plan B con el PC enlazado: `device_request_folder_access` sobre `~/Documents/GitHub/TheLastStoryDecomp` y `device_stage_files` de `orig/SLSP01/sys/main.dol`, `build/tools/sjiswrap.exe` y las ocho carpetas de compiladores de arriba (aparecen en `/mnt/user-data/uploads/TheLastStoryDecomp/...`).
- `git push` necesita permiso explícito del usuario en la sesión; sin él, entregar con `git bundle create x.bundle main..<rama>`.
- El clon de `add_repo` es superficial: antes de subir `git fetch origin main`, y tras el primer push `git fetch origin <rama>:refs/remotes/origin/<rama>` (si no, el hook sigue avisando de "commits sin subir"). Las ramas `agent-X` de las copias son locales: no se suben.
- Copia local del PC: puede ir por detrás de `main`; hacer `git pull` antes de usar su build.

## Lote en paralelo

**Solo con permiso explícito del usuario en la sesión** (regla 11 de `CLAUDE.md`). Las reglas que leen los agentes, en `docs/lote-comun.md`. Lo que hace el coordinador:

1. Rama de integración desde `main`, build limpio con `main.dol: OK`, `tools/decomp/mkref.sh` y una copia entera de referencia (`/home/claude/mainref`): contra sus `.o` se comparan todos.
2. Colas por carpetas, para que un fichero solo lo toque un agente.
3. Copia por agente en segundos, sin recompilar: `cp -a`, y `python3 tools/decomp/ninja_deps_mv.py <copia> <origen> <copia>` cambia las rutas de `.ninja_deps` (borrarlo obligaría a compilar todo).
4. Integración en una copia aparte, un merge cada vez: build, `main.dol: OK`, `enumcount.py`, `etiquetas.py`, `regress.py` con lost 0. Los `symbols.txt` casi nunca chocan si los agentes no lo tocan.
5. Un agente que se corta por el límite de uso se reanuda con su contexto. Si el contenedor se reinicia, los ficheros siguen.
6. Cierre: build limpio, clon limpio de la rama subida (con `orig/`) y un entorno virtual de Python vacío, CI en verde.

## Consumo de tokens

- `CLAUDE.md` se carga en cada turno de la sesión principal y de cada agente: mantenerlo corto.
- `docs/formas-mwcc.md`, `docs/trucos-mwcc.md` y `docs/mwcc-blockers.md`, con `grep`. No volcar ficheros `.s` o `.cpp` grandes: `fasm.py`/`odiff2.py` sobre la función concreta.
- Salidas largas de `ninja`, `regress.py` o `report.json`: filtrarlas (`| tail`, `grep`).
