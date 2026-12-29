// orden.cpp: planificador (dos pasadas) + reparto de FPR de MWCC Wii/1.3 para UN bloque sin saltos, contra el original. g++ -O3 orden.cpp
// DIRG=<dir> con spec.txt ("S nombre" y por linea: clave tipo operando operando direccion; tipos l lfs, s stfs, m fmuls, + fadds, - fsubs, d fdivs,
// r frsp, c copia fmr que se funde, b salto final) y tgt.txt (orden del original: clave registro, -1 si no define). s2 es la clave que acaba en f1.
//   orden e              evalua el orden P="..." (sin P, el del fichero) con los nombres N="..." (numero bajo, el primero el menor)
//   orden f semilla n it busca el orden de sentencias con los registros del original impuestos
//   orden n semilla n it busca que valores llevan nombre. FIXC: constantes vivas en todo el bloque; OPEN: primer salvado abierto
// (causas12 qEST: KPADMplsMath 0x8065AFB0 y, con otra version a medida, 0x8065B320 y DrawHelper 0x80061E2C)
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <random>
#include <cmath>
#include <ctime>
using namespace std;
typedef vector<int> VI;
// claves
map<string,int> ID;vector<string>NM;int id(const string&s){auto i=ID.find(s);if(i!=ID.end())return i->second;int n=NM.size();ID[s]=n;NM.push_back(s);return n;}
struct Op{int key;char t;int s[2];int a;}; // t: l lfs, d fdivs, m fmuls, + fadds, - fsubs, s stfs, r fmr ; a: direccion (0 nada; 1.. ) clase
struct Stm{string n;vector<Op>o;};vector<Stm>SP;int FIXC=3,OPEN=28;VI PFX;
struct Pr{VI p;VI v;};vector<vector<vector<Op>>>VR;
bool okp(const Pr&s){static char h[256];memset(h,0,256);for(int q:s.p){for(auto&o:SP[q].o){for(int j=0;j<2;j++)if(o.s[j]>=0&&!h[o.s[j]])return 0;h[o.key]=1;}}return s.p[0]==0&&s.p.back()==(int)SP.size()-1;}
void gen(const Pr&s,vector<Op>&I){I.clear();static char h[256];memset(h,0,256);for(int q:s.p)for(auto&o:(s.v.empty()?SP[q].o:VR[q][s.v[q]]))if(!h[o.key]){h[o.key]=1;I.push_back(o);}}
int lat(char t){return t=='l'||t=='s'?2:t=='d'?17:t=='b'?0:3;}
int ordn(char t){return t=='l'?3:t=='s'?1:t=='b'?0:2;} int ORD_D=2,ORD_R=2;
struct G{int n;vector<pair<int,int>>su[160];int np[160],path[160],mx;};
void edge(G&g,const vector<Op>&I,int a,int b,int w){if(w&&I[b].t=='s'&&I[a].t!='s'&&I[b].s[0]==I[a].key)w--;for(auto&p:g.su[a])if(p.first==b){if(p.second<w){p.second=w;g.path[a]=max(g.path[a],w+g.path[b]);}return;}g.su[a].push_back({b,w});g.np[b]++;g.path[a]=max(g.path[a],w+g.path[b]);}
bool memd(const Op&a,const Op&b){return a.a&&a.a==b.a&&(a.t=='s'||b.t=='s');}
// reg: registro fisico por clave, o null
void build(G&g,const vector<Op>&I,const int*reg){int n=I.size();g.n=n;static VI us[256],df[256];static VI usk,dfk;for(auto&v:us)v.clear();for(auto&v:df)v.clear();
 for(int i=0;i<n;i++){g.su[i].clear();g.np[i]=0;}
 auto R=[&](int k){return reg?reg[k]:k;};
 for(int i=n-1;i>=0;i--){const Op&o=I[i];int L=lat(o.t);g.path[i]=L;if(o.t!='s'&&o.t!='b'){int r=R(o.key);for(int b:us[r])edge(g,I,i,b,L);for(int b:df[r])edge(g,I,i,b,0);}
  int u[2],k=0;for(int j=0;j<2;j++)if(o.s[j]>=0)u[k++]=R(o.s[j]);for(int j=0;j<k;j++)for(int b:df[u[j]])edge(g,I,i,b,0);
  if(o.t!='s'&&o.t!='b')df[R(o.key)].push_back(i);for(int j=0;j<k;j++)us[u[j]].push_back(i);
  if(o.a)for(int b=i+1;b<n;b++)if(memd(o,I[b]))edge(g,I,i,b,L);if(g.su[i].empty()&&i!=n-1)edge(g,I,i,n-1,0);}
 g.mx=0;for(int i=0;i<n;i++)g.mx=max(g.mx,g.path[i]);}
void sched(G&g,const vector<Op>&I,vector<Op>&O,bool ord){int n=I.size();static int np[160],early[160];memcpy(np,g.np,n*4);memset(early,0,n*4);VI todo(n);for(int i=0;i<n;i++)todo[i]=i;O.clear();
 int u[9],ur[9]={};for(int&x:u)x=-1;int q[8],qd[8],qn=0,cyc=0;
 while(!todo.empty()){for(int z=0;z<2;z++){int b=-1,bf=0,bi=0;if(qn<6)for(size_t i=0;i<todo.size();i++){int m=todo[i];if(np[m]||early[m]>cyc)continue;char t=I[m].t;int k=t=='b'?0:t=='l'||t=='s'?3:5;if(u[k]>=0)continue;if(t=='s'&&u[4]>=0&&I[u[4]].t=='s')continue;
     int fr=0;for(auto&p:g.su[m])fr+=np[p.first]==1;if(b<0){b=m;bf=fr;bi=i;continue;}
     bool Aa=g.mx-g.path[b]<=cyc,Bb=g.mx-g.path[m]<=cyc;if(Aa&&!Bb)continue;
     if((Bb&&!Aa)||fr>bf||(fr==bf&&(g.path[m]>g.path[b]||(ord&&g.path[m]==g.path[b]&&ordn(t)<ordn(I[b].t))))){b=m;bf=fr;bi=i;}}
   if(b<0)break;for(auto&p:g.su[b]){np[p.first]--;early[p.first]=max(early[p.first],cyc+p.second);}
   int k=I[b].t=='b'?0:I[b].t=='l'||I[b].t=='s'?3:5;u[k]=b;ur[k]=I[b].t=='d'?17:I[b].t=='b'?0:1;q[qn]=b;qd[qn++]=0;todo.erase(todo.begin()+bi);O.push_back(I[b]);}
  for(int k=0;k<9;k++)if(u[k]>=0&&ur[k])ur[k]--;
  int r=0;while(r<2&&r<qn&&qd[r])r++;for(int i=r;i<qn;i++)q[i-r]=q[i],qd[i-r]=qd[i];qn-=r;
  auto done=[&](int k){if(u[k]>=0&&!ur[k]){for(int i=0;i<qn;i++)if(q[i]==u[k])qd[i]=1;u[k]=-1;}};
  done(4);done(7);if(u[5]>=0&&I[u[5]].t=='d')done(5);
  auto mv=[&](int a,int b){if(u[a]>=0&&!ur[a]&&u[b]<0){u[b]=u[a];ur[b]=1;u[a]=-1;}};mv(6,7);mv(5,6);mv(3,4);cyc++;}}
int CO[256],WANT[256];VI TGT;VI NMD;vector<char>NMI;int S2=-1;
void color(const vector<Op>&I,const vector<Op>&O){int n=O.size();static int pos[256],last[256];for(int i=0;i<256;i++)pos[i]=last[i]=-1,CO[i]=-1;
 for(int i=0;i<n;i++){if(O[i].t!='s'&&O[i].t!='b'){pos[O[i].key]=i;last[O[i].key]=max(last[O[i].key],i);}for(int j=0;j<2;j++)if(O[i].s[j]>=0)last[O[i].s[j]]=i;}
 last[S2]=n;static VI t;t.assign(1,S2);for(int k:NMD)if(NMI[k]&&k!=S2)t.push_back(k);for(auto&o:I)if(o.t!='s'&&o.t!='b'&&!NMI[o.key]&&o.key!=S2)t.push_back(o.key);
 int m=t.size();static bool ad[200][200];for(int i=0;i<m;i++)for(int j=0;j<m;j++)ad[i][j]=i!=j&&pos[t[j]]<last[t[i]]&&pos[t[i]]<last[t[j]];
 static int c0[200];VI st;vector<char>rem(m,0),dn(m,0);for(int i=0;i<m;i++){c0[i]=FIXC;for(int j=0;j<m;j++)c0[i]+=ad[i][j];}CO[S2]=1;dn[0]=1;rem[0]=1;
 for(int rd=0;rd<9&&(int)st.size()<m-1;rd++){for(int i=1;i<m;i++)if(!rem[i]&&c0[i]<32){rem[i]=1;st.push_back(i);for(int j=0;j<m;j++)if(ad[i][j])c0[j]--;}if(rd==0)for(int i=0;i<m;i++)c0[i]-=FIXC;}
 int extra=0;for(int z=st.size()-1;z>=0;z--){int i=st[z],k=t[i];unsigned q=0xd0000000u;for(int j=0;j<m;j++)if(dn[j]&&ad[i][j])q|=1u<<CO[t[j]];
  int c=-1;for(int r=0;r<14;r++)if(!(q>>r&1)){c=r;break;}if(c<0)for(int r=OPEN-extra;r<32;r++)if(!(q>>r&1)){c=r;break;}if(c<0)c=OPEN-(++extra);CO[k]=c;dn[i]=1;}}
int EC,EO,EM;
double eval(const Pr&s,bool force){static vector<Op>I,O,R;static G g;gen(s,I);build(g,I,0);sched(g,I,O,1);{vector<Op>q;for(auto&o:O)if(o.t!='c')q.push_back(o);O=q;q.clear();for(auto&o:I)if(o.t!='c')q.push_back(o);I=q;}color(I,O);EC=0;for(auto&o:I)if(o.t!='s'&&o.t!='b')EC+=CO[o.key]!=WANT[o.key];
 EO=0;static int pos[256],last[256];if(force){memset(pos,-1,sizeof pos);memset(last,-1,sizeof last);for(int i=0;i<(int)O.size();i++){if(O[i].t!='s'&&O[i].t!='b')pos[O[i].key]=last[O[i].key]=i;for(int j=0;j<2;j++)if(O[i].s[j]>=0)last[O[i].s[j]]=i;}last[S2]=O.size();
  for(int a=0;a<(int)NM.size();a++)if(WANT[a]>=0&&last[a]>=0)for(int b=0;b<a;b++)if(WANT[b]==WANT[a]&&last[b]>=0&&pos[b]<last[a]&&pos[a]<last[b])EO+=2;}
 build(g,O,force?WANT:CO);sched(g,O,R,0);if(getenv("RR")){for(auto&o:R)printf("%s ",NM[o.key].c_str());puts("");}
 static int tp[256];for(size_t i=0;i<TGT.size();i++)tp[TGT[i]]=i;EM=0;double w=0;for(size_t i=0;i<R.size();i++){int d=abs((int)i-tp[R[i].key]);EM+=d>0;w+=min(d,12)/4.0;}return EO+w;}
int main(int c,char**v){string dir=getenv("DIRG")?getenv("DIRG"):"/tmp/g";FILE*f=fopen((dir+"/spec.txt").c_str(),"r");char b1[64],b2[8],b3[64],b4[64];char ln[256];while(fgets(ln,256,f)){int ad;if(ln[0]=='S'&&ln[1]==' '){sscanf(ln,"S %s",b1);SP.push_back({b1,{}});}else{sscanf(ln,"%s %s %s %s %d",b1,b2,b3,b4,&ad);Op o;o.key=id(b1);o.t=b2[0];o.s[0]=b3[0]=='-'?-1:id(b3);o.s[1]=b4[0]=='-'?-1:id(b4);o.a=ad;SP.back().o.push_back(o);}}fclose(f);
 for(int&i:WANT)i=-1;f=fopen((dir+"/tgt.txt").c_str(),"r");int r;while(fscanf(f,"%s %d",b1,&r)==2){int k=id(b1);TGT.push_back(k);WANT[k]=r;}S2=id("s2");if(getenv("FIXC"))FIXC=atoi(getenv("FIXC"));if(getenv("OPEN"))OPEN=atoi(getenv("OPEN"));
 int NS=SP.size();Pr s;map<string,int>sn;for(int i=0;i<NS;i++)sn[SP[i].n]=i;if(getenv("P")){char*p=strdup(getenv("P"));for(char*q=strtok(p," ");q;q=strtok(0," "))s.p.push_back(sn[q]);}else for(int i=0;i<NS;i++)s.p.push_back(i);
 for(auto&S:SP){vector<vector<Op>>R{S.o};if(S.n[0]=='c'){ // variantes: productos al reves; cargas al reves
   auto spl=[&](const vector<Op>&o){int m=0;for(int i=0;i<(int)o.size();i++)if(o[i].t=='m'){m=i;break;}vector<Op>a(o.begin(),o.begin()+m+1),b(o.begin()+m+1,o.end()-2),z(o.end()-2,o.end());b.insert(b.end(),a.begin(),a.end());b.insert(b.end(),z.begin(),z.end());return b;};
   R.push_back(spl(S.o));for(int k=0;k<2;k++){auto o=R[k];for(int i=0;i+1<(int)o.size();i++)if(o[i].t=='l'&&o[i+1].t=='l'){swap(o[i],o[i+1]);i++;}R.push_back(o);}
   vector<Op>al;for(auto&x:S.o)if(x.t=='l')al.push_back(x);for(auto&x:S.o)if(x.t!='l')al.push_back(x);R.push_back(al);}
  else if(S.n=="sq"){auto o=S.o;rotate(o.begin(),o.begin()+1,o.begin()+4);R.push_back(o);auto o2=S.o;swap(o2[0],o2[1]);swap(o2[1],o2[2]);R.push_back(o2);}VR.push_back(R);}
 if(!getenv("NV"))s.v.assign(SP.size(),0);
 VI ks;for(auto&S:SP)for(auto&o:S.o)if(o.t!='s'&&o.t!='b'&&o.t!='c'&&find(ks.begin(),ks.end(),o.key)==ks.end())ks.push_back(o.key);NMD=ks;NMI.assign(NM.size(),0);NMI[id("inv")]=1;
 if(getenv("N")){NMD.clear();char*p=strdup(getenv("N"));for(char*q=strtok(p," ");q;q=strtok(0," ")){NMD.push_back(id(q));NMI[id(q)]=1;}}
 auto show=[&](const Pr&s){for(int q:s.p)printf("%s%s ",SP[q].n.c_str(),s.v.empty()||!s.v[q]?"":("/"+to_string(s.v[q])).c_str());puts("");fflush(stdout);};
 if(v[1][0]=='e'){eval(s,0);printf("col %d mov %d\n",EC,EM);vector<Op>I,O;static G g;gen(s,I);build(g,I,0);sched(g,I,O,1);{vector<Op>q;for(auto&o:O)if(o.t!='c')q.push_back(o);O=q;q.clear();for(auto&o:I)if(o.t!='c')q.push_back(o);I=q;}color(I,O);for(auto&o:O)if(o.t!='s'&&o.t!='b')printf("%s:%d(%d) ",NM[o.key].c_str(),CO[o.key],WANT[o.key]);puts("");for(auto&o:O)printf("%s ",NM[o.key].c_str());puts("");eval(s,1);printf("forzado %d mov %d\n",EO,EM);return 0;}
 mt19937 g(atoi(v[2]));auto U=[&]{return g()/4294967296.0;};double best=1e9;int runs=atoi(v[3]),N=atoi(v[4]);
 if(v[1][0]=='f'){for(int run=0;run<runs;run++){Pr a=s;for(int i=0;i<(int)(g()%40);i++){Pr q=a;swap(q.p[g()%NS],q.p[g()%NS]);if(okp(q))a=q;}double e=eval(a,1);
   for(int it=0;it<N&&e>0;it++){Pr q=a;int x=g()%NS,y=g()%NS;if(!a.v.empty()&&g()%3==0)q.v[x]=g()%VR[x].size();else if(g()%2)swap(q.p[x],q.p[y]);else{int z=q.p[x];q.p.erase(q.p.begin()+x);q.p.insert(q.p.begin()+y,z);}if(!okp(q))continue;double h=eval(q,1);if(h<=e||U()<exp((e-h)/(2.0*(1-it/(double)N)+0.2))){a=q;e=h;}}
   if(e<best||e==0){best=min(best,e);eval(a,1);printf("%.1f conf %d mov %d: ",e,EO,EM);show(a);}}return 0;}
 if(v[1][0]=='n'){vector<Op>I,O;static G gg;gen(s,I);build(gg,I,0);sched(gg,I,O,1);{vector<Op>q;for(auto&o:O)if(o.t!='c')q.push_back(o);O=q;q.clear();for(auto&o:I)if(o.t!='c')q.push_back(o);I=q;}for(int run=0;run<runs;run++){NMD=ks;shuffle(NMD.begin(),NMD.end(),g);for(int k:ks)NMI[k]=g()%3==0;
   auto cost=[&](){color(I,O);EC=0;for(int k:ks)EC+=CO[k]!=WANT[k];int c=0;for(int k:ks)c+=NMI[k];return EC+0.1*c;};double e=cost();
   for(int it=0;it<N;it++){int a=g()%ks.size(),b=g()%ks.size(),m=g()%3;auto s1=NMI;auto s2=NMD;if(m==0)NMI[ks[a]]^=1;else if(m==1)swap(NMI[ks[a]],NMI[ks[b]]);else{int x=NMD[a];NMD.erase(NMD.begin()+a);NMD.insert(NMD.begin()+b,x);}
    double h=cost();if(h<=e||U()<exp((e-h)/(1.5*(1-it/(double)N)+0.05)))e=h;else{NMI=s1;NMD=s2;}}
   cost();if(e<best+0.35){best=min(best,e);printf("%.1f col %d:",e,EC);for(int k:NMD)if(NMI[k])printf(" %s",NM[k].c_str());puts("");fflush(stdout);}}return 0;}
}
