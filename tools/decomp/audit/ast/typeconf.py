# MIT licence.
# same qualified class defined in 2+ places with different layout; and return-type mismatches; and extern var type mismatches
import glob,re,collections,os
W=os.environ.get('ASTWORK','/home/claude/scratch/ast')
R=collections.defaultdict(dict);F=collections.defaultdict(dict);V=collections.defaultdict(dict)
for f in glob.glob(W+'/facts/*.t'):
    for l in open(f):
        x=l.rstrip('\n').split('\t')
        if x[0]=='R' and x[2].split(':')[0]: R[x[1]][x[2]]=x
        elif x[0]=='F': F[(x[1] or x[2])][x[4]]=x
        elif x[0]=='V': V[x[1]][x[3]]=x
print('== CLASSES')
for q,d in sorted(R.items()):
    if q.endswith('::') or not q or len(d)<2: continue
    s=collections.defaultdict(list)
    for loc,x in d.items():
        off=re.sub(r'\w+:(-?\d+):',r'\1:',x[6]); s[(x[3],off,x[4])].append(loc)
    if len(s)>1 and len({k[0] for k in s}|{k[1] for k in s})>1: print(q,'|',' || '.join('%s: %s'%(k[0],' '.join(v[:3])) for k,v in s.items())[:300])
print('== RETURNS')
def cl(t):
    sp,sz,ps=t.rsplit('|',2)
    return sp
for q,d in sorted(F.items()):
    if q.startswith('_Z'): continue
    s=collections.defaultdict(list)
    for loc,x in d.items(): s[cl(x[5])].append((loc+('*' if x[3]=='1' else '')))
    if len(s)>1 and '::' not in q: print(q,' || '.join('%s: %s'%(k,' '.join(v[:4])) for k,v in s.items())[:330])
print('== VARS')
for q,d in sorted(V.items()):
    s=collections.defaultdict(list)
    for loc,x in d.items(): s[cl(x[4])].append((loc+('*' if x[2]=='1' else '')))
    if len(s)>1: print(q,' || '.join('%s: %s'%(k,' '.join(v[:3])) for k,v in s.items())[:330])
