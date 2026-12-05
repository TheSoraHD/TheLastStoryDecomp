#!/usr/bin/env python3
# opseq.py <unit> <symbol> [-v]: mnemonic sequence of the original against ours (difflib): lengths, ratio and,
# with -v, the blocks that differ (structural differences, not registers). Run from the repo root. MIT.
import json,sys,subprocess,difflib
u,sym=sys.argv[1],sys.argv[2]
d=json.loads(subprocess.run(['build/tools/objdiff-cli','diff','-p','.','-u','main/'+u,sym,'-o','-','--format','json-pretty'],capture_output=True,text=True).stdout)
def ins(side):
    for s in d[side]['symbols']:
        if s['name']==sym:
            return [i['instruction']['formatted'] for i in s.get('instructions',[]) if i.get('instruction')]
O=ins('left'); M=ins('right')
op=lambda L:[x.split()[0] for x in L]
sm=difflib.SequenceMatcher(None,op(O),op(M),autojunk=False)
print('len orig %d ours %d opratio %.3f'%(len(O),len(M),sm.ratio()))
if '-v' in sys.argv:
    for tag,i1,i2,j1,j2 in sm.get_opcodes():
        if tag!='equal': print(tag, i1, O[i1:i2][:6], '|', M[j1:j2][:6])
