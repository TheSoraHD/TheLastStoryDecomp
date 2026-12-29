#!/usr/bin/env python3
"""padsym.py fichero.o seccion valor_del_simbolo tamano_nuevo: alarga un simbolo (y su seccion, si hace falta) de un .o ya compilado.

El enlazador coloca por simbolos: si el ultimo de una seccion mide menos que en el original, el tamano de la seccion del .dol sale
corto (_bss_init_info, _rom_copy_info). Probado el 2026-12-26 con linktest.py, 0 bytes de diferencia:
  smg2/src/RVL_SDK/bte/bd                                .sbss2 0x00 -> 0x08   (bd_addr_null, 6 bytes)
  PowerPC_EABI_Support/src/Runtime/Gecko_ExceptionPPC    extab  0x94 -> 0x14   (@1068, 0x12 bytes)
  ss_nw4r/src/ut/ut_TextWriterBase                       .sbss  0x11 -> 0x03   (guarda de TextWriterBase<w>, 1 byte; 2026-12-29)
La llama la regla mwcc_padsym de tools/project.py (opcion pad_symbol de la unidad). Solo biblioteca estandar: el build del CI no
tiene pyelftools. MIT licence."""
import struct
import sys

SHT_SYMTAB, SHT_NOBITS = 2, 8

path, sec, val, size = sys.argv[1], sys.argv[2], int(sys.argv[3], 0), int(sys.argv[4], 0)
with open(path, 'rb') as f:
    data = bytearray(f.read())
if data[:6] != b'\x7fELF\x01\x02':
    sys.exit('padsym: %s no es un ELF de 32 bits big-endian' % path)
shoff, = struct.unpack_from('>I', data, 32)
shentsize, shnum, shstrndx = struct.unpack_from('>HHH', data, 46)
# sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size, sh_link, sh_info, sh_addralign, sh_entsize
shdrs = [struct.unpack_from('>10I', data, shoff + k * shentsize) for k in range(shnum)]


def secname(sh):
    start = shdrs[shstrndx][4] + sh[0]
    return data[start:data.index(0, start)].decode('latin-1')


idx = next((k for k, sh in enumerate(shdrs) if secname(sh) == sec), None)
if idx is None:
    sys.exit('padsym: %s no tiene seccion %s' % (path, sec))
_, sh_type, _, _, sh_offset, sh_size = shdrs[idx][:6]
symtab = next(sh for sh in shdrs if sh[1] == SHT_SYMTAB)
found = 0
for off in range(symtab[4], symtab[4] + symtab[5], symtab[9]):
    st_value, st_size = struct.unpack_from('>II', data, off + 4)
    st_shndx, = struct.unpack_from('>H', data, off + 14)
    if st_shndx == idx and st_value == val and st_size:
        struct.pack_into('>I', data, off + 8, size)
        found += 1
if found != 1:
    sys.exit('padsym: %d simbolos en %s+0x%x' % (found, sec, val))
end = val + size
if end > sh_size:
    h = shoff + idx * shentsize
    if sh_type != SHT_NOBITS:
        body = data[sh_offset:sh_offset + sh_size]
        while len(data) % 16:
            data.append(0)
        struct.pack_into('>I', data, h + 16, len(data))
        data += body + b'\0' * (end - sh_size)
    struct.pack_into('>I', data, h + 20, end)
with open(path, 'wb') as f:
    f.write(data)
