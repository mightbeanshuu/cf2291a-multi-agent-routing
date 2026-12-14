// hb3.cpp (hb2 + weak-link-biased segment choice LS_WB, guided heat-bath LS_GH): heat-bath segment-insertion annealer + guided long moves + local double-bridge.
// Objective (S-points, linearised, refreshed): sum W[a][b] - kap*C, W = S - .002(Q+G) R, kap = (Q+G)/B; true objective tracked for the best.
// env: LS_SEC LS_T0 LS_T1 LS_D LS_L LS_SEED LS_INIT LS_KAP0 LS_PG (prob guided) LS_PX (prob exchange) LS_K (cand list)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static double cpuSec(){return double(clock())/CLOCKS_PER_SEC;}
static int gc(){static char b[1<<16];static size_t p=0,z=0;if(p==z){z=fread(b,1,sizeof b,stdin);p=0;if(!z)return -1;}return b[p++];}
static double num(){int c;do c=gc();while(c>=0&&c<=32);long long v=0;while(c>='0'&&c<='9'){v=v*10+c-'0';c=gc();}double x=(double)v;if(c=='.'){double d=.1;while((c=gc())>='0'&&c<='9'){x+=(c-'0')*d;d*=.1;}}return x;}
static uint64_t rs=88172645463325252ULL;static inline uint32_t rnd(){rs^=rs<<7;rs^=rs>>9;return (uint32_t)(rs>>11);}
static inline int ri(int m){return (int)(((uint64_t)rnd()*(uint32_t)m)>>32);}
static double envd(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}
int n;double L0,B,Q;vector<double> o,pin,pout;vector<float> S,R,W;vector<vector<int>> succ,pred;vector<int> l,r;
vector<int> p,pos;vector<double> PO,PP;double C,G,E;
static inline float w(int a,int b){return W[(size_t)a*n+b];}
static inline float sv(int a,int b){return S[(size_t)a*n+b];}
static inline float rv(int a,int b){return R[(size_t)a*n+b];}
void rebuild(int a,int b){for(int k=a;k<b;k++){pos[p[k]]=k;PO[k+1]=PO[k]+o[p[k]];PP[k+1]=PP[k]+pin[p[k]];}}
void fullEval(){C=0;G=0;E=0;for(int k=0;k<n;k++){C+=pin[p[k]]*(L0+PO[k])+pout[p[k]]*o[p[k]];if(k){G+=sv(p[k-1],p[k]);E+=rv(p[k-1],p[k]);}}}
double trueObj(){return log(Q+G)-C/B-.002*E;}
// rotation [Lb,Mb)[Mb,Rb) -> [Mb,Rb)[Lb,Mb)
static inline double rotDC(int Lb,int Mb,int Rb){double OB=PO[Mb]-PO[Lb],PB=PP[Mb]-PP[Lb],OC=PO[Rb]-PO[Mb],PC=PP[Rb]-PP[Mb];return OC*PB-OB*PC;}
template<class F> static inline double rotLinks(int Lb,int Mb,int Rb,F f){int a=Lb?p[Lb-1]:-1,b1=p[Lb],b2=p[Mb-1],c1=p[Mb],c2=p[Rb-1],d=Rb<n?p[Rb]:-1;
 double x=f(c2,b1)-f(b2,c1);if(a>=0)x+=f(a,c1)-f(a,b1);if(d>=0)x+=f(b2,d)-f(c2,d);return x;}
static bool rotFeasible(int Lb,int Mb,int Rb){int lb=Mb-Lb,lc=Rb-Mb;
 for(int k=Lb;k<Mb;k++)if(k+lc>r[p[k]])return false;for(int k=Mb;k<Rb;k++)if(k-lb<l[p[k]])return false;
 if(lb<=lc){for(int k=Lb;k<Mb;k++)for(int v:succ[p[k]]){int pv=pos[v];if(pv>=Mb&&pv<Rb)return false;}}
 else{for(int k=Mb;k<Rb;k++)for(int v:pred[p[k]]){int pv=pos[v];if(pv>=Lb&&pv<Mb)return false;}}
 return true;}
static void rotApply(int Lb,int Mb,int Rb,double dC){
 G+=rotLinks(Lb,Mb,Rb,[](int a,int b){return (double)sv(a,b);});E+=rotLinks(Lb,Mb,Rb,[](int a,int b){return (double)rv(a,b);});C+=dC;
 rotate(p.begin()+Lb,p.begin()+Mb,p.begin()+Rb);rebuild(Lb,Rb);}
int main(){
 n=(int)num();L0=num();B=num();o.resize(n);pin.resize(n);pout.resize(n);Q=0;
 for(int i=0;i<n;i++){Q+=num();o[i]=num();pin[i]=num();pout[i]=num();}
 S.resize((size_t)n*n);R.resize((size_t)n*n);W.resize((size_t)n*n);
 for(auto&x:S)x=(float)num();for(auto&x:R)x=(float)num();
 int m=(int)num();succ.assign(n,{});pred.assign(n,{});vector<int> indeg(n,0);
 for(int k=0;k<m;k++){int u=(int)num()-1,v=(int)num()-1;succ[u].push_back(v);pred[v].push_back(u);indeg[v]++;}
 l.resize(n);r.resize(n);for(int i=0;i<n;i++){l[i]=(int)num()-1;r[i]=(int)num()-1;}
 if(n==1){printf("1\n");return 0;}
 {vector<int> top,deg=indeg;for(int i=0;i<n;i++)if(!deg[i])top.push_back(i);for(size_t t=0;t<top.size();t++)for(int v:succ[top[t]])if(!--deg[v])top.push_back(v);
  for(int u:top)for(int v:succ[u])l[v]=max(l[v],l[u]+1);for(int t=n-1;t>=0;t--)for(int v:succ[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);}
 if(getenv("LS_SEED"))rs^=(uint64_t)atoll(getenv("LS_SEED"))*0x9E3779B97F4A7C15ULL;
 for(int i=0;i<10;i++)rnd();
 const double limit=envd("LS_SEC",4.7);
 auto validOrder=[&](const vector<int>&q){vector<int> ps(n);for(int k=0;k<n;k++){ps[q[k]]=k;if(k<l[q[k]]||k>r[q[k]])return false;}for(int u=0;u<n;u++)for(int v:succ[u])if(ps[u]>ps[v])return false;return true;};
 p.assign(n,0);
 {vector<char> used(n,0);vector<int> deg=indeg;vector<int> cnt(n+1,0);bool ok=true;
  for(int t=0;t<n&&ok;t++){int dcrit=-1;{fill(cnt.begin(),cnt.end(),0);for(int u=0;u<n;u++)if(!used[u])cnt[r[u]]++;int c=0;for(int d=t;d<n;d++){c+=cnt[d];if(c>=d-t+1){dcrit=d;break;}}}
   int best=-1;for(int u=0;u<n;u++)if(!used[u]&&!deg[u]&&l[u]<=t&&r[u]>=t&&(dcrit<0||r[u]<=dcrit)){if(best<0||o[u]*pin[best]<o[best]*pin[u])best=u;}
   if(best<0){ok=false;break;}used[best]=1;p[t]=best;for(int v:succ[best])deg[v]--;}
  if(!ok||!validOrder(p)){fill(used.begin(),used.end(),0);deg=indeg;for(int t=0;t<n;t++){int a=-1;for(int u=0;u<n;u++)if(!used[u]&&!deg[u]&&l[u]<=t&&(a<0||r[u]<r[a]))a=u;if(a<0)for(int u=0;u<n;u++)if(!used[u]&&(a<0||r[u]<r[a]))a=u;used[a]=1;p[t]=a;for(int v:succ[a])deg[v]--;}}}
 if(getenv("LS_INIT")){FILE*fi=fopen(getenv("LS_INIT"),"r");vector<int> t(n);bool ok=fi!=0;for(int k=0;k<n&&ok;k++){if(fscanf(fi,"%d",&t[k])!=1)ok=false;else t[k]--;}if(fi)fclose(fi);if(ok&&validOrder(t))p=t;else fprintf(stderr,"LS_INIT rejected\n");}
 pos.assign(n,0);PO.assign(n+1,0);PP.assign(n+1,0);rebuild(0,n);fullEval();
 double D0;{ double s=0;for(int i=0;i<n;i++){float mx=0;for(int j=0;j<n;j++)if(i!=j)mx=max(mx,sv(i,j));s+=mx;} D0=Q+.85*s; }
 auto buildW=[&](double Dq){float lam=(float)(.002*Dq);for(size_t i=0;i<(size_t)n*n;i++)W[i]=S[i]-lam*R[i];};
 if(getenv("LS_INIT"))D0=Q+G;
 buildW(D0);double Dq=D0;
 const double T0=envd("LS_T0",15),T1=envd("LS_T1",2),KAP0=envd("LS_KAP0",1.0),KAPF=envd("LS_KAPF",.7);
 const int DM=(int)envd("LS_D",60),LM=(int)envd("LS_L",4),K=(int)envd("LS_K",8),BAND=(int)envd("LS_BAND",120);
 const double MR=envd("LS_MR",0);auto rd01=[&](){return rnd()*(1.0/4294967296.0);};const int GH=(int)envd("LS_GH",0),WB=(int)envd("LS_WB",0);const double PG=envd("LS_PG",0.2),PX=envd("LS_PX",0.1);
 const uint32_t thG=(uint32_t)(PG*4294967295.0),thX=(uint32_t)((PG+PX)*4294967295.0);
 // candidate successor / predecessor lists within a Smith-rank band
 vector<int> rk(n);{vector<int> so(n);iota(so.begin(),so.end(),0);sort(so.begin(),so.end(),[&](int a,int b){double x=o[a]*pin[b],y=o[b]*pin[a];return x!=y?x<y:a<b;});for(int i=0;i<n;i++)rk[so[i]]=i;}
 vector<int> co((size_t)n*K),ci((size_t)n*K);
 {vector<int> id(n);for(int u=0;u<n;u++){int c=0;for(int v=0;v<n;v++)if(v!=u&&abs(rk[u]-rk[v])<=BAND)id[c++]=v;int k=min(K,c);
   partial_sort(id.begin(),id.begin()+k,id.begin()+c,[&](int a,int b){return w(u,a)>w(u,b);});for(int t=0;t<K;t++)co[(size_t)u*K+t]=id[min(t,k-1)];
   partial_sort(id.begin(),id.begin()+k,id.begin()+c,[&](int a,int b){return w(a,u)>w(b,u);});for(int t=0;t<K;t++)ci[(size_t)u*K+t]=id[min(t,k-1)];}}
 vector<float> gum(1<<16),lg(1<<16);{mt19937 g(12345);uniform_real_distribution<double> U(1e-12,1);for(auto&x:gum)x=(float)(-log(-log(U(g))));for(int i=0;i<65536;i++)lg[i]=(float)log((i+.5)/65536.);}
 vector<int> best=p;bool vb=validOrder(p)&&C<=B;double bestObj=vb?trueObj():-1e300;
 vector<int> mark(n,0);int stamp=0;
 ll it=0,mv=0,mvG=0,mvX=0;double T=T0,kap=KAP0*Dq/B,frac=0;
 static bool chk=getenv("LS_CHECK")!=0;
 auto tryBest=[&](){if(chk){double g=G,e=E,c=C;fullEval();if(fabs(g-G)>1e-3||fabs(e-E)>1e-3||fabs(c-C)>1||!validOrder(p)){fprintf(stderr,"MISMATCH %f %f %f %f %f %f valid %d\n",g,G,e,E,c,C,(int)validOrder(p));exit(1);}}if(C<=B){double t=trueObj();if(t>bestObj){bestObj=t;best=p;}}};
 while(true){
  if((it&255)==0){double el=cpuSec();if(el>=limit)break;frac=el/limit;T=T0*pow(T1/T0,frac);
   if((it&((1<<16)-1))==0){Dq=Q+G;buildW(Dq);}
   double km=KAP0+(1-KAP0)*min(1.0,frac/KAPF);kap=km*Dq/B;}
  it++;
  uint32_t mr=rnd();
  if(mr<thG){ // guided
   if(GH){ // heat-bath over all K out-candidates of u (both sides) and K in-candidates
    int u=ri(n);int a=pos[u];float bestv=gum[rnd()&65535]*(float)T;int bL=-1,bM=0,bR=0;double bdc=0;
    for(int t=0;t<K;t++){
     int v=co[(size_t)u*K+t];int b=pos[v];if(b==a+1)continue;int len=1;while(len<LM&&(rnd()&1))len++;
     for(int side=0;side<2;side++){int Lb,Mb,Rb;
      if(b>a){ if(side){Lb=a+1;Mb=b;Rb=min(n,b+len);} else{Lb=max(0,a-len+1);Mb=a+1;Rb=b;} }
      else { if(side){Lb=b;Mb=min(a,b+len);Rb=a+1;} else{Lb=b;Mb=max(b+1,a-len+1);Rb=a+1;} }
      if(!(Lb<Mb&&Mb<Rb))continue;
      double dC=rotDC(Lb,Mb,Rb);float v2=(float)(rotLinks(Lb,Mb,Rb,w)-kap*dC)+gum[rnd()&65535]*(float)T;
      if(v2>bestv){bestv=v2;bL=Lb;bM=Mb;bR=Rb;bdc=dC;}}
     int x=ci[(size_t)u*K+t];int c=pos[x];if(c==a-1)continue;len=1;while(len<LM&&(rnd()&1))len++;
     for(int side=0;side<2;side++){int Lb,Mb,Rb; // make x->u adjacent
      if(c<a){ if(side){Lb=c+1;Mb=a;Rb=min(n,a+len);} else{Lb=max(0,c-len+1);Mb=c+1;Rb=a;} }
      else { if(side){Lb=a;Mb=min(c,a+len);Rb=c+1;} else{Lb=a;Mb=max(a+1,c-len+1);Rb=c+1;} }
      if(!(Lb<Mb&&Mb<Rb))continue;
      double dC=rotDC(Lb,Mb,Rb);float v2=(float)(rotLinks(Lb,Mb,Rb,w)-kap*dC)+gum[rnd()&65535]*(float)T;
      if(v2>bestv){bestv=v2;bL=Lb;bM=Mb;bR=Rb;bdc=dC;}}
    }
    if(bL<0||!rotFeasible(bL,bM,bR))continue;
    rotApply(bL,bM,bR,bdc);mvG++;tryBest();continue;
   }
   // make u->v adjacent by moving a segment starting at v after u, or a segment ending at u before v
   int u=ri(n),v=co[(size_t)u*K+ri(K)];int a=pos[u],b=pos[v];if(b==a+1)continue;int len=1;while(len<LM&&(rnd()&1))len++;
   int Lb,Mb,Rb;bool side=rnd()&1;
   if(b>a){ if(side){Lb=a+1;Mb=b;Rb=min(n,b+len);} else{Lb=max(0,a-len+1);Mb=a+1;Rb=b;} }
   else { if(side){Lb=b;Mb=min(a,b+len);Rb=a+1;} else{Lb=b;Mb=max(b+1,a-len+1);Rb=a+1;} }
   if(!(Lb<Mb&&Mb<Rb))continue;
   double dC=rotDC(Lb,Mb,Rb);double d=rotLinks(Lb,Mb,Rb,w)-kap*dC;
   if(d<0&&d<T*lg[rnd()&65535])continue;
   if(!rotFeasible(Lb,Mb,Rb))continue;
   rotApply(Lb,Mb,Rb,dC);mvG++;tryBest();continue;
  }
  if(mr<thX){ // local double bridge: X M Y -> Y M X  (= two rotations), small X,Y
   int lx=1+ri(LM),ly=1+ri(LM),lm=1+ri(DM/2);int a=ri(n);int bq=a+lx,c=bq+lm,d=c+ly;if(d>n)continue;
   // cost: X past M, X past Y, M past Y
   double OX=PO[bq]-PO[a],PXs=PP[bq]-PP[a],OM=PO[c]-PO[bq],PM=PP[c]-PP[bq],OY=PO[d]-PO[c],PY=PP[d]-PP[c];
   double dC=OM*PXs-OX*PM+OY*PM-OM*PY+OY*PXs-OX*PY;
   int pa=a?p[a-1]:-1,x0=p[a],x1=p[bq-1],m0=p[bq],m1=p[c-1],y0=p[c],y1=p[d-1],sd=d<n?p[d]:-1;
   auto lk=[&](auto f){double g=f(y1,m0)+f(m1,x0)-f(x1,m0)-f(m1,y0);if(pa>=0)g+=f(pa,y0)-f(pa,x0);if(sd>=0)g+=f(x1,sd)-f(y1,sd);return g;};
   double dl=lk(w)-kap*dC;if(dl<0&&dl<T*lg[rnd()&65535])continue;
   // feasibility via two rotations: [a,bq)[bq,d) -> M Y X ; then [a,a+lm+ly) = M Y : rotate to Y M
   // check windows directly
   bool ok=true;
   for(int k=a;k<bq&&ok;k++){int np=k+lm+ly;if(np>r[p[k]])ok=false;}
   for(int k=bq;k<c&&ok;k++){int np=k-lx+ly;if(np<l[p[k]]||np>r[p[k]])ok=false;}
   for(int k=c;k<d&&ok;k++){int np=k-lx-lm;if(np<l[p[k]])ok=false;}
   if(ok&&m){for(int k=a;k<bq&&ok;k++)for(int v:succ[p[k]]){int pv=pos[v];if(pv>=bq&&pv<d){ok=false;break;}}
    for(int k=bq;k<c&&ok;k++)for(int v:succ[p[k]]){int pv=pos[v];if(pv>=c&&pv<d){ok=false;break;}}}
   if(!ok)continue;
   G+=lk([](int x,int y){return (double)sv(x,y);});E+=lk([](int x,int y){return (double)rv(x,y);});C+=dC;
   static vector<int> tmp;tmp.clear();for(int k=c;k<d;k++)tmp.push_back(p[k]);for(int k=bq;k<c;k++)tmp.push_back(p[k]);for(int k=a;k<bq;k++)tmp.push_back(p[k]);
   for(int k=a;k<d;k++)p[k]=tmp[k-a];rebuild(a,d);mvX++;tryBest();continue;
  }
  // heat-bath insertion of a segment within +-DM
  int len=1;
  if(MR&&rd01()<MR){static const int lo[4]={1,4,9,25},hi[4]={3,8,24,64};int c=ri(4);len=lo[c]+ri(hi[c]-lo[c]+1);if(len>n/2)len=max(1,n/2);}
  else while(len<LM&&(rnd()&1))len++;
  int i=ri(n-len+1);
  if(WB){int i2=ri(n-len+1);auto inl=[&](int q){return q?w(p[q-1],p[q]):1e9f;};if(inl(i2)<inl(i))i=i2;}int x1=p[i],xl=p[i+len-1];
  int a=i?p[i-1]:-1,b=i+len<n?p[i+len]:-1;
  double rem=0;if(a>=0)rem-=w(a,x1);if(b>=0)rem-=w(xl,b);if(a>=0&&b>=0)rem+=w(a,b);
  double OX=PO[i+len]-PO[i],PX=PP[i+len]-PP[i];
  int slo=-n,shi=n;++stamp;for(int k=i;k<i+len;k++){int x=p[k];slo=max(slo,l[x]-k);shi=min(shi,r[x]-k);mark[x]=stamp;}
  float Tf=(float)T,bestv=gum[rnd()&65535]*Tf;int bj=-1;double bdC=0;
  {double dC=0;int jmax=min(n-1,i+len-1+DM);
   for(int j=i+len;j<=jmax;j++){int y=p[j];
    if(j-len<l[y])break;
    if(m){bool bad=false;for(int u:pred[y])if(mark[u]==stamp){bad=true;break;} if(bad)break;}
    dC+=o[y]*PX-OX*pin[y];int s=j-len+1-i;if(s>shi)break;
    if(s<slo)continue;
    int d=j+1<n?p[j+1]:-1;double ins=w(y,x1);if(d>=0)ins+=w(xl,d)-w(y,d);
    float v=(float)(rem+ins-kap*dC)+gum[rnd()&65535]*Tf;if(v>bestv){bestv=v;bj=j;bdC=dC;}}}
  {double dC=0;int jmin=max(0,i-DM);
   for(int j=i-1;j>=jmin;j--){int y=p[j];
    if(j+len>r[y])break;
    if(m){bool bad=false;for(int u:succ[y])if(mark[u]==stamp){bad=true;break;} if(bad)break;}
    dC+=OX*pin[y]-o[y]*PX;int s=j-i;if(s<slo)break;
    if(s>shi)continue;
    int c=j?p[j-1]:-1;double ins=w(xl,y);if(c>=0)ins+=w(c,x1)-w(c,y);
    float v=(float)(rem+ins-kap*dC)+gum[rnd()&65535]*Tf;if(v>bestv){bestv=v;bj=j;bdC=dC;}}}
  if(bj<0)continue;
  if(bj>=i+len)rotApply(i,i+len,bj+1,bdC);else rotApply(bj,i,i+len,bdC);
  mv++;tryBest();
 }
 p=best;rebuild(0,n);fullEval();
 fprintf(stderr,"{\"it\":%lld,\"mv\":%lld,\"mvG\":%lld,\"mvX\":%lld,\"obj\":%.6f,\"score\":%.5f,\"C/B\":%.4f,\"G\":%.0f,\"E\":%.2f,\"valid\":%d}\n",it,mv,mvG,mvX,trueObj(),100*(Q+G)/(Q+100.0*(n-1))*exp(-C/B)*exp(-.002*E),C/B,G,E,(int)validOrder(p));
 for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');
}
