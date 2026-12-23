import glob,json,re,os,subprocess
A='/home/claude/agentes/';R='/home/claude/thelaststorydecomp/'
cd={(f['u'],f['s']):f for f in json.load(open('/home/claude/scratch/cd_ini.json')) if f['raw']>0}
M={'S':['S','A'],'E':['E','D'],'H':['H','J'],'F':['F','P'],'B':['B','Q'],'K':['K1','K2'],'L':['L1','L2'],**{q:[q] for q in 'NORICGT'}}
rows={}
for p in glob.glob(A+'raw/q*.tsv'):
    L=open(p).read().strip().split('\n');H=L[0]
    for l in L[1:]:
        c=l.split('\t');rows[c[9],c[10]]=(os.path.basename(p)[1:-4],c)
def ad(k): return cd[k]['ad'].lower().replace('0x','')
par=' '.join(os.listdir(R+'docs/causas4-20261222-parches')+os.listdir(R+'docs/causas3-20261218-parches'))
ptxt=subprocess.run('cat %sdocs/causas*-parches/*.patch'%R,shell=True,capture_output=True).stdout.decode('utf8','ignore').lower()
cand='800e7f04 800f8c6c 803382f4 8033ef90 801d94d0 '.split()
def key(k):
    f=cd[k];a=ad(k);b=int(a,16)
    pr=-1 if k in NZ else 0 if (a in par.lower() or a in ptxt) else 1 if a in cand else 2 if f['est']<=10 else 3
    return (pr,-f['sz'])
zl='8027c38c 8045c83c 801eb188 801b9128 800e7f04 800f8c6c 8033ef90 801d94d0'.split()
Z=[k for k in cd if ad(k) in zl or (k[0].endswith('EnemyQuarkFirst') and k[1].startswith('vf108')) or (k[0].endswith('DropItem') and k[1].startswith('vf10__')) or (k[0].endswith('BattleTask') and k[1].startswith('vf14')) or (cd[k]['p']>=99.9)]
Z.sort(key=lambda k:(0 if ad(k) in zl[:4] else 1 if cd[k]['p']<99.9 else 2,-cd[k]['sz']))
def w(q,ks):
    ks=[k for k in ks if k in rows]
    open(A+'q%s.tsv'%q,'w').write('\n'.join([H]+['\t'.join(rows[k][1]) for k in ks])+'\n')
    print(q,len(ks),sum(cd[k]['sz'] for k in ks))
NZ=[k for k in Z if k[0].startswith('MP/') or k[0]=='atn/PacketPack'];Z=[k for k in Z if k not in NZ]
w('Z',Z)
for q,s in M.items(): w(q,sorted([k for k in rows if rows[k][0] in s and cd[k]['est']<=40],key=key))
if __name__=='__main__':
    # logica
    w('V1',sorted(cd,key=lambda k:-cd[k]['sz']))
    t=open(A+'v2.txt').read();u=None;S=[]
    for l in t.split('\n'):
        m=re.match(r'- (\S+): (.*)',l)
        if m: S+=[x.lower() for x in re.findall(r'0x(\w+) \(',m.group(2))]
    o=['GameEventScript','atn/Model','LayerShadow','LensFlare','EffectManager','TextureComposite','Scene','ReplayBuffer','Event/Manager']
    def ko(k):
        for i,n in enumerate(o):
            if k[0].endswith(n): return i
        return 99 if re.search('WordWrap|SmallAllocator_8',k[0]) else 50
    v=[k for k in cd if ad(k) in S];w('V2',sorted(v,key=lambda k:(ko(k),-cd[k]['sz'])))
    m={}
    for un in json.load(open(R+'build/SLSP01/report.json'))['units']:
        m[un['name'][5:]]=[f for f in un.get('functions',[]) if f.get('fuzzy_match_percent',0)<100]
    W=[k for k in cd if len(m.get(k[0],[]))==1 and cd[k]['est']<=3];w('W',sorted(W,key=lambda k:cd[k]['raw']))
