// ins: INSERTION frontier beam. Agents are processed in Smith-rank order; a state is an ORDERED list of path fragments
// (the final relative order of all processed agents is fixed). Agent x goes into one position: new fragment, append to the
// left neighbour's tail, prepend to the right neighbour's head, or join the two neighbours. Cost of processed agents is exact.
// Value-to-go: every interior gap needs >=1 future agent: H_gap = max(best single bridge - LAMBDA, independent ends - 2 PHI).
// Ignores windows/precedence (prototype).
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <numeric>
#include <vector>
using namespace std;
static double envd(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}
static const int MAXF=100;
struct Fr{short h,t;int O,P;};
struct St{double val,reg,sc;uint64_t hash;int nf,par;short pr,su;float gH[MAXF+2];Fr f[MAXF];};
struct Ch{float sc;int par;short g;unsigned char op;};
static inline uint64_t mix(uint64_t x){x^=x>>33;x*=0xff51afd7ed558ccdULL;x^=x>>33;x*=0xc4ceb9fe1a85ec53ULL;x^=x>>33;return x;}
static inline uint64_t fh(const Fr&f){return mix(((uint64_t)(unsigned short)f.h<<48)^((uint64_t)(unsigned short)f.t<<32)^(uint64_t)(unsigned)f.O);}
int main(){
 int n;double L0d,Bd;if(scanf("%d %lf %lf",&n,&L0d,&Bd)!=3)return 1;
 vector<double> q(n),o(n),pin(n),pout(n);double Q=0;
 for(int i=0;i<n;i++){if(scanf("%lf %lf %lf %lf",&q[i],&o[i],&pin[i],&pout[i])!=4)return 1;Q+=q[i];}
 vector<double> S((size_t)n*n),R((size_t)n*n);
 for(auto&x:S)if(scanf("%lf",&x)!=1)return 1;
 for(auto&x:R)if(scanf("%lf",&x)!=1)return 1;
 const int W=(int)envd("FW",1000),PRE=(int)envd("FPRE",3),BAND=(int)envd("FBAND",250),DW=(int)envd("FDW",100);
 const double KAP=envd("FKAP",1.0),PHI=envd("FPHI",0.45),LAMV=envd("FLAMV",0.85),KF=envd("FKF",1.0),RCUT=envd("FRCUT",60),FRONT=envd("FFRONT",1),SB=envd("FSB",1),EHW=envd("FEH",1);
 const int PASSES=(int)envd("FPASS",1),DBG=(int)envd("FDBG",0);
 vector<int> sm(n);iota(sm.begin(),sm.end(),0);
 stable_sort(sm.begin(),sm.end(),[&](int a,int b){return o[a]*pin[b]<o[b]*pin[a];});
 vector<double> oR(n),pR(n);for(int t=0;t<n;t++){oR[t]=o[sm[t]];pR[t]=pin[sm[t]];}
 vector<double> cO(n+1,0),cP(n+1,0);for(int t=0;t<n;t++){cO[t+1]=cO[t]+oR[t];cP[t+1]=cP[t]+pR[t];}
 double Gest=envd("FGEST",90.0)*(n-1);vector<int> bestOrder;double bestObj=-1e300;
 auto exactObj=[&](const vector<int>&ord){double G=0,E=0,C=0,T=L0d;for(int k=0;k<n;k++){int a=ord[k];C+=pin[a]*T+pout[a]*o[a];T+=o[a];if(k){G+=S[(size_t)ord[k-1]*n+a];E+=R[(size_t)ord[k-1]*n+a];}}return log(Q+G)-C/Bd-.002*E;};
 vector<int> orank;
 if(getenv("FORACLE")){FILE*f=fopen(getenv("FORACLE"),"r");vector<int> inv(n);for(int t=0;t<n;t++)inv[sm[t]]=t;int a;while(f&&fscanf(f,"%d",&a)==1)orank.push_back(inv[a-1]);if(f)fclose(f);if((int)orank.size()!=n)orank.clear();}
 const int OSEED=(int)envd("FOSEED",-1);
 for(int pass=0;pass<PASSES;pass++){
 const double alpha=1.0/max(1.0,Q+Gest),invB=1.0/Bd;
 vector<float> Wt((size_t)n*n),WtT((size_t)n*n);
 for(int a=0;a<n;a++)for(int b=0;b<n;b++){float w=(float)(alpha*S[(size_t)sm[a]*n+sm[b]]-.002*R[(size_t)sm[a]*n+sm[b]]);Wt[(size_t)a*n+b]=w;WtT[(size_t)b*n+a]=w;}
 // independent-end tables (as in fbm): best adjusted future link of an open tail / head
 const int D=min(BAND,n);vector<float> hO((size_t)n*(D+1)),hI((size_t)n*(D+1));
 {vector<double> a1(D+2),a2(D+2);double wsum=0;long long wc=0;
  for(int u=0;u<n;u++){
   for(int k=1;k<=D;k++){int v=u+k;if(v>=n){a1[k]=a2[k]=-1e9;continue;}
    double sf=0,sb=oR[v]*pR[u]-oR[u]*pR[v];
    for(int r=u+1;r<v;r++){double x=oR[r]*pR[u]-oR[u]*pR[r],y=oR[v]*pR[r]-oR[r]*pR[v];sf+=min(x,y);sb+=min(x,y);}
    a1[k]=Wt[(size_t)u*n+v]-KAP*sf/Bd;a2[k]=Wt[(size_t)v*n+u]-KAP*sb/Bd;if(k<=32){wsum+=a1[k];wc++;}}
   double m1=-1e9,m2=-1e9;
   for(int d=D;d>=0;d--){if(d+1<=D){m1=max(m1,a1[d+1]);m2=max(m2,a2[d+1]);}hO[(size_t)u*(D+1)+d]=(float)m1;hI[(size_t)u*(D+1)+d]=(float)m2;}}
  const double fl=wc?wsum/wc:0;
  for(size_t i=0;i<hO.size();i++){if(hO[i]<-1e8)hO[i]=(float)(fl-0.2*alpha*100);if(hI[i]<-1e8)hI[i]=(float)(fl-0.2*alpha*100);}}
 const double PHIv=PHI*alpha*100,LAMBDA=LAMV*alpha*100;
 auto HO=[&](int u,int x)->double{int d=x-u;if(d>D)d=D;return hO[(size_t)u*(D+1)+d];};
 auto HI=[&](int u,int x)->double{int d=x-u;if(d>D)d=D;return hI[(size_t)u*(D+1)+d];};
 vector<float> ay(n),by(n),cy(n);int ylo=0,yhi=0; // per-level future candidate arrays, y in [ylo,yhi)
 auto setLevel=[&](int x){ylo=x+1;yhi=min(n,x+1+DW);for(int y=ylo;y<yhi;y++){ay[y]=(float)(oR[y]*invB);by[y]=(float)(pR[y]*invB);cy[y]=(float)(KF*(oR[y]*(cP[y]-cP[x+1])-pR[y]*(cO[y]-cO[x+1]))*invB);}};
 // gap values of a state at frontier x
 auto evalH=[&](St&t,int x)->double{
  const int F=t.nf;double sP=0,sO=0,tot=0;float sufP[MAXF+1],sufO[MAXF+1];sufP[F]=sufO[F]=0;
  for(int i=F-1;i>=0;i--){sP+=t.f[i].P;sO+=t.f[i].O;sufP[i]=(float)sP;sufO[i]=(float)sO;}
  const bool none=ylo>=yhi;
  for(int i=1;i<F;i++){const int tl=t.f[i-1].t,hd=t.f[i].h;float best=-1e30f,bo=-1e30f,bi=-1e30f;
   {const float*w1=Wt.data()+(size_t)tl*n,*w2=WtT.data()+(size_t)hd*n;const float SP=sufP[i],SO=sufO[i];
    for(int y=ylo;y<yhi;y++){const float c=ay[y]*SP-by[y]*SO+cy[y];const float a=w1[y]-c,b=w2[y]-c,v=w1[y]+w2[y]-c;if(v>best)best=v;if(a>bo)bo=a;if(b>bi)bi=b;}}
   double g=none?-1e6:max(SB>0?(double)best-LAMBDA:-1e30,(double)bo+bi-2*PHIv);t.gH[i]=(float)g;tot+=g;}
  {double g=0;if(FRONT>0&&!none&&F>0){const float*w2=WtT.data()+(size_t)t.f[0].h*n;const float SP=sufP[0],SO=sufO[0];float best=-1e30f;for(int y=ylo;y<yhi;y++){const float v=w2[y]-ay[y]*SP+by[y]*SO-cy[y];if(v>best)best=v;}g=max(0.0,(double)best-LAMBDA);}t.gH[0]=(float)g;tot+=g;}
  {double g=0;if(!none&&F>0){const float*w1=Wt.data()+(size_t)t.f[F-1].t*n;float best=-1e30f;for(int y=ylo;y<yhi;y++){const float v=w1[y]-cy[y];if(v>best)best=v;}g=EHW*((double)best-LAMBDA);}t.gH[F]=(float)g;tot+=g;}
  return tot;};
 vector<St> cur,nxt,tmp;cur.reserve(W);nxt.reserve(W);tmp.reserve((size_t)PRE*W+2);
 {St s;memset(&s,0,sizeof s);cur.push_back(s);}
 vector<int> hp((size_t)n*W);vector<short> hpr((size_t)n*W),hsu((size_t)n*W);
 vector<Ch> ch;vector<int> ord2;
 int hb=10;while((1<<hb)<8*W*PRE)hb++;vector<uint64_t> hk((size_t)1<<hb);vector<int> hs((size_t)1<<hb,-1);
 double sufO[MAXF+2],sufP[MAXF+2];long long nch=0,nmat=0;
 for(int x=0;x<n;x++){
  ch.clear();const double ox=oR[x],px=pR[x];const int rem=n-1-x;const double rcut=RCUT*alpha*Bd;
  const double hox=HO(x,x),hix=HI(x,x);
  for(int pi=0;pi<(int)cur.size();pi++){const St&s=cur[pi];const int F=s.nf;
   sufO[F]=sufP[F]=0;for(int i=F-1;i>=0;i--){sufO[i]=sufO[i+1]+s.f[i].O;sufP[i]=sufP[i+1]+s.f[i].P;}
   const double base=s.sc;
   for(int g=F;g>=0;g--){const double ri=ox*sufP[g]-px*sufO[g];if(ri>rcut&&g<F)break;const double b2=base-invB*ri;
    if(F<MAXF&&F<=rem)ch.push_back(Ch{(float)(b2+hox+hix-2*PHIv),pi,(short)g,0});
    if(F-1<=rem){
     if(g>=1){const int t=s.f[g-1].t;ch.push_back(Ch{(float)(b2+Wt[(size_t)t*n+x]+hox-HO(t,x)),pi,(short)g,1});}
     if(g<F){const int h=s.f[g].h;ch.push_back(Ch{(float)(b2+Wt[(size_t)x*n+h]+hix-HI(h,x)),pi,(short)g,2});}}
    if(g>=1&&g<F){const int t=s.f[g-1].t,h=s.f[g].h;ch.push_back(Ch{(float)(b2+Wt[(size_t)t*n+x]+Wt[(size_t)x*n+h]-s.gH[g]),pi,(short)g,3});}
   }
  }
  if(ch.empty()){fprintf(stderr,"dead at %d\n",x);return 2;}
  nch+=ch.size();
  const int want=min((int)ch.size(),PRE*W);
  if((int)ch.size()>want)nth_element(ch.begin(),ch.begin()+want,ch.end(),[](const Ch&a,const Ch&b){return a.sc>b.sc;});
  sort(ch.begin(),ch.begin()+want,[](const Ch&a,const Ch&b){return a.sc>b.sc;});
  setLevel(x);tmp.clear();
  for(int c=0;c<want;c++){const Ch&k=ch[c];const St&s=cur[k.par];const int g=k.g,F=s.nf;
   tmp.emplace_back();St&t=tmp.back();t.par=k.par;t.val=s.val;
   double sO=0,sP=0;for(int i=g;i<F;i++){sO+=s.f[i].O;sP+=s.f[i].P;}
   t.reg=s.reg+ox*sP-px*sO;int pr=-1,su=-1;
   if(k.op==0){memcpy(t.f,s.f,sizeof(Fr)*g);t.f[g]=Fr{(short)x,(short)x,(int)ox,(int)px};memcpy(t.f+g+1,s.f+g,sizeof(Fr)*(F-g));t.nf=F+1;}
   else if(k.op==1){memcpy(t.f,s.f,sizeof(Fr)*F);t.nf=F;Fr&f=t.f[g-1];pr=f.t;t.val+=Wt[(size_t)f.t*n+x];f.t=(short)x;f.O+=(int)ox;f.P+=(int)px;}
   else if(k.op==2){memcpy(t.f,s.f,sizeof(Fr)*F);t.nf=F;Fr&f=t.f[g];su=f.h;t.val+=Wt[(size_t)x*n+f.h];f.h=(short)x;f.O+=(int)ox;f.P+=(int)px;}
   else{memcpy(t.f,s.f,sizeof(Fr)*g);const Fr&a=s.f[g-1],&b=s.f[g];pr=a.t;su=b.h;t.val+=Wt[(size_t)a.t*n+x]+Wt[(size_t)x*n+b.h];
    t.f[g-1]=Fr{a.h,b.t,(int)(a.O+ox+b.O),(int)(a.P+px+b.P)};memcpy(t.f+g,s.f+g+1,sizeof(Fr)*(F-g-1));t.nf=F-1;}
   t.pr=(short)pr;t.su=(short)su;
   uint64_t h=1469598103934665603ULL;for(int i=0;i<t.nf;i++)h=h*1099511628211ULL+fh(t.f[i]);h=mix(h);t.hash=h;
   {size_t slot=h>>(64-hb);bool dup=false;
    while(hs[slot]==x){if(hk[slot]==h){dup=true;break;}slot=(slot+1)&(((size_t)1<<hb)-1);}
    if(dup){tmp.pop_back();continue;}hs[slot]=x;hk[slot]=h;}
   nmat++;t.sc=t.val-invB*t.reg+evalH(t,x);
  }
  ord2.resize(tmp.size());iota(ord2.begin(),ord2.end(),0);sort(ord2.begin(),ord2.end(),[&](int a,int b){return tmp[a].sc>tmp[b].sc;});
  nxt.clear();
  for(int c=0;c<(int)ord2.size()&&(int)nxt.size()<W;c++){const St&t=tmp[ord2[c]];
   const int idx=(int)nxt.size();hp[(size_t)x*W+idx]=t.par;hpr[(size_t)x*W+idx]=t.pr;hsu[(size_t)x*W+idx]=t.su;nxt.push_back(t);}
  cur.swap(nxt);
  if(!orank.empty()&&(x==OSEED||x%10==9||x==n-1||getenv("FORALL"))){
   St t;memset(&t,0,sizeof t);double T=0,cost=0,smc=0;
   for(int k=0;k<n;k++){int a=orank[k];if(a>x)continue;cost+=pR[a]*T;T+=oR[a];}
   T=0;for(int a=0;a<=x;a++){smc+=pR[a]*T;T+=oR[a];}
   for(int k=0;k<n;){if(orank[k]>x){k++;continue;}int j=k;double O=0,P=0;while(j<n&&orank[j]<=x){int a=orank[j];O+=oR[a];P+=pR[a];if(j>k)t.val+=Wt[(size_t)orank[j-1]*n+a];j++;}t.f[t.nf++]=Fr{(short)orank[k],(short)orank[j-1],(int)O,(int)P};k=j;}
   t.reg=cost-smc;const double oh=evalH(t,x);t.sc=t.val-invB*t.reg+oh;
   const St&b=cur[0];const St&w=cur.back();int rank=0;for(auto&z:cur)if(z.sc>t.sc)rank++;
   fprintf(stderr,"OR x %3d rank %4d/%d  osc-best %7.1f osc-cut %7.1f | nf %2d vs %2d | val %7.1f regret %7.1f H %7.1f (oracle minus best, S-units)\n",x,rank,(int)cur.size(),(t.sc-b.sc)/alpha,(t.sc-w.sc)/alpha,t.nf,b.nf,(t.val-b.val)/alpha,-invB*(t.reg-b.reg)/alpha,(oh-(b.sc-b.val+invB*b.reg))/alpha);
   if(x==OSEED){vector<int> opos(n);for(int k=0;k<n;k++)opos[orank[k]]=k;
    for(int y=0;y<=x;y++){int k=opos[y];int pr=(k>0&&orank[k-1]<y)?orank[k-1]:-1,su=(k+1<n&&orank[k+1]<y)?orank[k+1]:-1;hp[(size_t)y*W]=0;hpr[(size_t)y*W]=(short)pr;hsu[(size_t)y*W]=(short)su;}
    cur.clear();cur.push_back(t);fprintf(stderr,"seeded oracle state at level %d nf %d\n",x,t.nf);}
  }
  if(DBG&&(x%25==24||x==n-1)){const St&b=cur[0];int mx=0;double av=0;for(auto&z:cur){mx=max(mx,z.nf);av+=z.nf;}
   fprintf(stderr,"x %d states %d nf0 %d nfavg %.1f nfmax %d regret0/B %.4f links %d val/link %.2f | children %lld materialised %lld\n",x,(int)cur.size(),b.nf,av/cur.size(),mx,b.reg/Bd,x+1-b.nf,(x+1-b.nf)?b.val/alpha/(x+1-b.nf):0.,nch,nmat);}
 }
 int bi=-1;double bv=-1e300;vector<int> bord;
 for(int i=0;i<(int)cur.size();i++){if(cur[i].nf!=1)continue;
  vector<short> nx(n,-1);vector<char> hasPred(n,0);int idx=i;
  for(int x=n-1;x>=0;x--){int pr=hpr[(size_t)x*W+idx],su=hsu[(size_t)x*W+idx];if(pr>=0){nx[pr]=(short)x;hasPred[x]=1;}if(su>=0){nx[x]=(short)su;hasPred[su]=1;}idx=hp[(size_t)x*W+idx];}
  int st=-1;for(int a=0;a<n;a++)if(!hasPred[a]){st=a;break;}
  vector<int> ord;for(int a=st;a>=0&&(int)ord.size()<=n;a=nx[a])ord.push_back(sm[a]);
  if((int)ord.size()!=n)continue;double v=exactObj(ord);if(v>bv){bv=v;bi=i;bord=ord;}}
 if(bi<0){fprintf(stderr,"no complete state\n");return 3;}
 {double G=0;for(int k=1;k<n;k++)G+=S[(size_t)bord[k-1]*n+bord[k]];Gest=G;}
 fprintf(stderr,"pass %d obj %.6f score %.4f\n",pass,bv,100*exp(bv)/(Q+100.0*(n-1)));
 if(bv>bestObj){bestObj=bv;bestOrder=bord;}
 }
 for(int k=0;k<n;k++)printf("%d%c",bestOrder[k]+1,k+1<n?' ':'\n');
 return 0;
}
