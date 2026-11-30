#!/bin/bash
# symguard.sh [backup symbols.txt]: after refmap2/pairdata/pd.sh puts back the names of the addresses that the
# re-pairing tools sometimes rename with a symbol of another unit (link fails), runs symdups.py against the backup
# and lists the added names that are not @N (uniones-20261130; rewritten from pendientes-20261129).
cd "$(dirname "$0")/../.."
M=${MAINREF:-/home/claude/mainref}
python3 - "$M/config/SLSP01/symbols.txt" <<'P'
import re,sys
pin=['.sdata:0x8087D6E8','.sdata:0x8087D6EC','.sdata:0x8087EE78','.sdata2:0x80885CB0','.sbss:0x8087F3B8','.sbss:0x8087F3BC','.sdata:0x80885CB0','.sbss:0x8087EE78']
ref={}
for l in open(sys.argv[1]):
    m=re.match(r'\S+ = (\.\w+:0x[0-9A-F]+);',l)
    if m and m.group(1) in pin: ref[m.group(1)]=l
p='config/SLSP01/symbols.txt'; cur=open(p).read().split('\n'); n=0
for j,l in enumerate(cur):
    m=re.match(r'\S+ = (\.\w+:0x[0-9A-F]+);',l)
    if m and m.group(1) in ref and l+'\n'!=ref[m.group(1)]:
        cur[j]=ref[m.group(1)].rstrip('\n'); n+=1; print('pin restored',cur[j][:80])
open(p,'w').write('\n'.join(cur)); print('symguard pins:',n)
P
[ -n "$1" ] && python3 tools/decomp/symdups.py "$1" | tail -2
git diff config/SLSP01/symbols.txt | grep "^+[^+@]" | head -20
