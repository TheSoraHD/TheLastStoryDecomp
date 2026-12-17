#!/usr/bin/env python3
# nostr.py: quita el "data:string_table" que configure.py anade al @stringBase0 de MiniMapTask, sin cambiar la fecha del fichero
# (asi ninja no repite el split)
import os
p="config/SLSP01/symbols.txt";st=os.stat(p);L=open(p).read().split("\n");n=0
for i,l in enumerate(L):
    if l.startswith("@stringBase0 = .rodata:0x8075765C;") and " data:string_table" in l: L[i]=l.replace(" data:string_table","");n=1
if n:
    open(p,"w").write("\n".join(L)); os.utime(p,ns=(st.st_atime_ns,st.st_mtime_ns))
