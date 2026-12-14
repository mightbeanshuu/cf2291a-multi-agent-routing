// fb3: FRONTIER beam with an EXACT residual-assignment value-to-go per state (incremental Hungarian).
// Agents are processed in Smith-rank order; state = path fragments over processed ranks (sorted by composite ratio).
// Value-to-go = max-weight assignment: rows = open tails + future agents + dummy, cols = open heads + future agents + dummy,
// weights = adjusted link values (link value - crude cost-to-realise). Children inherit the parent's matching and duals and
// repair them with 0-3 shortest augmenting paths. Ignores windows/precedence (prototype).
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <numeric>
#include <queue>
#include <vector>
using namespace std;
static double envd(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}
static const int MAXF=120;
struct Fr{short h,t;int O,P;};
struct St{double val,cst,ap,sc;uint64_t hash;int nf,par,slot;short pr,su;Fr f[MAXF];};
struct Ch{float sc;int par;short i,j;unsigned char op;};
static inline uint64_t mix(uint64_t x){x^=x>>33;x*=0xff51afd7ed558ccdULL;x^=x>>33;x*=0xc4ceb9fe1a85ec53ULL;x^=x>>33;return x;}
static inline uint64_t fh(const Fr&f){return mix(((uint64_t)(unsigned short)f.h<<48)^((uint64_t)(unsigned short)f.t<<32)^(uint64_t)(unsigned)f.O);}
// ---- assignment machinery ----
static int N1;static vector<float> AA; // (n+1)x(n+1) adjusted link values, index n = dummy
static vector<float> dist_,rowD_;static vector<short> way_,ulist_,rowsVis_;static vector<char> used_;
static long long g_steps=0,g_aug=0,g_fail=0;
static const float INF=1e30f;
// one shortest augmenting path from free row r0. Active cols: heads[0..nh) (ranks<=x), x+1..n. Rows<=x cannot use head cols.
static bool augment(float*u,float*v,short*RM,short*CM,int r0,int x,const short*heads,int nh){
 const int n=N1-1;g_aug++;float*dist=dist_.data();short*way=way_.data();char*used=used_.data();
 for(int k=0;k<nh;k++){dist[heads[k]]=INF;used[heads[k]]=0;}
 for(int j=x+1;j<=n;j++){dist[j]=INF;used[j]=0;}
 int nu=0,nr=0,i0=r0,jfin=-1;float D=0;
 while(true){
  rowsVis_[nr]=(short)i0;rowD_[nr]=D;nr++;g_steps++;
  const float ui=u[i0]+D;const float*a=AA.data()+(size_t)i0*N1;float best=INF;int j1=-1;
  if(i0>x){for(int k=0;k<nh;k++){const int j=heads[k];if(used[j])continue;const float c=ui+v[j]-a[j];if(c<dist[j]){dist[j]=c;way[j]=(short)i0;}if(dist[j]<best){best=dist[j];j1=j;}}}
  else{for(int k=0;k<nh;k++){const int j=heads[k];if(!used[j]&&dist[j]<best){best=dist[j];j1=j;}}}
  for(int j=x+1;j<=n;j++){if(used[j])continue;const float c=ui+v[j]-a[j];if(c<dist[j]){dist[j]=c;way[j]=(short)i0;}if(dist[j]<best){best=dist[j];j1=j;}}
  if(j1<0||best>=INF/2){g_fail++;return false;}
  used[j1]=1;ulist_[nu++]=(short)j1;D=best;
  if(CM[j1]==-1){jfin=j1;break;}
  i0=CM[j1];
 }
 for(int k=0;k<nr;k++)u[rowsVis_[k]]-=D-rowD_[k];
 for(int k=0;k<nu;k++){const int j=ulist_[k];v[j]+=D-dist[j];}
 for(int j=jfin;;){const int i=way[j];const int pj=RM[i];RM[i]=(short)j;CM[j]=(short)i;if(i==r0)break;j=pj;}
 return true;
}
int main(){
 int n;double L0d,Bd;if(scanf("%d %lf %lf",&n,&L0d,&Bd)!=3)return 1;
 vector<double> q(n),o(n),pin(n),pout(n);double Q=0;
 for(int i=0;i<n;i++){if(scanf("%lf %lf %lf %lf",&q[i],&o[i],&pin[i],&pout[i])!=4)return 1;Q+=q[i];}
 vector<double> S((size_t)n*n),R((size_t)n*n);
 for(auto&x:S)if(scanf("%lf",&x)!=1)return 1;
 for(auto&x:R)if(scanf("%lf",&x)!=1)return 1;
 const int W=(int)envd("FW",300),KT=(int)envd("FKT",6),KH=(int)envd("FKH",6),PRE=(int)envd("FPRE",3);
 const double HT=envd("FHT",1.0),LAM=envd("FLAM",1.0),KAP=envd("FKAP",1.0),PHI=envd("FPHI",0.0),BR=envd("FBR",0.0);const int BM=(int)envd("FBM",12);
 const int PASSES=(int)envd("FPASS",1);const double PEN=envd("FPEN",1.0);const int DBG=(int)envd("FDBG",0);
 vector<int> sm(n);iota(sm.begin(),sm.end(),0);
 stable_sort(sm.begin(),sm.end(),[&](int a,int b){return o[a]*pin[b]<o[b]*pin[a];});
 vector<double> oR(n),pR(n);for(int t=0;t<n;t++){oR[t]=o[sm[t]];pR[t]=pin[sm[t]];}
 double Gest=envd("FGEST",90.0)*(n-1);vector<int> bestOrder;double bestObj=-1e300;
 auto exactObj=[&](const vector<int>&ord){double G=0,E=0,C=0,T=L0d;for(int k=0;k<n;k++){int a=ord[k];C+=pin[a]*T+pout[a]*o[a];T+=o[a];if(k){G+=S[(size_t)ord[k-1]*n+a];E+=R[(size_t)ord[k-1]*n+a];}}return log(Q+G)-C/Bd-.002*E;};
 vector<int> orank;
 if(getenv("FORACLE")){FILE*f=fopen(getenv("FORACLE"),"r");vector<int> inv(n);for(int t=0;t<n;t++)inv[sm[t]]=t;int a;while(f&&fscanf(f,"%d",&a)==1)orank.push_back(inv[a-1]);if(f)fclose(f);if((int)orank.size()!=n)orank.clear();}
 const int OSEED=(int)envd("FOSEED",-1);
 N1=n+1;dist_.resize(N1);rowD_.resize(N1+2);way_.resize(N1);ulist_.resize(N1+2);rowsVis_.resize(N1+2);used_.resize(N1);
 for(int pass=0;pass<PASSES;pass++){
 const double alpha=1.0/max(1.0,Q+Gest),invB=LAM/Bd;
 vector<float> Wt((size_t)n*n);
 for(int a=0;a<n;a++)for(int b=0;b<n;b++)Wt[(size_t)a*n+b]=(float)(alpha*S[(size_t)sm[a]*n+sm[b]]-.002*R[(size_t)sm[a]*n+sm[b]]);
 // adjusted link values, full matrix: forward u->v (u<v): agents r between go before u or after v; backward v->u adds the pair itself
 AA.assign((size_t)N1*N1,0.f);
 for(int u=0;u<n;u++){double sf=0;
  for(int v=u+1;v<n;v++){
   // incremental: sf(u,v)=sum_{r in (u,v)} min(x_r,y_rv) is not prefix-summable (y depends on v) -> direct sum
   sf=0;const double ov=oR[v],pv=pR[v],ou=oR[u],pu=pR[u];
   for(int r=u+1;r<v;r++){const double x=oR[r]*pu-ou*pR[r],y=ov*pR[r]-oR[r]*pv;sf+=x<y?x:y;}
   const double sb=sf+ov*pu-ou*pv;
   AA[(size_t)u*N1+v]=(float)(Wt[(size_t)u*n+v]-KAP*sf/Bd);AA[(size_t)v*N1+u]=(float)(Wt[(size_t)v*n+u]-KAP*sb/Bd);}
  AA[(size_t)u*N1+u]=(float)-PEN;}
 AA[(size_t)n*N1+n]=(float)-PEN;
 const double PF=PHI*alpha*100*2; // per-fragment penalty
 const int CAP=max(PRE*W,W)+2;
 vector<float> pu[2],pv[2];vector<short> prm[2],pcm[2];
 for(int c=0;c<2;c++){pu[c].resize((size_t)CAP*N1);pv[c].resize((size_t)CAP*N1);prm[c].resize((size_t)CAP*N1);pcm[c].resize((size_t)CAP*N1);}
 int pc=0; // pool holding cur
 vector<St> cur,nxt,tmp;cur.reserve(W);nxt.reserve(W);tmp.reserve(CAP);
 // residual assignment from scratch for a state at frontier x (ranks<=x processed)
 auto scratch=[&](St&s,int pool,int slot,int x)->bool{
  float*u=pu[pool].data()+(size_t)slot*N1,*v=pv[pool].data()+(size_t)slot*N1;short*RM=prm[pool].data()+(size_t)slot*N1,*CM=pcm[pool].data()+(size_t)slot*N1;
  short heads[MAXF];for(int i=0;i<s.nf;i++)heads[i]=s.f[i].h;
  for(int i=0;i<N1;i++){RM[i]=CM[i]=-2;u[i]=v[i]=0;}
  vector<int> rows;for(int i=0;i<s.nf;i++)rows.push_back(s.f[i].t);for(int i=x+1;i<=n;i++)rows.push_back(i);
  for(int i=0;i<s.nf;i++)CM[heads[i]]=-1;for(int j=x+1;j<=n;j++)CM[j]=-1;
  for(int i:rows){RM[i]=-1;float m=-INF;const float*a=AA.data()+(size_t)i*N1;if(i>x)for(int k=0;k<s.nf;k++)m=max(m,a[heads[k]]);for(int j=x+1;j<=n;j++)m=max(m,a[j]);u[i]=m;}
  for(int i:rows)if(!augment(u,v,RM,CM,i,x,heads,s.nf))return false;
  double ap=0;for(int i:rows)ap+=AA[(size_t)i*N1+RM[i]];s.ap=ap;s.slot=slot;return true;};
 auto bridge=[&](const Fr*f,int nf,int x)->double{double br=0;if(BR>0&&x+1<n){double SP=0,SO=0;const int y1=min(n-1,x+BM);for(int kf=nf-1;kf>=1;kf--){SP+=f[kf].P;SO+=f[kf].O;double m=1e300;for(int y=x+1;y<=y1;y++){double c=oR[y]*SP-pR[y]*SO;if(c<m)m=c;}if(m>0)br+=m;}}return br;};
 {St s;memset(&s,0,sizeof s);if(!scratch(s,pc,0,-1)){fprintf(stderr,"initial assignment failed\n");return 5;}cur.push_back(s);
  if(DBG)fprintf(stderr,"initial AP value %.1f S-units (%.2f per link), augment steps %lld\n",s.ap/alpha,s.ap/alpha/(n-1),g_steps);}
 vector<int> hp((size_t)n*W);vector<short> hpr((size_t)n*W),hsu((size_t)n*W);
 vector<Ch> ch;vector<int> ord2;
 int hb=10;while((1<<hb)<8*CAP)hb++;vector<uint64_t> hk((size_t)1<<hb);vector<int> hs((size_t)1<<hb,-1);
 double preO[MAXF+1],sufP[MAXF+2];int tl[MAXF],hl[MAXF];
 long long nmat=0,nch=0;
 for(int x=0;x<n;x++){
  ch.clear();const double ox=oR[x],px=pR[x];const int rem=n-1-x;
  for(int pi=0;pi<(int)cur.size();pi++){const St&s=cur[pi];const int F=s.nf;
   const float*u=pu[pc].data()+(size_t)s.slot*N1,*v=pv[pc].data()+(size_t)s.slot*N1;
   preO[0]=0;for(int i=0;i<F;i++)preO[i+1]=preO[i]+s.f[i].O;sufP[F]=0;for(int i=F-1;i>=0;i--)sufP[i]=sufP[i+1]+s.f[i].P;
   const double base=s.val-invB*s.cst+HT*s.ap;
   auto posOf=[&](double O,double P){int lo=0,hi=F;while(lo<hi){int m=(lo+hi)>>1;if((double)s.f[m].O*P<O*(double)s.f[m].P)lo=m+1;else hi=m;}return lo;};
   if(F<MAXF&&F<=rem){double dc=px*preO[F];ch.push_back(Ch{(float)(base-invB*dc-PF*(F+1)),pi,-1,-1,0});}
   // candidate tails / heads: smallest reduced cost of the link to x
   int nt=0,nh=0;
   {float bt[32],bh[32];const float ux=u[x],vx=v[x];const float*ax=AA.data()+(size_t)x*N1;
    for(int i=0;i<F;i++){float rc=u[s.f[i].t]+vx-AA[(size_t)s.f[i].t*N1+x];int k=nt;if(k<KT){nt++;}else if(rc>=bt[KT-1])k=-1;else k=KT-1;if(k>=0){while(k>0&&bt[k-1]>rc){bt[k]=bt[k-1];tl[k]=tl[k-1];k--;}bt[k]=rc;tl[k]=i;}
     float rd=ux+v[s.f[i].h]-ax[s.f[i].h];k=nh;if(k<KH){nh++;}else if(rd>=bh[KH-1])k=-1;else k=KH-1;if(k>=0){while(k>0&&bh[k-1]>rd){bh[k]=bh[k-1];hl[k]=hl[k-1];k--;}bh[k]=rd;hl[k]=i;}}}
   if(F-1<=rem){
   for(int a=0;a<nt;a++){const int i=tl[a];const Fr&f=s.f[i];const double O2=f.O+ox,P2=f.P+px;
    double dc=px*f.O;dc-=f.O*sufP[i+1]+f.P*preO[i];
    int qq=posOf(O2,P2);double bO=preO[qq]-(i<qq?f.O:0),aP=sufP[qq]-(i>=qq?f.P:0);dc+=bO*P2+O2*aP;
    ch.push_back(Ch{(float)(base+Wt[(size_t)f.t*n+x]-invB*dc-HT*(u[f.t]+v[x])-PF*F),pi,(short)i,-1,1});}
   for(int b=0;b<nh;b++){const int j=hl[b];const Fr&f=s.f[j];const double O2=f.O+ox,P2=f.P+px;
    double dc=ox*f.P;dc-=f.O*sufP[j+1]+f.P*preO[j];
    int qq=posOf(O2,P2);double bO=preO[qq]-(j<qq?f.O:0),aP=sufP[qq]-(j>=qq?f.P:0);dc+=bO*P2+O2*aP;
    ch.push_back(Ch{(float)(base+Wt[(size_t)x*n+f.h]-invB*dc-HT*(u[x]+v[f.h])-PF*F),pi,-1,(short)j,2});}
   }
   for(int a=0;a<nt;a++)for(int b=0;b<nh;b++){const int i=tl[a],j=hl[b];if(i==j)continue;const Fr&f=s.f[i];const Fr&g=s.f[j];
    const double O2=f.O+ox+g.O,P2=f.P+px+g.P;
    double dc=px*f.O+(double)g.P*(f.O+ox);
    const int lo=min(i,j),hi=max(i,j);
    dc-=s.f[lo].O*sufP[lo+1]+s.f[lo].P*preO[lo]+s.f[hi].O*sufP[hi+1]+s.f[hi].P*preO[hi]-(double)s.f[lo].O*s.f[hi].P;
    int qq=posOf(O2,P2);double bO=preO[qq]-(i<qq?f.O:0)-(j<qq?g.O:0),aP=sufP[qq]-(i>=qq?f.P:0)-(j>=qq?g.P:0);dc+=bO*P2+O2*aP;
    ch.push_back(Ch{(float)(base+Wt[(size_t)f.t*n+x]+Wt[(size_t)x*n+g.h]-invB*dc-HT*(u[f.t]+v[x]+u[x]+v[g.h])-PF*(F-1)),pi,(short)i,(short)j,3});}
  }
  if(ch.empty()){fprintf(stderr,"dead at %d\n",x);return 2;}
  nch+=ch.size();
  // children in decreasing order of the dual upper bound; exact value by repairing the parent's assignment; stop when the bound cannot enter the top W
  const int want=min((int)ch.size(),PRE*W);
  if((int)ch.size()>want)nth_element(ch.begin(),ch.begin()+want,ch.end(),[](const Ch&a,const Ch&b){return a.sc>b.sc;});
  sort(ch.begin(),ch.begin()+want,[](const Ch&a,const Ch&b){return a.sc>b.sc;});
  tmp.clear();const int tp=1-pc;priority_queue<double,vector<double>,greater<double>> topw;
  for(int c=0;c<want;c++){const Ch&k=ch[c];const St&s=cur[k.par];
   if((int)topw.size()>=W&&(double)k.sc<=topw.top())break;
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
   {size_t slot=h>>(64-hb);bool dup=false;
    while(hs[slot]==x){if(hk[slot]==h){dup=true;break;}slot=(slot+1)&(((size_t)1<<hb)-1);}
    if(dup){tmp.pop_back();continue;}hs[slot]=x;hk[slot]=h;}
   // assignment repair
   const int sl=(int)tmp.size()-1;t.slot=sl;nmat++;
   float*u=pu[tp].data()+(size_t)sl*N1,*v=pv[tp].data()+(size_t)sl*N1;short*RM=prm[tp].data()+(size_t)sl*N1,*CM=pcm[tp].data()+(size_t)sl*N1;
   memcpy(u,pu[pc].data()+(size_t)s.slot*N1,sizeof(float)*N1);memcpy(v,pv[pc].data()+(size_t)s.slot*N1,sizeof(float)*N1);
   memcpy(RM,prm[pc].data()+(size_t)s.slot*N1,sizeof(short)*N1);memcpy(CM,pcm[pc].data()+(size_t)s.slot*N1,sizeof(short)*N1);
   int cand[8],nc=0;
   auto fix=[&](int i,int j){const int c=RM[i],r=CM[j];RM[i]=-2;CM[j]=-2;if(c==j)return;if(c>=0)CM[c]=-1;if(r>=0){RM[r]=-1;cand[nc++]=r;}};
   if(k.op==1)fix(pr,x);else if(k.op==2)fix(x,su);else if(k.op==3){fix(pr,x);fix(x,su);}
   if(CM[x]>=0&&CM[x]<x){const int r=CM[x];RM[r]=-1;CM[x]=-1;cand[nc++]=r;}
   if(RM[x]>=0&&RM[x]<x){const int c2=RM[x];CM[c2]=-1;RM[x]=-1;cand[nc++]=x;}
   short heads[MAXF];for(int i=0;i<t.nf;i++)heads[i]=t.f[i].h;
   bool ok=true;for(int a=0;a<nc&&ok;a++){const int r=cand[a];if(RM[r]==-1)ok=augment(u,v,RM,CM,r,x,heads,t.nf);}
   if(!ok){tmp.pop_back();continue;}
   double ap=0;for(int i=0;i<t.nf;i++)ap+=AA[(size_t)t.f[i].t*N1+RM[t.f[i].t]];for(int i=x+1;i<=n;i++)ap+=AA[(size_t)i*N1+RM[i]];
   t.ap=ap;t.sc=t.val-invB*t.cst+HT*ap-PF*t.nf-invB*BR*bridge(t.f,t.nf,x);
   topw.push(t.sc);if((int)topw.size()>W)topw.pop();
  }
  ord2.resize(tmp.size());iota(ord2.begin(),ord2.end(),0);sort(ord2.begin(),ord2.end(),[&](int a,int b){return tmp[a].sc>tmp[b].sc;});
  nxt.clear();
  for(int c=0;c<(int)ord2.size()&&(int)nxt.size()<W;c++){const St&t=tmp[ord2[c]];
   const int idx=(int)nxt.size();hp[(size_t)x*W+idx]=t.par;hpr[(size_t)x*W+idx]=t.pr;hsu[(size_t)x*W+idx]=t.su;nxt.push_back(t);}
  cur.swap(nxt);pc=tp;
  if(!orank.empty()&&(x==OSEED||x%10==9||x==n-1||getenv("FORALL"))){
   // oracle state at level x
   vector<int> opos(n);for(int k=0;k<n;k++)opos[orank[k]]=k;
   St t;memset(&t,0,sizeof t);double ic=0;vector<Fr> fr;
   for(int k=0;k<n;){if(orank[k]>x){k++;continue;}int j=k;double O=0,P=0;while(j<n&&orank[j]<=x){int a=orank[j];ic+=pR[a]*O;O+=oR[a];P+=pR[a];if(j>k)t.val+=Wt[(size_t)orank[j-1]*n+a];j++;}fr.push_back(Fr{(short)orank[k],(short)orank[j-1],(int)O,(int)P});k=j;}
   stable_sort(fr.begin(),fr.end(),[](const Fr&a,const Fr&b){return (double)a.O*b.P<(double)b.O*a.P;});
   double cr=0,so=0;t.nf=(int)fr.size();for(int i=0;i<t.nf;i++){t.f[i]=fr[i];cr+=so*fr[i].P;so+=fr[i].O;}
   t.cst=ic+cr;const bool ok=scratch(t,pc,CAP-1,x);
   t.sc=t.val-invB*t.cst+HT*t.ap-PF*t.nf-invB*BR*bridge(t.f,t.nf,x);
   const St&b=cur[0];const St&w=cur.back();int rank=0;for(auto&z:cur)if(z.sc>t.sc)rank++;
   fprintf(stderr,"OR x %3d rank %4d/%d  osc-best %7.1f osc-cut %7.1f | nf %2d vs %2d | val %7.1f cost %7.1f AP %7.1f (oracle minus best, S-units)%s\n",x,rank,(int)cur.size(),(t.sc-b.sc)/alpha,(t.sc-w.sc)/alpha,t.nf,b.nf,(t.val-b.val)/alpha,-invB*(t.cst-b.cst)/alpha,HT*(t.ap-b.ap)/alpha,ok?"":" SCRATCH-FAIL");
   if(x==OSEED){for(int y=0;y<=x;y++){int k=opos[y];int pr=(k>0&&orank[k-1]<y)?orank[k-1]:-1,su=(k+1<n&&orank[k+1]<y)?orank[k+1]:-1;hp[(size_t)y*W]=0;hpr[(size_t)y*W]=(short)pr;hsu[(size_t)y*W]=(short)su;}
    cur.clear();cur.push_back(t);fprintf(stderr,"seeded oracle state at level %d nf %d\n",x,t.nf);}
  }
  if(DBG&&(x%25==24||x==n-1)){const St&b=cur[0];double sm0=0;{double T=0;for(int r=0;r<=x;r++){sm0+=pR[r]*T;T+=oR[r];}}int mx=0;double av=0;for(auto&z:cur){mx=max(mx,z.nf);av+=z.nf;}
   fprintf(stderr,"x %d states %d nf0 %d nfavg %.1f nfmax %d regret0/B %.4f links %d | children %lld materialised %lld augments %lld steps %lld fails %lld | sc best %.1f cut %.1f\n",x,(int)cur.size(),b.nf,av/cur.size(),mx,(b.cst-sm0)/Bd,x+1-b.nf,nch,nmat,g_aug,g_steps,g_fail,b.sc/alpha,cur.back().sc/alpha);}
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
