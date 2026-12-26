# formtest.py (biblioteca): H(unidad, metodo, clase, simbolo).run(nombre, (viejo, nuevo)..., h=ayudantes, show=N) compila una variante de la
# unidad entera (~1,3 s) y cuenta las instrucciones distintas del original; HF(fichero base, ...) parte de otro texto. causas11 qC.
import subprocess,re,os,sys,difflib
S=(os.environ.get('TMPDIR') or '/tmp')+'/'
class H:
    def __init__(s,unit,fn,cls,sym,ret='void'):
        s.unit=unit; s.src='src/%s.cpp'%unit; s.sym=sym
        b=s.base=open(s.src,encoding='latin-1').read()
        k='%s %s::%s('%(ret,cls,fn); s.a=b.index(k); s.b=b.index('\n}\n',s.a)+3; s.F=b[s.a:s.b]
        s.fn=fn
        s.tgt=s.dis('build/SLSP01/obj/%s.o'%unit)
        s.n=0; s.tag=os.getpid()
    def dis(s,o):
        r=subprocess.run(['build/binutils/powerpc-eabi-objdump','-M','750cl','-dr','--no-show-raw-insn','--disassemble='+s.sym,o],capture_output=True,text=True).stdout
        L=[]
        for l in r.split('\n'):
            m=re.match(r'\s+([0-9a-f]+):\t(\S+)\s*(.*)$',l)
            if m and not m[2].startswith('R_'):
                a=m[3]
                q=re.match(r'^(.*?)([0-9a-f]+) <.*>$',a)
                if q and m[2][0]=='b': a=q[1]+'%d'%((int(q[2],16)-int(m[1],16)))
                L.append(m[2]+' '+a)
            elif 'R_PPC' in l:
                x=l.split('R_PPC_')[1].split()
                if L[-1].startswith('bl '): L[-1]='bl '+x[1]
                elif x[0].startswith('ADDR') and not x[1].startswith('@') and not x[1].startswith('.'): L[-1]+=' '+x[1]
        return L
    def text(s,subs=(),h='',pre=()):
        f=s.F
        for x,y in subs:
            assert x in f,x; f=f.replace(x,y,1)
        head=s.base[:s.a]
        for x,y in pre:
            assert x in head,x; head=head.replace(x,y,1)
        return head+h+f+s.base[s.b:]
    def run(s,name,*subs,h='',pre=(),show=False,quiet=False):
        t=s.text(subs,h,pre); d=os.path.dirname(s.src); p='%s/zz%d.cpp'%(d,s.tag); o=S+'o%d.o'%s.tag
        open(p,'w',encoding='latin-1').write(t)
        if os.path.exists(o): os.remove(o)
        r=subprocess.run(['bash','tools/decomp/try.sh',p],capture_output=True,text=True,env=dict(os.environ,TRY_OUT=o,TRY_HEAD='8')).stdout
        os.remove(p)
        if not os.path.exists(o): print(name,'ERR',r[:400].replace('\n',' ')); return 9999,[]
        L=s.dis(o); n=0; mm=[]
        nb=lambda L:[re.sub(r'^(b\S*) (.*?)-?\d+$',r'\1 \2',x) if x[0]=='b' and not x.startswith('bl ') else x for x in L]
        A,B=nb(s.tgt),nb(L)
        for op in difflib.SequenceMatcher(None,A,B,autojunk=False).get_opcodes():
            if op[0]!='equal': n+=max(op[2]-op[1],op[4]-op[3]); mm.append(op)
        if not quiet: print('%-28s dif %4d  n %d/%d'%(name,n,len(L),len(A)),flush=True)
        if show:
            for t,i1,i2,j1,j2 in mm[:show]:
                for x in range(i1,i2): print('   -',x,A[x])
                for x in range(j1,j2): print('   +',x,B[x])
        return n,L
class HF(H):
    def __init__(s,basefile,*a,**k):
        H.__init__(s,*a,**k)
        s.base=open(basefile,encoding='latin-1').read(); fn=s.fn; cls=a[2]; ret=k.get('ret','void')
        q='%s %s::%s('%(ret,cls,fn); s.a=s.base.index(q); s.b=s.base.index('\n}\n',s.a)+3; s.F=s.base[s.a:s.b]
