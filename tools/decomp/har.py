# har.py: compila de una vez cientos de formas de UNA funcion (copias del cuerpo como zf0, zf1, ...) y las ordena por raw/est.
#   import har; t=har.base(unidad,'full')          # fuente entero (o lista de claves: recortado como fastvar)
#   add.append('struct X%d : CharaTask { void zf%d(int a); };\n'%(k,k) + cuerpo.replace('CharaTask::fn_X','X%d::zf%d'%(k,k)))
#   har.run(unidad, simbolo, t+'\n'.join(add), names, top=8, show=1, direct=1)
# direct=1 (solo CharaTask): las copias pasan a ser metodos de CharaTask (una clase derivada cambia registros al convertir
# `this`). show=1: diferencias de la mejor. Las cadenas/ptmf dan ~8-12 de ruido fijo. Funciones enormes: lotes de 3-7 copias.
# Barrer cada diferencia por separado (dimensiones) y juntar las mejores. (causas2-20261217 qD)
import sys,re,subprocess,difflib,os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import clasdiff as C
V=C.V
S=os.environ.get('TMPDIR','/tmp').rstrip('/')+'/'
def base(unit,keys,sub=lambda t:t):
    if keys=='full': return open('src/%s.cpp'%unit,encoding='latin-1').read()
    src=open('tools/decomp/fastvar.py').read()
    g={'re':re}
    a=src.index("SK=re.compile");b=src.index("base=open(")
    g['K']=keys;g['full']=False
    exec(src[a:b],g)
    return g['trim'](open('src/%s.cpp'%unit,encoding='latin-1').read())
def run(unit,sym,text,names,show=0,top=12,inc='',direct=0):
    f=S+'har_'+str(os.getpid())
    if direct:
        os.makedirs(S+'inc/game',exist_ok=True); h=open('include/game/CharaTask.h',encoding='latin-1').read()
        m=re.search(r'^class CharaTask\b[^;{]*\{\s*public:\n',h,re.M)
        open(S+'inc/game/CharaTask.h','w',encoding='latin-1').write(h[:m.end()]+'#ifdef ZF_DECLS\nZF_DECLS\n#endif\n'+h[m.end():])
        D=[]
        def g(m): D.append(m.group(2)); return ''
        text=re.sub(r'struct X_?(\d+) : CharaTask \{ (.*?;) \};\n',g,text)
        text=re.sub(r'\bX_?(\d+)::zf','CharaTask::zf',text)
        text='#define ZF_DECLS '+' '.join(D)+'\n'+text
    open(f+'.cpp','w',encoding='latin-1').write(text)
    cmd=subprocess.run(['ninja','-t','commands','build/SLSP01/src/%s.o'%unit],capture_output=True,text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
    cmd=cmd.replace(' -MMD ',' ').replace('-c src/%s.cpp'%unit,'-c %s.cpp'%f).replace('-i include',('-i '+S+'inc ' if direct else '')+'-i '+os.path.dirname('src/'+unit)+' -i include',1); cmd=re.sub(r'-o \S+$','-o %s.o'%f,cmd).replace('-maxerrors 1 ','-maxerrors 1 -w off ')
    r=subprocess.run(cmd,shell=True,capture_output=True,text=True)
    if r.returncode or not os.path.exists(f+'.o'): print((r.stdout+r.stderr)[:1500]); return
    T=V.Obj('build/SLSP01/obj/%s.o'%unit); o=V.Obj(f+'.o'); T.other,o.other=o,T
    x=V.disasm(T,sym); res=[]
    for k in o.syms:
        m=re.match(r'zf(\d+)_',k)
        if not m: continue
        y=V.disasm(o,k); e=C.cnt(C.norm(x,1,1),C.norm(y,1,1)); res.append((C.cnt(x,y),e,names[int(m.group(1))] if int(m.group(1))<len(names) else int(m.group(1)),y))
    res.sort(key=lambda a:a[0]); seen=set(); print(len(res),'formas')
    for c,e,n,y in res:
        key=tuple(y)
        if key in seen: continue
        seen.add(key); print('raw',c,'est',e,n)
        if len(seen)>=top: break
    for c,e,n,y in res[:show]:
        for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,x,y,autojunk=False).get_opcodes():
            if g!='equal': print('@@',i1,x[i1:i2][:8],'|',y[j1:j2][:8])
    os.remove(f+'.cpp'); os.remove(f+'.o')
    return res
