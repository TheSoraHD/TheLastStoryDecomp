#!/usr/bin/env python3
# (bajas/decisiones-20261203) mide un bloque de unidades con otra version de MWCC; necesita el soporte de mw_version del parche docs/bajas-20261202-qA1-sinus.patch en una copia aparte
# meas.py V: compila las unidades del bloque del motor (0x800081C0-0x800DE000) con MWCC V y genera build/SLSP01/rep_<V>.json
import json,re,subprocess,sys,os
V=sys.argv[1];os.chdir('/home/claude/meas')
gf='config/SLSP01/game_units.json';d=json.load(open(gf))
cur=None;eng=set()
for l in open('config/SLSP01/splits.txt'):
    m=re.match(r'^(\S+\.(?:cpp|c)):',l)
    if m: cur=m.group(1);continue
    m=re.match(r'\s+\.text\s+start:0x(\w+)',l)
    if m and 0x800081C0<=int(m.group(1),16)<0x800DE000: eng.add(cur)
for u in d:
    u.pop('mw_version',None)
    if u['name'] in eng and V!='Wii/1.3': u['mw_version']=V
open(gf,'w').write(json.dumps(d,indent=1,ensure_ascii=False)+'\n')
subprocess.run('bash /home/claude/scratch/conf_meas.sh >/dev/null 2>&1',shell=True)
objs=[]
for u in d:
    if u['name'] in eng:
        o='build/SLSP01/src/'+re.sub(r'\.(cpp|c)$','.o',u['name'])
        if os.path.exists(o): os.remove(o)
        objs.append(o)
r=subprocess.run(['ninja','-k','0']+objs,capture_output=True,text=True)
fails=re.findall(r'FAILED: (\S+)',r.stdout)
import shutil
for f in fails:
    shutil.copy('/home/claude/thelaststorydecomp/'+f,f)
out='build/SLSP01/rep_%s.json'%V.replace('/','_')
subprocess.run(['/home/claude/tools/objdiff-cli','report','generate','-o',out],capture_output=True)
print(V,'units',len(objs),'compile fails',len(fails),fails[:10])
