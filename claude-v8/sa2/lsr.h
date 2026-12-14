// lsx.h: lean LS experiments. Readable rewrite of clu2/rel_d.h (heat-bath segment insertion + guided segment moves + weak-link
// macro moves) with knobs (struct LX) and new move classes: guided swap (S) and ejection double-insertion (E).
// Objective (linearised, refreshed every 64k its): sum W(a,b) - kap*C, W = S - .002*D*R, kap = D/B, D ~ Q+G.
#include <functional>
struct LX{double T0=15,T1=6,PG=.3,PM=.3,PS=0,PE=0,CM=1;int DM=120,LM=4,K=8,BD=120,TK=6,ML=60,MN=5;int verbose=0;double FIN=0;};
static LX lx;
static std::vector<int> gLock;
static long long lxIt=0,lxCnt[8],lxAcc[8];
static std::vector<int> lsxRun(int n,long long L0,long long Bl,double Q,const std::vector<long long>&o,const std::vector<long long>&pn,const std::vector<long long>&po,const std::vector<std::vector<double>>&S0,const std::vector<std::vector<double>>&R0,const std::vector<std::vector<int>>&sc,const std::vector<std::vector<int>>&pr,const std::vector<int>&l,const std::vector<int>&r,const std::function<double()>&el,double lim,unsigned long long sd,std::vector<int> p){
 using namespace std;const double B=(double)Bl;const size_t N=n;
 vector<float> S(N*N),R(N*N),W(N*N),WT(N*N),lk(N+1,0);
 for(int a=0;a<n;a++)for(int b=0;b<n;b++){S[a*N+b]=(float)S0[a][b];R[a*N+b]=(float)R0[a][b];}
 bool hasE=false;for(int i=0;i<n;i++)if(!sc[i].empty())hasE=true;
 uint64_t x=88172645463325252ULL^(sd*0x9E3779B97F4A7C15ULL);
 auto rn=[&](){x^=x<<7;x^=x>>9;return (uint32_t)(x>>11);};
 auto ri=[&](int m){return (int)(((uint64_t)rn()*(uint32_t)m)>>32);};
 vector<int> ps(n),st(n,0);vector<double> PO(n+1,0),PP(n+1,0);double C=0,G=0,E=0;
 auto rb=[&](int a,int b){for(int k=a;k<b;k++){ps[p[k]]=k;PO[k+1]=PO[k]+o[p[k]];PP[k+1]=PP[k]+pn[p[k]];}
  for(int k=max(0,a-1);k<min(n-1,b);k++)lk[k]=W[p[k]*N+p[k+1]];};
 auto fe=[&](){C=0;G=0;E=0;for(int k=0;k<n;k++){C+=pn[p[k]]*(L0+PO[k])+po[p[k]]*o[p[k]];if(k){G+=S[p[k-1]*N+p[k]];E+=R[p[k-1]*N+p[k]];}}};
 double Dq=0;for(int i=0;i<n;i++){float mx=0;for(int j=0;j<n;j++)if(i!=j)mx=max(mx,S[i*N+j]);Dq+=mx;}Dq=Q+.85*Dq;
 auto bw=[&](){float lm=(float)(.002*Dq);for(size_t i=0;i<N*N;i++)W[i]=S[i]-lm*R[i];for(size_t a=0;a<N;a++)for(size_t b=0;b<N;b++)WT[b*N+a]=W[a*N+b];};
 bw();rb(0,n);fe();if(C>B)return vector<int>();
 auto w=[&](int a,int b){return W[a*N+b];};
 const double T0=lx.T0,T1=lx.T1;const int DM=lx.DM,LM=lx.LM,K=lx.K,BD=lx.BD,TK=lx.TK,ML=lx.ML,MN=lx.MN;
 const uint32_t thG=(uint32_t)(lx.PG*4294967295.0),thM=(uint32_t)(lx.PM*4294967295.0),thS=(uint32_t)(lx.PS*4294967295.0),thE=(uint32_t)(lx.PE*4294967295.0);
 vector<int> rk(n),so(n),co(N*K);iota(so.begin(),so.end(),0);
 sort(so.begin(),so.end(),[&](int a,int b){double u=(double)o[a]*pn[b],v=(double)o[b]*pn[a];return u!=v?u<v:a<b;});for(int i=0;i<n;i++)rk[so[i]]=i;
 vector<int> ci(N*K); // candidate predecessors
 {vector<int> id(n);for(int u=0;u<n;u++){int c=0;for(int v=0;v<n;v++)if(v!=u&&abs(rk[u]-rk[v])<=BD)id[c++]=v;int k=min(K,c);
   partial_sort(id.begin(),id.begin()+k,id.begin()+c,[&](int a,int b){return w(u,a)>w(u,b);});for(int t=0;t<K;t++)co[u*K+t]=id[min(t,k-1)];
   partial_sort(id.begin(),id.begin()+k,id.begin()+c,[&](int a,int b){return w(a,u)>w(b,u);});for(int t=0;t<K;t++)ci[u*K+t]=id[min(t,k-1)];}}
 const int GM=16383;vector<float> gu(GM+1),lg(65536);
 {uint64_t y=12345;for(int i=0;i<=GM;i++){y^=y<<13;y^=y>>7;y^=y<<17;double U=((y>>11)+.5)/9007199254740992.0;gu[i]=(float)(-log(-log(U)));}
  for(int i=0;i<65536;i++)lg[i]=(float)log((i+.5)/65536.);}
 vector<int> lockN(n,-1);bool LKD=false;if(!gLock.empty()){lockN=gLock;LKD=true;}
 if(getenv("LX_LOCK")){FILE*f=fopen(getenv("LX_LOCK"),"r");double LF=getenv("LX_LF")?atof(getenv("LX_LF")):.5;vector<int> q(n);for(int k=0;k<n;k++){if(fscanf(f,"%d",&q[k])!=1)q[k]=1;q[k]--;}fclose(f);
  uint64_t y=777+sd;int c=0;for(int k=0;k+1<n;k++){y^=y<<13;y^=y>>7;y^=y<<17;if((y>>11)*(1.0/9007199254740992.0)<LF){lockN[q[k]]=q[k+1];c++;}}LKD=true;fprintf(stderr,"locked %d\n",c);}
 auto lkd=[&](int k){return k>=0&&k+1<n&&lockN[p[k]]==p[k+1];};
 vector<int> bs=p;double bo=C<=B?log(Q+G)-C/B-.002*E:-1e300;double T=T0,kap=lx.CM*Dq/B;long long it=0;const double t0=el();
 // rotation [Lb,Mb)[Mb,Rb) -> [Mb,Rb)[Lb,Mb): cost delta, link delta (matrix F), feasibility, apply
 auto rdc=[&](int a,int b,int c){return (PO[c]-PO[b])*(PP[b]-PP[a])-(PO[b]-PO[a])*(PP[c]-PP[b]);};
 auto rl=[&](int Lb,int Mb,int Rb,const vector<float>&F){int a=Lb?p[Lb-1]:-1,b1=p[Lb],b2=p[Mb-1],c1=p[Mb],c2=p[Rb-1],d=Rb<n?p[Rb]:-1;
  double v=(double)F[c2*N+b1]-F[b2*N+c1];if(a>=0)v+=(double)F[a*N+c1]-F[a*N+b1];if(d>=0)v+=(double)F[b2*N+d]-F[c2*N+d];return v;};
 auto rf=[&](int Lb,int Mb,int Rb){if(LKD&&(lkd(Lb-1)||lkd(Mb-1)||lkd(Rb-1)))return false;int lb=Mb-Lb,lc=Rb-Mb;for(int k=Lb;k<Mb;k++)if(k+lc>r[p[k]])return false;for(int k=Mb;k<Rb;k++)if(k-lb<l[p[k]])return false;if(!hasE)return true;
  if(lb<=lc){for(int k=Lb;k<Mb;k++)for(int v:sc[p[k]]){int q=ps[v];if(q>=Mb&&q<Rb)return false;}}else{for(int k=Mb;k<Rb;k++)for(int v:pr[p[k]]){int q=ps[v];if(q>=Lb&&q<Mb)return false;}}return true;};
 auto chk=[&](){if(C<=B){double t=log(Q+G)-C/B-.002*E;if(t>bo){bo=t;bs=p;}}};
 auto ap=[&](int Lb,int Mb,int Rb,double dC){G+=rl(Lb,Mb,Rb,S);E+=rl(Lb,Mb,Rb,R);C+=dC;rotate(p.begin()+Lb,p.begin()+Mb,p.begin()+Rb);rb(Lb,Rb);chk();};
 // swap of positions i<j: cost delta, link delta, feasibility, apply
 auto sdc=[&](int i,int j){int a=p[i],b=p[j];double OM=PO[j]-PO[i+1],PM=PP[j]-PP[i+1];return pn[a]*OM-o[a]*PM+o[b]*PM-pn[b]*OM+(double)pn[a]*o[b]-(double)pn[b]*o[a];};
 auto sl=[&](int i,int j,const vector<float>&F){int a=p[i],b=p[j];double v=0;
  if(j==i+1){if(i)v+=(double)F[p[i-1]*N+b]-F[p[i-1]*N+a];v+=(double)F[b*N+a]-F[a*N+b];if(j+1<n)v+=(double)F[a*N+p[j+1]]-F[b*N+p[j+1]];return v;}
  if(i)v+=(double)F[p[i-1]*N+b]-F[p[i-1]*N+a];v+=(double)F[b*N+p[i+1]]-F[a*N+p[i+1]];v+=(double)F[p[j-1]*N+a]-F[p[j-1]*N+b];if(j+1<n)v+=(double)F[a*N+p[j+1]]-F[b*N+p[j+1]];return v;};
 auto sf=[&](int i,int j){if(LKD&&(lkd(i-1)||lkd(i)||lkd(j-1)||lkd(j)))return false;int a=p[i],b=p[j];if(j>r[a]||i<l[b])return false;if(!hasE)return true;for(int v:sc[a]){int q=ps[v];if(q>i&&q<=j)return false;}for(int u:pr[b]){int q=ps[u];if(q>=i&&q<j)return false;}return true;};
 auto sa=[&](int i,int j,double dC){G+=sl(i,j,S);E+=sl(i,j,R);C+=dC;swap(p[i],p[j]);rb(i,j+1);chk();};
 const float*Wp=W.data();const float*WTp=WT.data();const float*gp=gu.data();
 const double PF=getenv("LX_PF")?atof(getenv("LX_PF")):0;const int FD=getenv("LX_FD")?atoi(getenv("LX_FD")):120,FL=getenv("LX_FL")?atoi(getenv("LX_FL")):60;const uint32_t thF=(uint32_t)(PF*4294967295.0);
 for(;;){
  if((it&255)==0){double e=el();if(e>=lim)break;double f=(e-t0)/max(1e-9,lim-t0);T=T0*pow(T1/T0,f);if((it&65535)==0){Dq=Q+G;bw();rb(0,n);}kap=lx.CM*Dq/B;}
  it++;int len=1;while(len<LM&&(rn()&1))len++;
  uint32_t mv=rn();
  if(mv<thF){ // full-scan guided or-3opt: create link u->v (v among u's top-K succ), Gibbs over the free cut point
   lxCnt[4]++;int u=ri(n),v=co[u*K+ri(K)];int a=ps[u],b=ps[v];if(b==a+1)continue;
   const int GM=16383;float Tf=(float)T;float bv=gp[rn()&GM]*Tf;int bL=-1,bM=0,bR=0;double bdC=0;
   auto ev=[&](int Lb,int Mb,int Rb){double dC=rdc(Lb,Mb,Rb);float vv=(float)(rl(Lb,Mb,Rb,W)-kap*dC)+gp[rn()&GM]*Tf;if(vv>bv){bv=vv;bL=Lb;bM=Mb;bR=Rb;bdC=dC;}};
   if(b>a+1){if(b-a>FD)continue;int re=min(n,b+FL);for(int Rb=b+1;Rb<=re;Rb++)ev(a+1,b,Rb);int ls=max(0,a+1-FL);for(int Lb=a;Lb>=ls;Lb--)ev(Lb,a+1,b);}
   else{if(a+1-b>FD)continue;for(int Mb=b+1;Mb<=a;Mb++)ev(b,Mb,a+1);}
   if(bL<0)continue;if(!rf(bL,bM,bR))continue;lxAcc[4]++;ap(bL,bM,bR,bdC);continue;}
  mv=rn();
  if(mv<thS){ // guided swap: make v follow u (swap v with succ slot of u) or u precede v
   lxCnt[2]++;int u=ri(n),v;bool fw=rn()&1;int i,j;
   if(fw){v=co[u*K+ri(K)];int a=ps[u]+1,b=ps[v];if(a>=n||a==b)continue;i=min(a,b);j=max(a,b);}
   else{v=ci[u*K+ri(K)];int a=ps[u]-1,b=ps[v];if(a<0||a==b)continue;i=min(a,b);j=max(a,b);}
   if(j-i>DM)continue;double dC=sdc(i,j),d=sl(i,j,W)-kap*dC;if(d<0&&d<T*lg[rn()&65535])continue;if(!sf(i,j))continue;lxAcc[2]++;sa(i,j,dC);continue;}
  if(mv<thS+thE){ // ejection: move v next to u (guided, single agent), then refill the hole a->b with best z among top preds of b / succs of a (exact, sequential)
   lxCnt[3]++;int u=ri(n),v=co[u*K+ri(K)];int a=ps[u],b=ps[v];if(b==a+1||abs(b-a)>DM)continue;
   int hp=b; // hole between p[b-1] and p[b+1]
   int ha=hp?p[hp-1]:-1,hb=hp+1<n?p[hp+1]:-1;if(ha<0||hb<0)continue;
   int Lb,Mb,Rb;if(b>a){Lb=a+1;Mb=b;Rb=b+1;}else{Lb=b;Mb=b+1;Rb=a+1;}
   double dC1=rdc(Lb,Mb,Rb),d1=rl(Lb,Mb,Rb,W)-kap*dC1;
   if(d1<-4*T*7)continue; // hopeless
   if(!rf(Lb,Mb,Rb))continue;
   // apply move 1 tentatively
   double G0=G,E0=E,C0=C;G+=rl(Lb,Mb,Rb,S);E+=rl(Lb,Mb,Rb,R);C+=dC1;rotate(p.begin()+Lb,p.begin()+Mb,p.begin()+Rb);rb(Lb,Rb);
   // hole now between ha and hb (adjacent): find z = candidate succ of ha or pred of hb, move z into the hole
   int hpos=ps[hb]; // ha at hpos-1
   double bestd=-1e30,bdC=0;int bL=0,bM=0,bR=0;
   for(int t=0;t<2*K;t++){int z=t<K?co[ha*K+t]:ci[hb*K+t-K];if(z==v||z==u||z==ha||z==hb)continue;int zp=ps[z];if(abs(zp-hpos)>DM)continue;
    int L2,M2,R2;if(zp>hpos){L2=hpos;M2=zp;R2=zp+1;}else{L2=zp;M2=zp+1;R2=hpos;}
    double dc=rdc(L2,M2,R2),dd=rl(L2,M2,R2,W)-kap*dc;if(dd>bestd&&rf(L2,M2,R2)){bestd=dd;bdC=dc;bL=L2;bM=M2;bR=R2;}}
   double tot=d1+(bestd>-1e29?max(bestd,0.0):0);
   if(tot<0&&tot<T*lg[rn()&65535]){ // revert move 1
    int lb=Mb-Lb,lc=Rb-Mb;(void)lc;rotate(p.begin()+Lb,p.begin()+(Rb-lb),p.begin()+Rb);rb(Lb,Rb);G=G0;E=E0;C=C0;continue;}
   lxAcc[3]++;chk();if(bestd>0&&bestd>-1e29)ap(bL,bM,bR,bdC);continue;}
  if(mv<thS+thE+thG){lxCnt[1]++;int u=ri(n),v=co[u*K+ri(K)];int a=ps[u],b=ps[v];if(b==a+1)continue;int Lb,Mb,Rb;bool sd2=rn()&1;
   if(b>a){if(sd2){Lb=a+1;Mb=b;Rb=min(n,b+len);}else{Lb=max(0,a-len+1);Mb=a+1;Rb=b;}}else{if(sd2){Lb=b;Mb=min(a,b+len);Rb=a+1;}else{Lb=b;Mb=max(b+1,a-len+1);Rb=a+1;}}
   if(!(Lb<Mb&&Mb<Rb))continue;double dC=rdc(Lb,Mb,Rb),d=rl(Lb,Mb,Rb,W)-kap*dC;if(d<0&&d<T*lg[rn()&65535])continue;if(!rf(Lb,Mb,Rb))continue;lxAcc[1]++;ap(Lb,Mb,Rb,dC);continue;}
  lxCnt[0]++;int i;
  if(rn()<thM){int a=-1;float av=1e30f;for(int t=0;t<TK;t++){int q=1+ri(n-1);if(lk[q-1]<av){av=lk[q-1];a=q;}}int b=-1;float bv2=1e30f;for(int t=0;t<TK;t++){int q=a+MN+ri(ML-MN+1);if(q>n)continue;float v=q<n?lk[q-1]:0.f;if(v<bv2){bv2=v;b=q;}}if(b<0)continue;i=a;len=b-a;}
  else i=ri(n-len+1);
  if(LKD){int e=i+len-1;while(i>0&&lkd(i-1))i--;while(e+1<n&&lkd(e))e++;len=e-i+1;if(len>=n)continue;}
  int x1=p[i],xl=p[i+len-1],a=i?p[i-1]:-1,b=i+len<n?p[i+len]:-1;
  double rm=0;if(a>=0)rm-=w(a,x1);if(b>=0)rm-=w(xl,b);if(a>=0&&b>=0)rm+=w(a,b);
  double OX=PO[i+len]-PO[i],PX=PP[i+len]-PP[i];int lo=-n,hi=n;const int sp=(int)it;for(int k=i;k<i+len;k++){int y=p[k];lo=max(lo,l[y]-k);hi=min(hi,r[y]-k);st[y]=sp;}
  const float*rx1=WTp+x1*N,*rxl=Wp+xl*N;float Tf=(float)T,bv=gp[rn()&GM]*Tf;int bj=-1;double bd=0;float frm=(float)rm,fk=(float)kap;
  {double dC=0;int jm=min(n-1,i+len-1+DM);for(int j=i+len;j<=jm;j++){int y=p[j];if(j-len<l[y])break;if(hasE){bool bad=false;for(int u:pr[y])if(st[u]==sp){bad=true;break;}if(bad)break;}
    dC+=o[y]*PX-OX*pn[y];int s=j-len+1-i;if(s>hi)break;if(s<lo)continue;if(LKD&&lkd(j))continue;float in=rx1[y];if(j+1<n)in+=rxl[p[j+1]]-lk[j];
    float v=frm+in-fk*(float)dC+gp[rn()&GM]*Tf;if(v>bv){bv=v;bj=j;bd=dC;}}}
  {double dC=0;int jm=max(0,i-DM);for(int j=i-1;j>=jm;j--){int y=p[j];if(j+len>r[y])break;if(hasE){bool bad=false;for(int u:sc[y])if(st[u]==sp){bad=true;break;}if(bad)break;}
    dC+=OX*pn[y]-o[y]*PX;int s=j-i;if(s<lo)break;if(s>hi)continue;if(LKD&&lkd(j-1))continue;float in=rxl[y];if(j)in+=rx1[p[j-1]]-lk[j-1];
    float v=frm+in-fk*(float)dC+gp[rn()&GM]*Tf;if(v>bv){bv=v;bj=j;bd=dC;}}}
  if(bj<0)continue;lxAcc[0]++;if(bj>=i+len)ap(i,i+len,bj+1,bd);else ap(bj,i,i+len,bd);}
 lxIt=it;if(lx.FIN>0&&C<=B)return p;
 return bo>-1e299?bs:vector<int>();}
