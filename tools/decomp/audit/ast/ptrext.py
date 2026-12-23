# MIT licence. calls that pass a local, member or array smaller than what the callee reads (ext.pkl + facts)
import pickle,glob,re,collections,sys,os
W=os.environ.get('ASTWORK','/home/claude/scratch/ast')
E=pickle.load(open(W+'/ext.pkl','rb'))
byfn={};byq=collections.defaultdict(list)
def dec(n):
    m=re.match(r'^(.+?)__(Q\d.*|\d+.*|C?F.*)$',n)
    if not m: return n
    nm,r=m.groups();cls=[]
    k=1
    if r[0]=='Q': k=int(r[1]); r=r[2:]
    elif not r[0].isdigit(): return nm
    for _ in range(k):
        mm=re.match(r'\d+',r); L=int(mm.group(0)); r=r[len(mm.group(0)):]; cls.append(re.sub('<.*','',r[:L])); r=r[L:]
    if nm=='__ct': nm=cls[-1]
    return '::'.join(cls+[nm])
for n in E:
    m=re.match(r'^(fn_[0-9A-F]{8})',n)
    if m: byfn[m.group(1)]=n
    byq[dec(n)].append(n)
def find(q):
    m=re.search(r'(fn_[0-9A-F]{8})',q)
    if m: return byfn.get(m.group(1))
    l=byq.get(q)
    return l[0] if l and len(l)==1 else None
def regs(ret,ism,params):
    r=3;out=[]
    sp,sz,ps=ret.rsplit('|',2)
    if int(ps)==-1 and int(sz)>4 and not re.match(r'^(unsigned |signed )?(long long|double)',sp): r+=1
    if ism: r+=1
    for t in params:
        sp,sz,ps=t.rsplit('|',2)
        if re.match(r'^(const )?(float|double|long double)$',sp): out.append(None);continue
        if re.match(r'^(const )?(unsigned )?long long',sp): r+=(r+1)%2; out.append(None); r+=2; continue
        out.append(r); r+=1
    return out
decl={}
rows=[l.rstrip('\n').split('\t') for f in glob.glob(W+'/facts/*.t') for l in open(f) if l[0] in 'FC']
for x in rows:
    if x[0]=='F':
        k=x[2]; decl.setdefault((k,len(x)-7,x[1]),x)
if __name__=='__main__':
    seen=set();n=nof=0
    for x in rows:
        if x[0]!='C': continue
        q=x[3]; o=find(q)
        if not o: nof+=1; continue
        d=decl.get((q,len(x)-7,x[2]))
        if not d: continue
        n+=1
        rg=regs(d[5],d[6]=='1',d[7:])
        for i,a in enumerate(x[7:]):
            if rg[i] is None: continue
            f,kind,nm,ty=a.split('|',3)
            sp,sz,ps=ty.rsplit('|',2); sz=int(sz)
            psp,psz,pps=d[7+i].rsplit('|',2)
            isarr='[' in sp
            if not('&' in f or isarr or (psp.endswith('&') )): continue
            if psp.endswith('*const &') or psp.endswith('*&'): continue
            if sz<=0: continue
            e=E[o].get(rg[i],{})
            mx=max([a+w for a,w in e],default=0); mn=min([a for a,w in e],default=0)
            if mx>sz or mn<0:
                key=(x[4],q,i)
                if key in seen: continue
                seen.add(key)
                w=[(hex(k[0]),k[1])+v for k,v in e.items() if k[0]+k[1]>sz or k[0]<0][:2]
                print(x[4],q,'arg%d'%i,f,kind,nm,sp,hex(sz),'par:',psp,'ext',mn,hex(mx),w)
    print(n,nof)
