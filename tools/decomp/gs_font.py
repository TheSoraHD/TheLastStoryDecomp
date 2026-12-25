# gs_font.py <semilla> <segundos>: ejemplo de gs.py (Font_unk fn_8006F684)
import sys; sys.path.insert(0,'tools/decomp'); from gs import *
def show(x,y,n=60):
    nx,ny=C.norm(x,1,1),C.norm(y,1,1); k=0
    for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,nx,ny,autojunk=False).get_opcodes():
        for q in range(max(i2-i1,j2-j1)):
            a=x[i1+q] if i1+q<i2 else ''; b=y[j1+q] if j1+q<j2 else ''
            if a!=b:
                k+=1
                if k<=n: print('%5X %s %-34s %s'%((i1+min(q,max(0,i2-i1)))*4,'!' if g!='equal' else '~',a[:34],b[:34]))
random.seed(int(sys.argv[1])); R=lambda *a: random.choice(a)
P='#include "atn/Font_unk.h"\nnamespace atn {\nstruct Pr_unk { unsigned short a; unsigned short b; };\n'
def gen():
    us='unsigned short'
    W=[(R(us,us,'int','unsigned int'),'sjis'),(R(us,us,'int','unsigned int'),'uni'),(R('int','int',us,'unsigned int'),'hi'),(R('int','unsigned int'),'i'),(R('int',us),'lo'),(R('int',us),'uhi'),(R('int',us),'ulo'),('int','k')]
    top=[w for w in W if R(0,1,1)]
    if R(0,1): random.shuffle(top)
    tn=[w[1] for w in top]; ty=dict((b,a) for a,b in W)
    D=lambda n: '' if n in tn else ty[n]+' '
    dt=R('const char* d = (const char*)data;','const unsigned char* d = (const unsigned char*)data;'); 
    a=R('*(const unsigned short*)(d + i)','*(const unsigned short*)&d[i]'); b_=R('*(const unsigned short*)&d[i + 2]','*(const unsigned short*)(&d[i + 2])')
    al=R(0,1,2,3)
    V={'hi':'(sjis >> 8) & 0xFF','lo':'sjis & 0xFF','uhi':'(uni >> 8) & 0xFF','ulo':'uni & 0xFF'}
    inl=[x for x in V if x not in tn and R(0,0,1)]
    vs=' '.join('%s%s = %s;'%(D(n),n,V[n]) for n in R(['hi','lo','uhi','ulo'],['uhi','ulo','hi','lo']) if n not in inl)
    q=lambda t: re.sub(r'\b(hi|lo|uhi|ulo)\b',lambda m:'(%s)'%V[m.group(1)] if m.group(1) in inl else m.group(1),t)
    A=q('this->m13260[uhi][ulo] = sjis;'); BB=q('if (hi >= 0x80) { this->m3260[(unsigned short)(hi - 0x80)][lo] = uni; }')
    s1='%ssjis = %s;'%(D('sjis'),a); u1='%suni = %s;'%(D('uni'),b_)
    body='%s if (sjis == 0xFFFF) { break; } %s %s for (%sk = 0; k < 2; k++) { if (k == 0) { %s } else { %s } }'%(s1,u1,vs,D('k'),A,BB)
    tp=' '.join('%s %s;'%w for w in top)
    pre='if (data == 0) { return 0; }'; o=R(0,1,2)
    hd={0:tp+pre+dt,1:pre+dt+tp,2:pre+tp+dt}[o]
    f='struct Z@ : Font_unk { int zf(const void* data, unsigned int dataSize); };\nint Z@::zf(const void* data, unsigned int dataSize) { %s for (%si = 0; i < dataSize; i += 4) { %s } return 1; }\n'%(hd,D('i'),body)
    return f[60:],f
g=G('atn/Font_unk','fn_8006F684__Q23atn8Font_unkFPCvUi',P,'}\n',our='zf__Q23atn2Z%dF')
B=g.rand(gen,float(sys.argv[2]),n=10,top=4)
show(g.x,B[0][3],40)
if B[0][0]+B[0][1]==0: print(B[0][4])
