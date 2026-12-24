# fastrun.py (module; causas6-20261224): run(unit, text) compiles `text` as the source of the unit in $TMPDIR (build/ is not touched, ~0.5 s) and
# returns ({function: differing instructions}, functions); used by random sweeps of source forms. MIT licence.
import subprocess,os,re
from elftools.elf.elffile import ELFFile
CMD={}
def load(p):
    e=ELFFile(open(p,'rb')); st=e.get_section_by_name('.symtab'); t=e.get_section_by_name('.text'); d=t.data(); ti=e.get_section_index('.text')
    R={x['r_offset']&~3:st.get_symbol(x['r_info_sym']).name for x in e.get_section_by_name('.rela.text').iter_relocations()}
    out={}
    for y in st.iter_symbols():
        if y['st_info']['type']=='STT_FUNC' and y['st_shndx']==ti:
            w=[]
            for i in range(y['st_value'],y['st_value']+y['st_size'],4):
                v=int.from_bytes(d[i:i+4],'big')
                if i in R: v=(v>>16 if (v>>26)!=18 else 18<<10)
                w.append(v)
            out[y.name]=w
    return out
O={}
def run(u,text,tag='f'):
    b=os.path.basename(u); od=(os.environ.get('TMPDIR','/tmp')+'/')+'%s_%d'%(tag,os.getpid()); os.makedirs(od,exist_ok=True)
    if u not in CMD:
        c=subprocess.run(['ninja','-t','commands','build/SLSP01/src/%s.o'%u],capture_output=True,text=True).stdout.strip().split('\n')[-1]
        c=c.split(' && ')[0].replace('-MMD','').replace('-c src/%s.cpp'%u,'-i src/%s -c %s/%s.cpp'%(os.path.dirname(u),od,b)); CMD[u]=re.sub(r'-o \S+$','-o '+od,c)
        O[u]=load('build/SLSP01/obj/%s.o'%u)
    open(od+'/'+b+'.cpp','w',encoding='latin-1').write(text); o=od+'/'+b+'.o'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(CMD[u],shell=True,capture_output=True,text=True)
    if not os.path.exists(o): return None,(r.stdout+r.stderr)[-700:]
    n=load(o); res={}
    for k,a in O[u].items():
        c=n.get(k)
        if c is None: res[k]=-1; continue
        if a!=c: res[k]=sum(x!=y for x,y in zip(a,c))+3*abs(len(a)-len(c))
    return res,n
