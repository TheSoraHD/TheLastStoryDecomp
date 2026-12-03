# batch.py <variants>: blocks "name\nFIND...\n===\nBODY...\n%%%"; prints diff count vs orig.txt and the line
import sys,subprocess,re
orig=open('orig.txt').read().strip().split(': ',1)[1].split(';')
def norm(x): return re.sub(r' [0-9a-f]+$','',x) if x.split(' ')[0] in('b','beq','bne','bl') else x
for blk in open(sys.argv[1]).read().split('%%%'):
    if not blk.strip(): continue
    name,rest=blk.strip('\n').split('\n',1)
    f,b=('',rest[4:]) if rest.startswith('===\n') else rest.split('\n===\n')
    b,p=(b.split('\n~~~')+[''])[:2]
    open('/tmp/vf','w').write(f);open('/tmp/vb','w').write(b);open('/tmp/vp','w').write(p)
    out=subprocess.run(['./run.sh','/tmp/vf','/tmp/vb','/tmp/vp'],capture_output=True,text=True).stdout.strip()
    got=[norm(x) for x in out.split(';') if x][:len(orig)]
    d=sum(1 for a,c in zip(got,orig) if a!=c)+abs(len(orig)-len(got))
    print('%-14s d=%2d %s'%(name,d,out if '-v' in sys.argv or d<4 else out[:150]))
