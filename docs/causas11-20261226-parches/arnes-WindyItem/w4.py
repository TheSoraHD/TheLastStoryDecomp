src=open('docs/causas11-20261226-parches/arnes-WindyItem/g2.py').read(); exec(src)
def one(kk):
    global FORCE
    FORCE[:]=kk; k,t=gen(); return k,t,list(NL)
def pat(y):
    k=[i for i,l in enumerate(y) if re.search(r'lfs f\d+,696\(',l)]
    if not k: return '-'
    out=[]
    for l in y[k[0]:k[0]+9]:
        m=re.search(r'lfs f\d+,(\d+)',l); out.append({'696':'z','680':'y','664':'x','3828':'R'}.get(m.group(1),'f') if m else l.split()[0])
    return ' '.join(out)
b0=[7,4,1,0,1,2,1,4,2,4,3,2,1,0,0]
k,t,nl=one(b0); vs=[(k,t)]
for i in range(len(b0)):
    for v in range(nl[i]):
        if v!=b0[i]:
            q=b0[:]; q[i]=v; k2,t2,_=one(q); vs.append((k2,t2))
print(len(vs))
R=[]
for i in range(0,len(vs),20): R+=gg.run(vs[i:i+20])
for x in R: print(x[0],x[1],x[2],pat(x[3]) if x[0]<9999 else x[3][-200:])
