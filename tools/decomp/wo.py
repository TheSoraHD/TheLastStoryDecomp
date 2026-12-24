# wo.py <unit> <src.cpp> [-a] [-s]: (causas6-20261224) compiles in $TMPDIR (build/ is not touched); prints the functions whose code differs from
# the original split .o, the section sizes and the order of all the functions (weak ones too). -a: whole list; -s: extra ones. MIT licence.
import sys,subprocess,os,re
u,src=sys.argv[1:3]
b=os.path.basename(u); od=(os.environ.get('TMPDIR','/tmp')+'/')+'o_%d'%os.getpid(); os.makedirs(od,exist_ok=True)
mod=open(src,encoding='latin-1').read(); s=od+'/'+b+'.cpp'; open(s,'w',encoding='latin-1').write(mod)
c=subprocess.run(['ninja','-t','commands','build/SLSP01/src/%s.o'%u],capture_output=True,text=True).stdout.strip().split('\n')[-1]
c=c.split(' && ')[0].replace('-MMD','').replace('-c src/%s.cpp'%u,'-i src/%s -c %s'%(os.path.dirname(u),s)); c=re.sub(r'-o \S+$','-o '+od,c)
r=subprocess.run(c,shell=True,capture_output=True,text=True); o=od+'/'+b+'.o'
if not os.path.exists(o): print((r.stdout+r.stderr)[-1500:]); sys.exit(1)
from elftools.elf.elffile import ELFFile
def load(p):
    e=ELFFile(open(p,'rb')); st=e.get_section_by_name('.symtab'); t=e.get_section_by_name('.text'); d=t.data(); ti=e.get_section_index('.text')
    rel=e.get_section_by_name('.rela.text'); R={}
    for x in rel.iter_relocations(): R[x['r_offset']&~3]=st.get_symbol(x['r_info_sym']).name
    F=[]
    for y in st.iter_symbols():
        if y['st_info']['type']=='STT_FUNC' and y['st_shndx']==ti: F.append((y['st_value'],y['st_size'],y.name))
    F.sort(); out=[]
    for a,n,nm in F:
        w=[]
        for i in range(a,a+n,4):
            v=int.from_bytes(d[i:i+4],'big')
            if i in R:
                r=R[i]; v=(v>>16 if (v>>26)!=18 else 18<<10, r if not re.match(r'@|lbl_|\.\.\.|__arraydtor|\$',r) else '')
            w.append(v)
        out.append((nm,w))
    return out,{n:e.get_section_by_name(n).data_size for n in ('.text','.rodata','.data','.sdata','.sbss','.bss','.sdata2') if e.get_section_by_name(n)}
A,sa=load('build/SLSP01/obj/%s.o'%u); B,sb=load(o)
da=dict(A); db=dict(B)
bad=[(n,sum(x!=y for x,y in zip(da[n],db[n]))+abs(len(da[n])-len(db[n]))) for n in da if n in db and da[n]!=db[n]]
print('DIF',[(n[:60],k) for n,k in bad]); print('FALTA',[n[:90] for n in da if n not in db]); 
if '-s' in sys.argv: print('SOBRA',[n[:90] for n in db if n not in da])
print('SEC orig',sa,'\n    ours',sb)
la=[n for n,_ in A if n in db]; lb=[n for n,_ in B if n in da]
if '-a' in sys.argv:
    for n,w in B: print('   ', ' ' if n in da else '+', n[:120], len(w)*4)
import difflib
print('ORDEN', 'igual' if la==lb else '')
if la!=lb:
    for t in difflib.unified_diff(la,lb,'orig','ours',lineterm='',n=1): print('  ',t[:130])
subprocess.run('rm -r '+od,shell=True)
