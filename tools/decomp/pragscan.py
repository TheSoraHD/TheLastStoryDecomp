#!/usr/bin/env python3
"""pragscan.py <unidad> <simbolo...>: SOLO DIAGNOSTICO (los pragmas no van al fuente). Compila la unidad con cada pragma de optimizacion de
MWCC en on/off y lista los que bajan est o raw de alguna funcion: dice que pase del compilador se comporta distinto en el original.
Asi salio BoneCalc_unk: `opt_dead_assignments off` daba 0 -> faltaba un local con nombre en una inline. (causas9-20261225 qM)"""
import sys,os,re,subprocess,tempfile
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import clasdiff as C
V=C.V
N='''opt_propagation opt_common_subs opt_dead_code opt_dead_assignments opt_loop_invariants opt_lifetimes opt_strength_reduction
opt_strength_reduction_strict opt_unroll_loops opt_unroll_count opt_vectorize_loops opt_classresults opt_pointer_analysis opt_rebuild_exprs
opt_full_unroll_limit optimize_for_size optimization_level=1 optimization_level=2 optimization_level=3 ppc_iro_level=0 ppc_iro_level=1 ppc_iro_level=2
peephole scheduling fp_contract use_lmw_stmw ppc_opt_bclr_bcctr ppc_unroll_speculative ppc_unroll_instructions_limit=0 ppc_unroll_factor_limit=0
side_effects auto_inline inline_bottom_up inline_bottom_up_once inline_depth=1 inline_depth=2 inline_depth=3 inline_depth=4 inline_max_size=0
global_optimizer pool_data pool_strings simple_class_byval const_strings float_constants auto_restrict optimizewithasm'''.split()
def main():
    unit,syms=sys.argv[1],sys.argv[2:]
    W=tempfile.mkdtemp()+'/'; src='src/%s.cpp'%unit
    c=subprocess.run(['ninja','-t','commands','build/SLSP01/src/%s.o'%unit],capture_output=True,text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
    c=c.replace(' -MMD ',' ').replace('-c %s'%src,'-c %sx.cpp'%W).replace('-i include','-i %s -i include'%os.path.dirname(src),1)
    c=re.sub(r'-o \S+$','-o %sx.o'%W,c); t=V.Obj('build/SLSP01/obj/%s.o'%unit); b=open(src,encoding='latin-1').read()
    S=[k for s in syms for k in t.syms if k.startswith(s)]; X={k:V.disasm(t,k) for k in S}
    def run(p):
        open(W+'x.cpp','w',encoding='latin-1').write(p+b)
        if os.path.exists(W+'x.o'): os.remove(W+'x.o')
        subprocess.run(c,shell=True,capture_output=True)
        if not os.path.exists(W+'x.o'): return None
        o=V.Obj(W+'x.o'); t.other,o.other=o,t; r={}
        for k in S:
            y=V.disasm(o,k); r[k]=(C.cnt(C.norm(X[k],1,1),C.norm(y,1,1)),C.cnt(X[k],y),len(y)) if y else (9999,9999,0)
        return r
    B=run('')
    for k in S: print('base',k[:40],len(X[k]),B[k])
    for n in N:
        for v in ([n.replace('=',' ')] if '=' in n else [n+' on',n+' off']):
            r=run('#pragma %s\n'%v)
            if r:
                m=['%s %d/%d (%d)'%((k[:28],)+r[k]) for k in S if r[k][0]<B[k][0] or r[k][1]<B[k][1]]
                if m: print(v,'|',' ; '.join(m),flush=True)
main()
