import sys; sys.path.insert(0,'/tmp/juguete'); sys.path.insert(0,'tools/decomp'); import m1; from m1 import *
import estw, clasdiff as C, time
S='Move_unk<13TeamPlace_unk>__10TeamAI_unkFiPC34TeamPointList_unk<13TeamPlace_unk>Uii_v'
u=estw.U('game/TeamAI_unk',S); V=estw.V; B=open('/home/claude/scratch-GU2/TA0.cpp',encoding='latin-1').read()
i0=B.index('// inferred: a pair (position on the line') if '// inferred: a pair (position on the line' in B else B.index('struct TeamDistPair_unk {'); i1=B.index('void TeamAI_unk::fn_805AE26C(')
m0=B.index('template <class P>\nvoid TeamAI_unk::Move_unk('); m1_=B.index('\n}\n',m0)+3
cm0=B.index('static inline bool CanMove_unk('); cm1=B.index('\n}\n',cm0)+3
HEAD=B[:i0]; ST=B[i0:i1]; CM=B[cm0:cm1]; MV=B[m0:m1_].replace('TeamAI_unk::Move_unk(','Z::zf(')
X=V.disasm(u.T,u.sym)
def ev(vs,n=6):
    """vs: lista de [(viejo,nuevo),..] sobre ST+MV"""
    out=[]
    for k in range(0,len(vs),n):
        t=HEAD+CM
        for q,subs in enumerate(vs[k:k+n]):
            b=ST+'struct Z : ::TeamAI_unk { template <class P> void zf(int kind, const TeamPointList_unk<P>* list, unsigned int flags, int mode); };\n'+MV+'template void Z::zf<TeamPlace_unk>(int, const TeamPointList_unk<TeamPlace_unk>*, unsigned int, int);\n'
            for o,nw in subs:
                assert b.count(o)==1,(b.count(o),o); b=b.replace(o,nw)
            t+='namespace z%d {\n%s}\n'%(q,b)
        open(u.W+'/t.cpp','w',encoding='latin-1').write(t)
        if os.path.exists(u.W+'/t.o'): os.remove(u.W+'/t.o')
        r=subprocess.run(u.cmd,shell=True,capture_output=True,text=True)
        if not os.path.exists(u.W+'/t.o'):
            if len(vs[k:k+n])==1 or n==1: out.append((999,999,(r.stdout+r.stderr)[-300:]))
            else: out+=ev(vs[k:k+n],1)
            continue
        o=V.Obj(u.W+'/t.o'); u.T.other,o.other=o,u.T
        for q in range(len(vs[k:k+n])):
            c=[x for x in o.syms if x.startswith('zf<') and 'Q22z%d1ZF'%q in x]
            y=V.disasm(o,c[0]); a,b2=C.norm(X,1,1),C.norm(y,1,1); out.append((C.cnt(a,b2),C.cnt(X,y),[str(l) for l in y]))
    return out
def info(y): 
    a=[l for l in y if re.match(r'addi r(1[4-9]|2\d|3[01]),r1,192',l)]; b=[l for l in y if re.match(r'lis r(1[4-9]|2\d|3[01]),16760',l)]; return a+b
if __name__=='__main__':
    t=time.time(); R=ev([[],[]]); print([r[:2] for r in R], R[0][2] if R[0][0]==999 else info(R[0][2]), time.time()-t)
