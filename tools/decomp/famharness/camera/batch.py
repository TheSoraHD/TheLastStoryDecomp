# batch.py <variants>: blocks "name\nBODY\n~~~\nPRE\n%%%"; prints line
import sys,subprocess
for blk in open(sys.argv[1]).read().split('%%%'):
    if not blk.strip(): continue
    name,rest=blk.strip('\n').split('\n',1)
    b,p=(rest.split('\n~~~')+[''])[:2]
    open('/tmp/b2','w').write(b);open('/tmp/p2','w').write(p)
    out=subprocess.run(['./run.sh','/tmp/b2','/tmp/p2'],capture_output=True,text=True).stdout.strip()
    import re; ok=bool(re.search(r'addi r\d+,r\d+,1240',out))
    print('%-12s %s %s'%(name,'PTR' if ok else '---',out[:int(sys.argv[2]) if len(sys.argv)>2 else 160]))
