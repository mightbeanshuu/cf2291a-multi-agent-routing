// sc: v14Lb (v14a1 + clustered gate, heat-bath LS) + beam speedups + clu2 annealer (v14Ca)
#define FBWMAX0 12000
#define FBALL0 1
#define FBHT0 0.5
#define FBHB0 64
#define ORP0 4
#define ORQ0 3
#define ORL0 6
#define ORD0 12
#define ORGP0 2
#define ORGQ0 2
#define ORK0 5
#define ORDF0 1.0
#define ORK20 16
#define ORENV(name,def) (getenv("ROUTE_" #name)?atoi(getenv("ROUTE_" #name)):def)
static long long orTrials=0,orAcc=0;static double gSaScore=0,gSpread=0;static int gFlat=0;static long long rvTrials=0,rvAcc=0,chTrials=0;
#define CHP0 4
#define CHQ0 0
#define CT0 3
#define CHMAX0 64
#define SPNEW0 1
#define SPCHQ0 2
#define SPTEMP0 3.0
#define SPMINROW0 2.0
#define SPLAMC0 2.0
static double gStrongRow=0;
#define RVP0 8
#define RVQ0 0
#define RVK0 8
#define RVL0 60
#define RVSP0 4
#define RVSQ0 1
#define RVSL0 6
#define FLATLAM0 0.0
#define FLATSPREAD 0.6
#define TRUETAIL0 1.0
#define TRUETAIL (TRUETAIL0)
#define TAILLAM (1.0)
#define SPBEAMLAM (1.0)
#define PLAMC 2.0
#define GP0 3
#define GQ0 1
#define GK0 12
#define GT0 4
#define GPRED0 0
#define GDF0 0.0
#define PATHGATE 1
#define LAMC0 3.0
#define FINCAP (.8)
#define FINSEC 3.2
#define BEAMW 256
#define MU (30.)
#define BOVER (0.)
#define CB_ON (1)
#define CBW (300)
#define CBD (24)
#define CBLAM (1.5)
#define CB_SEC (1.2)
static double LAMC=LAMC0;
#define NNW_ON 1
#define NNW_FRAC .03
static long long nnwBuilt=0;
#define LAMR 1.0
#include <unordered_set>
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
static double processCpuSeconds(){FILETIME c,e,k,u;if(!GetProcessTimes(GetCurrentProcess(),&c,&e,&k,&u))return 0;ULARGE_INTEGER a,b;a.LowPart=k.dwLowDateTime;a.HighPart=k.dwHighDateTime;b.LowPart=u.dwLowDateTime;b.HighPart=u.dwHighDateTime;return double(a.QuadPart+b.QuadPart)*1e-7;}
#else
#include <ctime>
static double processCpuSeconds(){return double(std::clock())/CLOCKS_PER_SEC;}
#endif
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
using namespace std;
using ll=long long;
using Clock=chrono::steady_clock;
struct FastInput {
char b[1<<16];int p=0,z=0;
int get(){if(p==z){z=fread(b,1,sizeof(b),stdin);p=0;if(!z)return -1;}return b[p++];}
double number(){int c;do{c=get();}while(c>=0&&c<=32);long long v=0;while(c>='0'&&c<='9'){v=v*10+c-'0';c=get();}double x=v;if(c=='.'){double d=.1;while((c=get())>='0'&&c<='9'){x+=(c-'0')*d;d*=.1;}}return x;}
};
#define FBSEC0 1.2
#define FBLAMTRIG0 0.5
#define FBLAMW0 100
#define FBSECSP0 4.2
#define FBROUNDS0 2
#define FBSECORD0 4.3
#define FBHG10 0.6
#define FBHB10 96
#define FBD1SP0 200
#define FBD2SP0 200
#define FBKSP0 0
#define FBDSP0 200
#define R0F0 0.5
#define SPR0 1
#define FBHBSP0 128
#define FBMODE0 1
#include <cstdint>
#include <cstring>
struct FBIn{int n;long long L0,B;double Q;const long long*o,*pin,*pout;const double*S,*R;const std::vector<std::vector<int>>*preds;const int*l,*r;};
struct FBStat{double bestObj=-1e300;int steps=0;long long props=0;int dead=0;};
static double fbAuction=0;static int fbAuctionIterations=4;static bool fbDag=true;
static double fbHR=0,fbHG=0;static double fbHT=0;static int fbHK=12,fbHB=128,fbHM=0;
static long long fbCostOff=0;
static int fbInc=1,fbAG=8;static double fbSC=0,fbSF=0;
#define FBKMIN 8
static double fbKill=1e9;
static int fbSelA=1;static double fbSoft=0,fbWavg=0;static int fbW0=0,fbCtl=1;static std::function<double()> fbClock;
static std::vector<float> gARC;static double gASR=0;static int gASM=0,fbRd=7;
static std::vector<int> asgnBuild(int n,const std::vector<long long>&o,const std::vector<long long>&pin,const std::vector<std::vector<double>>&S,const std::vector<std::vector<double>>&R,const std::vector<std::vector<int>>&out,const std::vector<std::vector<int>>&in,const std::vector<int>&l,const std::vector<int>&r,double alpha,double kap,long long B,int band,std::vector<int>&srk){
using namespace std;vector<int> so(n);iota(so.begin(),so.end(),0);sort(so.begin(),so.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});srk.assign(n,0);for(int k=0;k<n;k++)srk[so[k]]=k;
auto reg=[&](int x,int y)->double{return max(0.0,(double)pin[so[x]]*o[so[y]]-(double)o[so[x]]*pin[so[y]]);};
const int N1=n+1,WD=(n+63)>>6;vector<double> C((size_t)N1*N1,0);const double BIG=10;vector<uint64_t> rc((size_t)n*WD,0);
{vector<int> dg(n),tp;for(int i=0;i<n;i++){dg[i]=in[i].size();if(!dg[i])tp.push_back(i);}for(size_t t=0;t<tp.size();t++)for(int v:out[tp[t]])if(!--dg[v])tp.push_back(v);
for(int t=(int)tp.size()-1;t>=0;t--){int u=tp[t];for(int v:out[u]){rc[(size_t)u*WD+(v>>6)]|=1ULL<<(v&63);for(int w=0;w<WD;w++)rc[(size_t)u*WD+w]|=rc[(size_t)v*WD+w];}}}
auto rch=[&](int a,int b){return (rc[(size_t)a*WD+(b>>6)]>>(b&63))&1;};
for(int i=0;i<n;i++)for(int j=0;j<n;j++){const int a=so[i],b=so[j];double c=BIG;
if(i!=j&&abs(i-j)<=band){bool ok=!rch(b,a)&&l[b]-1<=r[a]&&l[a]+1<=r[b];if(ok&&rch(a,b)){for(int v:out[a])if(v!=b&&rch(v,b)){ok=false;break;}}
if(ok){double sc=0;if(i<j){for(int k=i+1;k<j;k++)sc+=min(reg(i,k),reg(k,j));}else{sc=reg(j,i);for(int k=j+1;k<i;k++)sc+=min(reg(j,k),reg(k,i));}c=-(alpha*S[a][b]-.002*R[a][b]-kap*sc/(double)B);}}
C[(size_t)a*N1+b]=c;}
C[(size_t)n*N1+n]=BIG;vector<double> u(N1+1,0),v(N1+1,0);vector<int> pp(N1+1,0),way(N1+1,0);
for(int i=1;i<=N1;i++){pp[0]=i;int j0=0;vector<double> mv(N1+1,1e18);vector<char> us(N1+1,0);
do{us[j0]=1;int i0=pp[j0],j1=0;double d=1e18;const double*cr=C.data()+(size_t)(i0-1)*N1;
for(int j=1;j<=N1;j++)if(!us[j]){double cu=cr[j-1]-u[i0]-v[j];if(cu<mv[j]){mv[j]=cu;way[j]=j0;}if(mv[j]<d){d=mv[j];j1=j;}}
for(int j=0;j<=N1;j++)if(us[j]){u[pp[j]]+=d;v[j]-=d;}else mv[j]-=d;j0=j1;}while(pp[j0]!=0);
do{int j1=way[j0];pp[j0]=pp[j1];j0=j1;}while(j0);}
vector<int> succ(N1);for(int j=1;j<=N1;j++)succ[pp[j]-1]=j-1;
gARC.assign((size_t)n*n,0);for(int a=0;a<n;a++)for(int b=0;b<n;b++)gARC[(size_t)a*n+b]=(float)max(0.0,C[(size_t)a*N1+b]-u[a+1]-v[b+1]);
return succ;}
static int fbRetro=0;
struct FBPr{long long reg;int parent;short t;unsigned short off;double dv;};
template<int F> static size_t fbGen(const uint64_t*__restrict pl,int minRank,const int WD,const long long*__restrict oR,const long long*__restrict pR,const uint64_t*__restrict em,const uint64_t*__restrict fm,const long long*__restrict cO2,const long long*__restrict cP2,const long long*__restrict OP,const int*__restrict pS,const uint8_t*__restrict pW,const uint64_t*__restrict pM,const float*__restrict wrow,const float*__restrict hV,const int H1,const uint8_t*__restrict aPI,const float*__restrict aLO,const float*__restrict auc,const double base,const double Hb,const double invB,const double ht,const long long room,const int D2,const int pi,double*__restrict PM,FBPr*__restrict PP,size_t np,long long*cf){
long long aO=0,aP=0;int cnt=0,found=0,w=minRank>>6;
#define FBEMIT {bool ok=true;if((F&2)&&!(F&8))ok=(fm[t>>6]>>(t&63))&1;if((F&4)&&ok){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auc[t])):0.0);{FBPr*r=PP+np++;r->reg=reg;const uint64_t v=(uint32_t)pi|((uint64_t)(uint16_t)t<<32);memcpy(&r->parent,&v,8);r->dv=0;}}}}
if(F&8){int p=minRank;for(int ww=w;ww<WD;ww++){uint64_t eb=~pl[ww]&em[ww]&fm[ww];if(ww==w)eb&=~0ULL<<(minRank&63);
while(eb){const int t=(ww<<6)+__builtin_ctzll(eb);eb&=eb-1;
aO+=cO2[t]-cO2[p];aP+=cP2[t]-cP2[p];cnt+=t-p;for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;
while(x){const int y=(v<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}
if(cnt>=D2&&found>=FBKMIN)goto done;
{const long long reg=oR[t]*aP-pR[t]*aO;FBEMIT}
aO+=oR[t];aP+=pR[t];cnt++;p=t+1;}}}
else{uint64_t bits=~pl[w]&(~0ULL<<(minRank&63));
while(true){while(!bits){if(++w>=WD)goto done;bits=~pl[w];}
const int t=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;const long long o=OP[2*t],q=OP[2*t+1],reg=o*aP-q*aO;
FBEMIT
aO+=o;aP+=q;cnt++;if(cnt>=D2&&found>=FBKMIN)break;}}
#undef FBEMIT
done:cf[0]+=cnt;cf[1]+=found;return np;}
struct FBX{const short*hIC,*hOC;const float*hIV,*hOV,*hV,*hIF,*hOF,*auc;const int*rIs,*rOs;const short*rIx,*rOx;const uint8_t*rIi,*rOi;const short*c0,*c1;const float*d01,*s0;int n,HK,H1,WD;};
static inline int fbNx(const uint64_t*__restrict pl,const short*__restrict c,int i,const int HK){for(;i<HK;i++){const int y=c[i];if(y<0)return HK;if(!((pl[y>>6]>>(y&63))&1))return i;}return HK;}
static void fbFull(const FBX&X,const uint64_t*__restrict pl,const int minRank,uint8_t*__restrict b,float*__restrict lo,double*__restrict d,const bool kp){
const int n=X.n,HK=X.HK,H1=X.H1,WD=X.WD;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc,*__restrict d01=X.d01,*__restrict s0=X.s0;const short*__restrict c0=X.c0,*__restrict c1=X.c1;
double A=0,HO=0;memset(lo+minRank,0,(n-minRank)*sizeof(float));uint8_t*__restrict qi=b,*__restrict q1=b+n;
for(int ww=minRank>>6;ww<WD;ww++){uint64_t bb=~pl[ww];while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
const int i=kp?qi[x]:fbNx(pl,hIC+(size_t)x*HK,0,HK);qi[x]=(uint8_t)i;A+=hV[(size_t)x*H1+i];
const int a0=c0[x],a1=c1[x];
if(a0<0){q1[x]=(uint8_t)HK;HO+=s0[x];}
else if(!((pl[a0>>6]>>(a0&63))&1)&&(a1<0||!((pl[a1>>6]>>(a1&63))&1))){q1[x]=0;lo[a0]+=d01[x];HO+=s0[x];}
else{const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;const int j=fbNx(pl,oc,0,HK);q1[x]=(uint8_t)j;
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);lo[oc[j]]+=ov[j]-(j2<HK?ov[j2]:hOF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}}
d[0]=A;d[1]=HO;}
static void fbUpd(const FBX&X,const uint64_t*__restrict pl,const int t,uint8_t*__restrict b,float*__restrict lo,double*__restrict d,const bool o){
const int n=X.n,HK=X.HK;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC,*__restrict rIx=X.rIx,*__restrict rOx=X.rOx;const float*__restrict hIV=X.hIV,*__restrict hOV=X.hOV,*__restrict hIF=X.hIF,*__restrict hOF=X.hOF,*__restrict auc=X.auc;
const int*__restrict rIs=X.rIs,*__restrict rOs=X.rOs;const uint8_t*__restrict rIi=X.rIi,*__restrict rOi=X.rOi;uint8_t*__restrict qi=b,*__restrict q1=b+n;double d0=d[0],d1=d[1];
{const int i=qi[t];d0-=i<HK?hIV[(size_t)t*HK+i]:hIF[t];if(o){const short*oc=hOC+(size_t)t*HK;const float*ov=hOV+(size_t)t*HK;const int j=q1[t];
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);lo[oc[j]]-=ov[j]-(j2<HK?ov[j2]:hOF[t]);d1-=ov[j]+auc[t];}else d1-=hOF[t]+auc[t];}}
for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[e],idx=rIi[e];if((pl[x>>6]>>(x&63))&1)continue;if(qi[x]!=idx)continue;
const int ni=fbNx(pl,hIC+(size_t)x*HK,idx+1,HK);d0+=(ni<HK?hIV[(size_t)x*HK+ni]:hIF[x])-hIV[(size_t)x*HK+idx];qi[x]=(uint8_t)ni;}
if(o)for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const int x=rOx[e],idx=rOi[e];if((pl[x>>6]>>(x&63))&1)continue;const int j=q1[x];const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;
if(idx==j){const int j2=fbNx(pl,oc,j+1,HK);if(j2<HK){const int j3=fbNx(pl,oc,j2+1,HK);lo[oc[j2]]+=ov[j2]-(j3<HK?ov[j3]:hOF[x]);d1+=ov[j2]-ov[j];}else d1+=hOF[x]-ov[j];q1[x]=(uint8_t)j2;}
else if(idx>j){const int j2=fbNx(pl,oc,j+1,HK);if(j2>idx)lo[oc[j]]+=ov[idx]-(j2<HK?ov[j2]:hOF[x]);}}
d[0]=d0;d[1]=d1;}
template<class TU> static std::vector<int> fastBeam(const FBIn&I,int W,int D1,int D2,int K,double LAM,double Gest,TU timeUp,FBStat*stat=nullptr){
using namespace std;
const int n=I.n,WD=(n+63)>>6;if(n<2||n>512)return {};
vector<int> sm(n);iota(sm.begin(),sm.end(),0);
stable_sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)I.o[a]*I.pin[b]<(__int128)I.o[b]*I.pin[a];});
vector<int> rk(n);for(int t=0;t<n;t++)rk[sm[t]]=t;
vector<long long> oR(n),pR(n),OPv(2*n);vector<int> lR(n),rR(n);
for(int t=0;t<n;t++){int a=sm[t];OPv[2*t]=oR[t]=I.o[a];OPv[2*t+1]=pR[t]=I.pin[a];lR[t]=I.l[a];rR[t]=I.r[a];}
const double alpha=1.0/max(1.0,I.Q+Gest);
vector<float> Wt((size_t)n*n);
for(int a=0;a<n;a++){const double*sr=I.S+(size_t)sm[a]*n,*rr=I.R+(size_t)sm[a]*n;float*w=Wt.data()+(size_t)a*n;for(int b=0;b<n;b++)w[b]=(float)(alpha*sr[sm[b]]-.002*rr[sm[b]]);}
const bool steer=!gARC.empty()&&((gASM>>fbRd)&1)&&gASR>0;vector<float> W0;
if(steer){W0=Wt;const float cap=(float)(100*alpha);for(int a=0;a<n;a++){float*w=Wt.data()+(size_t)a*n;const float*rc=gARC.data()+(size_t)sm[a]*n;for(int b=0;b<n;b++)if(b!=a)w[b]-=(float)gASR*std::min(rc[sm[b]],cap);}}
if(D1<D2||K>0)return {};
vector<unsigned char> adjacency((size_t)n*n,1);
if(fbDag&&I.preds){vector<vector<uint64_t>> reach(n,vector<uint64_t>(WD,0));
for(int v=0;v<n;v++)for(int u:(*I.preds)[v])reach[rk[u]][rk[v]>>6]|=1ULL<<(rk[v]&63);
for(int z=0;z<n;z++)for(int x=0;x<n;x++)if((reach[x][z>>6]>>(z&63))&1)for(int w=0;w<WD;w++)reach[x][w]|=reach[z][w];
vector<vector<uint64_t>> back(n,vector<uint64_t>(WD,0));for(int x=0;x<n;x++)for(int y=0;y<n;y++)if((reach[x][y>>6]>>(y&63))&1)back[y][x>>6]|=1ULL<<(x&63);
for(int x=0;x<n;x++)for(int y=0;y<n;y++){bool ok=!((reach[y][x>>6]>>(x&63))&1);for(int w=0;ok&&w<WD;w++)if(reach[x][w]&back[y][w])ok=false;adjacency[(size_t)x*n+y]=ok;}
}
const bool useH=fbHT>0;const bool hardH=fbHR==0&&(fbHM==0||fbHM>=4);const int HK=max(2,fbHK);vector<short> hIC,hOC;vector<float> hIV,hOV,hIF,hOF;
if(useH){hIC.assign((size_t)n*HK,-1);hOC.assign((size_t)n*HK,-1);hIV.assign((size_t)n*HK,0);hOV.assign((size_t)n*HK,0);hIF.assign(n,0);hOF.assign(n,0);
vector<int> id(n);vector<double> cO(n+1,0),cP(n+1,0);for(int t=0;t<n;t++){cO[t+1]=cO[t]+(double)oR[t];cP[t+1]=cP[t]+(double)pR[t];}
const double hg=fbHG/(double)I.B;vector<float> hv(n);
auto lv=[&](int y,int x)->float{double v=Wt[(size_t)y*n+x];if(hg>0&&x>y+1)v-=hg*((double)oR[x]*(cP[x]-cP[y+1])-(double)pR[x]*(cO[x]-cO[y+1]));else if(hg>0&&fbHM>=4&&x<y-1)v-=hg*((double)pR[x]*(cO[y]-cO[x+1])-(double)oR[x]*(cP[y]-cP[x+1]));return (float)v;};
for(int x=0;x<n;x++){
int c=0;for(int y=0;y<n;y++)if(y!=x&&adjacency[(size_t)y*n+x]&&abs(y-x)<=fbHB&&lR[y]+1<=rR[x]&&rR[y]+1>=lR[x]){hv[y]=lv(y,x);id[c++]=y;}
int kk=min(HK,c);partial_sort(id.begin(),id.begin()+kk,id.begin()+c,[&](int p,int q){return hv[p]>hv[q];});
for(int i=0;i<kk;i++){hIC[(size_t)x*HK+i]=(short)id[i];hIV[(size_t)x*HK+i]=hv[id[i]];}
hIF[x]=kk?hIV[(size_t)x*HK+kk-1]-(hIV[(size_t)x*HK]-hIV[(size_t)x*HK+kk-1])/kk:0;
c=0;for(int y=0;y<n;y++)if(y!=x&&adjacency[(size_t)x*n+y]&&abs(y-x)<=fbHB&&lR[x]+1<=rR[y]&&rR[x]+1>=lR[y]){hv[y]=lv(x,y);id[c++]=y;}
kk=min(HK,c);partial_sort(id.begin(),id.begin()+kk,id.begin()+c,[&](int p,int q){return hv[p]>hv[q];});
for(int i=0;i<kk;i++){hOC[(size_t)x*HK+i]=(short)id[i];hOV[(size_t)x*HK+i]=hv[id[i]];}
hOF[x]=kk?hOV[(size_t)x*HK+kk-1]-(hOV[(size_t)x*HK]-hOV[(size_t)x*HK+kk-1])/kk:0;}}
const int H1=HK+1;vector<float> hV;if(useH){hV.resize((size_t)n*H1);for(int x=0;x<n;x++){for(int i=0;i<HK;i++)hV[(size_t)x*H1+i]=hIV[(size_t)x*HK+i];hV[(size_t)x*H1+HK]=hIF[x];}}
bool anyPred=false;vector<uint64_t> predB((size_t)n*WD,0);
if(I.preds)for(int v=0;v<n;v++)for(int u:(*I.preds)[v]){int a=rk[v],b=rk[u];predB[(size_t)a*WD+(b>>6)]|=1ULL<<(b&63);anyPred=true;}
vector<int> pS(n+1,0);vector<uint8_t> pW;vector<uint64_t> pM;for(int t=0;t<n;t++){for(int x=0;x<WD;x++)if(predB[(size_t)t*WD+x]){pW.push_back(x);pM.push_back(predB[(size_t)t*WD+x]);}pS[t+1]=(int)pW.size();}
vector<int> rord(n);iota(rord.begin(),rord.end(),0);stable_sort(rord.begin(),rord.end(),[&](int a,int b){return rR[a]<rR[b];});
vector<uint64_t> EM((size_t)n*WD,0),FM((size_t)n*WD,0);vector<long long> cO2(n+1,0),cP2(n+1,0);for(int t=0;t<n;t++){cO2[t+1]=cO2[t]+oR[t];cP2[t+1]=cP2[t]+pR[t];for(int d=max(0,rR[t]);d<n;d++)EM[(size_t)d*WD+(t>>6)]|=1ULL<<(t&63);for(int d=max(0,lR[t]);d<n;d++)FM[(size_t)d*WD+(t>>6)]|=1ULL<<(t&63);}
vector<int> rrv(n+1,-1),posR(n);for(int j=0;j<n;j++){rrv[j]=rR[rord[j]];posR[rord[j]]=j;}vector<int> startJ(n+2,n);{int j=0;for(int k=0;k<=n;k++){while(j<n&&rR[rord[j]]<k)j++;startJ[k]=j;}}
vector<int> cntR(n,0);for(int t=0;t<n;t++)cntR[rR[t]]++;for(int d=1;d<n;d++)cntR[d]+=cntR[d-1];
vector<int> slack(n),sufMin(n+1,1<<29);for(int d=0;d<n;d++)slack[d]=d+1-cntR[d];for(int d=n-2;d>=0;d--)sufMin[d]=min(sufMin[d+1],slack[d]);
int maxL=0;for(int t=0;t<n;t++)maxL=max(maxL,lR[t]);int maxW=0;for(int t=0;t<n;t++)if(rR[t]<n-1)maxW=max(maxW,rR[t]-lR[t]+1);
long long Csm=fbCostOff;{long long ctx=I.L0;for(int t=0;t<n;t++){Csm+=pR[t]*ctx+I.pout[sm[t]]*oR[t];ctx+=oR[t];}}
struct St{uint64_t pl[8],pq[8];uint64_t h;long long cost;double val;int hist;short last,minRank,dcrit,U,tail[9];};
auto placed=[&](const St&s,int t){return (s.pl[t>>6]>>(t&63))&1;};
struct CG{int e,rv,sg,ms;};vector<CG> cg;int cgK=-1,cgD=-1;
auto computeD=[&](const St&s,int kN)->int{const int nearEnd=min(n-1,kN+maxW);
if(cgK!=kN){cgK=kN;cg.clear();const int tau=kN-startJ[kN];for(int j=startJ[kN];j<n;j++){const int rv=rrv[j];if(rv>=nearEnd)break;if(rrv[j+1]!=rv&&rv-j<=tau)cg.push_back(CG{j,rv,rv-j-tau,0});}for(int i=(int)cg.size()-1,m=1<<29;i>=0;i--)cg[i].ms=m=min(m,cg[i].sg);cgD=-1;if(nearEnd<=n-2)for(int d=nearEnd;d<=n-2;d++)if(slack[d]==sufMin[nearEnd]){cgD=d;break;}}
int p=startJ[kN],pc=0;
for(const CG&g:cg){if(g.ms+pc>0)break;for(const int e=g.e+1;p<e;){const int b=p&63,m=min(64-b,e-p);uint64_t x=s.pq[p>>6]>>b;if(m<64)x&=(1ULL<<m)-1;x-=(x>>1)&0x5555555555555555ULL;x=(x&0x3333333333333333ULL)+((x>>2)&0x3333333333333333ULL);pc+=(int)((((x+(x>>4))&0x0F0F0F0F0F0F0F0FULL)*0x0101010101010101ULL)>>56);p+=m;}
const int f=g.sg+pc;if(f<=0)return f<0?-1:g.rv;}
if(nearEnd<=n-2){int mn=sufMin[nearEnd];if(mn<s.U)return -1;if(mn==s.U)return cgD;}
return n-1;};
uint64_t zs=0x243F6A8885A308D3ULL;vector<uint64_t> zh(n),zl(n+1);
auto zr=[&](){zs^=zs<<13;zs^=zs>>7;zs^=zs<<17;return zs;};for(auto&x:zh)x=zr();for(auto&x:zl)x=zr();
vector<St> cur,nxt;cur.reserve(W);nxt.reserve(W);
{St s;memset(&s,0,sizeof s);for(int t=n;t<WD*64;t++)s.pl[t>>6]|=1ULL<<(t&63);for(int w=WD;w<8;w++)s.pl[w]=~0ULL;s.cost=Csm;s.last=-1;s.hist=0;s.dcrit=(short)computeD(s,0);if(s.dcrit<0||Csm>I.B)return {};cur.push_back(s);}
vector<int> hp((size_t)n*W);vector<short> ha((size_t)n*W);vector<unsigned char> hoff((size_t)n*W);
typedef FBPr Pr;vector<Pr> props;vector<double> pm;props.resize((size_t)W*min(n,D2+8));pm.resize((size_t)W*min(n,D2+8));vector<float> Z(n,0.f);
const int W2=2*W;int hb=8;while((1<<hb)<4*W2&&hb<22)hb++;const size_t HT=(size_t)1<<hb;
struct HE{uint64_t key;int stamp;int val;};vector<HE> ht(HT,HE{0,-1,0});vector<int> sel,uniq,sB;vector<double> samp;
const double invB=LAM/(double)I.B;long long totalProps=0;int deadCount=0;
vector<float> auction(n),bidMax(n),bidSecond(n);auto origOC=hOC;auto origOV=hOV;
vector<int> pcI,lcC(n,0);vector<Pr> pcP;vector<double> pcM;
const bool inc=useH&&hardH&&fbInc;const int AB=2*n;
vector<uint8_t> xB;vector<float> xF;vector<double> xD;vector<int> fr,pc;vector<int> rIs,rOs;vector<short> rIx,rOx;vector<uint8_t> rIi,rOi;
if(inc){xB.resize((size_t)2*W*AB);xF.resize((size_t)2*W*n);xD.resize((size_t)4*W);for(int i=2*W-1;i>0;i--)fr.push_back(i);}
auto buildRev=[&](const vector<short>&C,vector<int>&st,vector<short>&rx,vector<uint8_t>&ri){st.assign(n+1,0);for(size_t i=0;i<C.size();i++)if(C[i]>=0)st[C[i]+1]++;for(int i=0;i<n;i++)st[i+1]+=st[i];rx.resize(st[n]);ri.resize(st[n]);vector<int> fp(st.begin(),st.begin()+n);
for(int x=0;x<n;x++)for(int i=0;i<HK;i++){const int y=C[(size_t)x*HK+i];if(y<0)break;rx[fp[y]]=(short)x;ri[fp[y]++]=(uint8_t)i;}};
vector<short> xc0(n),xc1(n);vector<float> xd01(n),xs0(n);auto mkX=[&](){for(int x=0;x<n;x++){const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;xc0[x]=oc[0];xc1[x]=HK>1?oc[1]:-1;if(oc[0]<0)xs0[x]=hOF[x]+auction[x];else{xs0[x]=ov[0]+auction[x];xd01[x]=ov[0]-(xc1[x]>=0?ov[1]:hOF[x]);}}return FBX{hIC.data(),hOC.data(),hIV.data(),hOV.data(),hV.data(),hIF.data(),hOF.data(),auction.data(),rIs.data(),rOs.data(),rIx.data(),rOx.data(),rIi.data(),rOi.data(),xc0.data(),xc1.data(),xd01.data(),xs0.data(),n,HK,H1,WD};};FBX X;
bool sprint=false;double selMul=2;int We=(fbSoft>0&&fbW0>0)?min(W,fbW0):W;double ctT=0,weSum=0;int ctK=0;const bool ctl=fbSoft>0&&fbCtl&&(bool)fbClock;if(ctl)ctT=fbClock();
for(int k=0;k<n;k++){
if(timeUp()){if(!fbClock||fbClock()>fbKill)return {};sprint=true;We=min(We,64);}
if(!sprint&&ctl&&k>=8&&(k&7)==0){const double now=fbClock(),c=(now-ctT)/(k-ctK),want=(fbSoft-now)/(n-k);if(c>1e-9){const double f=min(1.25,max(0.6,want/c));We=(int)max(64.0,min((double)W,We*f));}ctT=now;ctK=k;}
weSum+=We;const int W2e=(int)(selMul*We);
if(fbAuction>0&&useH&&hardH&&k%fbAG==0){
fill(auction.begin(),auction.end(),0.f);int samples=min(4,(int)cur.size());
vector<float> increments(n);
for(int iteration=0;iteration<fbAuctionIterations;iteration++){
fill(increments.begin(),increments.end(),0.f);
for(int si=0;si<samples;si++){const St&s=cur[(size_t)si*cur.size()/samples];
fill(bidMax.begin(),bidMax.end(),0.f);fill(bidSecond.begin(),bidSecond.end(),0.f);
for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
const short*oc=origOC.data()+(size_t)x*HK;const float*ov=origOV.data()+(size_t)x*HK;int first=-1;float b1=-1e10f,b2=-1e10f;
for(int i=0;i<HK;i++){int y=oc[i];if(y<0)break;if(placed(s,y))continue;float v=ov[i]-auction[y];if(v>b1){b2=b1;b1=v;first=y;}else b2=max(b2,v);}
if(first>=0&&b2> -1e9f){float gap=max(0.f,b1-b2);if(gap>bidMax[first]){bidSecond[first]=bidMax[first];bidMax[first]=gap;}else bidSecond[first]=max(bidSecond[first],gap);}
}}
for(int x=0;x<n;x++)increments[x]+=float(fbAuction/samples)*bidSecond[x];
}
for(int x=0;x<n;x++)auction[x]+=increments[x];
}
vector<pair<float,short>> tmp;tmp.reserve(HK);
for(int x=0;x<n;x++){tmp.clear();for(int j=0;j<HK;j++){int y=origOC[(size_t)x*HK+j];if(y<0)break;tmp.emplace_back(origOV[(size_t)x*HK+j]-auction[y],(short)y);}
sort(tmp.begin(),tmp.end(),[](auto a,auto b){return a.first>b.first;});for(int j=0;j<(int)tmp.size();j++){hOV[(size_t)x*HK+j]=tmp[j].first;hOC[(size_t)x*HK+j]=tmp[j].second;}}
}
if(inc&&(k==0||(fbAuction>0&&k%fbAG==0))){buildRev(hOC,rOs,rOx,rOi);if(k==0)buildRev(hIC,rIs,rIx,rIi);X=mkX();
for(size_t i=0;i<cur.size();i++){const size_t z=cur[i].hist;fbFull(X,cur[i].pl,cur[i].minRank,xB.data()+z*AB,xF.data()+z*n,xD.data()+z*2,k>0);}}
typedef size_t(*GF)(const uint64_t*,int,int,const long long*,const long long*,const uint64_t*,const uint64_t*,const long long*,const long long*,const long long*,const int*,const uint8_t*,const uint64_t*,const float*,const float*,int,const uint8_t*,const float*,const float*,double,double,double,double,long long,int,int,double*,FBPr*,size_t,long long*);
static const GF gTab[16]={fbGen<0>,fbGen<1>,fbGen<2>,fbGen<3>,fbGen<4>,fbGen<5>,fbGen<6>,fbGen<7>,fbGen<8>,fbGen<9>,fbGen<10>,fbGen<11>,fbGen<12>,fbGen<13>,fbGen<14>,fbGen<15>};
size_t np=0;const bool useF=fbSF<.45*fbSC;fbSC=fbSF=0;
for(int pi=0;pi<(int)cur.size();pi++){if(inc&&pi+2<(int)cur.size()){const St&f=cur[pi+2];const size_t z=f.hist;__builtin_prefetch(xB.data()+z*AB+f.minRank);__builtin_prefetch(xB.data()+z*AB+f.minRank+64);__builtin_prefetch(xF.data()+z*n+f.minRank);__builtin_prefetch(xF.data()+z*n+f.minRank+16);__builtin_prefetch(xF.data()+z*n+f.minRank+32);}
const St&s=cur[pi];const int last=s.last,dc=s.dcrit;
const float*wrow=last>=0?Wt.data()+(size_t)last*n:Z.data();
const bool restricted=dc<n-1;const double base=s.val-invB*(double)s.cost;const long long room=I.B-s.cost;
double Hb=0;const uint8_t*aPI=nullptr;const float*aLO=nullptr;
if(inc){const size_t z=s.hist;aPI=xB.data()+z*AB;aLO=xF.data()+z*n;Hb=fbHT*(xD[z*2]+xD[z*2+1]);}
if((s.minRank>>6)>=WD)continue;
if(np+n>props.size()){props.resize(2*(np+n));pm.resize(2*(np+n));}
{const bool R=restricted||useF;const int F=(inc?1:0)|(R?8:(maxL>k?2:0))|(anyPred?4:0);long long cf[2]={0,0};
np=gTab[F](s.pl,s.minRank,WD,oR.data(),pR.data(),R?EM.data()+(size_t)(restricted?dc:n-1)*WD:nullptr,FM.data()+(size_t)k*WD,cO2.data(),cP2.data(),OPv.data(),pS.data(),pW.data(),pM.data(),wrow,hV.data(),H1,aPI,aLO,auction.data(),base,Hb,invB,fbHT,room,D2,pi,pm.data(),props.data(),np,cf);
if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}}
}
const size_t P=np;totalProps+=P;
if(!P)return {};
sel.clear();
if((int)P<=W2e){sel.resize(P);iota(sel.begin(),sel.end(),0);}
else{
const size_t SN=4096;size_t stride=max<size_t>(1,P/SN);samp.clear();for(size_t i=stride/2;i<P;i+=stride)samp.push_back(pm[i]);
size_t want=(size_t)min<double>(samp.size()-1,(double)samp.size()*(1.2*W2e/(double)P)+8);
nth_element(samp.begin(),samp.begin()+want,samp.end(),[](double a,double b){return a>b;});const double thr=samp[want];
{if(sB.size()<P)sB.resize(P);int*q=sB.data();const double*pp=pm.data();size_t m=0;for(size_t i=0;i<P;i++){q[m]=(int)i;m+=pp[i]>=thr;}sel.assign(q,q+m);}
if((int)sel.size()<W2e){sel.resize(P);iota(sel.begin(),sel.end(),0);}
if((int)sel.size()>W2e){nth_element(sel.begin(),sel.begin()+W2e,sel.end(),[&](int a,int b){return pm[a]>pm[b];});sel.resize(W2e);}
}

if(fbRetro!=0&&k>0){
    const size_t ns=sel.size();
    if(props.size()<np+ns){props.resize(np+ns);pm.resize(np+ns);}
    for(size_t si=0;si<ns;si++){
        const int id=sel[si];const Pr q=props[id];const St&st=cur[q.parent];
        const int t=q.t,len=min(k,9),mx=min(min(k,8),abs(fbRetro));
        long long os=0,ps=0;double bestDelta=-1e100,bestDv=0;long long bestReg=0;int bestOff=0;
        for(int off=1;fbRetro>0&&off<=mx;off++){
            const int u=st.tail[len-off];os+=oR[u];ps+=pR[u];
            if(rR[u]<k-off+1)break;
            if((predB[(size_t)t*WD+(u>>6)]>>(u&63))&1)break;
            if(lR[t]>k-off||rR[t]<k-off)continue;
            const int v=len-off>0?st.tail[len-off-1]:-1;
            const long long dr=oR[t]*ps-pR[t]*os,reg=q.reg+dr;
            if(st.cost+reg>I.B)continue;
            const double dv=(v<0?0.0:Wt[(size_t)v*n+t]-Wt[(size_t)v*n+u])
                +Wt[(size_t)t*n+u]-Wt[(size_t)st.last*n+t];
            const double delta=dv-invB*(double)dr;
            if(delta>bestDelta){bestDelta=delta;bestOff=off;bestDv=dv;bestReg=reg;}
        }
        if(fbRetro<0)for(int dist=2;dist<=mx;dist++){
            const int a=len-dist,b=len-1,u=st.tail[a],v=st.tail[b];
            if(rR[u]<k-1||lR[v]>k-dist)continue;
            bool ok=true;long long mo=0,mp=0;
            for(int z=a+1;z<=b;z++)if((predB[(size_t)st.tail[z]*WD+(u>>6)]>>(u&63))&1)ok=false;
            for(int z=a;z<b;z++)if((predB[(size_t)v*WD+(st.tail[z]>>6)]>>(st.tail[z]&63))&1)ok=false;
            if(!ok)continue;
            for(int z=a+1;z<b;z++){mo+=oR[st.tail[z]];mp+=pR[st.tail[z]];}
            const long long dr=(oR[v]-oR[u])*mp+(pR[u]-pR[v])*mo+oR[v]*pR[u]-oR[u]*pR[v];
            if(st.cost+q.reg+dr>I.B)continue;
            auto node=[&](int z,bool change){if(z<0)return -1;if(z==len)return t;
                if(change){if(z==a)return v;if(z==b)return u;}return (int)st.tail[z];};
            auto edge=[&](int z,bool change){int x=node(z,change),y=node(z+1,change);return x<0?0.0:(double)Wt[(size_t)x*n+y];};
            double dv=0;for(int z=a-1;z<=b;z++)if(z==a-1||z==a||z==b-1||z==b)dv+=edge(z,true)-edge(z,false);
            const double delta=dv-invB*(double)dr;
            if(delta>0&&delta>bestDelta){bestDelta=delta;bestOff=16+dist;bestDv=dv;bestReg=q.reg+dr;}
        }
        if(bestOff){Pr z=q;z.off=bestOff;z.dv=bestDv;z.reg=bestReg;props[np]=z;
            pm[np]=pm[id]+bestDelta;sel.push_back((int)np++);}
    }
}
uniq.clear();
for(int id:sel){const Pr&q=props[id];const uint64_t key=((cur[q.parent].h^zh[q.t])+zl[q.off&&q.off<16?cur[q.parent].last:q.t])*0x9E3779B97F4A7C15ULL;size_t slot=key>>(64-hb);
while(ht[slot].stamp==k&&ht[slot].key!=key)slot=(slot+1)&(HT-1);
if(ht[slot].stamp!=k){ht[slot]=HE{key,k,(int)uniq.size()};uniq.push_back(id);}
else{int&u=uniq[ht[slot].val];if(pm[u]<pm[id])u=id;}}
nxt.clear();
if(fbSelA){if((int)uniq.size()<We&&(int)P>W2e)selMul=min(4.0,selMul*1.25);else selMul=max(2.0,selMul*.97);}
if((int)uniq.size()>We){nth_element(uniq.begin(),uniq.begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(We);}
if(inc){pc.assign(cur.size(),0);for(int id:uniq)pc[props[id].parent]++;for(size_t i=0;i<cur.size();i++)if(!pc[i])fr.push_back(cur[i].hist);}
for(size_t ui=0;ui<uniq.size();ui++){const int id=uniq[ui];if(ui+6<uniq.size()){const St&f=cur[props[uniq[ui+6]].parent];__builtin_prefetch(&f);__builtin_prefetch((const char*)&f+64);__builtin_prefetch((const char*)&f+128);if(inc){const size_t z=f.hist;__builtin_prefetch(xB.data()+z*AB+f.minRank);__builtin_prefetch(xF.data()+z*n+f.minRank);__builtin_prefetch(xF.data()+z*n+f.minRank+16);}}const Pr&q=props[id];nxt.push_back(cur[q.parent]);St&c=nxt.back();const int t=q.t;const bool own=inc&&--pc[q.parent]==0;
c.pl[t>>6]|=1ULL<<(t&63);c.pq[posR[t]>>6]|=1ULL<<(posR[t]&63);c.h^=zh[t];
c.cost+=q.reg;if(c.last>=0)c.val+=Wt[(size_t)c.last*n+t];c.val+=q.dv;
{const int len=min(k,9),pos=len-(q.off<16?q.off:0);short tmp[10];for(int j=0;j<pos;j++)tmp[j]=c.tail[j];
tmp[pos]=(short)t;for(int j=pos;j<len;j++)tmp[j+1]=c.tail[j];
if(q.off>=16)swap(tmp[len-1],tmp[len-(q.off-16)]);
const int skip=len==9;for(int j=skip;j<=len;j++)c.tail[j-skip]=tmp[j];c.last=tmp[len];}if(rR[t]==n-1)c.U++;
int mr=c.minRank;while(mr<n&&((c.pl[mr>>6]>>(mr&63))&1))mr++;c.minRank=(short)mr;
if(k+1<n){int d=computeD(c,k+1);if(d<0){deadCount++;nxt.pop_back();if(own)fr.push_back(cur[q.parent].hist);continue;}c.dcrit=(short)d;}
const int idx=(int)nxt.size()-1;hp[(size_t)k*W+idx]=q.parent;ha[(size_t)k*W+idx]=(short)t;hoff[(size_t)k*W+idx]=(unsigned char)q.off;
if(inc&&k+1<n){const bool o=!(fbAuction>0&&(k+1)%fbAG==0);const size_t z0=cur[q.parent].hist;size_t z=z0;if(!own){z=fr.back();fr.pop_back();}c.hist=(int)z;uint8_t*b=xB.data()+z*AB;float*lo=xF.data()+z*n;double*d=xD.data()+z*2;
if(!own){const int m0=cur[q.parent].minRank,ml=n-m0;const uint8_t*sb=xB.data()+z0*AB;memcpy(b+m0,sb+m0,ml);if(o){memcpy(b+n+m0,sb+n+m0,ml);memcpy(lo+m0,xF.data()+z0*n+m0,ml*sizeof(float));}d[0]=xD[z0*2];d[1]=xD[z0*2+1];}fbUpd(X,c.pl,t,b,lo,d,o);}
}
if(nxt.empty())return {};
cur.swap(nxt);
}
auto reconstruct=[&](int idx){vector<int>nodes(n),offs(n),route;route.reserve(n);
for(int k=n-1;k>=0;k--){nodes[k]=ha[(size_t)k*W+idx];offs[k]=hoff[(size_t)k*W+idx];idx=hp[(size_t)k*W+idx];}
for(int k=0;k<n;k++){if(offs[k]<16)route.insert(route.end()-offs[k],nodes[k]);
else{route.push_back(nodes[k]);iter_swap(route.end()-2,route.end()-1-(offs[k]-16));}}return route;};
if(steer){for(int i=0;i<(int)cur.size();i++){auto route=reconstruct(i);double v=0;
for(int k=1;k<n;k++)v+=W0[(size_t)route[k-1]*n+route[k]];cur[i].val=v;}}
#ifdef RETRO_AUDIT
for(int i=0;i<(int)cur.size();i++){
    const auto route=reconstruct(i);long long cost=fbCostOff,tok=I.L0;double val=0;
    vector<int>pos(n,-1);for(int k=0;k<n;k++){
        const int x=route[k],v=sm[x];if(pos[v]>=0||k<lR[x]||k>rR[x])abort();pos[v]=k;
        cost+=I.pin[v]*tok+I.pout[v]*I.o[v];tok+=I.o[v];
        if(k)val+=(steer?W0:Wt)[(size_t)route[k-1]*n+x];
    }
    if(I.preds)for(int v=0;v<n;v++)for(int u:(*I.preds)[v])if(pos[u]>=pos[v])abort();
    if(cost!=cur[i].cost||fabs(val-cur[i].val)>1e-5){fprintf(stderr,"retro delta mismatch %lld %lld %.12f %.12f\n",cost,cur[i].cost,val,cur[i].val);abort();}
}
#endif
int bi=-1;double bo=-1e300;for(int i=0;i<(int)cur.size();i++){if(cur[i].cost>I.B)continue;double v=cur[i].val-(double)cur[i].cost/(double)I.B;if(v>bo){bo=v;bi=i;}}
if(bi<0)return {};
vector<int> order=reconstruct(bi);for(int&v:order)v=sm[v];
fbWavg=weSum/n;
if(stat){stat->bestObj=bo;stat->steps=n;stat->props=totalProps;stat->dead=deadCount;}
return order;
}
