import json,sys
NV={4:list(range(31,12,-1)),3:list(range(31,13,-1))}
def sim(p,hyp=0):
    """repite el reparto: orden de prioridad y color. Devuelve (orden ok, colores)"""
    cl=p['cls'];N=p['nodes'];R=32;avail=29 if cl==4 else 32
    vol=set([0]+list(range(3,13))) if cl==4 else set(range(14))
    col=[x['color'] for x in N];st=p.get('state') or [0]*32;vol={r for r in vol if st[r]==0};nv=[r for r in NV[cl] if st[r]==0];used=0
    for v in p['order']:
        bad={col[w]%32 for w in N[v]['adj'] if col[w]!=-1}
        ok=sorted(vol-bad)
        if ok:col[v]=ok[0]
        elif used<len(nv):col[v]=nv[used];vol.add(nv[used]);used+=1
    return col
if __name__=='__main__':
    for f in json.load(open(sys.argv[1])):
        for p in f['passes']:
            c=sim(p);bad=[v for v in p['order'] if c[v]!=p['colors'][v]]
            print('clase',p['cls'],'nodos',len(p['nodes']),'orden',len(p['order']),'derrames',len(p.get('spilled',[])),'simulador: distintos',len(bad),bad[:8])
