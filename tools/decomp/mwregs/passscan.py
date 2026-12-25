#!/usr/bin/env python3
"""passscan.py <unidad> <simbolo> [fichero.cpp]: SOLO DIAGNOSTICO. Compila (Wii/1.3, bajo gdb) saltando cada pase del optimizador IRO en esa
funcion, en todas las vueltas, solo en la primera o solo en la segunda, y mide est/raw. Si al saltar uno la funcion sale igual, el original
tenia algo que ese pase no pudo quitar: ahi esta la forma. BoneCalc_unk: saltar IRO_DeadStore (0x593551) en la vuelta 0 -> 0 = local con
nombre en una inline. (causas9-20261225 qM)"""
import sys,os,shlex,subprocess
D=os.path.dirname(os.path.abspath(__file__));R=os.path.abspath(D+'/../../..');os.chdir(R);sys.path.insert(0,R+'/tools/decomp')
import clasdiff as C
V=C.V
P={0x592d3c:'JumpChaining ini',0x592d4f:'RemoveLabels ini',0x593042:'EvalConditionals ini',0x593060:'RemoveUnreachable ini',0x5930c0:'TailRecursion',0x5933f0:'Scalarize',
0x593408:'SimplifyConditionals 1',0x593460:'BoundedInterval 1',0x5934c0:'CopyConstProp 1',0x5934d3:'ExpressionProp',0x5934e8:'RangeProp',0x593551:'DeadStore 1',0x593539:'SelfAssign 1',
0x593570:'ConstFold 1',0x593588:'EvalConditionals 1',0x5935a0:'RemoveUnreachable 1',0x5935b8:'SimplifyConditionals 2',0x5935d0:'SimplifyIfThenElse',0x5935e8:'OptimizeIfs',0x593600:'OptimizeSwitches',
0x593670:'PullOutInvariants',0x5936a2:'PullOutInvariants 2',0x593688:'EmptyLoops',0x5936c0:'LoopReversal',0x5936d8:'LoopUnroller',0x5936f0:'CommonLoopTransf',0x593720:'CopyConstProp 2',0x5932e5:'CommonSubs',
0x59331f:'ConstFold 2',0x5937b2:'CopyConstProp 3',0x593833:'DeadStore 3',0x593819:'SelfAssign 3',0x593850:'EvalConditionals 3',0x593798:'JumpChaining 3',0x593356:'RedundantJumps 3',0x59336b:'RemoveLabels 3',
0x593895:'SplitLifetimes',0x592ea7:'DoTransformations',0x5938c0:'BitFieldTemps',0x5938d8:'RecomposeAssign',0x592f14:'ECONDTransf'}
def main():
    unit,sym=sys.argv[1:3];src=sys.argv[3] if len(sys.argv)>3 else 'src/%s.cpp'%unit
    SJ='/tmp/sjis'+R.replace('/','_');subprocess.run(['python3',D+'/sjis.py',R,SJ],capture_output=True)
    c=subprocess.run(['ninja','-t','commands','build/SLSP01/src/%s.o'%unit],capture_output=True,text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
    a=[y for y in shlex.split(c) if not y.endswith('sjiswrap.exe') and y!='-MMD'];o='/tmp/pscan%d.o'%os.getpid();a[a.index('-o')+1]=o
    z=os.path.dirname(unit)+'/zz_pscan.cpp';open(SJ+'/src/'+z,'w',encoding='latin-1').write(open(src,encoding='latin-1').read());a[a.index('-c')+1]='src/'+z
    t=V.Obj('build/SLSP01/obj/%s.o'%unit);k=[s for s in t.syms if s.startswith(sym)][0];x=V.disasm(t,k);fn=k.split('__')[0]
    def run(sk):
        o='/tmp/pscan%d_%s.o'%(os.getpid(),sk.replace(':','_'));aa=list(a);aa[aa.index('-o')+1]=o
        r=subprocess.run(['timeout','200','gdb','-q','-batch','-x',D+'/passscan_gdb.py','--args']+aa,cwd=SJ,env=dict(os.environ,MW_FUNC=fn,SKIP=sk,MWP_ROOT=R,MW_OUT='/dev/null'),capture_output=True,text=True)
        if os.environ.get('DBG'):print((r.stdout+r.stderr)[-700:])
        if not os.path.exists(o):return None
        q=V.Obj(o);t.other,q.other=q,t;y=V.disasm(q,k);os.remove(o);return C.cnt(C.norm(x,1,1),C.norm(y,1,1)),C.cnt(x,y),len(y)
    b=run('ffffff:ff') if 0 else None
    subprocess.run(a,cwd=SJ,capture_output=True);q=V.Obj(o);t.other,q.other=q,t;y=V.disasm(q,k);b=(C.cnt(C.norm(x,1,1),C.norm(y,1,1)),C.cnt(x,y),len(y));print('base',b,'original',len(x),flush=True)
    from concurrent.futures import ThreadPoolExecutor
    def one(it):
        ad,n=it;r=run('%x:ff'%ad)
        if r==b:return
        q=[('todas',r)]+[(str(p),run('%x:%x'%(ad,p))) for p in(0,1)]
        m=any(s and(s[0]<b[0] or s[1]<b[1]) for _,s in q)
        print('%s%-24s %s'%('** ' if m else '   ',n,' | '.join('%s %s'%z for z in q)),flush=True)
    with ThreadPoolExecutor(int(os.environ.get('J','3'))) as e:list(e.map(one,P.items()))
if __name__=='__main__':main()
