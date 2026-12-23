#!/bin/bash
# ges.sh [unidades]: re-empareja con refmap2 (MAINREF) y pone a mano la tabla de saltos 0x8078A788
cd /home/claude/thelaststorydecomp; export MAINREF=/home/claude/mainref
python3 tools/decomp/refmap2.py ${@:-game/GameEventScript} | tail -2
python3 - <<'P'
import subprocess,re
o='build/SLSP01/src/game/GameEventScript.o'
S=open('config/SLSP01/symbols.txt').read();L=S.split('\n')
i=[k for k,l in enumerate(L) if ':0x8078A788;' in l][0]
out=subprocess.run(['build/binutils/powerpc-eabi-objdump','-t',o],capture_output=True,text=True).stdout
c=[t.split() for t in out.split('\n') if re.search(r'\.data\s+00000030 @\d+$',t)]
print('actual',L[i].split()[0],'nuestros 0x30:',[(x[-1],x[0]) for x in c])
P
