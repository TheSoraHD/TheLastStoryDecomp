# lv2.py unit sym [4|3] [TH]: vecinos vivos en cada pasada de la simplificacion
import sys,re,os
sys.path.insert(0,'tools/decomp/mwregs'); import mwregs as m
u,s=sys.argv[1:3]; cl=int(sys.argv[3]) if len(sys.argv)>3 else 4; TH=29
name=re.split('__',s,maxsplit=1)[0] if not s.startswith('__') else (re.match(r'__[a-z]+_[a-z_0-9]+?(?=<|__)',s) or re.match(r'.{4}',s)).group(0)
R=[r for r in m.dump(u,name) if r['final'] and r['name']==name]; ours=m.asm(f'{m.R}/build/SLSP01/src/{u}.o',s)
r=min(R,key=lambda r:abs(len(r['final'])-len(ours))); p=[p for p in r['passes'] if p['cls']==cl][-1]; N=p['nodes']
left=sorted(p['order']); rem=set(); k=0
while left:
    k+=1; nx=[]; out=[]
    for v in left:
        n=len([w for w in N[v]['adj'] if w not in rem])
        if n>=TH: nx.append(v); out.append('%d%s:%d*'%(v,'='+N[v]['obj'] if N[v].get('obj') else '',n))
        else:
            rem.add(v)
            if k>1 or n>22: out.append('%d%s:%d'%(v,'='+N[v]['obj'] if N[v].get('obj') else '',n))
    print('pasada',k,len(left),'->',len(nx),' '.join(out))
    if len(nx)==len(left): print('atasco'); break
    left=nx
