# mwx.py (biblioteca): mw(unidad, simbolo, texto del .cpp, cuantas, nombre) ensena el orden del reparto de una VARIANTE del fuente (3 s) con
# los vecinos vivos de cada variable y el registro del original; key() resume las de KEY (editarla por funcion). causas11 qC, NewCampPartsOption vf14.
import sys,os,io,contextlib,subprocess,re
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import mwregs as m
os.environ['LAX']='1'; os.environ['ORD']='1'
s0=open('tools/decomp/mwregs/mwregs.py').read()
def mw(unit,sym,text,top=16,name='',show=True):
    src='src/%s.cpp'%unit; keep=open(src,'rb').read()
    try:
        open(src,'wb').write(text.encode('latin-1'))
        r=subprocess.run(['ninja','-j1','build/SLSP01/src/%s.o'%unit],capture_output=True,text=True)
        if r.returncode: print(name,'ERR',r.stdout[-300:]); return
        q=subprocess.run(['timeout','100','python3','-c',PROG,unit,sym],capture_output=True,text=True).stdout.split('\n')
    finally: open(src,'wb').write(keep)
    L=[l for l in q if re.match(r'\d+ v\d+',l)]
    bad=sum(l.endswith('*') for l in L)
    print('##',name,'cruz',bad)
    if show:
        for l in L[:top]: print('  ',l[:110])
    return bad,L
# solo el orden: corta la busqueda de movimientos
PROG=s0.split("        # el deseo del original")[0].replace("D=os.path.dirname(os.path.abspath(__file__))","D='%s'"%os.path.dirname(os.path.abspath(__file__)))+"\n    return res\nanalyse(sys.argv[1],sys.argv[2])\n"

K0="        if os.environ.get('ORD'):"
assert K0 in PROG
PROG=PROG.replace(K0,"""        rem_=set(); LV={}
        for v in sorted(p['order']):
            LV[v]=sum(1 for w in N[v]['adj'] if w not in rem_)
            if LV[v]<(29 if cl==4 else 48): rem_.add(v)
"""+K0,1).replace("'deg',len(N[v]['adj'])","'live',LV[v]")
KEY={'2aab':r"\(146, 'lis",'joff':r"\(179, 'li",'brd':r"\(164, 'slwi",'pgIV':r"\(142, 'mr",'pg1':r"\(566, 'mr",'lay':r"\(378, 'mr",'it1':r"\(260, 'lwz",'show':r"\(16, 'li",'i':r"\(144, 'li",'j':r"\(178, 'li",'i2':r"\(331, 'li",'s2':r"\(460, 'mr",'cl':r"\(271, 'srwi",'dv':r"\(478, 'addi",'str2':r"\(329, 'lis"}
def key(r):
    b,L=r; o=[]
    for l in L:
        for k,p in KEY.items():
            if re.search(p,l):
                q=l.split(); i=q.index('ours'); o.append('%s:%s/%s(%s)%s'%(k,q[i+1],q[i+3],q[i+5],q[2] if q[2]!='ours' else q[1]))
    return ' '.join(o)
