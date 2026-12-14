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
 const int PASSES=(int)envd("FPASS",2);const double DFR=envd("FDFR",1);const int DK=4;
 vector<int> sm(n);iota(sm.begin(),sm.end(),0);
 stable_sort(sm.begin(),sm.end(),[&](int a,int b){return o[a]*pin[b]<o[b]*pin[a];});
 vector<double> oR(n),pR(n);for(int t=0;t<n;t++){oR[t]=o[sm[t]];pR[t]=pin[sm[t]];}
 vector<double> cO(n+1,0),cP(n+1,0);for(int t=0;t<n;t++){cO[t+1]=cO[t]+oR[t];cP[t+1]=cP[t]+pR[t];}
 double Gest=85.0*(n-1);vector<int> bestOrder;double bestObj=-1e300;
 auto exactObj=[&](const vector<int>&ord){double G=0,E=0,C=0,T=L0d;for(int k=0;k<n;k++){int a=ord[k];C+=pin[a]*T+pout[a]*o[a];T+=o[a];if(k){G+=S[(size_t)ord[k-1]*n+a];E+=R[(size_t)ord[k-1]*n+a];}}return log(Q+G)-C/Bd-.002*E;};
 for(int pass=0;pass<PASSES;pass++){
 const double alpha=1.0/max(1.0,Q+Gest),invB=LAM/Bd;
 vector<float> Wt((size_t)n*n);
 for(int a=0;a<n;a++)for(int b=0;b<n;b++)Wt[(size_t)a*n+b]=(float)(alpha*S[(size_t)sm[a]*n+sm[b]]-.002*R[(size_t)sm[a]*n+sm[b]]);

 vector<short> candO((size_t)n*n*DK,-1),candI((size_t)n*n*DK,-1);
 if(DFR!=0){
  for(int u=0;u<n;u++){
   vector<pair<double,int>> vo,vi;
   for(int x=n-1;x>=u;x--){
    int y=x+1;
    if(y<n&&y-u<=BAND){
     double reg=0;for(int k=u+1;k<y;k++)reg+=min(oR[k]*pR[u]-oR[u]*pR[k],oR[y]*pR[k]-oR[k]*pR[y]);
     vo.emplace_back(Wt[(size_t)u*n+y]-KAP*reg/Bd,y);
     vi.emplace_back(Wt[(size_t)y*n+u]-KAP*(reg+oR[y]*pR[u]-oR[u]*pR[y])/Bd,y);
     sort(vo.rbegin(),vo.rend());sort(vi.rbegin(),vi.rend());if((int)vo.size()>DK)vo.pop_back();if((int)vi.size()>DK)vi.pop_back();
    }
    for(int j=0;j<(int)vo.size();j++)candO[((size_t)u*n+x)*DK+j]=vo[j].second;
    for(int j=0;j<(int)vi.size();j++)candI[((size_t)u*n+x)*DK+j]=vi[j].second;
   }
  }
 }
 // lookahead tables: open tail u at frontier x=u+d: best adjusted forward link u->v, v>x; open head u: best backward link v->u, v>x
 const int D=BAND;vector<float> hO((size_t)n*(D+1)),hI((size_t)n*(D+1));
 {vector<double> a1(D+2),a2(D+2);double wsum=0;long long wc=0;
  for(int u=0;u<n;u++){
   // forward link u->v: between agents r (u<r<v) go before u (cost o_r pin_u - o_u pin_r) or after v (o_v pin_r - o_r pin_v)
   for(int k=1;k<=D;k++){int v=u+k;if(v>=n){a1[k]=a2[k]=-1e9;continue;}
    double sf=0,sb=oR[v]*pR[u]-oR[u]*pR[v];
    for(int r=u+1;r<v;r++){double x=oR[r]*pR[u]-oR[u]*pR[r],y=oR[v]*pR[r]-oR[r]*pR[v];sf+=min(x,y);sb+=min(x,y);}
    a1[k]=Wt[(size_t)u*n+v]-KAP*sf/Bd;a2[k]=Wt[(size_t)v*n+u]-KAP*sb/Bd;if(k<=32){wsum+=a1[k];wc++;}}
   double m1=-1e9,m2=-1e9;
   for(int d=D;d>=0;d--){ // candidates v>u+d i.e. k>=d+1
    if(d+1<=D){m1=max(m1,a1[d+1]);m2=max(m2,a2[d+1]);}
    hO[(size_t)u*(D+1)+d]=(float)m1;hI[(size_t)u*(D+1)+d]=(float)m2;}
  }
  const double fl=wc?wsum/wc:0; // mean adjusted link value: floor for ends without candidates
  for(size_t i=0;i<hO.size();i++){if(hO[i]<-1e8)hO[i]=(float)(fl-STALE*alpha*100);if(hI[i]<-1e8)hI[i]=(float)(fl-STALE*alpha*100);}
 }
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

   t.sc=(double)k.sc-invB*BR*br;
   if(DFR!=0&&x+1<n){
    const int nf=t.nf;double po[MAXF+1],pp[MAXF+1];po[0]=pp[0]=0;
    for(int j=0;j<nf;j++){po[j+1]=po[j]+t.f[j].O;pp[j+1]=pp[j]+t.f[j].P;}
    double oldH=0,newH=0;
    for(int j=0;j<nf;j++){
     const Fr&f=t.f[j];oldH+=HO(f.t,x)+HI(f.h,x);
     auto mergeCost=[&](int y,bool incoming){
      const double oy=oR[y],py=pR[y],O2=f.O+oy,P2=f.P+py;
      int lo=0,hi=nf;while(lo<hi){int mid=(lo+hi)/2;if((double)t.f[mid].O*P2<O2*t.f[mid].P)lo=mid+1;else hi=mid;}int qf=lo;
      lo=x+1;hi=n;while(lo<hi){int mid=(lo+hi)/2;if(oR[mid]*P2<O2*pR[mid])lo=mid+1;else hi=mid;}int qy=lo;
      double beforeO=po[qf]+cO[qy]-cO[x+1]-(j<qf?f.O:0)-(y<qy?oy:0);
      double afterP=pp[nf]-pp[qf]+cP[n]-cP[qy]-(j>=qf?f.P:0)-(y>=qy?py:0);
      double oldF=f.O*(pp[nf]-pp[j+1]+cP[n]-cP[x+1])+f.P*po[j];
      double oldY=oy*(cP[n]-cP[y+1])+py*(po[nf]+cO[y]-cO[x+1]);
      double internal=incoming?oy*f.P:(double)f.O*py;
      double delta=internal-oldF-oldY+(double)f.O*py+beforeO*P2+O2*afterP;
      return max(0.,delta);
     };
     double bo=-1e9,bi=-1e9;
     for(int a=-1;a<DK;a++){
      int yo=a<0?x+1:candO[((size_t)f.t*n+x)*DK+a];
      int yi=a<0?x+1:candI[((size_t)f.h*n+x)*DK+a];
      if(yo>=0)bo=max(bo,(double)Wt[(size_t)f.t*n+yo]-KAP*mergeCost(yo,false)/Bd);
      if(yi>=0)bi=max(bi,(double)Wt[(size_t)yi*n+f.h]-KAP*mergeCost(yi,true)/Bd);
     }
     newH+=bo+bi-2*PHI*alpha*100/max(1e-9,HT);
    }
    t.sc+=DFR*HT*(newH-oldH);
   }
  }
  ord2.resize(tmp.size());iota(ord2.begin(),ord2.end(),0);sort(ord2.begin(),ord2.end(),[&](int a,int b){return tmp[a].sc>tmp[b].sc;});
  nxt.clear();
  for(int c=0;c<(int)ord2.size()&&(int)nxt.size()<W;c++){const St&t=tmp[ord2[c]];const uint64_t h=t.hash;
   size_t slot=h>>(64-hb);bool dup=false;
   while(hs[slot]==x){if(hk[slot]==h){dup=true;break;}slot=(slot+1)&(((size_t)1<<hb)-1);}
   if(dup)continue;hs[slot]=x;hk[slot]=h;
   const int idx=(int)nxt.size();hp[(size_t)x*W+idx]=t.par;hpr[(size_t)x*W+idx]=t.pr;hsu[(size_t)x*W+idx]=t.su;
   nxt.push_back(t);}
  cur.swap(nxt);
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
