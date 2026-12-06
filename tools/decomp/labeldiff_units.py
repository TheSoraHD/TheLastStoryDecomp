#!/usr/bin/env python3
# labeldiff_units.py [MAINREF]: units whose @N / $N local labels differ between the .o of a reference build
# ($MAINREF/build/SLSP01/src, default /home/claude/mainref) and the current build; the list to pass to
# relabel.sh after a shared header change (familias3-20261206). MIT licence.
import os,subprocess,sys
root=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..'))
os.chdir(root)
M=os.path.join(sys.argv[1] if len(sys.argv)>1 else os.environ.get('MAINREF','/home/claude/mainref'),'build/SLSP01/src')+'/'
R='build/SLSP01/src/'
def labs(p):
    out=subprocess.run(['build/binutils/powerpc-eabi-nm',p],capture_output=True,text=True).stdout
    return sorted(l.split()[-1] for l in out.split('\n') if l.split() and (l.split()[-1].startswith('@') or '$' in l.split()[-1]))
for d,ds,fs in os.walk(M):
    for f in sorted(fs):
        if not f.endswith('.o'): continue
        rel=os.path.relpath(os.path.join(d,f),M)
        if os.path.exists(R+rel) and labs(M+rel)!=labs(R+rel): print(rel[:-2])
