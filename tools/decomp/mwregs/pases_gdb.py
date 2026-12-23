import gdb,struct,os,json
exec(open(os.environ['MWP_ROOT']+'/tools/decomp/mwregs/mwregs_gdb.py').read().split("gdb.execute('starti'")[0])
BR=[int(x,16) for x in os.environ['BR'].split(',')]
def code2():
    r=[];b=u32(BLOCKS);bi=0
    while b:
        h=rd(b,0x30);p=struct.unpack('<I',h[0x14:0x18])[0];bn,=struct.unpack('<I',h[0x1c:0x20]);r.append('B%d'%bn)
        while p:
            q=rd(p,0x2c);nx,=struct.unpack('<I',q[:4]);f1,f2=struct.unpack('<II',q[12:20]);al,=struct.unpack('<I',q[0x1c:0x20]);op,n=struct.unpack('<hh',q[0x28:0x2c])
            a=rd(p+0x2c,14*n) if n>0 else b'';s=[]
            for k in range(max(n,0)):
                o=a[14*k:14*k+14];kd,cl,ef,rg=struct.unpack('<BBHh',o[:6])
                if kd==0:s.append('%s%d%s'%({4:'r',3:'f'}.get(cl,'c%d_'%cl),rg,'=' if ef&2 else ''))
                elif kd==2:s.append('#%d'%struct.unpack('<i',o[2:6])[0])
                elif kd==4:
                    v,ob=struct.unpack('<iI',o[2:10]);s.append('&%s+%d'%(oname(ob),v))
                elif kd==6:s.append('L')
                else:s.append('k%d'%kd)
            r.append('  %-7s %s   {%x %x a%x}'%(opn(op),', '.join(s),f1,f2,al));p=nx
        b=struct.unpack('<I',h[:4])[0];bi+=1
    return r
gdb.execute('set displaced-stepping off');gdb.execute('starti',to_string=True)
for a in BR:gdb.execute('hbreak *%#x'%a,to_string=True)
n=0;OUTD=os.environ['MW_OUT']
while 1:
    try:gdb.execute('continue',to_string=True);pc=int(gdb.parse_and_eval('$rip'))
    except gdb.error:break
    if pc not in BR:continue
    f=u32(GFUNC)
    open(OUTD+'/names','a').write('%x %s\n'%(pc,oname(f)))
    if oname(f) not in NAME:continue
    if pc==0x656dc5:
        e=int(gdb.parse_and_eval('$rbx'))&0xffffffff;x=rd(e,0x90);hd=u32(e+0x10);h2=u32(e+0x14)
        g=lambda b:struct.unpack('<I',rd(b+0x1c,4))[0]
        open(OUTD+'/loops','a').write('%x flags %02x cnt %d f86 %d blk %d %d\n'%(pc,x[1],struct.unpack('<i',x[0x58:0x5c])[0],x[0x86],g(hd),g(h2)));continue
    sp=int(gdb.parse_and_eval('$rsp'))&0xffffffff
    st=' '.join('%x'%u32(sp+4*i) for i in range(6))
    open(OUTD+'/%03d_%x.txt'%(n,pc),'w').write(st+'\n'+'\n'.join(code2())+'\n');n+=1
