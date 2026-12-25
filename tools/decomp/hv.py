#!/usr/bin/env python3
# hv.py unit sym[,sym] variantsfile : bloques %%% ; dentro pares old===new separados por +++ ; linea "@@ fichero" al principio de old cambia fichero
import sys,subprocess,re,os,concurrent.futures as cf,shutil,tempfile
S='/home/claude/scratch-G/w/'
unit=sys.argv[1]; syms=sys.argv[2].split(','); show='--show' in sys.argv
src='src/%s.cpp'%unit
CMD=subprocess.run(['ninja','-t','commands','build/SLSP01/src/%s.o'%unit],capture_output=True,text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
sys.path.insert(0,'tools/decomp')
import clasdiff as C
V=C.V
def comp(ch,tag):
    d=S+'v%s_%d/'%(tag,os.getpid()); shutil.rmtree(d,ignore_errors=True); os.makedirs(d+'inc')
    for f,t in ch.items():
        p=d+('inc/'+f[8:] if f.startswith('include/') else 'x.cpp'); os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin-1').write(t)
    if src not in ch: open(d+'x.cpp','w',encoding='latin-1').write(open(src,encoding='latin-1').read())
    c=CMD.replace(' -MMD ',' ').replace('-c %s'%src,'-c %sx.cpp'%d).replace('-i include','-i %sinc -i %s -i include'%(d,os.path.dirname(src)),1)
    c=re.sub(r'-o \S+$','-o %sx.o'%d,c)
    r=subprocess.run(c,shell=True,capture_output=True,text=True)
    return d,r
def score(d,sym):
    T=V.Obj('build/SLSP01/obj/%s.o'%unit); o=V.Obj(d+'x.o'); T.other,o.other=o,T
    x=V.disasm(T,sym); y=V.disasm(o,sym)
    if show:
        import difflib
        for l in list(difflib.unified_diff(x,y,lineterm='',n=0))[:int(os.environ.get("N","60"))]: print('   ',l)
    return C.cnt(C.norm(x,1,1),C.norm(y,1,1)),C.cnt(x,y),len(x),len(y)
def main():
    blocks=['']+[b.strip('\n') for b in open(sys.argv[3],encoding='latin-1').read().split('%%%') if b.strip()]
    jobs=[]
    for i,b in enumerate(blocks):
        ch={};bad=None;f=src
        for p in (b.split('\n+++\n') if b else []):
            old,new=p.split('\n===\n') if '\n===\n' in p else (p.split('\n===')[0],'')
            m=re.match(r'@@ (\S+)\n',old)
            if m: f=m.group(1); old=old[m.end():]
            t=ch.get(f) or open(f,encoding='latin-1').read()
            if t.count(old)!=1: bad='old x%d: %s'%(t.count(old),old[:50]); break
            ch[f]=t.replace(old,new)
        jobs.append((i,ch,bad))
    with cf.ThreadPoolExecutor(int(os.environ.get('J','3'))) as ex:
        fs=[(i,bad,None if bad else ex.submit(comp,ch,i)) for i,ch,bad in jobs]
        for i,bad,f in fs:
            if bad: print(i,bad); continue
            d,r=f.result()
            if r.returncode or not os.path.exists(d+'x.o'): print(i,'FAIL',(r.stdout+r.stderr)[-600:]); continue
            out=[]
            for s in syms:
                try: out.append('est %d raw %d (%d/%d)'%score(d,s))
                except Exception as e: out.append('ERR '+repr(e)[:80])
            print(i,' | '.join(out),flush=True)
            if '--keepo' not in sys.argv: shutil.rmtree(d)
main()
