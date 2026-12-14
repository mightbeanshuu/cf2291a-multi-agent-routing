// hb.cpp: heat-bath segment-insertion annealer (Gumbel-max sampling over all insertion points within +-D).
// env: LS_SEC LS_T0 LS_T1 (S-points) LS_D LS_L LS_SEED LS_INIT LS_KAP0 (cost weight multiplier at start) LS_X (prob of exchange move)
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
void rebuild(int a,int b){for(int k=a;k<b;k++){pos[p[k]]=k;PO[k+1]=PO[k]+o[p[k]];PP[k+1]=PP[k]+pin[p[k]];}}
void fullEval(){C=0;G=0;E=0;for(int k=0;k<n;k++){C+=pin[p[k]]*(L0+PO[k])+pout[p[k]]*o[p[k]];if(k){G+=S[(size_t)p[k-1]*n+p[k]];E+=R[(size_t)p[k-1]*n+p[k]];}}}
double trueObj(){return log(Q+G)-C/B-.002*E;}
int main(){
 n=(int)num();L0=num();B=num();o.resize(n);pin.resize(n);pout.resize(n);Q=0;
 for(int i=0;i<n;i++){Q+=num();o[i]=num();pin[i]=num();pout[i]=num();}
 S.resize((size_t)n*n);R.resize((size_t)n*n);W.resize((size_t)n*n);
 for(auto&x:S)x=(float)num();for(auto&x:R)x=(float)num();
 int m=(int)num();succ.assign(n,{});pred.assign(n,{});vector<int> indeg(n,0);
 for(int k=0;k<m;k++){int u=(int)num()-1,v=(int)num()-1;succ[u].push_back(v);pred[v].push_back(u);indeg[v]++;}
 l.resize(n);r.resize(n);for(int i=0;i<n;i++){l[i]=(int)num()-1;r[i]=(int)num()-1;}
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
 // weights in S-points: W = S - lam R, lam = .002 (Q+G); cost weight kap = (Q+G)/B
 double D0=Q+G;
 auto buildW=[&](double Dq){float lam=(float)(.002*Dq);for(size_t i=0;i<(size_t)n*n;i++)W[i]=S[i]-lam*R[i];};
 { double s=0;for(int i=0;i<n;i++){float mx=0;for(int j=0;j<n;j++)if(i!=j)mx=max(mx,S[(size_t)i*n+j]);s+=mx;} D0=Q+.85*s; }
 buildW(D0);double Dq=D0;
 const double T0=envd("LS_T0",15),T1=envd("LS_T1",2),KAP0=envd("LS_KAP0",1.0);
 const int DM=(int)envd("LS_D",60),LM=(int)envd("LS_L",4);
 vector<float> gum(1<<16);{mt19937 g(12345);uniform_real_distribution<double> U(1e-12,1);for(auto&x:gum)x=(float)(-log(-log(U(g))));}
 vector<int> best=p;bool vb=validOrder(p)&&C<=B;double bestObj=vb?trueObj():-1e300;
 vector<int> mark(n,0);int stamp=0;
 ll it=0,mv=0;double T=T0,kap=KAP0*Dq/B,frac=0;
 vector<int> tmp;tmp.reserve(n);
 while(true){
  if((it&255)==0){double el=cpuSec();if(el>=limit)break;frac=el/limit;T=T0*pow(T1/T0,frac);
   if((it&((1<<16)-1))==0){Dq=Q+G;buildW(Dq);}
   double km=KAP0+(1-KAP0)*min(1.0,frac/0.7);kap=km*Dq/B;}
  it++;
  int len=1;while(len<LM&&(rnd()&1))len++;
  int i=ri(n-len+1);int x1=p[i],xl=p[i+len-1];
  int a=i?p[i-1]:-1,b=i+len<n?p[i+len]:-1;
  double rem=0;if(a>=0)rem-=w(a,x1);if(b>=0)rem-=w(xl,b);if(a>=0&&b>=0)rem+=w(a,b);
  double OX=PO[i+len]-PO[i],PX=PP[i+len]-PP[i];
  // allowed shift range for the segment by its own windows
  int slo=-n,shi=n;++stamp;for(int k=i;k<i+len;k++){int x=p[k];slo=max(slo,l[x]-k);shi=min(shi,r[x]-k);mark[x]=stamp;}
  float bestv=gum[rnd()&65535]*(float)T; int bj=-1; double bpred=0; // stay option value 0
  float invT=1.f;(void)invT;
  // scan right: insert after position j (j>=i+len), i.e. between p[j] and p[j+1]
  {double dC=0;int jmax=min(n-1,i+len-1+DM);
   for(int j=i+len;j<=jmax;j++){int y=p[j];
    if(y<0)break; // passing y: y shifts left by len
    if(j-len<l[y])break;
    bool bad=false;for(int u:pred[y])if(mark[u]==stamp){bad=true;break;} if(bad)break;
    dC+=o[y]*PX-OX*pin[y];int s=j-len+1-i;if(s>shi)break;
    if(s<slo)continue;
    int d=j+1<n?p[j+1]:-1;double ins=w(y,x1);if(d>=0)ins+=w(xl,d)-w(y,d);
    float v=(float)(rem+ins-kap*dC)+gum[rnd()&65535]*(float)T;if(v>bestv){bestv=v;bj=j;bpred=rem+ins-kap*dC;}}}
  // scan left: insert before position j (j<i), i.e. between p[j-1] and p[j]
  {double dC=0;int jmin=max(0,i-DM);
   for(int j=i-1;j>=jmin;j--){int y=p[j];
    if(j+len>r[y])break;
    bool bad=false;for(int u:succ[y])if(mark[u]==stamp){bad=true;break;} if(bad)break;
    dC+=OX*pin[y]-o[y]*PX;int s=j-i;if(s<slo)break;
    if(s>shi)continue;
    int c=j?p[j-1]:-1;double ins=w(xl,y);if(c>=0)ins+=w(c,x1)-w(c,y);
    float v=(float)(rem+ins-kap*dC)+gum[rnd()&65535]*(float)T;if(v>bestv){bestv=v;bj=j;bpred=rem+ins-kap*dC;}}}
  if(bj<0)continue;
  double oldLin=0;static bool chk=getenv("LS_CHECK")!=0; if(chk){for(int k=1;k<n;k++)oldLin+=w(p[k-1],p[k]);oldLin-=kap*C;}
  // apply
  int lo,hi;
  if(bj>=i+len){lo=i;hi=bj+1;rotate(p.begin()+i,p.begin()+i+len,p.begin()+bj+1);}
  else{lo=bj;hi=i+len;rotate(p.begin()+bj,p.begin()+i,p.begin()+i+len);}
  // exact update of G,E,C
  {double g0=0,e0=0,g1=0,e1=0;int a0=lo?p[lo-1]:-1;(void)a0;
   // recompute links over [lo-1,hi] and cost over the range via prefix sums
   // old values: use tmp copy approach: simpler to recompute delta from scratch on the range
   }
  mv++;
  rebuild(lo,hi);
  // recompute G,E,C fully every move is O(n): acceptable? do incremental: recompute range terms
  {double g=0,e=0,c=0;for(int k=0;k<n;k++){c+=pin[p[k]]*(L0+PO[k]);if(k){g+=S[(size_t)p[k-1]*n+p[k]];e+=R[(size_t)p[k-1]*n+p[k]];}}
   double cf=0;for(int k=0;k<n;k++)cf+=pout[p[k]]*o[p[k]];C=c+cf;G=g;E=e;}
  if(chk){double nl=0;for(int k=1;k<n;k++)nl+=w(p[k-1],p[k]);nl-=kap*C;if(fabs(nl-oldLin-bpred)>1e-2*max(1.0,fabs(bpred)))fprintf(stderr,"MISMATCH pred %.4f act %.4f bj %d i %d len %d\n",bpred,nl-oldLin,bj,i,len);}
  if(C<=B){double t=trueObj();if(t>bestObj){bestObj=t;best=p;}}
 }
 p=best;rebuild(0,n);fullEval();
 fprintf(stderr,"{\"it\":%lld,\"mv\":%lld,\"obj\":%.6f,\"score\":%.5f,\"C/B\":%.4f,\"G\":%.0f,\"E\":%.2f,\"valid\":%d}\n",it,mv,trueObj(),100*(Q+G)/(Q+100.0*(n-1))*exp(-C/B)*exp(-.002*E),C/B,G,E,(int)validOrder(p));
 for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');
}
