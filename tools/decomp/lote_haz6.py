import json,glob,re,os,subprocess,sys
A='/home/claude/agentes/';R='/home/claude/thelaststorydecomp/'
cdp=sys.argv[1] if len(sys.argv)>1 else '/home/claude/scratch/cd_ini.json'
F=[f for f in json.load(open(cdp)) if f['raw']>0]
for f in F: f['a']=f['ad'].lower().replace('0x','')
lib={l.split('|')[3].strip()[2:].lower() for l in open('/tmp/libres.txt') if l.startswith('| ') and ' 0x' in l}
pn=' '.join(os.listdir(R+'docs/causas5-20261223-parches')+os.listdir(R+'docs/causas4-20261222-parches')).lower()
AG='801adc14 805bb654 8020cc64 8000f1ec 803fff40 803405c0 80251344 802531f4 805af614 805b01c0 805b0d6c 80520634 80073a6c 800748d8 804e291c 8010b398 804ccb54 80013558 801eb188 80546b84'.split()
MW={}
for p in glob.glob(A+'q??.tsv')+glob.glob(A+'q?.tsv'):
    for l in open(p).read().split('\n')[1:]:
        c=l.split('\t')
        if len(c)>11 and c[11]: MW[c[9],c[10]]=c[11]
json.dump([[*k,v] for k,v in MW.items()],open('/home/claude/scratch/mw.json','w')) if len(sys.argv)<2 else MW.update({(a,b):c for a,b,c in json.load(open('/home/claude/scratch/mw.json'))})
H='grupo bytes pct est raw causa V fam falta unidad simbolo mw direccion'.split()
def g(f):
    if f['a'] in lib: return 'L0' if f['est']<=10 else 'L1'
    if f['a'] in pn: return 'P'
    return 'R'
def w(q,L,key=None):
    L=sorted(L,key=key or (lambda f:({'L0':0,'L1':1,'P':2,'R':3}[g(f)],f['est']>10 if g(f)=='R' else 0,-f['sz']/(f['est']+f['raw']/25+2) if g(f)[0]=='L' else -f['sz'])))
    open(A+'q%s.tsv'%q,'w').write('\n'.join(['\t'.join(H)]+['\t'.join(map(str,[g(f),f['sz'],'%.2f'%f['p'],f['est'],f['raw'],f['k'],'V' if f['V'] else '',f['fam'],f['falta'],f['u'],f['s'],MW.get((f['u'],f['s']),''),'0x'+f['ad'].upper().replace('0X','')])) for f in L])+'\n')
    print(q,len(L),sum(f['sz'] for f in L),'libres',sum(f['sz'] for f in L if g(f)[0]=='L'))
if __name__=='__main__':
    M={'L':'L','C':'C','S':'SR','K':'K','E':'ED','N':'N','O':'OJ','I':'IQT','G':'GH','A':'AB','F':'FP'}
    for q,s in M.items(): w(q,[f for f in F if f['q'][0] in s and f['est']<=40 and f['a'] not in AG])
    w('X',[f for f in F if 41<=f['est']<=100 and f['sz']>=1024],key=lambda f:-f['sz'])
