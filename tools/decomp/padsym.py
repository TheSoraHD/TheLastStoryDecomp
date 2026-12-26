#!/usr/bin/env python3
"""padsym.py fichero.o seccion valor_del_simbolo tamano_nuevo: alarga un simbolo (y su seccion, si hace falta) de un .o ya compilado.

El enlazador coloca por simbolos: si el ultimo de una seccion mide menos que en el original, el tamano de la seccion del .dol sale
corto (_bss_init_info, _rom_copy_info). Probado el 2026-12-26 con linktest.py, 0 bytes de diferencia en las dos:
  smg2/src/RVL_SDK/bte/bd                                .sbss2 0x00 -> 0x08   (bd_addr_null, 6 bytes)
  PowerPC_EABI_Support/src/Runtime/Gecko_ExceptionPPC    extab  0x94 -> 0x14   (@1068, 0x12 bytes)
La llama la regla mwcc_padsym de tools/project.py (opcion pad_symbol de la unidad). Necesita pyelftools. MIT licence."""
import struct
import sys

from elftools.elf.elffile import ELFFile

path, sec, val, size = sys.argv[1], sys.argv[2], int(sys.argv[3], 0), int(sys.argv[4], 0)
f = open(path, 'rb')
elf = ELFFile(f)
data = bytearray(open(path, 'rb').read())
idx = [k for k, s in enumerate(elf.iter_sections()) if s.name == sec][0]
s = elf.get_section(idx)
symtab = elf.get_section_by_name('.symtab')
found = 0
for i, y in enumerate(symtab.iter_symbols()):
    if y['st_shndx'] == idx and y['st_value'] == val and y['st_size']:
        struct.pack_into('>I', data, symtab['sh_offset'] + symtab['sh_entsize'] * i + 8, size)
        found += 1
if found != 1:
    sys.exit('padsym: %d simbolos en %s+0x%x' % (found, sec, val))
end = val + size
if end > s['sh_size']:
    h = elf['e_shoff'] + idx * elf['e_shentsize']
    if s['sh_type'] != 'SHT_NOBITS':
        while len(data) % 16:
            data.append(0)
        struct.pack_into('>I', data, h + 16, len(data))
        data += s.data() + b'\0' * (end - s['sh_size'])
    struct.pack_into('>I', data, h + 20, end)
open(path, 'wb').write(data)
