import sys,subprocess
orig='cntlzw r5,r4;li r8,0;li r6,0'
for blk in open(sys.argv[1]).read().split('%%%'):
    if not blk.strip(): continue
    name,rest=blk.strip('\n').split('\n',1)
    b,p=(rest.split('\n~~~')+[''])[:2]
    open('/tmp/b4','w').write(b);open('/tmp/p4','w').write(p)
    out=subprocess.run(['./run.sh','/tmp/b4','/tmp/p4'],capture_output=True,text=True).stdout.strip()
    ok = 'add r7,r0,r6' in out and out.startswith(orig)
    print('%-12s %s %s'%(name,'MATCH?' if ok else '-', out[:int(sys.argv[2]) if len(sys.argv)>2 else 200]))
