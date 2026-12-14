// rr.cpp: ruin & recreate (region-limited) with SA acceptance. Ruin: k agents (strings or scattered) of a positional region [s,e);
// recreate: greedy best-slot insertion inside the region (exact link + exact cost deltas), random order with blinks.
// env: LS_SEC LS_T0 LS_T1 LS_SEED LS_INIT LS_RMIN LS_RMAX LS_KMIN LS_KMAX LS_BLINK LS_ORD (0 random,1 rank) LS_STR (prob string ruin)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static double cpuSec(){return double(clock())/CLOCKS_PER_SEC;}
static int gc(){static char b[1<<16];static size_t p=0,z=0;if(p==z){z=fread(b,1,sizeof b,stdin);p=0;if(!z)return -1;}return b[p++];}
static double num(){int c;do c=gc();while(c>=0&&c<=32);long long v=0;while(c>='0'&&c<='9'){v=v*10+c-'0';c=gc();}double x=(double)v;if(c=='.'){double d=.1;while((c=gc())>='0'&&c<='9'){x+=(c-'0')*d;d*=.1;}}return x;}
static uint64_t rs=88172645463325252ULL;static inline uint32_t rnd(){rs^=rs<<7;rs^=rs>>9;return (uint32_t)(rs>>11);}
static inline int ri(int m){return (int)(((uint64_t)rnd()*(uint32_t)m)>>32);}
static inline double rd(){return rnd()*(1.0/4294967296.0);}
static double envd(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}
int n;double L0,B,Q;vector<double> o,pin,pout;vector<float> S,R,W;vector<vector<int>> succ,pred;vector<int> l,r;
vector<int> p,pos;vector<double> PO,PP;double C,G,E;
static inline float w(int a,int b){return W[(size_t)a*n+b];}
static inline float sv(int a,int b){return S[(size_t)a*n+b];}
static inline float rv(int a,int b){return R[(size_t)a*n+b];}
void rebuild(int a,int b){for(int k=a;k<b;k++){pos[p[k]]=k;PO[k+1]=PO[k]+o[p[k]];PP[k+1]=PP[k]+pin[p[k]];}}
void fullEval(){C=0;G=0;E=0;for(int k=0;k<n;k++){C+=pin[p[k]]*(L0+PO[k])+pout[p[k]]*o[p[k]];if(k){G+=sv(p[k-1],p[k]);E+=rv(p[k-1],p[k]);}}}
double trueObj(){return log(Q+G)-C/B-.002*E;}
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
 if(getenv("LS_INIT"))D0=Q+G;
 auto buildW=[&](double Dq){float lam=(float)(.002*Dq);for(size_t i=0;i<(size_t)n*n;i++)W[i]=S[i]-lam*R[i];};
 buildW(D0);double Dq=D0;
 const double T0=envd("LS_T0",10),T1=envd("LS_T1",1);
 const int RMIN=(int)envd("LS_RMIN",20),RMAX=(int)envd("LS_RMAX",60),KMIN=(int)envd("LS_KMIN",2),KMAX=(int)envd("LS_KMAX",10),ORD=(int)envd("LS_ORD",0);
 const double BLINK=envd("LS_BLINK",0.02),PSTR=envd("LS_STR",0.5);
 vector<int> best=p;bool vb=validOrder(p)&&C<=B;double bestObj=vb?trueObj():-1e300;
 vector<int> inR(n,0);int stamp=0;vector<int> seq,rem,nseq;seq.reserve(n);rem.reserve(n);
 vector<double> pre;pre.reserve(n+2);
 ll it=0,acc=0;double T=T0,kap=Dq/B,frac=0;
 static bool chk=getenv("LS_CHECK")!=0;
 vector<float> lg(1<<16);for(int i=0;i<65536;i++)lg[i]=(float)log((i+.5)/65536.);
 while(true){
  if((it&63)==0){double el=cpuSec();if(el>=limit)break;frac=el/limit;T=T0*pow(T1/T0,frac);
   if((it&((1<<14)-1))==0){Dq=Q+G;buildW(Dq);}kap=Dq/B;}
  it++;
  int len=RMIN+ri(RMAX-RMIN+1);if(len>n)len=n;int s=ri(n-len+1),e=s+len;
  ++stamp;rem.clear();
  int k=KMIN+ri(KMAX-KMIN+1);if(k>len)k=len;
  if(rd()<PSTR){ // strings: up to 3 strings
   int ns=1+ri(3);for(int t=0;t<ns&&(int)rem.size()<k;t++){int sl=1+ri(max(1,k/ns));int st=s+ri(len);for(int q=st;q<min(e,st+sl);q++){int x=p[q];if(inR[x]!=stamp){inR[x]=stamp;rem.push_back(x);}}}
  }else{while((int)rem.size()<k){int x=p[s+ri(len)];if(inR[x]!=stamp){inR[x]=stamp;rem.push_back(x);}}}
  seq.clear();for(int q=s;q<e;q++)if(inR[p[q]]!=stamp)seq.push_back(p[q]);
  // insertion order
  if(ORD==1)sort(rem.begin(),rem.end(),[&](int a,int b){return o[a]*pin[b]<o[b]*pin[a];});
  else for(int i=(int)rem.size()-1;i>0;i--)swap(rem[i],rem[ri(i+1)]);
  int a0=s?p[s-1]:-1,b0=e<n?p[e]:-1;
  double Obef=PO[s],Paft=PP[n]-PP[e];
  bool fail=false;int left=(int)rem.size();
  for(int x:rem){left--;
   int m2=(int)seq.size();
   // precedence range among present seq agents
   int lo=0,hi=m2;
   if(m){for(int u:pred[x]){if(inR[u]==stamp+1000000000)continue;}
    for(int q=0;q<m2;q++){int y=seq[q];for(int u:pred[x])if(u==y){lo=max(lo,q+1);}for(int v:succ[x])if(v==y){hi=min(hi,q);}}}
   if(lo>hi){fail=true;break;}
   // window necessary conditions: final pos = s+slot+(#later insertions before it) in [s+slot, s+slot+left]
   int wlo=max(lo,l[x]-s-left),whi=min(hi,r[x]-s);if(wlo>whi){fail=true;break;}
   // prefix O and suffix pin within seq
   double Oacc=0;for(int q=0;q<wlo;q++)Oacc+=o[seq[q]];
   double Psuf=0;for(int q=wlo;q<m2;q++)Psuf+=pin[seq[q]];
   double bv=-1e300;int bs=-1;
   for(int q=wlo;q<=whi;q++){
    int pr=q?seq[q-1]:a0,nx=q<m2?seq[q]:b0;
    double dl=0;if(pr>=0)dl+=w(pr,x);if(nx>=0)dl+=w(x,nx);if(pr>=0&&nx>=0)dl-=w(pr,nx);
    double dc=pin[x]*(Obef+Oacc)+o[x]*(Paft+Psuf);
    double v=dl-kap*dc;
    if(v>bv&&(bs<0||rd()>=BLINK)){bv=v;bs=q;}
    if(q<m2){Oacc+=o[seq[q]];Psuf-=pin[seq[q]];}
   }
   seq.insert(seq.begin()+bs,x);
  }
  if(fail)continue;
  // exact delta over region: links [s-1..e], internal pairwise cost
  double dG=0,dE=0,dC=0;
  {int prv=a0;for(int q=s;q<e;q++){int y=p[q];if(prv>=0){dG-=sv(prv,y);dE-=rv(prv,y);}prv=y;}if(prv>=0&&b0>=0){dG-=sv(prv,b0);dE-=rv(prv,b0);}
   prv=a0;for(int q=0;q<len;q++){int y=seq[q];if(prv>=0){dG+=sv(prv,y);dE+=rv(prv,y);}prv=y;}if(prv>=0&&b0>=0){dG+=sv(prv,b0);dE+=rv(prv,b0);}
   double oacc=0,c0=0,c1=0;for(int q=s;q<e;q++){c0+=pin[p[q]]*oacc;oacc+=o[p[q]];}oacc=0;for(int q=0;q<len;q++){c1+=pin[seq[q]]*oacc;oacc+=o[seq[q]];}dC=c1-c0;}
  double dF=log((Q+G+dG)/(Q+G))-dC/B-.002*dE;
  if(dF<0&&dF<T/Dq*lg[rnd()&65535])continue;
  // windows final check
  bool ok=true;for(int q=0;q<len&&ok;q++){int y=seq[q];if(s+q<l[y]||s+q>r[y])ok=false;}
  if(!ok)continue;
  if(m){ // precedence check vs agents outside region: region agents' preds must be before s, succs after e (true before; unchanged); inside handled by ranges
  }
  for(int q=0;q<len;q++)p[s+q]=seq[q];rebuild(s,e);G+=dG;E+=dE;C+=dC;acc++;
  if(chk){double g=G,e2=E,c=C;fullEval();if(fabs(g-G)>1e-3||fabs(e2-E)>1e-3||fabs(c-C)>1||!validOrder(p)){fprintf(stderr,"MISMATCH %f %f %f %f %f %f valid %d\n",g,G,e2,E,c,C,(int)validOrder(p));exit(1);}}
  if(C<=B){double t=trueObj();if(t>bestObj){bestObj=t;best=p;}}
 }
 p=best;rebuild(0,n);fullEval();
 fprintf(stderr,"{\"it\":%lld,\"acc\":%lld,\"obj\":%.6f,\"score\":%.5f,\"C/B\":%.4f,\"G\":%.0f,\"E\":%.2f,\"valid\":%d}\n",it,acc,trueObj(),100*(Q+G)/(Q+100.0*(n-1))*exp(-C/B)*exp(-.002*E),C/B,G,E,(int)validOrder(p));
 for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');
}
