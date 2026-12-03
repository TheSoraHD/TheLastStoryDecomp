#!/usr/bin/env python3
# met.py [report.json]: cifras de la sesion bajas (100 %, <90, <50, tramos, codigo, datos, unidades)
import json,sys
r=json.load(open(sys.argv[1] if len(sys.argv)>1 else 'build/SLSP01/report.json'));m=r['measures']
b={'99':0,'95':0,'90':0,'50':0,'0':0}
for u in r['units']:
    for f in u.get('functions',[]):
        p=f.get('fuzzy_match_percent',0)
        if p>=100: continue
        k='99' if p>=99 else '95' if p>=95 else '90' if p>=90 else '50' if p>=50 else '0'
        b[k]+=1
print("f100 %d/%d code %.2f data %.2f units %d | <90 %d <50 %d | 99-100 %d 95-99 %d 90-95 %d 50-90 %d"%(m['matched_functions'],m['total_functions'],m['matched_code_percent'],m['complete_data_percent'],m['complete_units'],b['50']+b['0'],b['0'],b['99'],b['95'],b['90'],b['50']))
