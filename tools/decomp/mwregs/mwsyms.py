"""mwsyms.py <mwcceppc.exe Wii/1.3>: simbolos publicos (CodeView) del compilador: direccion nombre"""
import struct,re,sys
p=sys.argv[1]
d=open(p,'rb').read()
pe=struct.unpack('<I',d[60:64])[0]; n=struct.unpack('<H',d[pe+6:pe+8])[0]; oh=struct.unpack('<H',d[pe+20:pe+22])[0]
base=struct.unpack('<I',d[pe+24+28:pe+24+32])[0]; S=[]
for i in range(n):
    q=pe+24+oh+40*i; nm=d[q:q+8].rstrip(b'\0').decode(); vs,va,rs,ro=struct.unpack('<IIII',d[q+8:q+24]); S.append((nm,va,vs,ro,rs))
R=[]
for m in re.finditer(rb'\x09\x10\x00\x00\x00\x00(.{4})(.\x00)(.)',d,re.S):
    o,=struct.unpack('<I',m.group(1)); s,=struct.unpack('<H',m.group(2)); L=m.group(3)[0]; nm=d[m.end():m.end()+L]
    if 1<=s<=9 and all(32<c<127 for c in nm): R.append((base+S[s-1][1]+o,nm.decode()))
print('\n'.join('%08x %s'%r for r in sorted(set(R))))
