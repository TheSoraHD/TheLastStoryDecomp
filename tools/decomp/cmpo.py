#!/usr/bin/env python3
# cmpo.py <unit> <origsym> [oursym]: compares one function of the original .o with one of ours that may have another
# name (normalized objdump, pairwise differing lines), without a dtk split. (familias3-20261206) MIT licence.
# cmpo.py <unit> <origsym> [oursym] [--o ourobj]: compare one function of the original .o with one of ours
# (normalized: relocation targets dropped, @N and branch addresses masked). Prints match % and first diffs.
import os,subprocess,sys,re,difflib
u=sys.argv[1]; os_=sys.argv[2]; us=sys.argv[3] if len(sys.argv)>3 else os_
R=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "build", "SLSP01"))
def dis(o,sym):
    out=subprocess.run([os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "build", "binutils", "powerpc-eabi-objdump"),"-d","--no-show-raw-insn",o],capture_output=True,text=True).stdout
    lines=[];on=False
    for l in out.split("\n"):
        if l.endswith(">:") :
            on = (l.split("<",1)[1][:-2]==sym); continue
        if on:
            if not l.strip(): 
                if lines: break
                continue
            m=re.match(r"\s*[0-9a-f]+:\s+(.*)",l)
            if not m: continue
            t=m.group(1).split("<")[0].strip()
            t=re.sub(r"\s+"," ",t)
            if t.split(" ")[0].startswith("b") and " " in t:
                parts=t.split(" "); 
                if re.match(r"^[0-9a-f]+$",parts[-1].split(",")[-1]): t=parts[0]+" "+",".join(parts[-1].split(",")[:-1]+["X"])
            lines.append(t)
    return lines
a=dis(R+"/obj/"+u+".o",os_); b=dis(R+"/src/"+u+".o",us)
nd=sum(1 for x,y in zip(a,b) if x!=y) if len(a)==len(b) else -1
print("pairwise diffs",nd)
sm=difflib.SequenceMatcher(None,a,b,autojunk=False)
print("orig %d ours %d ratio %.4f"%(len(a),len(b),sm.ratio()))
n=0
for op,i1,i2,j1,j2 in sm.get_opcodes():
    if op!="equal":
        print(op,a[i1:i2][:3],"|",b[j1:j2][:3]); n+=1
        if n>8: break
