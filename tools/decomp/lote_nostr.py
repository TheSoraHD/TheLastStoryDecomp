p="config/SLSP01/symbols.txt";L=open(p).read().split("\n")
for i,l in enumerate(L):
    if l.startswith("@stringBase0 = .rodata:0x8075765C;") and " data:string_table" in l: L[i]=l.replace(" data:string_table","")
open(p,"w").write("\n".join(L))
