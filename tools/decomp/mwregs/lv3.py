# lv3.py unit sym [3|4] [vN...]: like lv.py, but blocked variables (29 or more live neighbours; FPR 30) stay in the graph and the
# simplification is repeated in rounds, as MWCC does: the allocation order is last round first, each one from the highest number to the
# lowest. With vN it lists the neighbours of those variables. (causas6-20261224 qQ8) MIT licence.
import sys,os,re
sys.path.insert(0,'tools/decomp/mwregs')
src=open('tools/decomp/mwregs/lv.py').read().split('for v in sorted')[0].replace('os.path.dirname(os.path.abspath(__file__))',"'tools/decomp/mwregs'")
exec(src)
T=28 if cl==4 else 29
blk=[]
for v in sorted(p['order']):
    A=[w for w in N[v]['adj'] if w not in rem]
    b=len(A)>T
    if b: blk.append(v)
    else: rem.add(v)
    if str(v) in sys.argv[4:] or (len(sys.argv)<5 and (b or len(A)>25)):
        print(v,N[v].get('obj'),'live',len(A),'BLOQ' if b else '','order',p['order'].index(v),ins(v))
        if str(v) in sys.argv[4:]: print('   ',' | '.join('%d %s %s'%(w,N[w].get('obj','') if w>=32 else 'fis',ins(w) if w>=32 else '') for w in sorted(A)))
print('bloq',blk)
r=2; cur=blk
while cur:
    nb=[]
    for v in cur:
        A=[w for w in N[v]['adj'] if w not in rem]
        b=len(A)>T
        if str(v) in sys.argv[4:]: print('ronda',r,v,'live',len(A),b,' | '.join('%d %s %s'%(w,N[w].get('obj','') if w>=32 else 'fis',ins(w) if w>=32 else '') for w in sorted(A)))
        if b: nb.append(v)
        else: rem.add(v)
    print('ronda',r,'bloq',nb)
    if nb==cur: break
    cur=nb; r+=1
