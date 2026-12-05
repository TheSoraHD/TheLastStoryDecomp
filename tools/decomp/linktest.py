#!/usr/bin/env python3
# linktest.py [-a] <unit...>: links a test main.elf/main.dol in /tmp with the given units taken from build/SLSP01/src
# instead of build/SLSP01/obj (the tree and the build are not touched) and groups the DOL bytes that differ from
# orig/ by symbol of symbols.txt. READY = only the pending functions differ. -a: when the link fails on undefined
# globals that our .o defines with another name at the same place, adds aliases for those names (aliaso.py).
# Run after a build. (enlazar4-20261205) MIT licence.
import sys,os,re,subprocess,struct,bisect,glob
R=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')); os.chdir(R)
units=[a for a in sys.argv[1:] if not a.startswith('-')]
tag=os.environ.get('LT','lt')
bn=open('build.ninja').read()
m=re.search(r'^build build/SLSP01/main\.elf: link \$\n(.*?)\| \$',bn,re.S|re.M)
objs=m.group(1).replace('$\n',' ').split()
for u in units:
    o='build/SLSP01/obj/%s.o'%u; s='build/SLSP01/src/%s.o'%u
    if o not in objs: print('NOOBJ',u); continue
    objs[objs.index(o)]=s
elf='/tmp/%s.elf'%tag; dol='/tmp/%s.dol'%tag
def link():
  open('/tmp/%s.rsp'%tag,'w').write('\n'.join(objs)+'\n')
  return subprocess.run(['timeout','40','build/tools/wibo',os.environ.get('MWLD', glob.glob('build/compilers/GC/1.3.2/mwldeppc.exe')[0] if glob.glob('build/compilers/GC/1.3.2/mwldeppc.exe') else '/home/claude/tls-build/build/compilers/GC/1.3.2/mwldeppc.exe'),'-fp','hardware','-nodefaults','-lcf','build/SLSP01/ldscript.lcf','-o',elf,'@/tmp/%s.rsp'%tag],capture_output=True,text=True)
r=link()
und=sorted(set(re.findall(r"undefined: '([^']+)'",r.stdout+r.stderr)))
if r.returncode not in (0,124) and und and '-a' in sys.argv:
    for u in units:
        a='/tmp/%s_%s.o'%(tag,u.replace('/','_')); rr=subprocess.run(['python3',os.path.join(R,'tools/decomp/aliaso.py'),u,a,','.join(und)],capture_output=True,text=True)
        al=[l.split()[1] for l in rr.stderr.split('\n') if l.startswith('alias')]
        if al: print('ALIASED',' '.join(al[:6])); objs[objs.index('build/SLSP01/src/%s.o'%u)]=a
    r=link()
if r.returncode==124: print('LINKTIMEOUT'); sys.exit(1)
if r.returncode:
    out=(r.stdout+r.stderr).split('### ')
    errs=[e.strip().replace('\n#  ','') for e in out if 'Error' in e[:40]]
    print('LINKFAIL',len(errs)); [print('  ',' '.join(e.split())[:220]) for e in errs[:12]]; sys.exit(1)
subprocess.run(['build/tools/dtk','elf2dol',elf,dol],check=True,capture_output=True)
a=open('orig/SLSP01/sys/main.dol','rb').read(); b=open(dol,'rb').read()
def segs(d):
    off=struct.unpack('>18I',d[0:72]); addr=struct.unpack('>18I',d[72:144]); sz=struct.unpack('>18I',d[144:216])
    return [(off[i],addr[i],sz[i]) for i in range(18) if sz[i]]
sa=segs(a); sb=segs(b)
syms=[]
for line in open('config/SLSP01/symbols.txt'):
    mm=re.match(r'(\S+) = \S+:0x([0-9A-F]+);.*?size:0x([0-9A-F]+)',line)
    if mm: syms.append((int(mm.group(2),16),int(mm.group(3),16),mm.group(1)))
syms.sort(); keys=[s[0] for s in syms]
def sym(ad):
    i=bisect.bisect_right(keys,ad)-1
    if i<0: return '?'
    s=syms[i]; return '%s+0x%x'%(s[2],ad-s[0])
if [(x[1],x[2]) for x in sa]!=[(x[1],x[2]) for x in sb]:
    print('SEGDIFF', [(hex(x[1]),hex(x[2])) for x in sa if x not in sb][:4], [(hex(x[1]),hex(x[2])) for x in sb if x not in sa][:4])
diffs=[]
for (oa,ad,sz),(ob,_,szb) in zip(sa,sb):
    n=min(sz,szb); x=a[oa:oa+n]; y=b[ob:ob+n]
    if x==y: continue
    i=0
    while i<n:
        if x[i]!=y[i]: diffs.append(ad+i)
        i+=1
print('DIFFBYTES',len(diffs))
# group by symbol
grp={}
for d in diffs:
    s=sym(d).split('+')[0]; grp.setdefault(s,[0,d]); grp[s][0]+=1
for s,(c,d) in sorted(grp.items(),key=lambda t:t[1][1])[:25]: print('  %08X %5d %s'%(d,c,s))
if len(grp)>25: print('  ... %d symbols'%len(grp))
