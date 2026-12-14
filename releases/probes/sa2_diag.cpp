// sa2_diag: retuned clean annealer alone (band T .15-.08, cost weight 2 to 90 %, final quench) - official per-test profile
// sa2.cpp: cs.cpp + narrow temperature band (CS_TH0..CS_TH1), held cost weight (CS_WCH until CS_WCF), optional walk/quench cycles (CS_LW/CS_LQ kilo-iterations, CS_RESTORE), final quench from best (CS_FQ, CS_TF).
// cs.cpp: clean-room single-trajectory annealer (experiment suggested by the research agent and Gemini).
// One anneal on the linearised objective  sum W[a][b] - wc*C/B  (W = S/(Q+G) - 0.002 R, refreshed), hard windows/precedence,
// soft budget. Moves: guided or-opt / two-edge block exchange, random or-opt, swap, short block exchange.
// env: CS_LIMIT (s, default 4.7) CS_T0 CS_T1 (multiples of the edge scale) CS_WC0 (start cost weight) CS_K CS_SEED CS_MIX
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <cstdint>
#include <ctime>
#include <vector>
#include <algorithm>
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
static double cpuSec(){FILETIME c,e,k,u;GetProcessTimes(GetCurrentProcess(),&c,&e,&k,&u);ULARGE_INTEGER a,b;a.LowPart=k.dwLowDateTime;a.HighPart=k.dwHighDateTime;b.LowPart=u.dwLowDateTime;b.HighPart=u.dwHighDateTime;return double(a.QuadPart+b.QuadPart)*1e-7;}
#else
static double cpuSec(){return double(std::clock())/CLOCKS_PER_SEC;}
#endif
using namespace std;
static int gc(){static char b[1<<16];static size_t p=0,z=0;if(p==z){z=fread(b,1,sizeof b,stdin);p=0;if(!z)return -1;}return b[p++];}
static double num(){int c;do c=gc();while(c>=0&&c<=32);long long v=0;while(c>='0'&&c<='9'){v=v*10+c-'0';c=gc();}double x=(double)v;if(c=='.'){double d=.1;while((c=gc())>='0'&&c<='9'){x+=(c-'0')*d;d*=.1;}}return x;}
static uint64_t rs=88172645463325252ULL;static inline uint32_t rnd(){rs^=rs<<7;rs^=rs>>9;return (uint32_t)(rs>>11);}
static inline int ri(int m){return (int)(((uint64_t)rnd()*(uint32_t)m)>>32);}
static double envd(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}
int main(){
 int n=(int)num();double L0=num(),B=num();
 vector<double> q(n),o(n),pin(n),pout(n);double Q=0,Cfix=0;
 for(int i=0;i<n;i++){q[i]=num();o[i]=num();pin[i]=num();pout[i]=num();Q+=q[i];Cfix+=pout[i]*o[i]+pin[i]*L0;}
 vector<float> S((size_t)n*n),R((size_t)n*n),W((size_t)n*n);
 for(size_t i=0;i<(size_t)n*n;i++)S[i]=(float)num();for(size_t i=0;i<(size_t)n*n;i++)R[i]=(float)num();
 int m=(int)num();vector<vector<int>> succ(n),pred(n);vector<int> indeg(n,0);
 for(int k=0;k<m;k++){int u=(int)num()-1,v=(int)num()-1;succ[u].push_back(v);pred[v].push_back(u);indeg[v]++;}
 vector<int> l(n),r(n);bool anyWin=false;for(int i=0;i<n;i++){l[i]=(int)num()-1;r[i]=(int)num()-1;}
 // tighten windows along the DAG
 {vector<int> top,deg=indeg;for(int i=0;i<n;i++)if(!deg[i])top.push_back(i);for(size_t t=0;t<top.size();t++)for(int v:succ[top[t]])if(!--deg[v])top.push_back(v);
  for(int u:top)for(int v:succ[u])l[v]=max(l[v],l[u]+1);for(int t=n-1;t>=0;t--)for(int v:succ[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);}
 for(int i=0;i<n;i++)if(l[i]>0||r[i]<n-1)anyWin=true;
 if(getenv("CS_SEED"))rs^=(uint64_t)atoll(getenv("CS_SEED"))*0x9E3779B97F4A7C15ULL;
 const double limit=envd("CS_LIMIT",4.7);
 // ---- start: cheapest-ratio greedy with deadline safety; fallback deadline-first
 auto validOrder=[&](const vector<int>&p){vector<int> ps(n);for(int k=0;k<n;k++){ps[p[k]]=k;if(k<l[p[k]]||k>r[p[k]])return false;}for(int u=0;u<n;u++)for(int v:succ[u])if(ps[u]>ps[v])return false;return true;};
 vector<int> p(n);
 {vector<char> used(n,0);vector<int> deg=indeg;vector<int> cnt(n+1,0);bool ok=true;
  for(int t=0;t<n&&ok;t++){ // cnt of unplaced with r<=d
   int dcrit=-1;{fill(cnt.begin(),cnt.end(),0);for(int u=0;u<n;u++)if(!used[u])cnt[r[u]]++;int c=0;for(int d=t;d<n;d++){c+=cnt[d];if(c>=d-t+1){dcrit=d;break;}}}
   int best=-1;for(int u=0;u<n;u++)if(!used[u]&&!deg[u]&&l[u]<=t&&r[u]>=t&&(dcrit<0||r[u]<=dcrit)){if(best<0||o[u]*pin[best]<o[best]*pin[u])best=u;}
   if(best<0){ok=false;break;}used[best]=1;p[t]=best;for(int v:succ[best])deg[v]--;}
  if(!ok||!validOrder(p)){fill(used.begin(),used.end(),0);deg=indeg;for(int t=0;t<n;t++){int a=-1;for(int u=0;u<n;u++)if(!used[u]&&!deg[u]&&l[u]<=t&&(a<0||r[u]<r[a]))a=u;if(a<0)for(int u=0;u<n;u++)if(!used[u]&&(a<0||r[u]<r[a]))a=u;used[a]=1;p[t]=a;for(int v:succ[a])deg[v]--;}}
 }
 if(getenv("CS_INIT")){FILE*fi=fopen(getenv("CS_INIT"),"r");if(fi){vector<int> t(n);bool ok=true;for(int k=0;k<n;k++){if(fscanf(fi,"%d",&t[k])!=1){ok=false;break;}t[k]--;}fclose(fi);if(ok&&validOrder(t))p=t;else fprintf(stderr,"CS_INIT rejected\n");}}
 bool startValid=validOrder(p);
 vector<int> pos(n);vector<double> PO(n+1,0),PP(n+1,0);
 auto rebuild=[&](int a,int b){for(int k=a;k<b;k++){pos[p[k]]=k;PO[k+1]=PO[k]+o[p[k]];PP[k+1]=PP[k]+pin[p[k]];}};
 rebuild(0,n);
 double C=Cfix,G=0,E=0;for(int k=0;k<n;k++){C+=pin[p[k]]*PO[k];if(k){G+=S[(size_t)p[k-1]*n+p[k]];E+=R[(size_t)p[k-1]*n+p[k]];}}
 // ---- linearised weights
 double D=Q;{double s=0;for(int i=0;i<n;i++){float mx=0;for(int j=0;j<n;j++)if(i!=j)mx=max(mx,S[(size_t)i*n+j]);s+=mx;}D=Q+.9*s;}
 // landscape smoothing: link loss (100-S)+0.002*D*R (synergy units) above the cap grows with slope CAPE only; the cap rises from CAP0 to CAP1 over the first CAPF of the run, then off
 const double CAP0=envd("CS_CAP0",0),CAP1=envd("CS_CAP1",80),CAPF=envd("CS_CAPF",.7),CAPE=envd("CS_CAPE",.1);double cap=CAP0>0?CAP0:1e18;
 auto buildW=[&](){if(cap>1e17){for(size_t i=0;i<(size_t)n*n;i++)W[i]=(float)(S[i]/D-.002*R[i]);return;}
  for(size_t i=0;i<(size_t)n*n;i++){double ls=(100.-S[i])+.002*D*R[i];if(ls>cap)ls=cap+CAPE*(ls-cap);W[i]=(float)(-ls/D);}};buildW();
 double scale=0;{vector<float> row(n);for(int i=0;i<n;i++){int c=0;float mx=-1e9f;for(int j=0;j<n;j++)if(i!=j){row[c++]=W[(size_t)i*n+j];mx=max(mx,W[(size_t)i*n+j]);}nth_element(row.begin(),row.begin()+c/2,row.begin()+c);scale+=mx-row[c/2];}scale/=n;}
 const double T0=envd("CS_T0",1.0)*scale,T1=envd("CS_T1",0.01)*scale,WC0=envd("CS_WC0",1.6);
 const int K=(int)envd("CS_K",6);const double WC1=envd("CS_WC1",1.0),WCF=envd("CS_WCF",.9);
 vector<int> co((size_t)n*K),ci((size_t)n*K);vector<int> nco(n),nci(n);
 const int BAND=(int)envd("CS_BAND",0);vector<int> rk(n);{vector<int> so(n);for(int i=0;i<n;i++)so[i]=i;sort(so.begin(),so.end(),[&](int a,int b){double x=o[a]*pin[b],y=o[b]*pin[a];return x!=y?x<y:a<b;});for(int i=0;i<n;i++)rk[so[i]]=i;}
 auto nearRk=[&](int u,int v){return BAND<=0||abs(rk[u]-rk[v])<=BAND;};
 {vector<int> id(n);for(int u=0;u<n;u++){int c=0;for(int v=0;v<n;v++)if(v!=u&&nearRk(u,v)&&l[u]+1<=r[v]&&r[u]+1>=l[v])id[c++]=v;int k=min(K,c);partial_sort(id.begin(),id.begin()+k,id.begin()+c,[&](int a,int b){return W[(size_t)u*n+a]>W[(size_t)u*n+b];});nco[u]=k;for(int t=0;t<k;t++)co[(size_t)u*K+t]=id[t];
   c=0;for(int v=0;v<n;v++)if(v!=u&&nearRk(u,v)&&l[v]+1<=r[u]&&r[v]+1>=l[u])id[c++]=v;k=min(K,c);partial_sort(id.begin(),id.begin()+k,id.begin()+c,[&](int a,int b){return W[(size_t)a*n+u]>W[(size_t)b*n+u];});nci[u]=k;for(int t=0;t<k;t++)ci[(size_t)u*K+t]=id[t];}}
 vector<float> logt(65536);for(int i=0;i<65536;i++)logt[i]=(float)log((i+.5)/65536.);
 auto trueObj=[&](){return log(Q+G)-C/B-.002*E;};
 vector<int> best=p;double bestObj=(startValid&&C<=B)?trueObj():-1e300;bool haveBest=startValid&&C<=B;
 double T=T0,wc=WC0,lamB=4;long long it=0,acc=0;const double invB=1.0/B;
 const double MU0=envd("CS_MU0",0),MU1=envd("CS_MU1",30),MUF=envd("CS_MUF",.8);const bool soft=MU0>0&&anyWin;double mu=1e9;long long V=0;
 auto viol=[&](int a,int k)->int{return k<l[a]?l[a]-k:(k>r[a]?k-r[a]:0);};
 const double MIXG=envd("CS_MIXG",.5);const uint32_t thG=(uint32_t)(MIXG*4294967295.0);
 auto wOf=[&](int a,int b)->double{return W[(size_t)a*n+b];};
 const double TH0=envd("CS_TH0",.15),TH1=envd("CS_TH1",.08),TL=envd("CS_TL",.005),WCH=envd("CS_WCH",2.0),WQF=envd("CS_WQF",.3),TF=envd("CS_TF",.02);
 const long long LW=((long long)envd("CS_LW",0))<<10,LQ=((long long)envd("CS_LQ",0))<<10,FQ=((long long)envd("CS_FQ",200))<<10;const bool RESTORE=envd("CS_RESTORE",1)>0;
 bool fin=false,saved=false;long long finEnd=0;double f=0;vector<int> sp;double sC=0,sG=0,sE=0;
 while(true){
  if((it&1023)==0){
   if(!fin){double el=cpuSec();if(el>=limit){if(FQ<=0||!haveBest)break;fin=true;finEnd=it+FQ;p=best;rebuild(0,n);C=Cfix;G=0;E=0;for(int k=0;k<n;k++){C+=pin[p[k]]*PO[k];if(k){G+=S[(size_t)p[k-1]*n+p[k]];E+=R[(size_t)p[k-1]*n+p[k]];}}V=0;D=Q+max(G,1.0);buildW();}
    else{f=el/limit;const double TH=TH0*pow(TH1/TH0,f)*scale;
     if(LQ<=0){T=TH;wc=f<WCF?WCH:1.0;}
     else{long long cyc=it%(LW+LQ);
      if(cyc==0&&it>0&&RESTORE&&saved){p=sp;rebuild(0,n);C=sC;G=sG;E=sE;V=0;}
      if(cyc==LW&&RESTORE){sp=p;sC=C;sG=G;sE=E;saved=(V==0);}
      if(cyc<LW){T=TH;wc=WCH;}else{double g=double(cyc-LW)/LQ;T=TH*pow(TL/TH0,g);wc=g<WQF?WCH+(1.0-WCH)*(g/WQF):1.0;}}
     if(soft)mu=f<MUF?T*MU0*pow(MU1/MU0,f/MUF):100*scale;lamB=4*pow(80.,f);}}
   if(fin){if(it>=finEnd)break;double g=double(finEnd-it)/FQ;T=TF*scale*g;wc=1.0;lamB=320;}
   if((it&((1<<20)-1))==0&&!fin){D=Q+max(G,1.0);buildW();}}
  it++;
  int Lb=-1,Mb=-1,Rb=-1;uint32_t rr=rnd();
  if(rr<thG){ // guided: make u->v adjacent
   int a=ri(n),u=p[a];bool out=rnd()&1;
   if(out){if(!nco[u])continue;int v=co[(size_t)u*K+ri(nco[u])];int b=pos[v];if(b==a+1)continue;int mode=ri(10);
    if(a<b){ // v is to the right
     if(mode<4){int len=1+(ri(4)==0?ri(3):0);Lb=a+1;Mb=b;Rb=min(n,b+len);}
     else if(mode<7&&a+1<n){int x=p[a+1];if(!nci[x])continue;int y=ci[(size_t)x*K+ri(nci[x])];if(pos[y]<b)continue;Lb=a+1;Mb=b;Rb=pos[y]+1;}
     else{int len=1+(ri(4)==0?ri(3):0);Lb=max(0,a-len+1);Mb=a+1;Rb=b;}
    }else{ // v is to the left: b<a
     if(mode<4){int len=1+(ri(4)==0?ri(3):0);Lb=b;Mb=min(a,b+len);Rb=a+1;if(Mb<=Lb)continue;}
     else if(mode<7&&a+1<n){int x=p[a+1];if(!nci[x])continue;int y=ci[(size_t)x*K+ri(nci[x])];int py=pos[y];if(py<b||py>=a)continue;Lb=b;Mb=py+1;Rb=a+1;}
     else{int len=1+(ri(4)==0?ri(3):0);Lb=b;Mb=max(b+1,a-len+1);Rb=a+1;}
    }
   }else{ // make v->u adjacent, v from in-candidates
    if(!nci[u])continue;int v=ci[(size_t)u*K+ri(nci[u])];int b=pos[v];if(b==a-1)continue;int len=1+(ri(4)==0?ri(3):0);
    if(b<a){if(rnd()&1){Lb=max(0,b-len+1);Mb=b+1;Rb=a;}else{Lb=b+1;Mb=a;Rb=min(n,a+len);}}
    else{if(rnd()&1){Lb=a;Mb=max(a+1,b-len+1);Rb=b+1;}else{Lb=a;Mb=min(b,a+len);Rb=b+1;if(Mb<=Lb)continue;}}
   }
   if(!(Lb>=0&&Lb<Mb&&Mb<Rb&&Rb<=n))continue;
  }else{int kind=ri(10);
   if(kind<3){ // random or-opt
    int len=1+(ri(3)==0?ri(3):0);int i=ri(n-len+1);int d=1+ri(ri(2)?16:n);if(rnd()&1){Lb=i;Mb=i+len;Rb=min(n,i+len+d);if(Rb<=Mb)continue;}else{Lb=max(0,i-d);Mb=i;Rb=i+len;if(Mb<=Lb)continue;}
   }else if(kind<5){int i=ri(n-1);Lb=i;Mb=i+1;Rb=i+2;}
   else if(kind<6){int la=1+ri(8),lb=1+ri(8);if(la+lb>n)continue;int i=ri(n-la-lb+1);Lb=i;Mb=i+la;Rb=i+la+lb;}
   else{ // swap two agents
    int i=ri(n),j;if(ri(2)){j=i+1+ri(24);}else j=ri(n);if(j>=n||j==i)continue;if(j<i)swap(i,j);if(j==i+1){Lb=i;Mb=i+1;Rb=i+2;}
    else{int x=p[i],y=p[j];int dV=0;if(anyWin){dV=viol(y,i)+viol(x,j)-viol(y,j)-viol(x,i);if(!soft&&dV>0)continue;}
     double OM=PO[j]-PO[i+1],PM=PP[j]-PP[i+1];double dC=pin[x]*(o[y]+OM)-pin[y]*(o[x]+OM)+PM*(o[y]-o[x]);
     double nC=C+dC;double pen=lamB*(max(0.,nC-B)-max(0.,C-B))*invB;
     int a=i?p[i-1]:-1,b=p[i+1],c=p[j-1],d=j+1<n?p[j+1]:-1;
     double dW=wOf(y,b)+wOf(c,x)-wOf(x,b)-wOf(c,y);if(a>=0)dW+=wOf(a,y)-wOf(a,x);if(d>=0)dW+=wOf(x,d)-wOf(y,d);
     double delta=dW-wc*dC*invB-pen-(soft?mu*dV:0.);if(delta<0&&delta<T*logt[rnd()&65535])continue;
     if(m){bool bad=false;for(int v:succ[x]){int pv=pos[v];if(pv>i&&pv<=j){bad=true;break;}}if(!bad)for(int v:pred[y]){int pv=pos[v];if(pv>=i&&pv<j){bad=true;break;}}if(bad)continue;}
     double dG=(double)S[(size_t)y*n+b]+S[(size_t)c*n+x]-S[(size_t)x*n+b]-S[(size_t)c*n+y],dE=(double)R[(size_t)y*n+b]+R[(size_t)c*n+x]-R[(size_t)x*n+b]-R[(size_t)c*n+y];
     if(a>=0){dG+=S[(size_t)a*n+y]-S[(size_t)a*n+x];dE+=R[(size_t)a*n+y]-R[(size_t)a*n+x];}if(d>=0){dG+=S[(size_t)x*n+d]-S[(size_t)y*n+d];dE+=R[(size_t)x*n+d]-R[(size_t)y*n+d];}
     p[i]=y;p[j]=x;rebuild(i,j+1);C=nC;G+=dG;E+=dE;acc++;V+=dV;
     if(C<=B&&V==0){double t=trueObj();if(t>bestObj){bestObj=t;best=p;haveBest=true;}}
     continue;}
   }
   if(!(Lb>=0&&Lb<Mb&&Mb<Rb&&Rb<=n))continue;
  }
  { // block exchange [Lb,Mb) <-> [Mb,Rb)
   double OB=PO[Mb]-PO[Lb],PB=PP[Mb]-PP[Lb],OC=PO[Rb]-PO[Mb],PC=PP[Rb]-PP[Mb];double dC=OC*PB-OB*PC;double nC=C+dC;
   double pen=lamB*(max(0.,nC-B)-max(0.,C-B))*invB;
   int a=Lb?p[Lb-1]:-1,b1=p[Lb],b2=p[Mb-1],c1=p[Mb],c2=p[Rb-1],d=Rb<n?p[Rb]:-1;
   double dW=wOf(c2,b1)-wOf(b2,c1);if(a>=0)dW+=wOf(a,c1)-wOf(a,b1);if(d>=0)dW+=wOf(b2,d)-wOf(c2,d);
   double delta=dW-wc*dC*invB-pen;const double thr=T*logt[rnd()&65535];if(delta<thr&&(!soft||V==0))continue;
   int lenB=Mb-Lb,lenC=Rb-Mb;long long dV=0;
   if(anyWin){if(!soft){bool bad=false;for(int k=Lb;k<Mb;k++)if(k+lenC>r[p[k]]){bad=true;break;}if(!bad)for(int k=Mb;k<Rb;k++)if(k-lenB<l[p[k]]){bad=true;break;}if(bad)continue;}
    else{for(int k=Lb;k<Mb;k++){const int a=p[k];dV+=viol(a,k+lenC)-viol(a,k);}for(int k=Mb;k<Rb;k++){const int a=p[k];dV+=viol(a,k-lenB)-viol(a,k);}delta-=mu*dV;if(delta<thr)continue;}}
   if(m){bool bad=false;if(lenB<=lenC){for(int k=Lb;k<Mb&&!bad;k++)for(int v:succ[p[k]]){int pv=pos[v];if(pv>=Mb&&pv<Rb){bad=true;break;}}}else{for(int k=Mb;k<Rb&&!bad;k++)for(int v:pred[p[k]]){int pv=pos[v];if(pv>=Lb&&pv<Mb){bad=true;break;}}}if(bad)continue;}
   double dG=(double)S[(size_t)c2*n+b1]-S[(size_t)b2*n+c1],dE=(double)R[(size_t)c2*n+b1]-R[(size_t)b2*n+c1];
   if(a>=0){dG+=S[(size_t)a*n+c1]-S[(size_t)a*n+b1];dE+=R[(size_t)a*n+c1]-R[(size_t)a*n+b1];}if(d>=0){dG+=S[(size_t)b2*n+d]-S[(size_t)c2*n+d];dE+=R[(size_t)b2*n+d]-R[(size_t)c2*n+d];}
   rotate(p.begin()+Lb,p.begin()+Mb,p.begin()+Rb);rebuild(Lb,Rb);C=nC;G+=dG;E+=dE;acc++;V+=dV;
   if(C<=B&&V==0){double t=trueObj();if(t>bestObj){bestObj=t;best=p;haveBest=true;}}
  }
 }
 if(!haveBest)best=p;
 fprintf(stderr,"{\"cs\":1,\"iters\":%lld,\"acc\":%lld,\"scale\":%.6f,\"start_valid\":%d,\"best\":%.6f,\"have_best\":%d}\n",it,acc,scale,(int)startValid,bestObj,(int)haveBest);
 for(int k=0;k<n;k++)printf("%d%c",best[k]+1,k+1==n?'\n':' ');
 return 0;
}
