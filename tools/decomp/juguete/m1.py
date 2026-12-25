import subprocess,re,sys,os,itertools,difflib,random
W='/tmp/juguete'
def dis(o,sym=None):
    r=subprocess.run(['build/binutils/powerpc-eabi-objdump','-dr','--no-show-raw-insn',o],capture_output=True,text=True).stdout
    D={}
    for m in re.finditer(r'<(\S+)>:\n(.*?)(?=\n[0-9a-f]{8} <|\Z)',r,re.S):
        L=[re.sub(r'\s+',' ',l.split('\t',1)[1]).strip() for l in m.group(2).split('\n') if '\t' in l and 'R_PPC' not in l]
        D[m.group(1)]=[re.sub(r'^(b\w*[+-]?) [0-9a-f]+ <.*',r'\1',l) for l in L]
    return D
def comp(srcs,H=''):
    """srcs: lista de textos con @ = numero; la funcion a medir se llama t@"""
    t=H+'\n'.join('namespace n%d {\n%s\n}'%(i,s.replace('@',str(i))) for i,s in enumerate(srcs))
    p=W+'/m%d.cpp'%os.getpid(); o=p[:-3]+'o'; open(p,'w').write(t)
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['bash','tools/decomp/try.sh',p],capture_output=True,text=True,env={**os.environ,'TRY_OUT':o,'TRY_HEAD':'12'}).stdout
    if not os.path.exists(o):
        if len(srcs)==1: return [['ERR',r[-400:]]]
        h=len(srcs)//2; return comp(srcs[:h],H)+comp(srcs[h:],H)
    return list(dis(o).items()) if 0 else [next((v for k,v in dis_c(o).items() if '%dn%d'%(len('n%d'%i),i) in k and MK in k),['ERR','no sym']) for i in range(len(srcs))]
_c={}
def dis_c(o):
    k=(o,os.path.getmtime(o),os.path.getsize(o))
    if k not in _c: _c.clear(); _c[k]=dis(o)
    return _c[k]
def dist(T,L):
    if L[0]=='ERR': return 999,999
    n=lambda l:re.sub(r'\b[rf]\d+','r',l); a=[n(x) for x in T]; b=[n(x) for x in L]; e=r=0
    for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
        if g=='equal': r+=sum(T[i1+k]!=L[j1+k] for k in range(i2-i1))
        else: e+=max(i2-i1,j2-j1)
    return e,r
MK='T1Fv'
