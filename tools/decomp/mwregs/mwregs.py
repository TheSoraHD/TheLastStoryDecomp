#!/usr/bin/env python3
"""mwregs.py <unidad> <simbolo> [--full] : por que cada registro. Vuelca el reparto de MWCC Wii/1.3 y lo compara con el original."""
import sys,os,re,json,subprocess,collections,difflib
D=os.path.dirname(os.path.abspath(__file__));R=os.path.abspath(D+'/../../..');TMP='/tmp/mw%d'%os.getpid();SJ=os.environ.get('MW_SJIS','/tmp/sjis'+R.replace('/','_'));sys.path.insert(0,R+'/tools/decomp');sys.path.insert(0,D)
from sim import sim
OBJD=R+'/build/binutils/powerpc-eabi-objdump'
def asm(o,s):
    out=subprocess.run([OBJD,'-M','750cl','-d','--no-show-raw-insn','--disassemble='+s,o],capture_output=True,text=True).stdout
    return [re.sub(r'\s+',' ',m.group(1)).strip() for m in re.finditer(r'^\s+[0-9a-f]+:\t(.*)$',out,re.M)]
RG={4:re.compile(r'\br(\d+)\b'),3:re.compile(r'\bf(\d+)\b')}
def norm(l):
    l=re.sub(r'\b[rf]\d+\b','R',re.sub(r'^(b\S*) .*',r'\1',l));l=re.sub(r'-?\d+\(R\)','S(R)',l);return l
def dump(unit,name):
    c=subprocess.run(['ninja','-t','commands',f'build/SLSP01/src/{unit}.o'],cwd=R,capture_output=True,text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
    import shlex
    a=[y.replace('Wii/1.5','Wii/1.3').replace('Wii/1.0','Wii/1.3').replace('Wii/1.1','Wii/1.3') for y in shlex.split(c) if not y.endswith('sjiswrap.exe') and y!='-MMD'];subprocess.run(['python3',D+'/sjis.py',R,SJ],capture_output=True);os.makedirs(TMP,exist_ok=True);a[a.index('-o')+1]=TMP;out=TMP+'/d.json'
    if os.path.exists(out):os.remove(out)
    e=dict(os.environ,MW_OUT=out,MW_FUNC=name)
    r=subprocess.run(['timeout','580','gdb','-q','-batch','-x',D+'/mwregs_gdb.py','--args']+a,cwd=SJ,env=e,capture_output=True,text=True)
    if not os.path.exists(out):sys.exit('sin volcado: '+(r.stdout+r.stderr)[-800:])
    return json.load(open(out))
def analyse(unit,sym,full=False,recs=None):
    ours=asm(f'{R}/build/SLSP01/src/{unit}.o',sym);tgt=asm(f'{R}/build/SLSP01/obj/{unit}.o',sym)
    name=re.split(r'__',sym,maxsplit=1)[0] if not sym.startswith('__') else (re.match(r'__[a-z]+_[a-z_0-9]+?(?=<|__)',sym) or re.match(r'.{4}',sym)).group(0)
    if '<' in name and not name.startswith('__'):name=name.split('<')[0]   # plantillas: el compilador guarda el nombre sin argumentos
    recs=recs or dump(unit,name)
    canon=lambda x:'B' if re.match(r'b(?!l$|lr|ctr|la)',x) else re.sub(r'^(cmp)l?[wi]*$',r'\1','addic' if x=='addicr' else x.rstrip('.'))
    B=[canon(x.split()[0]) for x in ours];rec=[]
    for r in recs:
        if not r['final'] or r['name']!=name or not len(ours)<=len(r['final'])<=len(ours)*1.06+3:continue
        A=[canon(x[1]) for x in r['final']];m={};ok=True
        for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,A,B,autojunk=False).get_opcodes():
            if i2-i1==j2-j1:m.update(zip(range(i1,i2),range(j1,j2)))
            elif [x for x in A[i1:i2] if x!='B']==[x for x in B[j1:j2] if x!='B']:m.update(zip([i for i in range(i1,i2) if A[i]!='B'],[j for j in range(j1,j2) if B[j]!='B']))
            elif not os.environ.get('LAX'):ok=False   # LAX=1: sigue aunque una mirilla posterior junte instrucciones (stfsux)
        if ok:r['map']=m;rec.append(r)
    res=dict(unit=unit,sym=sym,n=len(ours),recs=len(recs),match=len(rec))
    if not rec:return res
    rec=rec[0] if len(rec)==1 else max(rec,key=lambda r:sum(f[1].split('.')[0]==o.split()[0].split('.')[0] for f,o in zip(r['final'],ours)))
    pos={f[0]:rec['map'][i] for i,f in enumerate(rec['final']) if i in rec['map']};al={}
    for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,[norm(x) for x in ours],[norm(x) for x in tgt],autojunk=False).get_opcodes():
        if g=='equal':
            for k in range(i2-i1):al[i1+k]=j1+k
    res['alineadas']=len(al);res['cls']={}
    for cl in(4,3):
        P=[p for p in rec['passes'] if p['cls']==cl]
        if not P:continue
        p=P[-1];s=sim(p);col=p['colors'];N=p['nodes']
        def root(v):
            c=0
            while v>=32 and N[v]['flags']&4 and c<99:v=N[v]['color'];c+=1
            return v
        votes=collections.defaultdict(collections.Counter);where=collections.defaultdict(list)
        for q in p['code']:
            i=pos.get(q[0])
            if i is None:continue
            vs=[root(a[3]) for a in q[3] if a[0]==0 and a[1]==cl and 32<=a[3]<len(N)]
            if i not in al:
                for v in vs:where[v].append(i)
                continue
            o=[int(x) for x in RG[cl].findall(ours[i])];t=[int(x) for x in RG[cl].findall(tgt[al[i]])]
            for v in set(vs):
                if v<32:continue
                where[v].append(i);c={b for a,b in zip(o,t) if a==col[v]}
                if len(c)==1:votes[v][c.pop()]+=2
                else:
                    for b in c:votes[v][b]+=1
        want={v:c.most_common(1)[0][0] for v,c in votes.items()}
        if os.environ.get('ORD'):   # (ORD=0: todos) orden de prioridad de los registros salvados: variable, nuestro, original, vecinos, uso
            for k,v in enumerate(p['order']):
                if col[v]>=13 or os.environ['ORD']=='0':print(k,'v%d'%v,N[v]['obj'],'ours',col[v],'want',want.get(v),'deg',len(N[v]['adj']),(where[v][0],ours[where[v][0]]) if where[v] else '','*' if v in want and want[v]!=col[v] else '')
        order=p['order'];bad=[v for v in order if v in want and want[v]!=col[v]]
        x=dict(simfail=sum(s[v]!=col[v] for v in order),orden=len(order),pases=len(P),cruzados=len(bad),
               conflicto=sum(len(c)>1 and c.most_common(2)[1][1]*2>c.most_common(1)[0][1] for c in votes.values()))
        # el deseo del original, es coherente con nuestro grafo?
        inco=sum(1 for v in want for w in N[v]['adj'] if w in want and w<v and want[w]==want[v]);x['choques']=inco
        inv=[v for a,b in zip(order,order[1:]) for v in [b] if b>a];x['niveles']=1+len(inv)
        def miss(o2):
            q=dict(p,order=o2);c=sim(q);return sum(want[v]!=c[v] for v in want)
        base=miss(order);best=(base,None)
        if bad and len(order)<900:
            cand=set(bad)
            for v in bad:cand|={w for w in N[v]['adj'] if w in set(order) and w in want and want[v]==col[w]}
            lim=0
            for v in sorted(cand,key=order.index):
                i=order.index(v);rest=order[:i]+order[i+1:]
                for k in sorted({order.index(w)+d for w in cand if w!=v for d in(0,1)}|{0,len(rest)}):
                    if k==i or k>len(rest):continue
                    lim+=1
                    if lim>20000:break
                    m=miss(rest[:k]+[v]+rest[k:])
                    if m<best[0]:best=(m,(v,i,k))
        x['base']=base;x['mejor']=best[0]
        dsc=lambda v:'v%d%s'%(v,'='+N[v]['obj'] if N[v]['obj'] else '')
        ifr=None
        x['todas']=[]
        if bad and len(order)<900:   # una interferencia de mas o de menos
            so=set(order);bi=(best[0],None);W=[w for w in order if w in want]+[w for w in range(32)]
            for v in bad[:12]:
                av=set(N[v]['adj'])
                for w in W:
                    if w==v:continue
                    if w in av and w>=32:
                        n1,n2=N[v]['adj'],N[w]['adj'];N[v]['adj']=[z for z in n1 if z!=w];N[w]['adj']=[z for z in n2 if z!=v]
                        m=miss(order);N[v]['adj'],N[w]['adj']=n1,n2
                        if m==0:x['todas'].append('quitar %s-%s'%(dsc(v),dsc(w)))
                        if m<bi[0]:bi=(m,('quitar',v,w))
                    elif w not in av:
                        N[v]['adj'].append(w);N[w]['adj'].append(v);m=miss(order);N[v]['adj'].pop();N[w]['adj'].pop()
                        if m==0:x['todas'].append('anadir %s-%s'%(dsc(v),dsc(w)+'(%d)'%col[w]))
                        if m<bi[0]:bi=(m,('anadir',v,w))
            if bi[1]:ifr=bi;x['interferencia']='%s %s - %s(%d) deja %d'%(bi[1][0],dsc(bi[1][1]),dsc(bi[1][2]) if bi[1][2]>=32 else 'reg',col[bi[1][2]],bi[0])
        x['resuelve']='nada que resolver' if base==0 else 'orden' if best[0]==0 else 'interferencia' if ifr and ifr[0]==0 else 'no'
        if best[1]:
            v,i,k=best[1];rest=order[:i]+order[i+1:]
            x['mover']='%s de %d a %d (entre %s y %s)'%(dsc(v),i,k,dsc(rest[k-1]) if k else 'inicio',dsc(rest[k]) if k<len(rest) else 'fin');x['ln']=[(j,ours[j]) for j in where[v][:4]]
        x['primeros']=[(dsc(v),col[v],want[v],ours[where[v][0]] if where[v] else '') for v in bad[:8]]
        res['cls'][cl]=x
    return res
if __name__=='__main__':
    r=analyse(sys.argv[1],sys.argv[2]);print({k:v for k,v in r.items() if k!='cls'})
    for c,x in r.get('cls',{}).items():
        print('== clase','GPR' if int(c)==4 else 'FPR');[print('  ',k,':',v) for k,v in x.items()]
