from ta import *
import random,collections,pickle
def nr(l): return re.sub(r'(REL24:\w+?)__.*',r'\1',str(l))
X[:]=[nr(l) for l in X]
FS=ST[ST.index('    Node* Find_unk(const float& key) {'):ST.index('    // inferred: tree::insert_one')]
L2=MV[MV.index('    int i = 0;\n    if (i < count) {'):MV.index('    unsigned int num = points.mSize;')]
EN='    Node* End_unk() { return (Node*)&mRoot; }\n'
r=random.Random(int(sys.argv[1])); c=r.choice
def one():
    d={}
    p=[]
    ef=['End_unk()','End_unk()','E2_unk()','(Node*)&mRoot','end']
    kind=c([0,0,1,1,2])   # 0 = Find sin cambios
    if kind:
        e1=c(ef[:4]); e2=c(ef); e3=c(ef)
        a='        Node* end = %s;\n'%c(ef[:4]) if 'end' in (e2,e3) else ''
        dn=['        Node* node = mRoot;\n','        Node* result = %s;\n'%e1]
        if r.random()<.5: dn.reverse()
        cp=c(['result == %s','%s == result'])%e2
        t=c(['        if (%s || Less_unk(key, result->mValue.first)) {\n            return %s;\n        }\n        return result;\n'%(cp,e3),'        if (%s || Less_unk(key, result->mValue.first)) {\n            result = %s;\n        }\n        return result;\n'%(cp,e3),'        if (!(%s) && !Less_unk(key, result->mValue.first)) {\n            return result;\n        }\n        return %s;\n'%(cp,e3)])
        w='''        while (node != 0) {
            if (!Less_unk(node->mValue.first, key)) {
                result = node;
                node = node->mLeft;
            } else {
                node = node->mRight;
            }
        }
'''
        p.append((FS,'    Node* Find_unk(%s) {\n'%c(['const float& key','const float& key','float key'])+a+''.join(dn)+w+t+'    }\n'))
        if kind==2: # solo para points
            p[-1]=(FS,FS+p[-1][1].replace('Find_unk(','Find2_unk('))
    p.append((EN,EN+'    Node* E2_unk() { Node* e = (Node*)&mRoot; return e; }\n    const Node* E3_unk() const { return (const Node*)&mRoot; }\n    struct NI { Node* n; NI(Node* q) : n(q) {} bool operator!=(const NI& o) const { return n != o.n; } };\n    NI E4_unk() { return NI((Node*)&mRoot); }\n    static int Rn_unk(int n) { return rand() % n; }\n    static float Rr_unk() { return (rand() % 1001) / 1000.0f; }\n    static float Rl_unk() { int r = rand() % 1001; return r / 1000.0f; }\n    static void Jt_unk(float& t) { t += 0.001f * ((rand() % 1001) / 1000.0f); }\n'))
    fn='points.Find2_unk(t)' if kind==2 else 'points.Find_unk(t)'
    en=c(['points.End_unk()','points.E2_unk()','points.E3_unk()','(TeamDistNode_unk*)&points.mRoot','points.E4_unk().n','E0'])
    pre=''; e0=en=='E0'; en='e0' if e0 else en
    x=r.random()
    if x<.25: pre='                TeamDistNode_unk* f = %s;\n'%fn; cd='f != %s'%en
    elif x<.35 and not e0: cd='TeamDistMap_unk::NI(%s) != points.E4_unk()'%fn
    else: cd=c(['%s != %s','%s != %s'][:1])%(fn,en) if r.random()<.75 else '%s != %s'%(en,fn)
    j=c(['t += 0.001f * ((rand() % 1001) / 1000.0f);','t += 0.001f * ((rand() % 1001) / 1000.0f);','t += 0.001f * (TeamDistMap_unk::Rn_unk(1001) / 1000.0f);','t += 0.001f * TeamDistMap_unk::Rr_unk();','t += 0.001f * TeamDistMap_unk::Rl_unk();','TeamDistMap_unk::Jt_unk(t);','int r = rand() % 1001;\n t += 0.001f * (r / 1000.0f);','float r = (rand() % 1001) / 1000.0f;\n t += 0.001f * r;','t = t + 0.001f * ((rand() % 1001) / 1000.0f);'])
    pt=c(['list->mPoints[i]','list->mPoints[i]','pt','(*pt)','q'])
    dcl={'pt':'P* pt = list->mPoints[i];\n','(*pt)':'P* const* pt = &list->mPoints[i];\n','q':'P* const& q = list->mPoints[i];\n'}.get(pt,'')
    pt2=c([pt,pt,'list->mPoints[i]'])
    e0a='TeamDistNode_unk* e0 = %s;\n'%c(['points.End_unk()','points.E2_unk()'])
    wh=r.random()
    b='%s            float len = PSVECSquareMag(&axis);\n            float t = -PSVECDotProduct(&axis, &(line.mStart - %s->mPos)) / len;\n%s%s            if (%s) {\n %s\n}\n            points.Insert_unk(TeamDistPair_unk(t, %s));\n'%(dcl,pt,e0a if e0 and wh<.5 else '',pre,cd,j,pt2)
    lp=c(['for (int i = 0; i < count; i++) {\n%s}\n','int i = 0; if (i < count) { for (; i < count; i++) {\n%s} }\n','int i = 0; if (i < count) { for (; i < count; i++) {\n%s} }\n','int i = 0; if (i < count) { do {\n%s i++; } while (i < count); }\n','int i = 0; while (i < count) {\n%s i++; }\n','if (count > 0) { for (int i = 0; i < count; i++) {\n%s} }\n'])%b
    p.append((L2,(e0a if e0 and wh>=.5 else '')+lp))
    return p
if __name__=='__main__':
    t0=time.time(); seen=set(); Q=[]; n=0
    while time.time()-t0<float(sys.argv[2]):
        vs=[one() for _ in range(16)]; vs=[v for v in vs if str(v) not in seen]; seen.update(map(str,vs)); n+=len(vs)
        for v,(e,rr,y) in zip(vs,ev(vs,8)):
            if e==999: Q.append((9999,'ERR',v,y)); continue
            y=[nr(l) for l in y]; a,b=C.norm(X,1,1),C.norm(y,1,1); Q.append((C.cnt(a,b)*8+C.cnt(X,y),'; '.join(info(y)),v,''))
    Q.sort(key=lambda q:q[0]); print(n,'err',sum(q[0]==9999 for q in Q)); 
    k=collections.Counter((q[0],q[1]) for q in Q); print([x for x in sorted(k.items())][:12])
    for q in Q[:3]: print(q[0],q[1]); [print('   ',b) for a,b in q[2] if a!=EN]
    e=[q for q in Q if q[0]==9999][:1]; print(e[0][3][-200:] if e else '')
    pickle.dump(Q,open('/tmp/juguete/ta2_%s.pkl'%sys.argv[1],'wb'))
