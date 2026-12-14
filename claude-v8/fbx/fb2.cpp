// fbm: FRONTIER (fragment-merging) beam, prototype. Agents are processed in Smith-rank order;
// each new agent starts a fragment, extends a fragment tail/head, or joins two fragments.
// Cost = exact composite-Smith lower bound of the fragment set. Ignores windows/precedence.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <numeric>
#include <vector>
#include <ctime>
using namespace std;
typedef long long ll;
static double envd(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}
static const int MAXF=80;
struct Fr{short h,t;int O,P;};
struct St{double val,cst,Hs,sc;uint64_t hash;int nf,par;short pr,su;Fr f[MAXF];};
struct Ch{float sc;int par;short i,j;unsigned char op;};
static inline uint64_t mix(uint64_t x){x^=x>>33;x*=0xff51afd7ed558ccdULL;x^=x>>33;x*=0xc4ceb9fe1a85ec53ULL;x^=x>>33;return x;}
static inline uint64_t fh(const Fr&f){return mix(((uint64_t)(unsigned short)f.h<<48)^((uint64_t)(unsigned short)f.t<<32)^(uint64_t)(unsigned)f.O);}
int main(){
 int n;double L0d,Bd;if(scanf("%d %lf %lf",&n,&L0d,&Bd)!=3)return 1;
 vector<double> q(n),o(n),pin(n),pout(n);double Q=0;
 for(int i=0;i<n;i++){if(scanf("%lf %lf %lf %lf",&q[i],&o[i],&pin[i],&pout[i])!=4)return 1;Q+=q[i];}
 vector<double> S((size_t)n*n),R((size_t)n*n);
 for(auto&x:S)if(scanf("%lf",&x)!=1)return 1;
 for(auto&x:R)if(scanf("%lf",&x)!=1)return 1;
 const int W=(int)envd("FW",2000),KT=(int)envd("FKT",6),KH=(int)envd("FKH",6),BAND=(int)envd("FBAND",200);
 const double HT=envd("FHT",0.8),LAM=envd("FLAM",1.0),KAP=envd("FKAP",1.0),STALE=envd("FSTALE",0.2),PHI=envd("FPHI",0.0),BR=envd("FBR",1.0);const int BM=(int)envd("FBM",12),PRE=(int)envd("FPRE",3);
 const double STR=envd("FSTR",0);const int PASSES=(int)envd("FPASS",2),PR=(int)envd("FPR",0);
 vector<int> sm(n);iota(sm.begin(),sm.end(),0);
 stable_sort(sm.begin(),sm.end(),[&](int a,int b){return o[a]*pin[b]<o[b]*pin[a];});
 vector<double> oR(n),pR(n);for(int t=0;t<n;t++){oR[t]=o[sm[t]];pR[t]=pin[sm[t]];}
 vector<double> cO(n+1,0),cP(n+1,0);for(int t=0;t<n;t++){cO[t+1]=cO[t]+oR[t];cP[t+1]=cP[t]+pR[t];}
 double Gest=envd("FGEST",85.0)*(n-1);vector<int> bestOrder;double bestObj=-1e300;
 auto exactObj=[&](const vector<int>&ord){double G=0,E=0,C=0,T=L0d;for(int k=0;k<n;k++){int a=ord[k];C+=pin[a]*T+pout[a]*o[a];T+=o[a];if(k){G+=S[(size_t)ord[k-1]*n+a];E+=R[(size_t)ord[k-1]*n+a];}}return log(Q+G)-C/Bd-.002*E;};
 vector<int> orank; // oracle order as ranks
 if(getenv("FORACLE")){FILE*f=fopen(getenv("FORACLE"),"r");vector<int> inv(n);for(int t=0;t<n;t++)inv[sm[t]]=t;int a;while(f&&fscanf(f,"%d",&a)==1)orank.push_back(inv[a-1]);if(f)fclose(f);if((int)orank.size()!=n)orank.clear();}
 for(int pass=0;pass<PASSES;pass++){
 const double alpha=1.0/max(1.0,Q+Gest),invB=LAM/Bd;
 vector<float> Wt((size_t)n*n);
 for(int a=0;a<n;a++)for(int b=0;b<n;b++)Wt[(size_t)a*n+b]=(float)(alpha*S[(size_t)sm[a]*n+sm[b]]-.002*R[(size_t)sm[a]*n+sm[b]]);

 // adjusted link values A[i][j] for link i->j (rank indices), banded |i-j|<=D
 const int D=BAND;vector<float> hO((size_t)n*(D+1)),hI((size_t)n*(D+1));
 const float NEG=-1e9f;vector<float> A((size_t)n*n,NEG);double wsum=0;long long wc=0;
 for(int u=0;u<n;u++)for(int k=1;k<=D&&u+k<n;k++){int v=u+k;
   double sf=0,sb=oR[v]*pR[u]-oR[u]*pR[v];
   for(int r=u+1;r<v;r++){double x=oR[r]*pR[u]-oR[u]*pR[r],y=oR[v]*pR[r]-oR[r]*pR[v];sf+=min(x,y);sb+=min(x,y);}
   A[(size_t)u*n+v]=(float)(Wt[(size_t)u*n+v]-KAP*sf/Bd);A[(size_t)v*n+u]=(float)(Wt[(size_t)v*n+u]-KAP*sb/Bd);if(k<=32){wsum+=A[(size_t)u*n+v];wc++;}}
 const double fl=wc?wsum/wc:0;
 // prices: PR=0 none; 1 static global AP duals; 2 per-level future-only AP duals
 // U[y] = price of y's out-slot (row), V[y] = price of y's in-slot (column); U_i+V_j>=A[i][j]
 vector<float> PU,PV; // per level x (states that processed ranks<=x): PU[x*n+y], y>x
 if(PR>0){
  const double BIGC=1.0; // cost of a forbidden pair (objective units; a link is ~0.0025)
  auto C=[&](int i,int j)->double{float a=A[(size_t)i*n+j];return a<=NEG/2?BIGC:-(double)a;};
  vector<double> u(n+1,0),v(n+1,0),minv(n+1);vector<int> p(n+1,-1),way(n+1);vector<char> used(n+1);
  PU.assign((size_t)n*n,0);PV.assign((size_t)n*n,0);
  if(PR==1){
   for(int i=0;i<n;i++){p[n]=i;int j0=n;fill(minv.begin(),minv.end(),1e18);fill(used.begin(),used.end(),0);
    do{used[j0]=1;int i0=p[j0],j1=-1;double delta=1e18;
     for(int j=0;j<n;j++)if(!used[j]){double cur=C(i0,j)-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}if(minv[j]<delta){delta=minv[j];j1=j;}}
     for(int j=0;j<=n;j++){if(used[j]){u[p[j]]+=delta;v[j]-=delta;}else minv[j]-=delta;}
     j0=j1;}while(p[j0]!=-1);
    do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0!=n);}
   for(int x=0;x<n;x++)for(int y=0;y<n;y++){PU[(size_t)x*n+y]=(float)(-u[y]);PV[(size_t)x*n+y]=(float)(-v[y]);}
  }else{
   for(int x=n-1;x>=0;x--){
    // snapshot for level x: future set {y>x}
    for(int y=x+1;y<n;y++){PU[(size_t)x*n+y]=(float)(-u[y]);PV[(size_t)x*n+y]=(float)(-v[y]);}
    // add column x and row x
    {double m=1e18;for(int i=x+1;i<n;i++)m=min(m,C(i,x)-u[i]);v[x]=(x+1<n)?m:0;u[x]=0;p[x]=-1;}
    p[n]=x;int j0=n;for(int j=x;j<=n;j++){minv[j]=1e18;used[j]=0;}
    do{used[j0]=1;int i0=p[j0],j1=-1;double delta=1e18;
     for(int j=x;j<n;j++)if(!used[j]){double cur=C(i0,j)-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}if(minv[j]<delta){delta=minv[j];j1=j;}}
     for(int j=x;j<=n;j++){if(used[j]){u[p[j]]+=delta;v[j]-=delta;}else minv[j]-=delta;}
     j0=j1;}while(p[j0]!=-1);
    do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0!=n);
   }
  }
  // centre the gauge per level (cosmetic)
  for(int x=0;x<n;x++){double su=0,sv=0;int c=0;for(int y=x+1;y<n;y++){su+=PU[(size_t)x*n+y];sv+=PV[(size_t)x*n+y];c++;}if(c){double g=(su-sv)/(2*c);for(int y=x+1;y<n;y++){PU[(size_t)x*n+y]-=(float)g;PV[(size_t)x*n+y]+=(float)g;}}}
 }
 for(int u=0;u<n;u++)for(int d=0;d<=D;d++){const int x=u+d;double m1=-1e9,m2=-1e9;
   if(x<n)for(int v=x+1;v<=u+D&&v<n;v++){double pv=PR?PV[(size_t)x*n+v]:0,pu=PR?PU[(size_t)x*n+v]:0;m1=max(m1,(double)A[(size_t)u*n+v]-pv);m2=max(m2,(double)A[(size_t)v*n+u]-pu);}
   if(m1<-1e8)m1=(PR?fl*0.5:fl)-STALE*alpha*100;if(m2<-1e8)m2=(PR?fl*0.5:fl)-STALE*alpha*100;
   hO[(size_t)u*(D+1)+d]=(float)m1;hI[(size_t)u*(D+1)+d]=(float)m2;}
 if(pass==PASSES-1&&getenv("FDUMPA")){FILE*f=fopen(getenv("FDUMPA"),"wb");int hd[2]={n,D};double al=alpha;fwrite(hd,4,2,f);fwrite(&al,8,1,f);fwrite(A.data(),4,A.size(),f);fclose(f);if(getenv("FEXIT"))return 0;}
 if(getenv("FLOAD")){FILE*f=fopen(getenv("FLOAD"),"rb");int hd[2];if(!f||fread(hd,4,2,f)!=2||hd[0]!=n||hd[1]!=D){fprintf(stderr,"bad FLOAD\n");return 4;}if(fread(hO.data(),4,hO.size(),f)!=hO.size()||fread(hI.data(),4,hI.size(),f)!=hI.size())return 4;fclose(f);}
 if(pass==PASSES-1&&getenv("FDUMP")){FILE*f=fopen(getenv("FDUMP"),"wb");int hd[2]={n,D};fwrite(hd,4,2,f);fwrite(hO.data(),4,hO.size(),f);fwrite(hI.data(),4,hI.size(),f);fclose(f);}
 {const double AGE=envd("FAGE",0);if(AGE!=0)for(int u=0;u<n;u++)for(int d=0;d<=D;d++){hO[(size_t)u*(D+1)+d]+=(float)(AGE*alpha*d/max(1e-9,HT));hI[(size_t)u*(D+1)+d]+=(float)(AGE*alpha*d/max(1e-9,HT));}}
 for(auto&v:hO)v-=(float)(PHI*alpha*100/max(1e-9,HT));for(auto&v:hI)v-=(float)(PHI*alpha*100/max(1e-9,HT));
 auto HO=[&](int u,int x)->double{int d=x-u;if(d>D)d=D;return hO[(size_t)u*(D+1)+d];};
 auto HI=[&](int u,int x)->double{int d=x-u;if(d>D)d=D;return hI[(size_t)u*(D+1)+d];};
 vector<St> cur,nxt;cur.reserve(W);nxt.reserve(W);
 {St s;memset(&s,0,sizeof s);cur.push_back(s);}
 vector<int> hp((size_t)n*W);vector<short> hpr((size_t)n*W),hsu((size_t)n*W);
 vector<Ch> ch;vector<int> sel,ord2;vector<St> tmp;
 int hb=10;while((1<<hb)<8*W*PRE)hb++;vector<uint64_t> hk((size_t)1<<hb);vector<int> hv((size_t)1<<hb),hs((size_t)1<<hb,-1);
 double preO[MAXF+1],sufP[MAXF+2];int tl[MAXF],hl[MAXF];
 for(int x=0;x<n;x++){
  ch.clear();const double ox=oR[x],px=pR[x];const int rem=n-1-x;
  for(int pi=0;pi<(int)cur.size();pi++){const St&s=cur[pi];const int F=s.nf;
   preO[0]=0;for(int i=0;i<F;i++)preO[i+1]=preO[i]+s.f[i].O;sufP[F]=0;for(int i=F-1;i>=0;i--)sufP[i]=sufP[i+1]+s.f[i].P;
   double Hp=0;for(int i=0;i<F;i++)Hp+=HO(s.f[i].t,x)+HI(s.f[i].h,x);
   const double base=s.val-invB*s.cst;
   // position of a new composite (O,P) among the original sorted list
   auto posOf=[&](double O,double P){int lo=0,hi=F;while(lo<hi){int m=(lo+hi)>>1;if((double)s.f[m].O*P<O*(double)s.f[m].P)lo=m+1;else hi=m;}return lo;};
   // a) singleton
   if(F<MAXF&&F<=rem){double dc=px*preO[F];ch.push_back(Ch{(float)(base-invB*dc+HT*(Hp+HO(x,x)+HI(x,x))),pi,-1,-1,0});}
   // candidate tails / heads
   int nt=0,nh=0;
   {float bt[16],bh[16];
    for(int i=0;i<F;i++){float v=Wt[(size_t)s.f[i].t*n+x];int k=nt;if(k<KT){nt++;}else if(v<=bt[KT-1])k=-1;else k=KT-1;if(k>=0){while(k>0&&bt[k-1]<v){bt[k]=bt[k-1];tl[k]=tl[k-1];k--;}bt[k]=v;tl[k]=i;}
     float w=Wt[(size_t)x*n+s.f[i].h];k=nh;if(k<KH){nh++;}else if(w<=bh[KH-1])k=-1;else k=KH-1;if(k>=0){while(k>0&&bh[k-1]<w){bh[k]=bh[k-1];hl[k]=hl[k-1];k--;}bh[k]=w;hl[k]=i;}}}
   if(F-1<=rem){
   // b) append to tail of i
   for(int a=0;a<nt;a++){const int i=tl[a];const Fr&f=s.f[i];const double O2=f.O+ox,P2=f.P+px;
    double dc=px*f.O; // internal
    dc-=f.O*sufP[i+1]+f.P*preO[i];
    int q=posOf(O2,P2);double bO=preO[q]-(i<q?f.O:0),aP=sufP[q]-(i>=q?f.P:0);dc+=bO*P2+O2*aP;
    ch.push_back(Ch{(float)(base+Wt[(size_t)f.t*n+x]-invB*dc+HT*(Hp-HO(f.t,x)+HO(x,x))),pi,(short)i,-1,1});}
   // c) prepend to head of j
   for(int b=0;b<nh;b++){const int j=hl[b];const Fr&f=s.f[j];const double O2=f.O+ox,P2=f.P+px;
    double dc=ox*f.P;dc-=f.O*sufP[j+1]+f.P*preO[j];
    int q=posOf(O2,P2);double bO=preO[q]-(j<q?f.O:0),aP=sufP[q]-(j>=q?f.P:0);dc+=bO*P2+O2*aP;
    ch.push_back(Ch{(float)(base+Wt[(size_t)x*n+f.h]-invB*dc+HT*(Hp-HI(f.h,x)+HI(x,x))),pi,-1,(short)j,2});}
   }
   // d) join i (tail) -> x -> j (head)
   for(int a=0;a<nt;a++)for(int b=0;b<nh;b++){const int i=tl[a],j=hl[b];if(i==j)continue;const Fr&f=s.f[i];const Fr&g=s.f[j];
    const double O2=f.O+ox+g.O,P2=f.P+px+g.P;
    double dc=px*f.O+(double)g.P*(f.O+ox);
    const int lo=min(i,j),hi=max(i,j);
    dc-=s.f[lo].O*sufP[lo+1]+s.f[lo].P*preO[lo]+s.f[hi].O*sufP[hi+1]+s.f[hi].P*preO[hi]-(double)s.f[lo].O*s.f[hi].P;
    int q=posOf(O2,P2);double bO=preO[q]-(i<q?f.O:0)-(j<q?g.O:0),aP=sufP[q]-(i>=q?f.P:0)-(j>=q?g.P:0);dc+=bO*P2+O2*aP;
    ch.push_back(Ch{(float)(base+Wt[(size_t)f.t*n+x]+Wt[(size_t)x*n+g.h]-invB*dc+HT*(Hp-HO(f.t,x)-HI(g.h,x))),pi,(short)i,(short)j,3});}
  }
  if(ch.empty()){fprintf(stderr,"dead at %d\n",x);return 2;}
  // preselect top PRE*W by cheap score, materialise, add bridge-cost estimate, dedupe, keep W
  const int want=min((int)ch.size(),PRE*W);
  if((int)ch.size()>want)nth_element(ch.begin(),ch.begin()+want,ch.end(),[](const Ch&a,const Ch&b){return a.sc>b.sc;});
  tmp.clear();
  for(int c=0;c<want;c++){const Ch&k=ch[c];const St&s=cur[k.par];
   tmp.emplace_back();St&t=tmp.back();t.nf=0;t.val=s.val;t.cst=s.cst;t.par=k.par;
   Fr nf;int pr=-1,su=-1;double dint=0;
   if(k.op==0){nf=Fr{(short)x,(short)x,(int)ox,(int)px};}
   else if(k.op==1){const Fr&f=s.f[k.i];nf=Fr{f.h,(short)x,(int)(f.O+ox),(int)(f.P+px)};pr=f.t;t.val+=Wt[(size_t)f.t*n+x];dint=px*f.O;}
   else if(k.op==2){const Fr&f=s.f[k.j];nf=Fr{(short)x,f.t,(int)(f.O+ox),(int)(f.P+px)};su=f.h;t.val+=Wt[(size_t)x*n+f.h];dint=ox*f.P;}
   else{const Fr&f=s.f[k.i];const Fr&g=s.f[k.j];nf=Fr{f.h,g.t,(int)(f.O+ox+g.O),(int)(f.P+px+g.P)};pr=f.t;su=g.h;t.val+=Wt[(size_t)f.t*n+x]+Wt[(size_t)x*n+g.h];dint=px*f.O+(double)g.P*(f.O+ox);}
   t.pr=(short)pr;t.su=(short)su;
   bool ins=false;uint64_t h=0;
   for(int i=0;i<s.nf;i++){if(i==k.i||i==k.j)continue;const Fr&f=s.f[i];if(!ins&&!((double)f.O*nf.P<(double)nf.O*f.P)){t.f[t.nf++]=nf;ins=true;}t.f[t.nf++]=f;}
   if(!ins)t.f[t.nf++]=nf;
   {double cr=0,so=0;for(int i=0;i<t.nf;i++){cr+=so*t.f[i].P;so+=t.f[i].O;h^=fh(t.f[i]);}
    double cr0=0;so=0;for(int i=0;i<s.nf;i++){cr0+=so*s.f[i].P;so+=s.f[i].O;}
    t.cst=s.cst+dint+(cr-cr0);}
   t.hash=h;
   // bridge estimate: every gap between consecutive fragments needs a future agent placed before all later fragments
   double br=0;if(BR>0&&x+1<n){double SP=0,SO=0;const int y1=min(n-1,x+BM);for(int kf=t.nf-1;kf>=1;kf--){SP+=t.f[kf].P;SO+=t.f[kf].O;double m=1e300;for(int y=x+1;y<=y1;y++){double c=oR[y]*SP-pR[y]*SO;if(c<m)m=c;}if(m>0)br+=m;}}
   t.sc=(double)k.sc-invB*BR*br;}
  ord2.resize(tmp.size());iota(ord2.begin(),ord2.end(),0);sort(ord2.begin(),ord2.end(),[&](int a,int b){return tmp[a].sc>tmp[b].sc;});
  nxt.clear();
  {int cnt[MAXF+2];memset(cnt,0,sizeof cnt);const int quota=STR>0?max(1,(int)(W/STR)):W;vector<int> skipped;
  for(int c=0;c<(int)ord2.size()&&(int)nxt.size()<W;c++){const St&t=tmp[ord2[c]];const uint64_t h=t.hash;
   size_t slot=h>>(64-hb);bool dup=false;
   while(hs[slot]==x){if(hk[slot]==h){dup=true;break;}slot=(slot+1)&(((size_t)1<<hb)-1);}
   if(dup)continue;hs[slot]=x;hk[slot]=h;
   if(cnt[t.nf]>=quota){skipped.push_back(ord2[c]);continue;}cnt[t.nf]++;
   const int idx=(int)nxt.size();hp[(size_t)x*W+idx]=t.par;hpr[(size_t)x*W+idx]=t.pr;hsu[(size_t)x*W+idx]=t.su;
   nxt.push_back(t);}
  for(int c=0;c<(int)skipped.size()&&(int)nxt.size()<W;c++){const St&t=tmp[skipped[c]];
   const int idx=(int)nxt.size();hp[(size_t)x*W+idx]=t.par;hpr[(size_t)x*W+idx]=t.pr;hsu[(size_t)x*W+idx]=t.su;nxt.push_back(t);}
  }
  cur.swap(nxt);
  if(!orank.empty()&&x==(int)envd("FOSEED",-1)){
   // replace the beam by the oracle state at this level; history slot 0 of levels<=x carries the oracle links
   vector<int> opos(n);for(int k=0;k<n;k++)opos[orank[k]]=k;
   for(int y=0;y<=x;y++){int k=opos[y];int pr=(k>0&&orank[k-1]<y)?orank[k-1]:-1,su=(k+1<n&&orank[k+1]<y)?orank[k+1]:-1;hp[(size_t)y*W]=0;hpr[(size_t)y*W]=(short)pr;hsu[(size_t)y*W]=(short)su;}
   St t;memset(&t,0,sizeof t);double ic=0;vector<Fr> fr;
   for(int k=0;k<n;){if(orank[k]>x){k++;continue;}int j=k;double O=0,P=0;while(j<n&&orank[j]<=x){int a=orank[j];ic+=pR[a]*O;O+=oR[a];P+=pR[a];if(j>k)t.val+=Wt[(size_t)orank[j-1]*n+a];j++;}fr.push_back(Fr{(short)orank[k],(short)orank[j-1],(int)O,(int)P});k=j;}
   stable_sort(fr.begin(),fr.end(),[](const Fr&a,const Fr&b){return (double)a.O*b.P<(double)b.O*a.P;});
   double cr=0,so=0;t.nf=(int)fr.size();for(int i=0;i<t.nf;i++){t.f[i]=fr[i];cr+=so*fr[i].P;so+=fr[i].O;}
   t.cst=ic+cr;cur.clear();cur.push_back(t);fprintf(stderr,"seeded oracle state at level %d nf %d\n",x,t.nf);
  }
  if(!orank.empty()&&pass==PASSES-1){
   // oracle state at level x: maximal runs of the oracle order with ranks<=x
   struct OF{double O,P;int h,t;};vector<OF> of;double val=0,ic=0;
   for(int k=0;k<n;){if(orank[k]>x){k++;continue;}int j=k;double O=0,P=0;while(j<n&&orank[j]<=x){int a=orank[j];ic+=pR[a]*O;O+=oR[a];P+=pR[a];if(j>k)val+=Wt[(size_t)orank[j-1]*n+a];j++;}of.push_back(OF{O,P,orank[k],orank[j-1]});k=j;}
   sort(of.begin(),of.end(),[](const OF&a,const OF&b){return a.O*b.P<b.O*a.P;});
   double cr=0,so=0,Hs=0;for(auto&f:of){cr+=so*f.P;so+=f.O;Hs+=HO(f.t,x)+HI(f.h,x);}
   double br=0;if(BR>0&&x+1<n){double SP=0,SO=0;const int y1=min(n-1,x+BM);for(int kf=(int)of.size()-1;kf>=1;kf--){SP+=of[kf].P;SO+=of[kf].O;double m=1e300;for(int y=x+1;y<=y1;y++){double c=oR[y]*SP-pR[y]*SO;if(c<m)m=c;}if(m>0)br+=m;}}
   const double osc=val-invB*(ic+cr)+HT*Hs-invB*BR*br;
   if(getenv("FSDUMP")&&x%(int)envd("FSDEV",10)==0){static FILE*sd=fopen(getenv("FSDUMP"),"w");const int K=min((int)cur.size(),(int)envd("FSDK",60));
    fprintf(sd,"L %d %d %.10g\n",x,K+1,alpha);
    fprintf(sd,"S %.10g %.10g %.10g %.10g %d",osc,val,ic+cr,invB*BR*br,(int)of.size());for(auto&f:of)fprintf(sd," %d %d %.0f %.0f",f.h,f.t,f.O,f.P);fprintf(sd,"\n");
    for(int c=0;c<K;c++){const St&z=cur[(size_t)c*cur.size()/K];double zh=0;for(int i=0;i<z.nf;i++)zh+=HO(z.f[i].t,x)+HI(z.f[i].h,x);
     fprintf(sd,"S %.10g %.10g %.10g %.10g %d",z.sc,z.val,z.cst,z.val-invB*z.cst+HT*zh-z.sc,z.nf);for(int i=0;i<z.nf;i++)fprintf(sd," %d %d %d %d",z.f[i].h,z.f[i].t,z.f[i].O,z.f[i].P);fprintf(sd,"\n");}
    fflush(sd);}
   const St&b=cur[0];const St&w=cur.back();double bH=0;for(int i=0;i<b.nf;i++)bH+=HO(b.f[i].t,x)+HI(b.f[i].h,x);
   int rank=0;for(auto&z:cur)if(z.sc>osc)rank++;
   // double-counting check: sum of independent best partners vs greedy distinct-partner matching, tails and heads separately
   auto dbl=[&](const vector<int>&tails,const vector<int>&heads,double&indep,double&dist,int&ndis){indep=dist=0;ndis=0;
    for(int side=0;side<2;side++){const vector<int>&E=side?heads:tails;vector<pair<float,pair<int,int>>> pr;
     for(int e=0;e<(int)E.size();e++){int u=E[e];float best=-1e9f;for(int v=x+1;v<=u+D&&v<n;v++){float a=side?A[(size_t)v*n+u]:A[(size_t)u*n+v];pr.push_back({a,{e,v}});best=max(best,a);}if(best>-1e8)indep+=best;}
     sort(pr.begin(),pr.end(),[](const pair<float,pair<int,int>>&a,const pair<float,pair<int,int>>&b){return a.first>b.first;});
     vector<char> ue(E.size(),0),uv(n,0);for(auto&q:pr){if(ue[q.second.first]||uv[q.second.second])continue;ue[q.second.first]=1;uv[q.second.second]=1;dist+=q.first;}
     vector<char> seen(n,0);for(int e=0;e<(int)E.size();e++){int u=E[e];float best=-1e9f;int bv=-1;for(int v=x+1;v<=u+D&&v<n;v++){float a=side?A[(size_t)v*n+u]:A[(size_t)u*n+v];if(a>best){best=a;bv=v;}}if(bv>=0&&!seen[bv]){seen[bv]=1;ndis++;}}}};
   if(x%10==9){vector<int> t1,h1,t2,h2;for(auto&f:of){t1.push_back(f.t);h1.push_back(f.h);}const St&bb=cur[0];for(int i=0;i<bb.nf;i++){t2.push_back(bb.f[i].t);h2.push_back(bb.f[i].h);}
    double i1,d1,i2,d2;int n1,n2;dbl(t1,h1,i1,d1,n1);dbl(t2,h2,i2,d2,n2);
    fprintf(stderr,"DC x %3d oracle ends %2d distinct-best %2d indep-greedy %6.1f (%.1f/end) | beam-best ends %2d distinct-best %2d indep-greedy %6.1f (%.1f/end)\n",x,2*(int)of.size(),n1,(i1-d1)/alpha,(i1-d1)/alpha/(2*of.size()),2*bb.nf,n2,(i2-d2)/alpha,(i2-d2)/alpha/(2*bb.nf));}
   if(x%10==9||x==n-1){double sm0=0,T=0;for(int r=0;r<=x;r++){sm0+=pR[r]*T;T+=oR[r];}
    fprintf(stderr,"AB x %3d oracle: score %8.1f = val %8.1f - regret %6.1f + H %7.1f - br %5.1f | best: score %8.1f = val %8.1f - regret %6.1f + H %7.1f (S-units; cost net of Smith baseline)\n",x,(osc+invB*sm0)/alpha,val/alpha,invB*(ic+cr-sm0)/alpha,HT*Hs/alpha,invB*BR*br/alpha,(b.sc+invB*sm0)/alpha,b.val/alpha,invB*(b.cst-sm0)/alpha,HT*bH/alpha);}
   if(x%10==9||x==n-1||getenv("FORALL"))fprintf(stderr,"OR x %3d rank %4d/%d  osc-best %7.1f osc-cut %7.1f | nf %2d vs %2d | val %7.1f cost %7.1f H %7.1f br %6.1f (oracle minus best, S-units)\n",x,rank,(int)cur.size(),(osc-b.sc)/alpha,(osc-w.sc)/alpha,(int)of.size(),b.nf,(val-b.val)/alpha,-invB*(ic+cr-b.cst)/alpha,HT*(Hs-bH)/alpha,0.0);
  }
  if(getenv("FDBG")&&(x%25==24||x==n-1)){const St&b=cur[0];double sm0=0;{double T=0;for(int r=0;r<=x;r++){sm0+=pR[r]*T;T+=oR[r];}}int mx=0;double av=0;for(auto&z:cur){mx=max(mx,z.nf);av+=z.nf;}fprintf(stderr,"x %d states %d nf0 %d nfavg %.1f nfmax %d regret0/B %.4f links %d val/link %.2f\n",x,(int)cur.size(),b.nf,av/cur.size(),mx,(b.cst-sm0)/Bd,x+1-b.nf,(x+1-b.nf)?b.val/alpha/(x+1-b.nf):0.);}
 }
 // final: states with one fragment; reconstruct and score exactly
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
