# script de gdb: vuelca el reparto de registros de MWCC Wii/1.3 para una funcion. Lo lanza mwregs.py
import gdb,struct,json,os
NAME=set(os.environ['MW_FUNC'].split(','));OUT=os.environ['MW_OUT']
PRE,POST,ASM=0x5b9b10,0x5b9947,0x5a1970
CLASS,GRAPH,USED,NREAL,GFUNC,BLOCKS,OPINFO=0x7994b2,0x77814c,0x77d568,0x775a1c,0x777000,0x776edc,0x6f3b9a
for c in('set pagination off','set confirm off','set follow-fork-mode child','set detach-on-fork on','set print inferior-events off'):gdb.execute(c)
I=gdb.selected_inferior
rd=lambda a,n:bytes(I().read_memory(a,n));u32=lambda a:struct.unpack('<I',rd(a,4))[0]
def cstr(a):
    b=b''
    while len(b)<200:
        c=rd(a+len(b),1)
        if c==b'\0':break
        b+=c
    return b.decode('latin1')
def oname(o):
    try:return cstr(u32(o+12)+10)
    except Exception:return '?'
OP={}
def opn(o):
    if o not in OP:
        try:OP[o]=cstr(u32(OPINFO+o*0x16)).lower()
        except Exception:OP[o]='op%d'%o
    return OP[o]
def code():
    r=[];b=u32(BLOCKS);bi=0
    while b:
        h=rd(b,0x30);p=struct.unpack('<I',h[0x14:0x18])[0]
        while p:
            q=rd(p,0x2c);nx,=struct.unpack('<I',q[:4]);fl,=struct.unpack('<I',q[12:16]);op,n=struct.unpack('<hh',q[0x28:0x2c])
            a=rd(p+0x2c,14*n) if n>0 else b'';args=[]
            for k in range(max(n,0)):
                kd,cl,ef,rg=struct.unpack('<BBHh',a[14*k:14*k+6]);args.append([kd,cl,ef,rg])
            r.append([p,opn(op),bi,args,fl]);p=nx
        b=struct.unpack('<I',h[:4])[0];bi+=1
    return r
gdb.execute('starti',to_string=True)
for a in(PRE,POST,ASM):gdb.execute('hbreak *%#x'%a,to_string=True)
res=[];cur=None
while 1:
    try:gdb.execute('continue',to_string=True);pc=int(gdb.parse_and_eval('$rip'))
    except gdb.error:break
    if pc not in(PRE,POST,ASM):continue
    f=u32(GFUNC)
    nm=oname(f)
    if nm not in NAME:continue
    if pc==PRE:
        cl=rd(CLASS,1)[0]
        if cl not in(3,4):continue
        if cur is None or cur['f']!=f:cur=dict(f=f,name=nm,passes=[],final=None);res.append(cur)
        g=u32(GRAPH);n=u32(USED+4*cl);raw=rd(g,32*n);N=[]
        for k in range(n):
            nx,ob,ins,cost,rg,col,fl,deg,x,y,adj=struct.unpack('<IIIihhHhhhI',raw[32*k:32*k+32])
            ne=[];e=adj;c=0
            while e and c<5000:
                d=rd(e,16);n1,n2,a,b=struct.unpack('<IIhh',d[4:16])
                if rg<b:ne.append(b);e=n1
                else:ne.append(a);e=n2
                c+=1
            N.append(dict(reg=rg,obj=oname(ob) if ob else '',cost=cost,color=col,flags=fl,adj=ne))
        order=[];e=struct.unpack('<I',rd(int(gdb.parse_and_eval('$rsp'))&0xffffffff,8)[4:])[0]
        while e and len(order)<=n:order.append(struct.unpack('<h',rd(e+16,2))[0]);e=u32(e)
        cur['passes'].append(dict(cls=cl,nodes=N,order=order,code=code(),colors=None,state=list(rd(0x774ae0+32*cl,32))))
    elif pc==POST and cur and cur['f']==f and cur['passes'] and cur['passes'][-1]['colors'] is None and rd(CLASS,1)[0] in(3,4):
        p=cur['passes'][-1];g=u32(GRAPH);raw=rd(g,32*len(p['nodes']))
        p['colors']=[struct.unpack('<h',raw[32*k+18:32*k+20])[0] for k in range(len(p['nodes']))]
        p['spilled']=[k for k in range(len(p['nodes'])) if raw[32*k+20]&1]
    elif pc==ASM and cur and cur['f']==f and cur['final'] is None:cur['final']=code()
json.dump(res,open(OUT,'w'))
