#!/bin/bash
# emunames.sh <unidad> <simbolo> [opciones de emu.py]: emu.py con los estaticos `@...` que usa la funcion renombrados igual
# en los dos .o (se emparejan por reubicacion; copia en /tmp). emu.py les da una direccion distinta en cada lado y una
# funcion con los mismos bytes sale distinta. Solo para funciones que ya dan los mismos bytes y las mismas reubicaciones.
cd "$(dirname "$0")/../.."; U=$1; S=$2; shift 2; D=$(mktemp -d /tmp/emunames.XXXX)
mkdir -p $D/build/SLSP01/{src,obj}/$(dirname $U); ln -s $PWD/tools $PWD/config $PWD/objdiff.json $D/
python3 - "$U" "$S" > $D/pares <<'P' || exit 1
import sys
from elftools.elf.elffile import ELFFile
def L(p, n):
    e = ELFFile(open(p, 'rb')); S = list(e.get_section_by_name('.symtab').iter_symbols())
    f = [s for s in S if s.name == n][0]; a, z, sec = f['st_value'], f['st_size'], f['st_shndx']; o = []
    for r in e.iter_sections():
        if r['sh_type'] == 'SHT_RELA' and r['sh_info'] == sec:
            o += [(x['r_offset'] - a, x['r_info_type'], S[x['r_info_sym']].name, x['r_addend']) for x in r.iter_relocations() if a <= x['r_offset'] < a + z]
    return sorted(o)
u, n = sys.argv[1:3]; a, b = L('build/SLSP01/obj/%s.o' % u, n), L('build/SLSP01/src/%s.o' % u, n)
if [(x[0], x[1], x[3]) for x in a] != [(x[0], x[1], x[3]) for x in b]: sys.exit('reubicaciones distintas: no vale')
seen = {}
for x, y in zip(a, b):
    if x[2].startswith('@') and y[2].startswith('@') and '@stringBase0' not in x[2] and '@STRING@' not in x[2] and x[2] not in seen:
        seen[x[2]] = 1; print('%s\t%s\tzs%d' % (x[2], y[2], len(seen)))
P
for d in obj src; do A=(); c=$([ $d = obj ] && echo 1 || echo 2)
  while IFS= read -r l; do n=$(cut -f$c <<<"$l"); t=$(cut -f3 <<<"$l"); A+=(--globalize-symbol "$n" --redefine-sym "$n=$t"); done < $D/pares
  powerpc-linux-gnu-objcopy "${A[@]}" build/SLSP01/$d/$U.o $D/build/SLSP01/$d/$U.o || exit 1
done
EMU_ROOT=$D python3 tools/decomp/audit/emu.py $U "$S" "$@"
