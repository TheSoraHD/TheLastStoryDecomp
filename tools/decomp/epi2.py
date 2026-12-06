#!/usr/bin/env python3
# epi2.py <objdir>: functions whose epilogue restore (lwz r14-r31, N(r1)) is moved above a store that is not on the
# stack (only the __sinit of Event/Channel, Cut, Label and Sequence in the original). (familias3-20261206) MIT licence.
import os,subprocess,glob,re,sys
root=sys.argv[1]
for o in glob.glob(root+'/**/*.o',recursive=True):
    out=subprocess.run([os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'build', 'binutils', 'powerpc-eabi-objdump'),'-d','--no-show-raw-insn',o],capture_output=True,text=True).stdout
    fn=None; ins=[]
    def chk():
        if not ins or not ins[-1].startswith('blr'): return
        tail=ins[-10:]
        for i,t in enumerate(tail):
            if re.match(r'lwz\s+r(1[4-9]|2\d|3[01]),\d+\(r1\)',t):
                for t2 in tail[i+1:]:
                    if re.match(r'st[wbh]\s+r\d+,-?\d+\(r(?!1\))\d+\)',t2) or re.match(r'stfs\s+f\d+,-?\d+\(r(?!1\))\d+\)',t2):
                        print(o[len(root)+1:-2],fn); return
                return
    for l in out.split('\n'):
        m=re.match(r'^[0-9a-f]+ <(.*)>:$',l)
        if m: chk(); fn=m.group(1); ins=[]; continue
        m=re.match(r'\s*[0-9a-f]+:\s+(.*)',l)
        if m: ins.append(re.sub(r'\s+',' ',m.group(1).split('<')[0].strip()))
    chk()
