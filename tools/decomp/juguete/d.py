import subprocess,re,sys,os
H='static inline bool IsR(int c){return c >= 199900 && c <= 199999;} static inline bool IsR2(const int& c){return c >= 199900 && c <= 199999;}\n#include "game/GameSaveData.h"\nextern "C" GameSaveData_unk* lbl_8087F460; extern "C" int foo(void*); extern "C" void bar(int,int); struct Q { int a,b,c,d,e; Q* n; void m(); }; extern "C" Q* gq;\n'
def run(vs,F=''):
    if len(vs)>60:
        for k in range(0,len(vs),50): run(vs[k:k+50],F)
        return
    t=H+F+'\n'
    for i,(nm,b) in enumerate(vs): t+='struct S%d { int a,b,c; void f(); };\nvoid S%d::f() { %s }\n'%(i,i,b)
    p='/tmp/juguete/d.cpp'; open(p,'w').write(t); o='/tmp/juguete/d.o'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['bash','tools/decomp/try.sh',p],capture_output=True,text=True,env={**os.environ,'TRY_OUT':o,'TRY_HEAD':'9'}).stdout
    if not os.path.exists(o): print(r[:600]); return
    for i,(nm,b) in enumerate(vs):
        m=re.search(r'<f__%dS%dFv>:\n(.*?)(?=\n[0-9a-f]{8} <|\Z)'%(1+len(str(i)),i),r,re.S)
        print(nm,'|',' '.join(re.findall(r'-24992|4548|-20444|cmpl?wi +r\d+,[1-9]\d*',m.group(1))))
G={}; exec(open(sys.argv[1]).read(),G); run(G["VS"],G.get("F",""))
