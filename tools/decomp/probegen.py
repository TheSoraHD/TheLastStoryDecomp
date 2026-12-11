#!/usr/bin/env python3
"""probegen.py <repo> <unit> <symbol> <out> <kind>: variants file for var.py that probe the forms found in
casi100-20261211 on the statements of one function. Kinds:
  mref     a member written through MemberRef_unk(obj, &Class::m) (= named accessor returning T&)
  mof      a member read on the right of `x = obj->m` through MemberOf_unk(obj, &Class::m) (= const& accessor)
  vassign  VecAssign_unk(dst, expr): source in a local, source as const&, destination as a reference, plain =
  castloc  `((T*)e)->` read through a pointer local declared just before
  argof    a member of this passed whole as an argument through MemberOf_unk(this, &Class::m)
  cref     a member lvalue argument through CRef_unk(...) (identity const&: same code as a const& local)
  vlocal   a Vector3 member assigned from an expression through a local first
A winning probe is then written in a natural form (named accessor, const& local, local copy) and checked again.
Run: tools/decomp/probesweep.sh <copy> <kind> <list> <log>. MIT licence.
"""
import re,sys
repo,unit,sym,out,kind=sys.argv[1:6]
src=open('%s/src/%s.cpp'%(repo,unit),errors='ignore').read().split('\n')
meth=sym.split('__')[0]
cls=None
mm=re.match(r'\w+?__(\d+)(\w+)',sym)
if mm: n=int(mm.group(1)); cls=mm.group(2)[:n]
mq=re.match(r'\w+?__Q(\d)(.*)',sym)
if mq:
    k=int(mq.group(1)); s=mq.group(2); parts=[]
    for _ in range(k):
        d=re.match(r'(\d+)',s); n=int(d.group(1)); parts.append(s[len(d.group(1)):len(d.group(1))+n]); s=s[len(d.group(1))+n:]
    cls="::".join(parts)
start=None
if cls:
    short=cls.split('::')[-1]
    for i,l in enumerate(src):
        if re.match(r'^[\w:<>\*& ]*\b%s::%s\('%(re.escape(short),re.escape(meth)),l) and l.rstrip().endswith('{'):
            start=i;break
else:
    for i,l in enumerate(src):
        if re.match(r'^[\w:<>\*&" ]*\b%s\('%re.escape(meth),l) and l.rstrip().endswith('{'):
            start=i;break
if start is None: sys.exit("no body")
end=start
for j in range(start+1,len(src)):
    if src[j].startswith('}'): end=j;break

if kind == 'mref':
    if not cls: sys.exit('no class')
    globs={'atn::RenderManager::instance_':'atn::RenderManager'}
    for l in src:
        g=re.match(r'^extern\s+(?:"C"\s+)?([\w:]+)\s*\*\s*(lbl_\w+);',l)
        if g: globs[g.group(2)]=g.group(1)
    pat_this=re.compile(r'^(\s+)(?:this->)?(m\w+) = (.+);$')
    pat_ptr=re.compile(r'^(\s+)([\w:]+)->(m\w+) = (.+);$')
    vs=[]
    for i in range(start+1,end):
        l=src[i]
        a=pat_this.match(l); b=pat_ptr.match(l)
        if a and '.' not in a.group(2):
            new="%sMemberRef_unk(this, &%s::%s) = %s;"%(a.group(1),cls,a.group(2),a.group(3))
        elif b and b.group(2) in globs:
            new="%sMemberRef_unk(%s, &%s::%s) = %s;"%(b.group(1),b.group(2),globs[b.group(2)],b.group(3),b.group(4))
        else: continue
        rhs=(a.group(3) if a and '.' not in a.group(2) else b.group(4))
        if not re.match(r'^\*?[A-Za-z_][\w.\[\]>:-]*$',rhs) or re.match(r'^(0|NULL|true|false)$',rhs): continue
        ctx=src[i-1]+"\n"+l
        if "\n".join(src).count(ctx)!=1: continue
        vs.append(src[i-1]+"\n"+l+"\n===\n"+src[i-1]+"\n"+new)
    hdr_line=None
    for i,l in enumerate(src):
        if l.startswith('#include'): hdr_line=i
    H="template <class O, class C, class T> inline T& MemberRef_unk(O* o, T C::*m) { return o->*m; }"
    inc=src[hdr_line]
    vs=[v+"\n+++\n"+inc+"\n===\n"+inc+"\n"+H for v in vs[:8]]
    open(out,'w').write("\n%%%\n".join(vs))
    print(len(vs))

elif kind == 'mof':
    if not cls: sys.exit('no class')
    globs={'atn::RenderManager::instance_':'atn::RenderManager'}
    for l in src:
        g=re.match(r'^extern\s+(?:"C"\s+)?([\w:]+)\s*\*\s*(lbl_\w+);',l)
        if g: globs[g.group(2)]=g.group(1)
    pat_this=re.compile(r'^(\s+)(.+?) = (?:this->)?(m\w+);$')
    pat_ptr=re.compile(r'^(\s+)(.+?) = ([\w:]+)->(m\w+);$')
    vs=[]
    for i in range(start+1,end):
        l=src[i]
        a=pat_this.match(l); b=pat_ptr.match(l)
        if b and b.group(3) in globs:
            lhs=b.group(2); new="%s%s = MemberOf_unk(%s, &%s::%s);"%(b.group(1),lhs,b.group(3),globs[b.group(3)],b.group(4))
        elif a:
            lhs=a.group(2); new="%s%s = MemberOf_unk(this, &%s::%s);"%(a.group(1),lhs,cls,a.group(3))
        else: continue
        if not re.match(r'^((const )?[\w:<>]+ \w+|[\w.>\[\]-]+)$',lhs): continue
        if lhs.split()[0] in ('int','float','bool','char','short','unsigned','double'): continue
        ctx=src[i-1]+"\n"+l
        if "\n".join(src).count(ctx)!=1: continue
        vs.append(src[i-1]+"\n"+l+"\n===\n"+src[i-1]+"\n"+new)
    hdr_line=None
    for i,l in enumerate(src):
        if l.startswith('#include'): hdr_line=i
    H="template <class O, class C, class T> inline const T& MemberOf_unk(const O* o, T C::*m) { return o->*m; }"
    inc=src[hdr_line]
    vs=[v+"\n+++\n"+inc+"\n===\n"+inc+"\n"+H for v in vs[:8]]
    open(out,'w').write("\n%%%\n".join(vs))
    print(len(vs))

elif kind == 'vassign':
    pat=re.compile(r'^(\s+)atn::VecAssign_unk\(([^,]+), (.+)\);$')
    vs=[]
    for i in range(start+1,end):
        m=pat.match(src[i])
        if not m: continue
        ind,dst,ex=m.groups()
        ctx=src[i-1]+"\n"+src[i]
        if "\n".join(src).count(ctx)!=1: continue
        for new in ["%satn::Vector3 tmp_unk = %s;\n%satn::VecAssign_unk(%s, tmp_unk);"%(ind,ex,ind,dst),
                    "%sconst atn::Vector3& src_unk = %s;\n%satn::VecAssign_unk(%s, src_unk);"%(ind,ex,ind,dst),
                    "%satn::Vector3& dst_unk = %s;\n%satn::VecAssign_unk(dst_unk, %s);"%(ind,dst,ind,ex),
                    "%s%s = %s;"%(ind,dst,ex)]:
            vs.append(ctx+"\n===\n"+src[i-1]+"\n"+new)
    open(out,'w').write("\n%%%\n".join(vs[:16]))
    print(len(vs[:16]))

elif kind == 'castloc':
    pat=re.compile(r'\(\((?:const )?([\w:]+)\s*\*\)\s*([\w>\[\].()-]+?)\)->')
    vs=[]
    for i in range(start+1,end):
        l=src[i]
        for m in pat.finditer(l):
            T,e=m.group(1),m.group(2)
            if e.count('(')!=e.count(')'): continue
            ind=re.match(r'^(\s*)',l).group(1)
            if l.strip().startswith(('if','for','while','}','else','return')) and not l.strip().startswith('return'): continue
            new=ind+"%s* p_unk = (%s*)%s;\n"%(T,T,e)+l.replace(m.group(0),"p_unk->")
            ctx=src[i-1]+"\n"+l
            if "\n".join(src).count(ctx)!=1: continue
            vs.append(ctx+"\n===\n"+src[i-1]+"\n"+new)
            break
    open(out,'w').write("\n%%%\n".join(vs[:10]))
    print(len(vs[:10]))

elif kind == 'argof':
    if not cls: sys.exit("no class")
    pat=re.compile(r'([(,] ?)(?:this->)?(m[0-9A-Z]\w*)(?=[,)])')
    vs=[]
    for i in range(start+1,end):
        l=src[i]
        for m in pat.finditer(l):
            new=l[:m.start()]+m.group(1)+"MemberOf_unk(this, &%s::%s)"%(cls,m.group(2))+l[m.end():]
            ctx=src[i-1]+"\n"+l
            if "\n".join(src).count(ctx)!=1: break
            vs.append(ctx+"\n===\n"+src[i-1]+"\n"+new)
    hdr=max(i for i,l in enumerate(src) if l.startswith('#include'))
    inc=src[hdr]
    H="template <class O, class C, class T> inline const T& MemberOf_unk(const O* o, T C::*m) { return o->*m; }"
    vs=[v+"\n+++\n"+inc+"\n===\n"+inc+"\n"+H for v in vs[:10]]
    open(out,'w').write("\n%%%\n".join(vs))
    print(len(vs))

elif kind == 'cref':
    pat=re.compile(r'([(,] ?)((?:[A-Za-z_]\w*(?:->|\.))*m[0-9A-Z]\w*(?:\.m[0-9A-Z]\w*)*)(?=[,)])')
    vs=[]
    for i in range(start+1,end):
        l=src[i]
        if l.strip().startswith('//'): continue
        for m in pat.finditer(l):
            e=m.group(2)
            new=l[:m.start()]+m.group(1)+"CRef_unk(%s)"%e+l[m.end():]
            ctx=src[i-1]+"\n"+l
            if "\n".join(src).count(ctx)!=1: break
            vs.append(ctx+"\n===\n"+src[i-1]+"\n"+new)
    hdr=max(i for i,l in enumerate(src) if l.startswith('#include'))
    inc=src[hdr]
    H="template <class T> inline const T& CRef_unk(const T& v) { return v; }"
    vs=[v+"\n+++\n"+inc+"\n===\n"+inc+"\n"+H for v in vs[:10]]
    open(out,'w').write("\n%%%\n".join(vs))
    print(len(vs))

elif kind == 'vlocal':
    V=set(re.findall(r'atn::Vector3 (m\w+);', open('%s/include/game/CharaTask.h'%repo).read()+open('%s/src/%s.cpp'%(repo,unit),errors='ignore').read()+''.join(open(f,errors='ignore').read() for f in __import__('glob').glob('%s/include/**/*.h'%repo, recursive=True))))
    pat=re.compile(r'^(\s+)((?:[\w]+(?:->|\.))*(?:this->)?(m\w+)) = (.+);$')
    vs=[]
    for i in range(start+1,end):
        l=src[i]; m=pat.match(l)
        if not m: continue
        ind,lhs,name,rhs=m.groups()
        if name not in V: continue
        if re.match(r'^\*?[A-Za-z_][\w.>\[\]-]*$',rhs): continue
        ctx=src[i-1]+"\n"+l
        if "\n".join(src).count(ctx)!=1: continue
        vs.append(ctx+"\n===\n"+src[i-1]+"\n%satn::Vector3 tmp_unk = %s;\n%s%s = tmp_unk;"%(ind,rhs,ind,lhs))
    open(out,'w').write("\n%%%\n".join(vs[:10]))
    print(len(vs[:10]))

else:
    sys.exit('unknown kind')
