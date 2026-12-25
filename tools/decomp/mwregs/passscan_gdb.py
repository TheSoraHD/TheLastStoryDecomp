# lo lanza passscan.py: salta llamadas a pases de IRO en una funcion
import gdb,os,struct
exec(open(os.environ['MWP_ROOT']+'/tools/decomp/mwregs/mwregs_gdb.py').read().split("gdb.execute('starti'")[0])
gdb.execute('set displaced-stepping off');gdb.execute('starti',to_string=True)
SK=[tuple(int(z,16) for z in s.split(':')) for s in os.environ['SKIP'].split(',') if s]  # direccion:pasada (ff = todas)
for a in set(x[0] for x in SK): gdb.execute('hbreak *%#x'%a,to_string=True)
while SK:
    try:gdb.execute('continue',to_string=True);pc=int(gdb.parse_and_eval('$rip'))
    except gdb.error:break
    if pc not in [x[0] for x in SK]: continue
    f=u32(0x776dd4)
    if not f or not oname(f).startswith(os.environ['MW_FUNC']): continue
    p=int(gdb.parse_and_eval('$rsi'))&0xffffffff
    for a,q in SK:
        if a==pc and q in (255,p): gdb.execute('set $eax=0',to_string=True); gdb.execute('set $pc=%#x'%(a+5),to_string=True); break
