#!/usr/bin/env python3
"""reldata.py: bytes behind every data reference of the original against the ones behind ours. MIT licence.

datacmp.py pairs the data by name; this one pairs it by use (the n-th data relocation of a function at 100 %, or of
one with the same mnemonics), so it also sees @N against lbl_ and local tables with another name.  STR = strings,
DAT = other data; a size that differs with equal bytes is only the split of the original.
"""
import sys,os,re
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','..')))
import symex
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection
SEC=('.data','.rodata','.sdata','.sdata2')
def load(p):
    e=ELFFile(open(p,'rb')); st=e.get_section_by_name('.symtab'); S=list(st.iter_symbols()); secs=list(e.iter_sections())
    D={i:(s.name,s.data()) for i,s in enumerate(secs) if s.name in SEC}
    R={}
    for r in secs:
        if isinstance(r,RelocationSection) and r['sh_info'] in D:
            for x in r.iter_relocations(): R[(r['sh_info'],x['r_offset'])]=(S[x['r_info_sym']].name,x['r_addend'])
    ob={}
    for s in S:
        i=s['st_shndx']
        if isinstance(i,int) and i in D and s['st_size']: ob.setdefault(i,[]).append((s['st_value'],s['st_size'],s.name))
    return S,D,R,ob
def at(o,rel):
    S,D,R,ob=o; k=int(rel[1].rsplit('@@',1)[1]); s=S[k]; i=s['st_shndx']
    if not isinstance(i,int) or i not in D: return None
    off=s['st_value']+(rel[2] or 0)
    for a,z,n in ob.get(i,()):
        if a<=off<a+z: return i,a,z,n,off
    return None
def words(o,q):
    S,D,R,ob=o; i,a,z,n,off=q; b=D[i][1][a:a+z]
    return b,{w-a:R[(i,w)] for w in range(a,a+z,4) if (i,w) in R}
seen=set(); cnt=0
for n,ours,orig,pct in symex.units():
    try: A=symex.disasm(orig); B=symex.disasm(ours); OA=load(orig); OB=load(ours)
    except Exception: continue
    for f,p in pct.items():
        if f not in A or f not in B: continue
        a=[x for x in A[f][1] if x[3] and x[3][0] not in('R_PPC_REL24','R_PPC_REL14')]; b=[x for x in B[f][1] if x[3] and x[3][0] not in('R_PPC_REL24','R_PPC_REL14')]
        if p<99.999:
            if [x[1] for x in A[f][1]]!=[x[1] for x in B[f][1]]: continue
        if len(a)!=len(b): continue
        for x,y in zip(a,b):
            q,r=at(OA,x[3]),at(OB,y[3])
            if not q or not r: continue
            k=(n,q[3],r[3],q[4]-q[1],r[4]-r[1])
            if k in seen: continue
            seen.add(k); cnt+=1
            u,ur=words(OA,q); v,vr=words(OB,r)
            # compare from the pointed offset
            u0=q[4]-q[1]; v0=r[4]-r[1]
            if 'string' in q[3].lower() or 'stringBase' in r[3]:
                su=u[u0:].split(b'\0')[0]; sv=v[v0:].split(b'\0')[0]
                if su!=sv: print('STR',n,f,'%X'%(x[0]-A[f][0]),q[3],r[3],su[:60],sv[:60])
                continue
            m=min(len(u)-u0,len(v)-v0)
            d=[]
            for w in range(0,m):
                wa=(w+u0)&~3
                if wa in ur or (w+v0)&~3 in vr: continue
                if u[u0+w]!=v[v0+w]: d.append(w)
            if d or (abs(len(u)-u0-(len(v)-v0))>=8): print('DAT',n,f,'%X'%(x[0]-A[f][0]),q[3],'+%X/%X'%(u0,len(u)),r[3],'+%X/%X'%(v0,len(v)),d[:4],u[u0:u0+16].hex(),v[v0:v0+16].hex())
print('pairs',cnt)
