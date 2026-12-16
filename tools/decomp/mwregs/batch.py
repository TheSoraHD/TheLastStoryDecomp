import json,sys,collections,time
import os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import mwregs as M
F=[f for f in json.load(open(sys.argv[3])) if f['raw'] and f['est']==0]
U=collections.defaultdict(list)
for f in F:U[f['u']].append(f)
out=[];t0=time.time()
part,tot=int(sys.argv[1]),int(sys.argv[2])
for k,(u,L) in enumerate(sorted(U.items())):
    if k%tot!=part:continue
    nm={f['s'].split('__')[0] if not f['s'].startswith('__') else f['s'][:4] for f in L}
    try:
        import subprocess
        recs=M.dump(u,','.join(sorted(nm)))
    except BaseException as e:
        out+=[dict(f=f,err='dump '+str(e)[:150]) for f in L];continue
    for f in L:
        try:out.append(dict(f=f,r=M.analyse(u,f['s'],recs=recs)))
        except BaseException as e:out.append(dict(f=f,err=repr(e)[:150]))
    json.dump(out,open(f'/tmp/mwb{part}.json','w'));print(u,round(time.time()-t0),flush=True)
