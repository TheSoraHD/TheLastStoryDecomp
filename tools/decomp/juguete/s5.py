import sys,itertools; sys.argv=['x','1','0']; exec(open('/tmp/juguete/s1.py').read())
V=[]
SW='switch (@) { case 1: bgm->d4(0x6C,1.0f,0,1,0); break; case 3: bgm->d4(0x6B,1.0f,0,1,0); break; }'
for s in ['B* s = bt;','B* s = B1();','B* s = B0();','PB s(bt);']:
 for ca,pa in itertools.product(['Cu2(&*s)','s->c','Cu(B0())','Cu2(bt)','B1()->C()','Cu(&*s)'],['Pr(B0())','B1()->P()','Pr2(&*s)','s->p','bt->p','Pr2(B0())']):
  for ct,pt in [('int cur = %s;','const int& prv = %s;'),('PI cur(%s);','const int& prv = %s;'),('int cur = %s;','int prv = %s;'),('PI cur(%s);','PI prv(%s);'),('const int& cur = %s;','int prv = %s;'),('const int& cur = %s;','const int& prv = %s;')]:
   for o in (0,1):
    for cd in ['Ne(cur,prv)','cur != prv','Ne(prv,cur)']:
     for u in ['Pl(cur);',SW.replace('@','cur'),'Pl(%s);'%ca]:
      a=ct%ca; b=pt%pa; V.append(('bt',s+(a+b if o==0 else b+a)+' if (%s) { %s }'%(cd,u)))
random.seed(int(3)); random.shuffle(V); print(len(V)); B={}; t0=time.time(); n=0
for k in range(0,len(V),60):
    if time.time()-t0>150: break
    for x,L in zip(V[k:k+60],comp(V[k:k+60])):
        n+=1; B.setdefault((sum(p!=q for p,q in zip(T,L)) if L[0]!='ERR' else 99,'; '.join(L[2:9])),[]).append(x)
print(n)
for k in sorted(B)[:7]: print(k,len(B[k])); [print('   ',x[1][:260]) for x in B[k][:2]]
