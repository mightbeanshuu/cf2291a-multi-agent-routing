// v14s4: v14s3 + deadline-check early exit (suffix min of group slack) + window-mask candidate walk for unrestricted states when most scanned agents are not yet open (chosen per depth) + dead zero terms removed; fastBeam bit-identical to v14s3 at fixed width, no pragmas
#define FBSEC0 3.0
#define FBWMAX0 12000
#define FBALL0 1
#define FBHT0 0.5
#define FBHB0 64
#ifndef ORP0
#define ORP0 4
#define ORQ0 3
#define ORL0 6
#define ORD0 12
#define ORGP0 2
#define ORGQ0 2
#define ORK0 5
#define ORDF0 1.0
#define ORK20 16
#endif
#define ORENV(name,def) (getenv("ROUTE_" #name)?atoi(getenv("ROUTE_" #name)):def)
static long long orTrials=0,orAcc=0;static double gSaScore=0,gSpread=0;static int gFlat=0;static long long rvTrials=0,rvAcc=0,chTrials=0;
#ifndef CHP0
#define CHP0 4
#define CHQ0 0
#define CT0 3
#define CHMAX0 64
#endif
#ifndef SPNEW0
#define SPNEW0 1
#define SPCHQ0 2
#define SPTEMP0 3.0
#define SPMINROW0 2.0
#define SPLAMC0 2.0
#endif
static double gStrongRow=0;
#ifndef RVP0
#define RVP0 8
#define RVQ0 0
#define RVK0 8
#define RVL0 60
#define RVSP0 4
#define RVSQ0 1
#define RVSL0 6
#endif
#ifndef FLATLAM0
#define FLATLAM0 0.0
#endif
#ifndef FLATSPREAD
#define FLATSPREAD 0.6
#endif
#define TRUETAIL0 1.0
#ifndef TRUETAIL0
#define TRUETAIL0 0.0
#endif
#define TRUETAIL (TRUETAIL0)
#define TAILLAM (1.0)
#define SPBEAMLAM (1.0)
#ifndef PLAMC
#define PLAMC 2.0
#endif
#ifndef GP0
#define GP0 3
#define GQ0 1
#define GK0 12
#define GT0 4
#define GPRED0 0
#define GDF0 0.0
#define PATHGATE 1
#endif
#define LAMC0 3.0
#define CB_ON 0
#ifndef FINCAP
#define FINCAP (.8)
#endif
#ifndef FINSEC
#define FINSEC 3.2
#endif
#ifndef BEAMW
#define BEAMW 256
#endif
#ifndef MU
#define MU (30.)
#endif
#ifndef BOVER
#define BOVER (0.)
#endif
#ifndef CB_ON
#define CB_ON (1)
#endif
#ifndef CBW
#define CBW (300)
#endif
#ifndef CBD
#define CBD (24)
#endif
#ifndef CBLAM
#define CBLAM (1.5)
#endif
#ifndef CB_SEC
#define CB_SEC (1.2)
#endif
#ifndef LAMC0
#define LAMC0 2.0
#endif
static double LAMC=LAMC0;
#ifndef NNW_ON
#define NNW_ON 1
#endif
#ifndef NNW_FRAC
#define NNW_FRAC .03
#endif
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
#ifndef FBSEC0
#define FBSEC0 1.2
#endif
#ifndef FBWMAX0
#define FBWMAX0 40000
#endif
#ifndef FBLAMTRIG0
#define FBLAMTRIG0 0.5
#endif
#ifndef FBLAMW0
#define FBLAMW0 100
#endif
#ifndef FBSECSP0
#define FBSECSP0 4.2
#endif
#ifndef FBROUNDS0
#define FBROUNDS0 2
#endif
#ifndef FBSECORD0
#define FBSECORD0 4.3
#endif
#ifndef FBHG10
#define FBHG10 0.6
#endif
#ifndef FBHB10
#define FBHB10 96
#endif
#ifndef FBD1SP0
#define FBD1SP0 200
#define FBD2SP0 200
#define FBKSP0 0
#endif
#ifndef FBDSP0
#define FBDSP0 200
#endif
#ifndef R0F0
#define R0F0 0.5
#endif
#ifndef SPR0
#define SPR0 1
#endif
#ifndef FBHBSP0
#define FBHBSP0 128
#endif
#ifndef FBALL0
#define FBALL0 0
#endif
#ifndef FBHT0
#define FBHT0 0.5
#endif
#ifndef FBHB0
#define FBHB0 64
#endif
#ifndef FBMODE0
#define FBMODE0 1
#endif
#include <vector>
#include <algorithm>
#include <numeric>
#include <cstdint>
#include <cmath>
#include <cstring>
#include <vector>
#include <algorithm>
#include <numeric>
#include <cstdint>
#include <cmath>
#include <cstring>
struct FBIn{int n;long long L0,B;double Q;const long long*o,*pin,*pout;const double*S,*R;const std::vector<std::vector<int>>*preds;const int*l,*r;};
struct FBStat{double bestObj=-1e300;int steps=0;long long props=0;int dead=0;};
static double fbAuction=0;static int fbAuctionIterations=4;static bool fbDag=true;static bool fbMandatory=false;
static double fbHR=0,fbHG=0,fbHS=0;static double fbHT=0;static int fbHK=12,fbHB=128,fbHM=0;
static const std::vector<std::vector<int>>* fbAllow=nullptr;
static double fbLT=0;
static long long fbCostOff=0;
static int fbFC=0,fbFM=1,fbFP=4;
static double fbDK=1.0;
static int fbPC=0,fbLC=0;
static int fbInc=1,fbAG=8;static double fbSC=0,fbSF=0;
// width controller: with fbSoft>0 the beam starts at fbW0 states and re-fits its width every 4 steps so that it ends at time fbSoft (capacity W)
#define FBKMIN 8
static double fbKill=1e9;
static int fbSelA=1;static double fbSoft=0,fbWavg=0;static int fbW0=0,fbCtl=1;static std::function<double()> fbClock;

static std::vector<int> gAS;static std::vector<float> gARC;static double gASB=0,gASR=0,gASCAP=100;static int gASM=0,fbRd=7;
template<class TU> static std::vector<int> fastBeam(const FBIn&I,int W,int D1,int D2,int K,double LAM,double Gest,TU timeUp,FBStat*stat=nullptr,int dualMode=0,double dualBand=0,double dualMix=1,const double*potIn=nullptr,const double*potReg=nullptr){
using namespace std;
const int n=I.n,WD=(n+63)>>6;if(n<2||n>512)return {};
vector<int> sm(n);iota(sm.begin(),sm.end(),0);
stable_sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)I.o[a]*I.pin[b]<(__int128)I.o[b]*I.pin[a];});
vector<int> rk(n);for(int t=0;t<n;t++)rk[sm[t]]=t;
vector<long long> oR(n),pR(n);vector<int> lR(n),rR(n);
for(int t=0;t<n;t++){int a=sm[t];oR[t]=I.o[a];pR[t]=I.pin[a];lR[t]=I.l[a];rR[t]=I.r[a];}
const double alpha=1.0/max(1.0,I.Q+Gest);
vector<float> Wt((size_t)n*n);
for(int a=0;a<n;a++){const double*sr=I.S+(size_t)sm[a]*n,*rr=I.R+(size_t)sm[a]*n;float*w=Wt.data()+(size_t)a*n;for(int b=0;b<n;b++)w[b]=(float)(alpha*sr[sm[b]]-.002*rr[sm[b]]);}
const bool steer=!gAS.empty()&&((gASM>>fbRd)&1)&&(gASB!=0||gASR>0);vector<float> W0;if(getenv("ROUTE_ASDIAG"))cerr<<"fb enter rd "<<fbRd<<" gAS "<<gAS.size()<<" M "<<gASM<<" R "<<gASR<<" steer "<<steer<<"\n";
if(steer){W0=Wt;const float bb=(float)(gASB*alpha),cap=(float)(gASCAP*alpha);for(int a=0;a<n;a++){float*w=Wt.data()+(size_t)a*n;const int A=sm[a];
if(gASR>0){const float*rc=gARC.data()+(size_t)A*n;for(int b=0;b<n;b++)if(b!=a)w[b]-=(float)gASR*std::min(rc[sm[b]],cap);}
if(gAS[A]>=0)w[rk[gAS[A]]]+=bb;}if(getenv("ROUTE_ASDIAG")){double s=0,c=0;int nb=0;for(int a=0;a<n;a++){const int A=sm[a];if(gAS[A]>=0&&abs(rk[gAS[A]]-a)<=D1)nb++;for(int b=max(0,a-20);b<min(n,a+20);b++)if(b!=a){s+=std::min(gARC[(size_t)A*n+sm[b]],cap)/alpha;c++;}}cerr<<"steer rd "<<fbRd<<" W "<<W<<" meanRC(band20,Spts) "<<s/c<<" AParcs within D1 "<<nb<<" D1 "<<D1<<"\n";}}
const bool useGood=K>0&&D2>D1;vector<uint64_t> good;
if(useGood){good.assign((size_t)n*WD,0);vector<int> id(n);for(int a=0;a<n;a++){int c=0;for(int b=0;b<n;b++)if(b!=a)id[c++]=b;int kk=min(K,c);const float*w=Wt.data()+(size_t)a*n;
partial_sort(id.begin(),id.begin()+kk,id.begin()+c,[&](int x,int y){return w[x]>w[y];});for(int i=0;i<kk;i++)good[(size_t)a*WD+(id[i]>>6)]|=1ULL<<(id[i]&63);}}
vector<unsigned char> adjacency((size_t)n*n,1);
if(fbDag&&I.preds){vector<vector<uint64_t>> reach(n,vector<uint64_t>(WD,0));
for(int v=0;v<n;v++)for(int u:(*I.preds)[v])reach[rk[u]][rk[v]>>6]|=1ULL<<(rk[v]&63);
for(int z=0;z<n;z++)for(int x=0;x<n;x++)if((reach[x][z>>6]>>(z&63))&1)for(int w=0;w<WD;w++)reach[x][w]|=reach[z][w];
vector<vector<uint64_t>> back(n,vector<uint64_t>(WD,0));for(int x=0;x<n;x++)for(int y=0;y<n;y++)if((reach[x][y>>6]>>(y&63))&1)back[y][x>>6]|=1ULL<<(x&63);
for(int x=0;x<n;x++)for(int y=0;y<n;y++){bool ok=!((reach[y][x>>6]>>(x&63))&1);for(int w=0;ok&&w<WD;w++)if(reach[x][w]&back[y][w])ok=false;adjacency[(size_t)x*n+y]=ok;}
}
const bool useH=fbHT>0;const bool hardH=fbHR==0&&(fbHM==0||fbHM>=4);const int HK=max(2,fbHK);const float hwi=fbHM==2?0.f:fbHM==1?2.f:1.f,hwo=fbHM==1?0.f:fbHM==2?2.f:1.f;const float hcs=1.f/(1+fbHR+fbHR*fbHR),hc0=hcs,hc1=hcs*(float)fbHR,hc2=hcs*(float)(fbHR*fbHR);vector<short> hIC,hOC;vector<float> hIV,hOV,hIF,hOF,hA1,hDI,hLO;
if(useH){hIC.assign((size_t)n*HK,-1);hOC.assign((size_t)n*HK,-1);hIV.assign((size_t)n*HK,0);hOV.assign((size_t)n*HK,0);hIF.assign(n,0);hOF.assign(n,0);hA1.assign(n,0);hDI.assign(n,0);hLO.assign(n,0);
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
const bool useAllow=fbAllow&&!fbAllow->empty();vector<uint64_t> allowB,allowF;
if(useAllow){allowB.assign((size_t)n*WD,0);allowF.assign(WD,0);for(const auto&od:*fbAllow){if((int)od.size()!=n)continue;allowF[rk[od[0]]>>6]|=1ULL<<(rk[od[0]]&63);
for(int k=0;k+1<n;k++){const int a=rk[od[k]],b=rk[od[k+1]];allowB[(size_t)a*WD+(b>>6)]|=1ULL<<(b&63);}}}
bool anyPred=false;vector<uint64_t> predB((size_t)n*WD,0);vector<char> hasPred(n,0);
if(I.preds)for(int v=0;v<n;v++)for(int u:(*I.preds)[v]){int a=rk[v],b=rk[u];predB[(size_t)a*WD+(b>>6)]|=1ULL<<(b&63);hasPred[a]=1;anyPred=true;}
vector<int> rord(n);iota(rord.begin(),rord.end(),0);stable_sort(rord.begin(),rord.end(),[&](int a,int b){return rR[a]<rR[b];});
vector<uint64_t> EM((size_t)n*WD,0),FM((size_t)n*WD,0);vector<long long> cO2(n+1,0),cP2(n+1,0);for(int t=0;t<n;t++){cO2[t+1]=cO2[t]+oR[t];cP2[t+1]=cP2[t]+pR[t];for(int d=max(0,rR[t]);d<n;d++)EM[(size_t)d*WD+(t>>6)]|=1ULL<<(t&63);for(int d=max(0,lR[t]);d<n;d++)FM[(size_t)d*WD+(t>>6)]|=1ULL<<(t&63);}
vector<int> rrv(n+1,-1),posR(n);for(int j=0;j<n;j++){rrv[j]=rR[rord[j]];posR[rord[j]]=j;}vector<int> startJ(n+2,n);{int j=0;for(int k=0;k<=n;k++){while(j<n&&rR[rord[j]]<k)j++;startJ[k]=j;}}
vector<int> cntR(n,0);for(int t=0;t<n;t++)cntR[rR[t]]++;for(int d=1;d<n;d++)cntR[d]+=cntR[d-1];
vector<int> slack(n),sufMin(n+1,1<<29);for(int d=0;d<n;d++)slack[d]=d+1-cntR[d];for(int d=n-2;d>=0;d--)sufMin[d]=min(sufMin[d+1],slack[d]);
int maxW=0;for(int t=0;t<n;t++)if(rR[t]<n-1)maxW=max(maxW,rR[t]-lR[t]+1);
long long Csm=fbCostOff;{long long ctx=I.L0;for(int t=0;t<n;t++){Csm+=pR[t]*ctx+I.pout[sm[t]]*oR[t];ctx+=oR[t];}}
struct St{uint64_t pl[8],pq[8];uint64_t h;long long cost;double val;int hist;short last,minRank,dcrit,U;};
auto placed=[&](const St&s,int t){return (s.pl[t>>6]>>(t&63))&1;};
// Hall check through the near deadlines: at the end g of each deadline group, cap-count = sg(g)+placed(g) with sg = rv-e-(kN-startJ[kN]) static per step;
// only groups with sg<=0 can be tight, placed(g) = placed agents among deadline-order positions [startJ[kN],e] (popcount of St.pq)
struct CG{int e,rv,sg,ms;};vector<CG> cg;int cgK=-1;
auto computeD=[&](const St&s,int kN)->int{const int nearEnd=min(n-1,kN+maxW);
if(cgK!=kN){cgK=kN;cg.clear();const int tau=kN-startJ[kN];for(int j=startJ[kN];j<n;j++){const int rv=rrv[j];if(rv>=nearEnd)break;if(rrv[j+1]!=rv&&rv-j<=tau)cg.push_back(CG{j,rv,rv-j-tau,0});}for(int i=(int)cg.size()-1,m=1<<29;i>=0;i--)cg[i].ms=m=min(m,cg[i].sg);}
int p=startJ[kN],pc=0;
for(const CG&g:cg){if(g.ms+pc>0)break;for(const int e=g.e+1;p<e;){const int b=p&63,m=min(64-b,e-p);uint64_t x=s.pq[p>>6]>>b;if(m<64)x&=(1ULL<<m)-1;x-=(x>>1)&0x5555555555555555ULL;x=(x&0x3333333333333333ULL)+((x>>2)&0x3333333333333333ULL);pc+=(int)((((x+(x>>4))&0x0F0F0F0F0F0F0F0FULL)*0x0101010101010101ULL)>>56);p+=m;}
const int f=g.sg+pc;if(f<=0)return f<0?-1:g.rv;}
if(nearEnd<=n-2){int mn=sufMin[nearEnd];if(mn<s.U)return -1;if(mn==s.U){for(int d=nearEnd;d<=n-2;d++)if(slack[d]==s.U)return d;}}
return n-1;};
uint64_t zs=0x243F6A8885A308D3ULL;vector<uint64_t> zh(n),zl(n+1);
auto zr=[&](){zs^=zs<<13;zs^=zs>>7;zs^=zs<<17;return zs;};for(auto&x:zh)x=zr();for(auto&x:zl)x=zr();
vector<St> cur,nxt;cur.reserve(W);nxt.reserve(W);
{St s;memset(&s,0,sizeof s);for(int t=n;t<WD*64;t++)s.pl[t>>6]|=1ULL<<(t&63);for(int w=WD;w<8;w++)s.pl[w]=~0ULL;s.cost=Csm;s.last=-1;s.hist=-1;s.dcrit=(short)computeD(s,0);if(s.dcrit<0||Csm>I.B)return {};cur.push_back(s);}
vector<int> hp((size_t)n*W);vector<short> ha((size_t)n*W);
struct Pr{long long reg;int parent;short t;};vector<Pr> props;vector<double> pm;props.resize((size_t)W*min(n,D2+8));pm.resize((size_t)W*min(n,D2+8));vector<float> Z(n,0.f);
const int W2=(fbFC>0?max(2,fbFP):2)*W;int hb=8;while((1<<hb)<4*W2&&hb<22)hb++;const size_t HT=(size_t)1<<hb;
struct HE{uint64_t key;int stamp;int val;};vector<HE> ht(HT,HE{0,-1,0});vector<int> sel,uniq;vector<double> samp;vector<uint64_t> skey;
const double invB=LAM/(double)I.B;long long totalProps=0;int deadCount=0;
vector<float> auction(n),bidMax(n),bidSecond(n);auto origOC=hOC;auto origOV=hOV;
vector<int> pcI,lcC(n,0);vector<Pr> pcP;vector<double> pcM;
// incremental lookahead: per state, index of the first unplaced in/out candidate of every agent, the out-regret array and the two sums
const bool inc=useH&&hardH&&fbInc;const int AB=2*n;
vector<uint8_t> xB,yB;vector<float> xF,yF;vector<double> xD,yD;vector<int> rIs,rOs;vector<short> rIx,rOx;vector<uint8_t> rIi,rOi;
if(inc){xB.resize((size_t)W*AB);yB.resize((size_t)W*AB);xF.resize((size_t)W*n);yF.resize((size_t)W*n);xD.resize((size_t)W*2);yD.resize((size_t)W*2);}
auto buildRev=[&](const vector<short>&C,vector<int>&st,vector<short>&rx,vector<uint8_t>&ri){st.assign(n+1,0);for(size_t i=0;i<C.size();i++)if(C[i]>=0)st[C[i]+1]++;for(int i=0;i<n;i++)st[i+1]+=st[i];rx.resize(st[n]);ri.resize(st[n]);vector<int> fp(st.begin(),st.begin()+n);
for(int x=0;x<n;x++)for(int i=0;i<HK;i++){const int y=C[(size_t)x*HK+i];if(y<0)break;rx[fp[y]]=(short)x;ri[fp[y]++]=(uint8_t)i;}};
auto nxU=[&](const uint64_t*pl,const short*c,int i)->int{for(;i<HK;i++){const int y=c[i];if(y<0)return HK;if(!((pl[y>>6]>>(y&63))&1))return i;}return HK;};
auto fullAux=[&](const St&s,uint8_t*b,float*lo,double*d,bool kp){double A=0,HO=0;memset(lo,0,n*sizeof(float));uint8_t*qi=b,*q1=b+n;
for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
const int i=kp?qi[x]:nxU(s.pl,hIC.data()+(size_t)x*HK,0);qi[x]=(uint8_t)i;A+=hV[(size_t)x*H1+i];
const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;const int j=nxU(s.pl,oc,0);q1[x]=(uint8_t)j;
if(j<HK){const int j2=nxU(s.pl,oc,j+1);lo[oc[j]]+=ov[j]-(j2<HK?ov[j2]:hOF[x]);HO+=ov[j]+auction[x];}else HO+=hOF[x]+auction[x];}}
d[0]=A;d[1]=HO;};
auto updAux=[&](const St&c,int t,uint8_t*b,float*lo,double*d,bool o){uint8_t*qi=b,*q1=b+n;const uint64_t*pl=c.pl;
{const int i=qi[t];d[0]-=i<HK?hIV[(size_t)t*HK+i]:hIF[t];if(o){const short*oc=hOC.data()+(size_t)t*HK;const float*ov=hOV.data()+(size_t)t*HK;const int j=q1[t];
if(j<HK){const int j2=nxU(pl,oc,j+1);lo[oc[j]]-=ov[j]-(j2<HK?ov[j2]:hOF[t]);d[1]-=ov[j]+auction[t];}else d[1]-=hOF[t]+auction[t];}}
for(int e=rIs[t];e<rIs[t+1];e++){const int x=rIx[e],idx=rIi[e];if((pl[x>>6]>>(x&63))&1)continue;if(qi[x]!=idx)continue;
const int ni=nxU(pl,hIC.data()+(size_t)x*HK,idx+1);d[0]+=(ni<HK?hIV[(size_t)x*HK+ni]:hIF[x])-hIV[(size_t)x*HK+idx];qi[x]=(uint8_t)ni;}
if(o)for(int e=rOs[t];e<rOs[t+1];e++){const int x=rOx[e],idx=rOi[e];if((pl[x>>6]>>(x&63))&1)continue;const int j=q1[x];const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;
if(idx==j){const int j2=nxU(pl,oc,j+1);if(j2<HK){const int j3=nxU(pl,oc,j2+1);lo[oc[j2]]+=ov[j2]-(j3<HK?ov[j3]:hOF[x]);d[1]+=ov[j2]-ov[j];}else d[1]+=hOF[x]-ov[j];q1[x]=(uint8_t)j2;}
else if(idx>j){const int j2=nxU(pl,oc,j+1);if(j2>idx)lo[oc[j]]+=ov[idx]-(j2<HK?ov[j2]:hOF[x]);}}};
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
if(inc&&(k==0||(fbAuction>0&&k%fbAG==0))){buildRev(hOC,rOs,rOx,rOi);if(k==0)buildRev(hIC,rIs,rIx,rIi);
for(size_t i=0;i<cur.size();i++)fullAux(cur[i],xB.data()+i*AB,xF.data()+i*n,xD.data()+i*2,k>0);}
size_t np=0;const bool useF=fbSF<.45*fbSC&&D1>=D2&&!useGood;fbSC=fbSF=0;
for(int pi=0;pi<(int)cur.size();pi++){
const St&s=cur[pi];const int last=s.last,dc=s.dcrit;long long aO=0,aP=0;int cnt=0,found=0;
const float*wrow=last>=0?Wt.data()+(size_t)last*n:Z.data();const uint64_t*grow=(useGood&&last>=0)?good.data()+(size_t)last*WD:nullptr;
const bool restricted=dc<n-1;const double base=s.val-invB*(double)s.cost;const long long room=I.B-s.cost;
double Hb=0;const uint8_t*aPI=nullptr;const float*aLO=nullptr;
if(inc){aPI=xB.data()+(size_t)pi*AB;aLO=xF.data()+(size_t)pi*n;Hb=fbHT*(xD[(size_t)pi*2]+xD[(size_t)pi*2+1]);}
int w=s.minRank>>6;if(w>=WD)continue;uint64_t bits=~s.pl[w]&(~0ULL<<(s.minRank&63));
if(np+n>props.size()){props.resize(2*(np+n));pm.resize(2*(np+n));}Pr*PP=props.data();double*PM=pm.data();
if(restricted||useF){const uint64_t*em=restricted?EM.data()+(size_t)dc*WD:EM.data()+(size_t)(n-1)*WD,*fm=FM.data()+(size_t)k*WD;int p=s.minRank;
for(int ww=w;ww<WD;ww++){uint64_t eb=~s.pl[ww]&em[ww]&fm[ww];if(ww==w)eb&=~0ULL<<(s.minRank&63);
while(eb){const int t=(ww<<6)+__builtin_ctzll(eb);eb&=eb-1;
aO+=cO2[t]-cO2[p];aP+=cP2[t]-cP2[p];cnt+=t-p;for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=s.pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;
while(x){const int y=(v<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}
if(cnt>=D2&&found>=FBKMIN)goto rdone;
{const long long reg=oR[t]*aP-pR[t]*aO;bool ok=true;
if(anyPred&&hasPred[t]){const uint64_t*pb=predB.data()+(size_t)t*WD;for(int x=0;x<WD;x++)if(pb[x]&~s.pl[x]){ok=false;break;}}
if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+(inc?Hb-fbHT*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auction[t])):0.0);PP[np++]=Pr{reg,pi,(short)t};}}}
aO+=oR[t];aP+=pR[t];cnt++;p=t+1;}}
rdone:if(!restricted){fbSC+=cnt;fbSF+=found;}continue;}
while(true){
while(!bits){if(++w>=WD)break;bits=~s.pl[w];}
if(w>=WD)break;
const int t=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;
const long long reg=oR[t]*aP-pR[t]*aO;
bool ok=(cnt<D1||found<FBKMIN||(grow&&((grow[t>>6]>>(t&63))&1))||restricted)&(lR[t]<=k)&(rR[t]<=dc);
if(ok&&anyPred&&hasPred[t]){const uint64_t*pb=predB.data()+(size_t)t*WD;for(int x=0;x<WD;x++)if(pb[x]&~s.pl[x]){ok=false;break;}}
if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+(inc?Hb-fbHT*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auction[t])):0.0);PP[np++]=Pr{reg,pi,(short)t};}}
aO+=oR[t];aP+=pR[t];cnt++;if(cnt>=D2&&found>=FBKMIN)break;}
fbSC+=cnt;fbSF+=found;
}
const size_t P=np;totalProps+=P;
if(!P)return {};
sel.clear();
if((int)P<=W2e){sel.resize(P);iota(sel.begin(),sel.end(),0);}
else{
const size_t SN=4096;size_t stride=max<size_t>(1,P/SN);samp.clear();for(size_t i=stride/2;i<P;i+=stride)samp.push_back(pm[i]);
size_t want=(size_t)min<double>(samp.size()-1,(double)samp.size()*(1.2*W2e/(double)P)+8);
nth_element(samp.begin(),samp.begin()+want,samp.end(),[](double a,double b){return a>b;});const double thr=samp[want];
{sel.resize(P);size_t m=0;for(size_t i=0;i<P;i++){sel[m]=(int)i;m+=pm[i]>=thr;}sel.resize(m);}
if((int)sel.size()<W2e){sel.resize(P);iota(sel.begin(),sel.end(),0);}
if((int)sel.size()>W2e){nth_element(sel.begin(),sel.begin()+W2e,sel.end(),[&](int a,int b){return pm[a]>pm[b];});sel.resize(W2e);}
}
uniq.clear();skey.clear();
for(int id:sel){const Pr&q=props[id];const uint64_t key=((cur[q.parent].h^zh[q.t])+zl[q.t])*0x9E3779B97F4A7C15ULL;size_t slot=key>>(64-hb);
while(ht[slot].stamp==k&&ht[slot].key!=key)slot=(slot+1)&(HT-1);
if(ht[slot].stamp!=k){ht[slot]=HE{key,k,(int)uniq.size()};uniq.push_back(id);}
else{int&u=uniq[ht[slot].val];if(pm[u]<pm[id])u=id;}}
if(fbLC>0&&(int)uniq.size()>We){sort(uniq.begin(),uniq.end(),[&](int a,int b){return pm[a]>pm[b];});fill(lcC.begin(),lcC.end(),0);int o2=0;vector<int> rest;
for(int id:uniq){int t=props[id].t;if(lcC[t]<fbLC){lcC[t]++;uniq[o2++]=id;}else rest.push_back(id);if(o2>=We)break;}
for(size_t i=0;i<rest.size()&&o2<We;i++)uniq[o2++]=rest[i];uniq.resize(o2);}
nxt.clear();
if(fbSelA){if((int)uniq.size()<We&&(int)P>W2e)selMul=min(4.0,selMul*1.25);else selMul=max(2.0,selMul*.97);}
if((int)uniq.size()>We){nth_element(uniq.begin(),uniq.begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(We);}
for(int id:uniq){const Pr&q=props[id];nxt.push_back(cur[q.parent]);St&c=nxt.back();const int t=q.t;
c.pl[t>>6]|=1ULL<<(t&63);c.pq[posR[t]>>6]|=1ULL<<(posR[t]&63);c.h^=zh[t];c.cost+=q.reg;if(c.last>=0)c.val+=Wt[(size_t)c.last*n+t];c.last=(short)t;if(rR[t]==n-1)c.U++;
int mr=c.minRank;while(mr<n&&((c.pl[mr>>6]>>(mr&63))&1))mr++;c.minRank=(short)mr;
if(k+1<n){int d=computeD(c,k+1);if(d<0){deadCount++;nxt.pop_back();continue;}c.dcrit=(short)d;}
const int idx=(int)nxt.size()-1;hp[(size_t)k*W+idx]=q.parent;ha[(size_t)k*W+idx]=(short)t;c.hist=idx;
if(inc&&k+1<n){const bool o=!(fbAuction>0&&(k+1)%fbAG==0);uint8_t*b=yB.data()+(size_t)idx*AB;float*lo=yF.data()+(size_t)idx*n;double*d=yD.data()+(size_t)idx*2;
{const int m0=cur[q.parent].minRank,ml=n-m0;const uint8_t*sb=xB.data()+(size_t)q.parent*AB;memcpy(b+m0,sb+m0,ml);if(o){memcpy(b+n+m0,sb+n+m0,ml);memcpy(lo+m0,xF.data()+(size_t)q.parent*n+m0,ml*sizeof(float));}}d[0]=xD[(size_t)q.parent*2];d[1]=xD[(size_t)q.parent*2+1];updAux(c,t,b,lo,d,o);}
}
if(nxt.empty())return {};
cur.swap(nxt);if(inc){xB.swap(yB);xF.swap(yF);xD.swap(yD);}
}
if(steer){for(int i=0;i<(int)cur.size();i++){int idx=i,nx=-1;double v=0;for(int k=n-1;k>=0;k--){const int t=ha[(size_t)k*W+idx];if(nx>=0)v+=W0[(size_t)t*n+nx];nx=t;idx=hp[(size_t)k*W+idx];}cur[i].val=v;}}
int bi=-1;double bo=-1e300;for(int i=0;i<(int)cur.size();i++){if(cur[i].cost>I.B)continue;double v=cur[i].val-(double)cur[i].cost/(double)I.B;if(v>bo){bo=v;bi=i;}}
if(bi<0)return {};
vector<int> order(n);int idx=bi;for(int k=n-1;k>=0;k--){order[k]=sm[ha[(size_t)k*W+idx]];idx=hp[(size_t)k*W+idx];}
fbWavg=weSum/n;
if(stat){stat->bestObj=bo;stat->steps=n;stat->props=totalProps;stat->dead=deadCount;}
return order;
}
typedef unsigned long long ull;
static int cbUsed=0;static double cbScore=0;
int main(){
auto start=Clock::now(); double limit=4.75;if(getenv("ROUTE_LAMC"))LAMC=atof(getenv("ROUTE_LAMC"));
if(const char* s=getenv("ROUTE_SECONDS")) limit=max(0.001,atof(s));
const double cpu0=processCpuSeconds(),wallCap=limit*1.4;
auto elapsed=[&](){double wall=chrono::duration<double>(Clock::now()-start).count();return max(processCpuSeconds()-cpu0,wall*limit/wallCap);};fbClock=[&](){return elapsed();};
ios::sync_with_stdio(false);cin.tie(nullptr);
FastInput fi;int n=fi.number();ll L=fi.number(),B=fi.number();if(n<1||n>500)return 1;
vector<ll> o(n),pin(n),pout(n);double Q=0;
for(int i=0;i<n;i++){Q+=fi.number();o[i]=fi.number();pin[i]=fi.number();pout[i]=fi.number();}
vector<vector<double>> S(n,vector<double>(n)),R=S;
for(auto& row:S)for(auto& x:row)x=fi.number();
for(auto& row:R)for(auto& x:row)x=fi.number();
int m=fi.number();vector<vector<int>> out(n),in(n);vector<vector<bool>> edge(n,vector<bool>(n));
for(int k=0,u,v;k<m;k++){u=fi.number()-1;v=fi.number()-1;out[u].push_back(v);in[v].push_back(u);edge[u][v]=true;}
vector<int> l(n),r(n);for(int i=0;i<n;i++){l[i]=fi.number()-1;r[i]=fi.number()-1;}
vector<int> deg(n),top;for(int i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top.push_back(i);}
for(int t=0;t<n;t++)for(int v:out[top[t]])if(!--deg[v])top.push_back(v);
for(int u:top)for(int v:out[u])l[v]=max(l[v],l[u]+1);
for(int t=n-1;t>=0;t--)for(int v:out[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);
vector<int> p;vector<bool> used(n);
for(int t=0;t<n;t++){
int a=-1;for(int u=0;u<n;u++)if(!used[u]&&l[u]<=t&&(a<0||r[u]<r[a]||(r[u]==r[a]&&o[u]*pin[a]<o[a]*pin[u])))a=u;
if(a<0||r[a]<t){cerr<<"{\"error\":\"interval construction failed\"}\n";return 2;}
used[a]=true;p.push_back(a);
}
struct Eval{ll c=0;double g=0,e=0;};
auto eval=[&](const vector<int>& a){Eval z;ll tok=L;for(int k=0;k<n;k++){int u=a[k];z.c+=pin[u]*tok+pout[u]*o[u];tok+=o[u];if(k){z.g+=S[a[k-1]][u];z.e+=R[a[k-1]][u];}}return z;};
double U=Q+100*(n-1);
auto score=[&](Eval z){return z.c>B?0.:100*(U>0?(Q+z.g)/U:1.)*exp(-double(z.c)/B-.002*z.e);};
auto obj=[&](Eval z,bool costOnly){return costOnly?-double(z.c)/B:log(max(1e-100,Q+z.g))-LAMC*double(z.c)/B-LAMR*.002*z.e-(z.c>B?MU*double(z.c-B)/B:0.);};
const ll Bsoft=B+ll(double(B)*BOVER);
Eval cur=eval(p),bestE=cur,minE=cur;vector<int> best=p,minP=p;bool found=cur.c<=B;
double initial=score(cur);uint64_t trials=0,legal=0,accepted=0,updates=0,beamPasses=0,beamTrials=0,beamGains=0;
auto remember=[&](){if(cur.c<minE.c){minE=cur;minP=p;}if(cur.c<=B&&(!found||score(cur)>score(bestE)+1e-12)){found=true;best=p;bestE=cur;updates++;}};
bool unconstrained=m==0;for(int u=0;u<n;u++)unconstrained&=l[u]==0&&r[u]==n-1;
if(unconstrained&&n>10){
vector<int> starts(n);iota(starts.begin(),starts.end(),0);mt19937 startRng(2291);shuffle(starts.begin(),starts.end(),startRng);
const double weights[]={0.,.0625,.125,.25,.5,1.,2.};
for(int seed=0;seed<min(192,n*7)&&elapsed()<limit*.2;seed++){
double invQuality=1./max(1.,Q+bestE.g),costPressure=weights[seed%7];
vector<int> a;vector<bool> done(n);ll remO=accumulate(o.begin(),o.end(),0LL),remP=accumulate(pin.begin(),pin.end(),0LL);
int first=starts[seed%n];
for(int k=0;k<n;k++){
int pick=-1;double value=-1e100;
for(int u=0;u<n;u++)if(!done[u]){
double v=(k?S[a.back()][u]*invQuality-.002*R[a.back()][u]:0);
v-=costPressure*(double(o[u])*remP-double(pin[u])*remO)/B;
if(k==0)v=(u==first?1e50:v);
if(v>value){value=v;pick=u;}
}
done[pick]=true;a.push_back(pick);remO-=o[pick];remP-=pin[pick];
}
p=a;cur=eval(p);remember();
}
}
bool sparseGain=false;{double sm=0,mx=0;for(int a=0;a<n;a++){double rm=0;for(int b=0;b<n;b++)if(a!=b){sm+=S[a][b];rm=max(rm,S[a][b]);}mx+=rm;}sparseGain=n>1&&sm/(double(n)*(n-1))<.3*mx/n;
if(sparseGain){double gm=0;for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b)gm=max(gm,(double)S[a][b]);long long cnt=0;for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b&&S[a][b]>=.5*gm)cnt++;gStrongRow=double(cnt)/n;}
if(sparseGain&&SPNEW0&&gStrongRow>=SPMINROW0&&Q<=10.*n&&!getenv("ROUTE_LAMC")&&!(getenv("ROUTE_SPNEW")&&!atoi(getenv("ROUTE_SPNEW"))))LAMC=SPLAMC0;}
if(!unconstrained&&n>10&&NNW_ON&&sparseGain){
vector<int> rem;rem.reserve(n);vector<int> heap;heap.reserve(n);
vector<int> byL(n);iota(byL.begin(),byL.end(),0);sort(byL.begin(),byL.end(),[&](int a,int b){return l[a]<l[b];});
vector<char> done(n);
auto feasibleRest=[&](int k,int skip)->bool{
heap.clear();size_t ptr=0;
for(int pos=k;pos<n;pos++){
while(ptr<byL.size()&&l[byL[ptr]]<=pos){int u=byL[ptr++];if(!done[u]&&u!=skip){heap.push_back(u);push_heap(heap.begin(),heap.end(),[&](int a,int b){return r[a]>r[b];});}}
if(heap.empty())return false;
pop_heap(heap.begin(),heap.end(),[&](int a,int b){return r[a]>r[b];});int u=heap.back();heap.pop_back();
if(r[u]<pos)return false;
}
return true;
};
vector<int> starts(n);iota(starts.begin(),starts.end(),0);mt19937 startRng(2291);shuffle(starts.begin(),starts.end(),startRng);
const double weights[]={0.,.0625,.125,.25,.5,1.,2.};
const double nnEnd=limit*NNW_FRAC;
for(int seed=0;seed<min(192,n*7)&&elapsed()<nnEnd;seed++){
double invQuality=1./max(1.,Q+bestE.g),costPressure=weights[seed%7];
vector<int> a;fill(done.begin(),done.end(),0);ll remO=accumulate(o.begin(),o.end(),0LL),remP=accumulate(pin.begin(),pin.end(),0LL);
int first=starts[seed%n];bool fail=false;
vector<pair<double,int>> cand;cand.reserve(n);
for(int k=0;k<n;k++){
cand.clear();int urgent=-1;
for(int u=0;u<n;u++)if(!done[u]&&l[u]<=k){
if(r[u]<k){fail=true;break;}
if(r[u]==k)urgent=u;
double v=(k?S[a.back()][u]*invQuality-.002*R[a.back()][u]:0);
v-=costPressure*(double(o[u])*remP-double(pin[u])*remO)/B;
if(k==0&&u==first)v=1e50;
cand.push_back({v,u});
}
if(fail)break;
int pick=-1;
if(urgent>=0)pick=urgent;
else{
sort(cand.begin(),cand.end(),[](const pair<double,int>&x,const pair<double,int>&y){return x.first>y.first;});
for(size_t t=0;t<cand.size()&&t<8;t++){int u=cand[t].second;done[u]=1;bool ok=feasibleRest(k+1,-1);done[u]=0;if(ok){pick=u;break;}}
if(pick<0){int best_=-1;for(auto&x:cand){int u=x.second;if(best_<0||r[u]<r[best_])best_=u;}pick=best_;}
}
if(pick<0){fail=true;break;}
done[pick]=1;a.push_back(pick);remO-=o[pick];remP-=pin[pick];
}
if(fail||int(a.size())!=n)continue;
vector<int> ps(n);for(int k=0;k<n;k++)ps[a[k]]=k;bool ok=true;
for(int u=0;u<n&&ok;u++){if(ps[u]<l[u]||ps[u]>r[u])ok=false;for(int v:out[u])if(ps[u]>=ps[v])ok=false;}
if(!ok)continue;
p=a;cur=eval(p);remember();nnwBuilt++;
}
}
double costSpread=1.;
if(unconstrained){vector<int> order(n);iota(order.begin(),order.end(),0);sort(order.begin(),order.end(),[&](int a,int b){return o[a]*pin[b]<o[b]*pin[a];});ll low=eval(order).c;reverse(order.begin(),order.end());costSpread=double(eval(order).c-low)/B;}
if(unconstrained&&n>22&&costSpread<.05){
int size=n+1;double endTime=min(limit*.35,elapsed()+.6);
for(int variant=0;variant<(costSpread<1e-14?1:3)&&elapsed()<endTime;variant++){
double pressure=(variant==0?0.:variant==1?.125:.5)*n/B;
vector<vector<double>> c(size,vector<double>(size));
for(int a=0;a<size;a++)for(int b=0;b<size;b++)c[a][b]=a==b?1e6:(a==n||b==n?0.:-S[a][b]/max(1.,Q+bestE.g)+.002*R[a][b]+pressure*max(0LL,o[a]*pin[b]-o[b]*pin[a]));
vector<double> u(size+1),v(size+1);vector<int> match(size+1),way(size+1);bool timeout=false;
for(int row=1;row<=size;row++){
if((row&15)==0&&elapsed()>endTime){timeout=true;break;}
match[0]=row;int col=0;vector<double> slack(size+1,1e100);vector<bool> seen(size+1);
do{seen[col]=true;int a=match[col],next=0;double delta=1e100;
for(int b=1;b<=size;b++)if(!seen[b]){double value=c[a-1][b-1]-u[a]-v[b];if(value<slack[b]){slack[b]=value;way[b]=col;}if(slack[b]<delta){delta=slack[b];next=b;}}
for(int b=0;b<=size;b++)if(seen[b]){u[match[b]]+=delta;v[b]-=delta;}else slack[b]-=delta;
col=next;
}while(match[col]);
do{int prev=way[col];match[col]=match[prev];col=prev;}while(col);
}
if(timeout)break;vector<int> succ(size);for(int b=1;b<=size;b++)succ[match[b]-1]=b-1;
while(true){
vector<int> color(size,-1);int cycles=0;
for(int a=0;a<size;a++)if(color[a]<0){int x=a;do{color[x]=cycles;x=succ[x];}while(color[x]<0);cycles++;}
if(cycles==1)break;if(elapsed()>endTime){timeout=true;break;}
int aa=-1,bb=-1;double loss=1e100;
for(int a=0;a<size;a++)for(int b=a+1;b<size;b++)if(color[a]!=color[b]){double value=c[a][succ[b]]+c[b][succ[a]]-c[a][succ[a]]-c[b][succ[b]];if(value<loss){loss=value;aa=a;bb=b;}}
swap(succ[aa],succ[bb]);
}
if(timeout)break;vector<int> candidate;for(int x=succ[n];x!=n;x=succ[x])candidate.push_back(x);
if(int(candidate.size())==n){p=candidate;cur=eval(p);remember();}
}
}
bool exactCost=false;
if(n>10&&n<=22&&elapsed()<limit*.3){
unsigned count=1u<<n;const ll INF=(1LL<<62);
vector<ll> dp(count,INF);vector<int> sums(count);vector<unsigned char> parent(count,255);vector<unsigned> pred(n);
for(int u=0;u<n;u++)for(int v:in[u])pred[u]|=1u<<v;
for(unsigned mask=1;mask<count;mask++){unsigned bit=mask&-mask;sums[mask]=sums[mask^bit]+o[__builtin_ctz(bit)];}
dp[0]=0;bool complete=true;
for(unsigned mask=0;mask<count;mask++){
if((mask&4095)==0&&elapsed()>limit*.45){complete=false;break;}
if(dp[mask]>B)continue;int k=__builtin_popcount(mask);ll tok=L+sums[mask];
for(unsigned rem=(count-1)^mask;rem;rem&=rem-1){int u=__builtin_ctz(rem);if((pred[u]&mask)!=pred[u]||k<l[u]||k>r[u])continue;
unsigned next=mask|(1u<<u);ll value=dp[mask]+pin[u]*tok+pout[u]*o[u];if(value<dp[next]){dp[next]=value;parent[next]=u;}
}
}
if(dp.back()<=B){vector<int> a;for(unsigned mask=count-1;mask;){int u=parent[mask];a.push_back(u);mask^=1u<<u;}reverse(a.begin(),a.end());p=a;cur=eval(p);remember();exactCost=complete;}
}
double constructionScore=score(bestE);
bool exact=false;
if(n<=10){
vector<int> a;vector<bool> done(n);bool timeout=false;
function<void(ll,ll,double,double)> dfs=[&](ll tok,ll cost,double g,double e){
if((++trials&1023)==0&&elapsed()>limit){timeout=true;return;}if(timeout)return;
int k=a.size();if(k==n){p=a;cur={cost,g,e};remember();return;}
for(int u=0;u<n;u++)if(!done[u]&&r[u]<k)return;
for(int u=0;u<n;u++)if(!done[u]&&l[u]<=k&&k<=r[u]){
bool ok=true;for(int v:in[u])if(!done[v]){ok=false;break;}if(!ok)continue;
ll nc=cost+pin[u]*tok+pout[u]*o[u];if(nc>B)continue;
double ng=g+(k?S[a.back()][u]:0),ne=e+(k?R[a.back()][u]:0);
done[u]=true;a.push_back(u);dfs(tok+o[u],nc,ng,ne);a.pop_back();done[u]=false;
}
};dfs(L,0,0,0);exact=!timeout;
}
if(!exact&&n>1){
struct XS{uint64_t x;uint32_t operator()(){x^=x>>12;x^=x<<25;x^=x>>27;return uint32_t((x*2685821657736338717ULL)>>32);}};
XS rng{0x9E3779B97F4A7C15ULL^(getenv("ROUTE_SEED")?strtoull(getenv("ROUTE_SEED"),nullptr,10):2291ULL)};for(int w=0;w<8;w++)rng();
auto rb=[&](uint32_t k){return uint32_t((uint64_t(rng())*k)>>32);};
auto unif=[&](){return (rng()+.5)/4294967296.;};
vector<vector<int>> neighbors(n);vector<int> positions(n);vector<ll> prefixO(n+1),prefixP(n+1);
const bool fastLegal=!unconstrained;vector<int> TL(n+1,0),TR(n+1,0);
int revDirty=0;
auto refresh=[&](int lo,int hi){revDirty=min(revDirty,max(0,lo-1));for(int k=lo;k<=hi;k++){int u=p[k];positions[u]=k;prefixO[k+1]=prefixO[k]+o[u];prefixP[k+1]=prefixP[k]+pin[u];}
if(fastLegal)for(int k=lo;k<n;k++){int u=p[k];TL[k+1]=TL[k]+(l[u]>=k);TR[k+1]=TR[k]+(r[u]<=k);}};
vector<vector<int>> pneighbors(n);
int GP=GP0,GQ=GQ0,GK=GK0,GT=GT0,GPRED=GPRED0;
bool pathFam=false;if(PATHGATE&&!(getenv("ROUTE_PATHGATE")&&atoi(getenv("ROUTE_PATHGATE"))==0)&&n>40){ll hi=0;for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b&&S[a][b]>=50)hi++;pathFam=double(hi)<.05*double(n)*(n-1)&&Q>10.*n;
double sx=0,sy=0,sxx=0,syy=0,sxy=0;ll np=0;for(int a=0;a<n;a++)for(int b=a+1;b<n;b++){double x=S[a][b],y=S[b][a];sx+=x;sy+=y;sxx+=x*x;syy+=y*y;sxy+=x*y;np++;}
double cxy=sxy/np-(sx/np)*(sy/np),vx=sxx/np-(sx/np)*(sx/np),vy=syy/np-(sy/np)*(sy/np);double sym=(vx>1e-12&&vy>1e-12)?cxy/sqrt(vx*vy):0;if(sym>.3)pathFam=true;}
if(pathFam){if(!getenv("ROUTE_GP"))GP=2;if(!getenv("ROUTE_GPRED"))GPRED=1;if(!getenv("ROUTE_LAMC"))LAMC=PLAMC;}
const int GD=([&]{double gf=GDF0;return gf>0?max(6,int(gf*n)):0;})();
const double GDN=70;
for(int u=0;u<n;u++){neighbors[u].resize(n);iota(neighbors[u].begin(),neighbors[u].end(),0);sort(neighbors[u].begin(),neighbors[u].end(),[&](int a,int b){return S[u][a]/max(1.,Q+GDN*n)-.002*R[u][a]>S[u][b]/max(1.,Q+GDN*n)-.002*R[u][b];});}
for(int u=0;u<n;u++){pneighbors[u].resize(n);iota(pneighbors[u].begin(),pneighbors[u].end(),0);sort(pneighbors[u].begin(),pneighbors[u].end(),[&](int a,int b){return S[a][u]/max(1.,Q+GDN*n)-.002*R[a][u]>S[b][u]/max(1.,Q+GDN*n)-.002*R[b][u];});}
int fbUsed=0;double fbScore=0,fbSecUsed=0;int fbWUsed=0;vector<int> fbBest;Eval fbE;bool fbHave=false;int fbWon=0,fbWallDiag=0;const int FBMODE=FBMODE0;
bool corrFam=false;if(n>40){double sx=0,sy=0,sxx=0,syy=0,sxy=0,np=double(n)*(n-1);for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b){const double x=S[a][b],y=R[a][b];sx+=x;sy+=y;sxx+=x*x;syy+=y*y;sxy+=x*y;}
const double vx=sxx/np-(sx/np)*(sx/np),vy=syy/np-(sy/np)*(sy/np);corrFam=vx>1e-12&&vy>1e-12&&(sxy/np-(sx/np)*(sy/np))/sqrt(vx*vy)>.5;}
if(getenv("ROUTE_NOCORR"))corrFam=false;
const bool spIid=sparseGain&&!pathFam;

bool asSkipBeam=false;
if(n>22&&(getenv("ROUTE_ASM")||getenv("ROUTE_AST"))){
const double asT0=elapsed();const double kap=getenv("ROUTE_ASK")?atof(getenv("ROUTE_ASK")):1.0;
gASM=getenv("ROUTE_ASM")?atoi(getenv("ROUTE_ASM")):0;gASB=getenv("ROUTE_ASB")?atof(getenv("ROUTE_ASB")):0;gASR=getenv("ROUTE_ASR")?atof(getenv("ROUTE_ASR")):0;if(getenv("ROUTE_ASCAP"))gASCAP=atof(getenv("ROUTE_ASCAP"));
vector<int> so(n);iota(so.begin(),so.end(),0);sort(so.begin(),so.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});vector<int> srk(n);for(int k=0;k<n;k++)srk[so[k]]=k;
auto reg=[&](int x,int y)->double{return max(0.0,(double)pin[so[x]]*o[so[y]]-(double)o[so[x]]*pin[so[y]]);};
const int asBand=getenv("ROUTE_ASBAND")?atoi(getenv("ROUTE_ASBAND")):n;const int N1=n+1;vector<double> C((size_t)N1*N1,0);const double alpha=1.0/max(1.0,Q+.92*100*(n-1)),BIG=10.0;
// reachability for adjacency feasibility
const int WDa=(n+63)>>6;vector<uint64_t> reach((size_t)n*WDa,0);{vector<int> dg(n),tp;for(int i=0;i<n;i++){dg[i]=in[i].size();if(!dg[i])tp.push_back(i);}for(size_t t=0;t<tp.size();t++)for(int v:out[tp[t]])if(!--dg[v])tp.push_back(v);
for(int t=(int)tp.size()-1;t>=0;t--){int u=tp[t];for(int v:out[u]){reach[(size_t)u*WDa+(v>>6)]|=1ULL<<(v&63);for(int w=0;w<WDa;w++)reach[(size_t)u*WDa+w]|=reach[(size_t)v*WDa+w];}}}
auto rch=[&](int a,int b){return (reach[(size_t)a*WDa+(b>>6)]>>(b&63))&1;};
for(int i=0;i<n;i++)for(int j=0;j<n;j++){const int a=so[i],b=so[j];double c=BIG;
if(i!=j&&abs(i-j)<=asBand){bool ok=!rch(b,a)&&l[b]-1<=r[a]&&l[a]+1<=r[b];if(ok&&rch(a,b)){for(int v:out[a])if(v!=b&&rch(v,b)){ok=false;break;}}
if(ok){double sc=0;if(i<j){for(int k=i+1;k<j;k++)sc+=min(reg(i,k),reg(k,j));}else{sc=reg(j,i);for(int k=j+1;k<i;k++)sc+=min(reg(j,k),reg(k,i));}
c=-(alpha*S[a][b]-.002*R[a][b]-kap*sc/(double)B);}}
C[(size_t)a*N1+b]=c;}
C[(size_t)n*N1+n]=BIG;
// Hungarian (min cost), rows/cols 1..N1
vector<double> u(N1+1,0),v(N1+1,0);vector<int> pp(N1+1,0),way(N1+1,0);
for(int i=1;i<=N1;i++){pp[0]=i;int j0=0;vector<double> minv(N1+1,1e18);vector<char> used(N1+1,0);
do{used[j0]=1;int i0=pp[j0],j1=0;double delta=1e18;const double*cr=C.data()+(size_t)(i0-1)*N1;
for(int j=1;j<=N1;j++)if(!used[j]){double cu=cr[j-1]-u[i0]-v[j];if(cu<minv[j]){minv[j]=cu;way[j]=j0;}if(minv[j]<delta){delta=minv[j];j1=j;}}
for(int j=0;j<=N1;j++)if(used[j]){u[pp[j]]+=delta;v[j]-=delta;}else minv[j]-=delta;j0=j1;}while(pp[j0]!=0);
do{int j1=way[j0];pp[j0]=pp[j1];j0=j1;}while(j0);}
vector<int> succ(N1);for(int j=1;j<=N1;j++)succ[pp[j]-1]=j-1;
gAS.assign(n,-1);for(int a=0;a<n;a++)gAS[a]=succ[a]<n?succ[a]:-1;
gARC.assign((size_t)n*n,0);for(int a=0;a<n;a++)for(int b=0;b<n;b++)gARC[(size_t)a*n+b]=(float)max(0.0,C[(size_t)a*N1+b]-u[a+1]-v[b+1]);
double apv=0;for(int a=0;a<N1;a++)apv-=C[(size_t)a*N1+succ[a]];
vector<int> cyc;{vector<char> seen(N1,0);for(int s0=0;s0<N1;s0++)if(!seen[s0]){int x=s0,len=0;while(!seen[x]){seen[x]=1;len++;x=succ[x];}cyc.push_back(len);}}sort(cyc.rbegin(),cyc.rend());
cerr<<"asgn: kappa "<<kap<<" APvalue "<<apv<<" cycles "<<cyc.size()<<" top";for(size_t i=0;i<min<size_t>(6,cyc.size());i++)cerr<<" "<<cyc[i];cerr<<" time "<<elapsed()-asT0<<"\n";
if(getenv("ROUTE_AST")){const int d=atoi(getenv("ROUTE_AST"));const int mode=getenv("ROUTE_ASTM")?atoi(getenv("ROUTE_ASTM")):0;
// paths: dummy path + cycles broken at the largest backward rank jump
vector<vector<int>> pcs;vector<char> seen(N1,0);seen[n]=1;
auto cutPush=[&](const vector<int>&path){vector<int> cur2;for(size_t i=0;i<path.size();i++){if(i&&abs(srk[path[i]]-srk[path[i-1]])>d){pcs.push_back(cur2);cur2.clear();}cur2.push_back(path[i]);}if(!cur2.empty())pcs.push_back(cur2);};
{vector<int> path;for(int x=succ[n];x!=n;x=succ[x]){path.push_back(x);seen[x]=1;}cutPush(path);}
for(int s0=0;s0<n;s0++)if(!seen[s0]){vector<int> cy;int x=s0;while(!seen[x]){seen[x]=1;cy.push_back(x);x=succ[x];}
int bi=0,bj=-1;for(size_t i=0;i<cy.size();i++){int jmp=srk[cy[i]]-srk[cy[(i+1)%cy.size()]];if(jmp>bj){bj=jmp;bi=i;}}
vector<int> path;for(size_t i=0;i<cy.size();i++)path.push_back(cy[(bi+1+i)%cy.size()]);cutPush(path);}
// Sidney refinement: split a piece where a prefix has a larger ratio than the rest (greedy: split at max-ratio prefix boundary when it beats the rest)
vector<pair<double,int>> key;vector<vector<int>> P2;
for(auto&pc:pcs){vector<int> rest=pc;while(!rest.empty()){double so2=0,sp=0,best=1e300;size_t bk=rest.size();for(size_t i=0;i<rest.size();i++){so2+=o[rest[i]];sp+=pin[rest[i]];double rr=so2/sp;if(rr<best-1e-12||mode==0){if(mode==0){best=rr;bk=i+1;}else{best=rr;bk=i+1;}}}
if(mode==0){bk=rest.size();}vector<int> head(rest.begin(),rest.begin()+bk);double ho=0,hp2=0;for(int x:head){ho+=o[x];hp2+=pin[x];}P2.push_back(head);key.push_back({ho/hp2,(int)P2.size()-1});rest.erase(rest.begin(),rest.begin()+bk);}}
sort(key.begin(),key.end());vector<int> want;for(auto&kv:key)for(int x:P2[kv.second])want.push_back(x);
// repair: list scheduling following 'want', EDF when a deadline group is tight
vector<int> res;vector<char> done(n,0);vector<int> npred(n);for(int x=0;x<n;x++)npred[x]=in[x].size();
for(int t=0;t<n;t++){vector<int> cntD(n+1,0);for(int x=0;x<n;x++)if(!done[x])cntD[r[x]]++;int forced=-1;{int c=0;for(int dd=t;dd<n-1;dd++){c+=cntD[dd];if(c>=dd-t+1){forced=dd;break;}}}
int pick=-1;if(forced>=0){for(int x=0;x<n;x++)if(!done[x]&&!npred[x]&&l[x]<=t&&r[x]<=forced&&(pick<0||r[x]<r[pick]||(r[x]==r[pick]&&srk[x]<srk[pick])))pick=x;}
if(pick<0)for(int x:want)if(!done[x]&&!npred[x]&&l[x]<=t){pick=x;break;}
if(pick<0){for(int x=0;x<n;x++)if(!done[x]&&!npred[x]){pick=x;break;}}
done[pick]=1;res.push_back(pick);for(int w:out[pick])npred[w]--;}
Eval z=eval(res);bool okw=true;for(int k=0;k<n;k++)if(k<l[res[k]]||k>r[res[k]])okw=false;
cerr<<"thread: pieces "<<key.size()<<" C/B "<<double(z.c)/B<<" winOK "<<okw<<" score "<<score(z)<<"\n";
if(okw){p=res;cur=z;if(z.c<=B){best=p;bestE=z;found=true;}else{minP=p;minE=z;}}
asSkipBeam=getenv("ROUTE_ASTB")&&atoi(getenv("ROUTE_ASTB"));}
}
if(!asSkipBeam&&n>22&&!corrFam&&!(getenv("ROUTE_FB")&&!atoi(getenv("ROUTE_FB")))&&((!sparseGain&&!pathFam)||(getenv("ROUTE_FB")?atoi(getenv("ROUTE_FB"))==2:FBALL0))){
const bool ordFam=!sparseGain&&!pathFam;const int FBR=(ordFam?FBROUNDS0:1);
const double FBSEC=(ordFam&&FBR>1?min<double>(FBSECORD0,limit-elapsed()-.35):min<double>(FBSECSP0,limit-elapsed()-.4));const int FBD=(spIid?FBDSP0:128),FBCAL=300;const int FBD1=getenv("ROUTE_FBD1")?atoi(getenv("ROUTE_FBD1")):(spIid?FBD1SP0:FBD),FBD2=getenv("ROUTE_FBD2")?atoi(getenv("ROUTE_FBD2")):(spIid?FBD2SP0:FBD),FBK=getenv("ROUTE_FBK")?atoi(getenv("ROUTE_FBK")):(spIid?FBKSP0:0);
const int FBDUAL=0;const int FBWMAX=FBWMAX0;
vector<double> SFb((size_t)n*n),RFb((size_t)n*n);for(int a=0;a<n;a++)for(int b=0;b<n;b++){SFb[(size_t)a*n+b]=S[a][b];RFb[(size_t)a*n+b]=R[a][b];}
vector<int> lt(l.begin(),l.end()),rt(r.begin(),r.end());
{vector<int> deg(n),top;for(int i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top.push_back(i);}for(size_t t=0;t<top.size();t++)for(int v:out[top[t]])if(!--deg[v])top.push_back(v);
if((int)top.size()==n){for(int u:top)for(int v:out[u])lt[v]=max(lt[v],lt[u]+1);for(int t=n-1;t>=0;t--)for(int v:out[top[t]])rt[top[t]]=min(rt[top[t]],rt[v]-1);}}
FBIn FI{n,L,B,Q,o.data(),pin.data(),pout.data(),SFb.data(),RFb.data(),&in,lt.data(),rt.data()};
fbHT=FBHT0;fbHB=(spIid?FBHBSP0:FBHB0);fbHK=12;
const double fb0=elapsed(),fbEnd=fb0+FBSEC;
long long lastC=0;auto take=[&](const vector<int>&cp)->double{if((int)cp.size()!=n)return -1.;vector<int> ps(n,-1);for(int k=0;k<n;k++){if(cp[k]<0||cp[k]>=n||ps[cp[k]]>=0)return -1.;ps[cp[k]]=k;}
for(int u=0;u<n;u++){if(ps[u]<l[u]||ps[u]>r[u])return -1.;for(int v:out[u])if(ps[u]>=ps[v])return -1.;}
Eval z=eval(cp);if(z.c>B)return -1.;lastC=z.c;fbScore=max(fbScore,score(z));if(!fbHave||score(z)>score(fbE)){fbBest=cp;fbE=z;fbHave=true;}if(FBMODE==0&&(!found||score(z)>score(bestE))){best=cp;bestE=z;found=true;fbUsed=1;}return score(z);};
fbAuction=ordFam?0.0:1.0;if(!ordFam&&!spIid){fbHG=FBHG10;fbHM=4;fbHB=FBHB10;}double Gest=.92*100*(n-1);
double t1=elapsed();const double s1=take(fastBeam(FI,FBCAL,FBD1,FBD2,FBK,1.0,Gest,[&](){return elapsed()>fbEnd;}));double tc=max(1e-4,elapsed()-t1);if(getenv("ROUTE_ASDIAG"))cerr<<"fbcal sc "<<s1<<"\n";
int rounds=FBR;const int SPR=getenv("ROUTE_SPR")?atoi(getenv("ROUTE_SPR")):SPR0;if(spIid&&SPR>1)rounds=SPR;
auto spv=[&](const char*e,int rd,double d){const char*p=getenv(e);if(!p)return d;for(int i=0;i<rd;i++){const char*q=strchr(p,',');if(!q)break;p=q+1;}return atof(p);};const double fbHard=min(fbEnd+.3,limit-.12);fbKill=limit-.06;
double fbLam=1.0;bool wall=false;
{vector<int> so(n);iota(so.begin(),so.end(),0);sort(so.begin(),so.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});const long long csm=eval(so).c;
wall=s1<0||double(B-lastC)<FBLAMTRIG0*double(lastC-csm);if(getenv("ROUTE_NOLAM"))wall=false;
if(wall){const int PW=FBLAMW0;const double lamEnd=fb0+FBSEC*.45;
double tcA=0;auto probe=[&](double lam){if(fbHave)Gest=fbE.g;const double tp=elapsed();const double sc=take(fastBeam(FI,PW,FBD1,FBD2,FBK,lam,Gest,[&](){return elapsed()>fbEnd;}));if(sc>=0)tcA=max(tcA,(elapsed()-tp)*FBCAL/(double)PW);return sc;};
double bS=s1;int worse=0;double lam=1.0;
for(int it=0;it<16&&elapsed()<lamEnd;it++){lam*=1.6;const double sc=probe(lam);if(sc>bS){bS=sc;fbLam=lam;worse=0;}else if(sc>=0&&++worse>=(fbLam>1?1:2))break;}
for(double e:{.5,.25}){const double base=fbLam;for(double sg:{-1.,1.}){if(elapsed()>lamEnd)break;const double l2=base*pow(1.6,sg*e);if(l2<1)continue;const double sc=probe(l2);if(sc>bS){bS=sc;fbLam=l2;}}}
if(tcA>0)tc=max(tc,tcA);if(rounds<2)rounds=2;fbWallDiag=fbLam>1?2:1;}}
const double R0F=getenv("ROUTE_R0F")?atof(getenv("ROUTE_R0F")):R0F0;
for(int rd=0;rd<rounds;rd++){double remain=fbEnd-elapsed();if(remain<.05)break;
const double shr=(rounds==2&&!spIid&&!wall&&rd==0)?2*R0F:1.0;const double Wp=FBCAL*(remain/(rounds-rd))*shr/tc;int Wm=(int)min<double>(FBWMAX,Wp*(rd>0&&!spIid?.74:.85));if(Wm<=FBCAL&&rd==0&&!fbCtl)break;Wm=max(Wm,200);
if(fbCtl){fbW0=Wm;Wm=(int)min<double>(FBWMAX,max(200.0,Wp*3));fbSoft=elapsed()+remain/(rounds-rd)*shr*.96;}fbWUsed=Wm;
if(fbHave)Gest=fbE.g;
if(rd>0&&!spIid){fbAuction=1.0;fbHG=FBHG10;fbHM=4;fbHB=FBHB10;}
if(spIid){fbHT=spv("ROUTE_SPHT",rd,FBHT0);fbHB=(int)spv("ROUTE_SPHB",rd,FBHBSP0);fbAuction=spv("ROUTE_SPAU",rd,1.0);fbAG=(int)spv("ROUTE_SPAG",rd,8);}
fbRd=rd;const double tr0=elapsed();const double sr=take(fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,[&](){return elapsed()>fbHard;},nullptr,rd>0?FBDUAL:0,.2,.5));if(wall&&sr<0)fbLam*=1.3;if(getenv("ROUTE_ASDIAG"))cerr<<"fbr "<<rd<<" W "<<Wm<<" sc "<<sr<<" t "<<elapsed()<<"\n";
if(fbSoft>0){if(sr>=0&&fbWavg>=4*FBCAL)tc=(elapsed()-tr0)*FBCAL/fbWavg;fbSoft=0;}else if(Wm>=4*FBCAL)tc=max(tc,(elapsed()-tr0)*FBCAL/(double)Wm);}
fbRd=7;fbHG=0;fbHM=0;
fbSecUsed=elapsed()-fb0;
}
p=found?best:minP;cur=eval(p);refresh(0,n-1);
auto at=[&](int k){return k<0||k>=n?-1:p[k];};
vector<double> SF(size_t(n)*n),RF(size_t(n)*n);for(int a=0;a<n;a++)for(int b=0;b<n;b++){SF[size_t(a)*n+b]=S[a][b];RF[size_t(a)*n+b]=R[a][b];}
const double* SFp=SF.data();const double* RFp=RF.data();
auto s=[&](int a,int b){return a<0||b<0?0.:SFp[a*n+b];};
auto rr=[&](int a,int b){return a<0||b<0?0.:RFp[a*n+b];};
double finishReserve=FINSEC;
if(n<=22)finishReserve=.65;
{vector<int> so(n);iota(so.begin(),so.end(),0);sort(so.begin(),so.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});
long double cs=0,cr=0,t=0;for(int k=0;k<n;k++){cs+=t*pin[so[k]];t+=o[so[k]];}t=0;for(int k=n-1;k>=0;k--){cr+=t*pin[so[k]];t+=o[so[k]];}
gSpread=double((cr-cs)/(long double)B);
double fl=FLATLAM0;
if(fl>0&&gSpread<FLATSPREAD&&!pathFam&&!sparseGain&&!getenv("ROUTE_LAMC")){LAMC=fl;gFlat=1;}}
vector<vector<int>> nb2(n),pnb2(n);{
double df=ORDF0;int KK=min(n-1,ORENV(ORK2,ORK20));
vector<int> smo(n);iota(smo.begin(),smo.end(),0);sort(smo.begin(),smo.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});
vector<int> srk(n);for(int k=0;k<n;k++)srk[smo[k]]=k;int D=df>=1?n:max(4,int(df*n));
for(int u=0;u<n;u++){
for(int v:neighbors[u]){if(v==u)continue;int d=srk[v]-srk[u];if(d<-D||d>D)continue;if(r[v]<l[u]+1)continue;nb2[u].push_back(v);if((int)nb2[u].size()>=KK)break;}
for(int v:pneighbors[u]){if(v==u)continue;int d=srk[v]-srk[u];if(d<-D||d>D)continue;if(l[v]>r[u]-1)continue;pnb2[u].push_back(v);if((int)pnb2[u].size()>=KK)break;}
if(nb2[u].empty())nb2[u].push_back(neighbors[u][0]==u?neighbors[u][1%n]:neighbors[u][0]);
if(pnb2[u].empty())pnb2[u].push_back(pneighbors[u][0]==u?pneighbors[u][1%n]:pneighbors[u][0]);
}}
const bool spFam=sparseGain&&!pathFam;const int SPNEW=(SPNEW0&&gStrongRow>=SPMINROW0);
const int CHP=ORENV(CHP,CHP0),CHQ=ORENV(CHQ,(spFam&&SPNEW)?SPCHQ0:CHQ0),CT=ORENV(CT,CT0),CHMAX=ORENV(CHMAX,CHMAX0);
vector<char> strong;if(CHQ){strong.assign(size_t(n)*n,0);for(int u=0;u<n;u++){int c=0;for(int v:neighbors[u]){if(v==u)continue;if(c++>=CT)break;strong[size_t(u)*n+v]=1;}c=0;for(int v:pneighbors[u]){if(v==u)continue;if(c++>=CT)break;strong[size_t(v)*n+u]=1;}}}
vector<ll> RA(n+1,0),RB(n+1,0);vector<double> RG(n+1,0),RE(n+1,0);
const int RVP=ORENV(RVP,RVP0),RVQ=ORENV(RVQ,RVQ0),RVK=ORENV(RVK,RVK0),RVL=ORENV(RVL,RVL0),RVSP=ORENV(RVSP,RVSP0),RVSQ=ORENV(RVSQ,RVSQ0),RVSL=max(1,ORENV(RVSL,RVSL0));
const int ORP=ORENV(ORP,ORP0),ORQ=(spFam&&!SPNEW&&!getenv("ROUTE_ORQ"))?0:ORENV(ORQ,ORQ0),ORL=max(1,ORENV(ORL,ORL0)),ORD=max(1,ORENV(ORD,ORD0)),ORGP=ORENV(ORGP,ORGP0),ORGQ=ORENV(ORGQ,ORGQ0),ORK=ORENV(ORK,ORK0);  double epochStart=elapsed(),temp=1;bool mode=!found;
const bool spNew=spFam&&SPNEW;
if((pathFam||spNew)&&!getenv("ROUTE_FINISH_SECONDS"))finishReserve=.6;
double epochLength=((pathFam||spNew)?max(.8,limit-finishReserve-elapsed()):.8);
const double TRATIO=1e-4;
double startTemp=(spNew?SPTEMP0:.5);
while(true){
if((trials++&511)==0){double t=elapsed();if(t>limit-min((!found||n<=22)?.65:finishReserve,limit*((!found||n<=22)?.30:FINCAP)))break;
if(t-epochStart>epochLength||mode!=!found){epochStart=t;p=found?best:minP;cur=eval(p);refresh(0,n-1);mode=!found;}
double f=min(1.,(t-epochStart)/epochLength);temp=(mode?.025:startTemp/n)*pow(TRATIO,f);
if(limit-t<.10)temp=0;
}
if(RVQ&&n>=4&&int(rb(uint32_t(RVP)))<RVQ){
int i0=int(rb(uint32_t(n))),x0=p[i0],i,j;
if(int(rb(uint32_t(RVSP)))<RVSQ){int len=2+int(rb(uint32_t(RVSL)));i=i0;j=i+len-1;if(j>=n)continue;}
else{bool pred=rb(2);const auto&nb=pred?pneighbors[x0]:neighbors[x0];int u=nb[int(rb(uint32_t(min(RVK,n-1))))];int q=positions[u];
if(!pred){if(q<=i0+1)continue;i=i0+1;j=q;}else{if(q>=i0-1)continue;i=q+1;j=i0;}
if(j-i+1>RVL)continue;}
if(revDirty<=j){for(int k=revDirty;k<n;k++){int u=p[k];RA[k+1]=RA[k]+o[u]*prefixP[k];RB[k+1]=RB[k]+pin[u]*prefixO[k];if(k<n-1){int v=p[k+1];RG[k+1]=RG[k]+SFp[v*n+u]-SFp[u*n+v];RE[k+1]=RE[k]+RFp[v*n+u]-RFp[u*n+v];}}revDirty=n;}
Eval nxt=cur;nxt.c+=(RA[j+1]-RA[i])-prefixP[i]*(prefixO[j+1]-prefixO[i])-(RB[j+1]-RB[i])+prefixO[i]*(prefixP[j+1]-prefixP[i]);
if(found&&nxt.c>Bsoft)continue;
int x=at(i-1),y=at(j+1),a=p[i],b=p[j];
nxt.g+=s(x,b)+s(a,y)-s(x,a)-s(b,y)+(RG[j]-RG[i]);nxt.e+=rr(x,b)+rr(a,y)-rr(x,a)-rr(b,y)+(RE[j]-RE[i]);
rvTrials++;double delta=obj(nxt,!found)-obj(cur,!found);
if(!(delta>=0||(temp>0&&unif()<exp(delta/temp))))continue;
bool ok=true;
if(!unconstrained){for(int k=i;k<=j;k++){int u=p[k],dest=i+j-k;if(dest<l[u]||dest>r[u]){ok=false;break;}}
if(ok&&m)for(int k=i;k<=j&&ok;k++)for(int v:out[p[k]])if(positions[v]>=i&&positions[v]<=j){ok=false;break;}}
if(!ok)continue;legal++;
reverse(p.begin()+i,p.begin()+j+1);cur=nxt;refresh(i,j);accepted++;rvAcc++;
remember();continue;
}
{int a=-1,b=-1,c=-1;
if(n>=4&&ORQ&&int(rb(uint32_t(ORP)))<ORQ){
int len=1+min(int(rb(uint32_t(ORL))),int(rb(uint32_t(ORL))));
if(int(rb(uint32_t(ORGP)))>=ORGQ){
int d=1+min(int(rb(uint32_t(ORD))),int(rb(uint32_t(ORD))));a=int(rb(uint32_t(n)));b=a+len;c=b+d;if(c>n)continue;
if(rb(2)){int t=b;b=a+d;(void)t;}
}else{
int i=int(rb(uint32_t(n))),x=p[i];int kind=int(rb(4));const auto&nb=(kind<2)?nb2[x]:pnb2[x];int u=nb[int(rb(uint32_t(min(ORK,(int)nb.size()))))];if(u==x)continue;int q=positions[u];
if(CHQ&&int(rb(uint32_t(CHP)))<CHQ){
auto fwd=[&](int st,int lim){int e=st+1;while(e<lim&&e-st<CHMAX&&strong[size_t(p[e-1])*n+p[e]])e++;return e;};
auto bwd=[&](int en,int lim){int b0=en;while(b0>lim&&en-b0+1<CHMAX&&strong[size_t(p[b0-1])*n+p[b0]])b0--;return b0;};
if(kind==0){if(q>i){if(q==i+1)continue;a=i+1;b=q;c=fwd(q,n);}else{a=q;b=fwd(q,i);c=i+1;}}
else if(kind==1){if(q>i){if(q==i+1)continue;a=bwd(i,0);b=i+1;c=q;}else{a=q;b=bwd(i,q+1);c=i+1;}}
else if(kind==2){if(q<i){if(q==i-1)continue;a=bwd(q,0);b=q+1;c=i;}else{a=i;b=bwd(q,i+1);c=q+1;}}
else{if(q<i){if(q==i-1)continue;a=q+1;b=i;c=fwd(i,n);}else{a=i;b=fwd(i,q);c=q+1;}}
chTrials++;
}else
if(kind==0){
if(q>i){if(q==i+1)continue;a=i+1;b=q;c=min(n,q+len);}else{a=q;b=min(i,q+len);c=i+1;}
}else if(kind==1){
if(q>i){if(q==i+1)continue;a=max(0,i-len+1);b=i+1;c=q;}else{a=q;b=max(q+1,i-len+1);c=i+1;}
}else if(kind==2){
if(q<i){if(q==i-1)continue;a=max(0,q-len+1);b=q+1;c=i;}else{a=i;b=max(i+1,q-len+1);c=q+1;}
}else{
if(q<i){if(q==i-1)continue;a=q+1;b=i;c=min(n,i+len);}else{a=i;b=min(q,i+len);c=q+1;}
}
if(!(a<b&&b<c))continue;
}
orTrials++;
}else if(n>=4&&int(rb(uint32_t(8)))==0){
a=int(rb(uint32_t((n-2))));b=min(n-1,a+2+int(int(rb(uint32_t(min(12,n-2))))));c=b+1+int(rb(uint32_t((n-b))));
if(int(rb(uint32_t(2)))){c=2+int(rb(uint32_t((n-1))));b=max(1,c-2-int(int(rb(uint32_t(min(12,c-1))))));a=int(rb(uint32_t(b)));}
}
if(a>=0){
ll oa=prefixO[b]-prefixO[a],pa=prefixP[b]-prefixP[a],ob=prefixO[c]-prefixO[b],pb=prefixP[c]-prefixP[b];
Eval nxt=cur;nxt.c+=ob*pa-oa*pb;if(found&&nxt.c>Bsoft)continue;
int x=at(a-1),af=at(a),al=at(b-1),bf=at(b),bl=at(c-1),y=at(c);
nxt.g+=s(x,bf)+s(bl,af)+s(al,y)-s(x,af)-s(al,bf)-s(bl,y);
nxt.e+=rr(x,bf)+rr(bl,af)+rr(al,y)-rr(x,af)-rr(al,bf)-rr(bl,y);
double delta=obj(nxt,!found)-obj(cur,!found);
if(!(delta>=0||(temp>0&&unif()<exp(delta/temp))))continue;
bool ok=true;
if(!unconstrained){
for(int k=a;k<b;k++){int u=p[k],dest=k+c-b;if(dest<l[u]||dest>r[u]){ok=false;break;}}
if(ok)for(int k=b;k<c;k++){int u=p[k],dest=k-(b-a);if(dest<l[u]||dest>r[u]){ok=false;break;}}
if(ok&&m){if(b-a<=c-b){for(int k=a;k<b&&ok;k++)for(int v:out[p[k]])if(positions[v]>=b&&positions[v]<c){ok=false;break;}}
else{for(int k=b;k<c&&ok;k++)for(int v:in[p[k]])if(positions[v]>=a&&positions[v]<b){ok=false;break;}}}
}
if(!ok)continue;legal++;
rotate(p.begin()+a,p.begin()+b,p.begin()+c);cur=nxt;refresh(a,c-1);accepted++;orAcc++;
remember();
continue;
}}
int i=int(rb(uint32_t(n))),j=int(rb(uint32_t(n)));if(i==j)continue;
if(rb(2)==0){
int a=p[i],lo=l[a],hi=r[a];
for(int u:in[a])lo=max(lo,positions[u]+1);
for(int v:out[a])hi=min(hi,positions[v]-1);
if(lo>hi)continue;
j=lo+int(rb(hi-lo+1));if(i==j)continue;
}
if(int(rb(uint32_t(3)))==0){j=clamp(i+int(int(rb(uint32_t(21))))-10,0,n-1);if(i==j)continue;}
if(int(rb(uint32_t(GP)))<GQ){int anchor=int(rb(uint32_t(n)));bool predMove=GPRED&&int(rb(2));const auto&nb=predMove?pneighbors[p[anchor]]:neighbors[p[anchor]];int u=-1;
if(GD>0){for(int t=0;t<GT;t++){int c=nb[int(rb(uint32_t(min(GK,n-1))))];int d=positions[c]-anchor;if(d<=GD&&d>=-GD){u=c;break;}}}
if(u<0)u=nb[int(rb(uint32_t(min(12,n-1))))];
i=positions[u];if(predMove)j=anchor-(i<anchor);else j=anchor+(i>anchor);if(j>=n||j<0||i==j)continue;}
bool swapMove=int(rb(uint32_t(4)))==0;int a=p[i],b=p[j];
if(j<l[a]||j>r[a])continue;
Eval nxt=cur;bool ok=true;ll so=0,sp=0;
if(!swapMove){
if(m){if(i<j){for(int v:out[a])if(positions[v]<=j){ok=false;break;}}
else {for(int u:in[a])if(positions[u]>=j){ok=false;break;}}if(!ok)continue;}
if(i<j){if(unconstrained||fastLegal){if(fastLegal&&TL[j+1]-TL[i+1]){continue;}so=prefixO[j+1]-prefixO[i+1];sp=prefixP[j+1]-prefixP[i+1];}else for(int k=i+1;k<=j;k++){int u=p[k];if(l[u]>k-1||edge[a][u]){ok=false;break;}so+=o[u];sp+=pin[u];}nxt.c+=pin[a]*so-o[a]*sp;}
else {if(unconstrained||fastLegal){if(fastLegal&&TR[i]-TR[j]){continue;}so=prefixO[i]-prefixO[j];sp=prefixP[i]-prefixP[j];}else for(int k=j;k<i;k++){int u=p[k];if(r[u]<k+1||edge[u][a]){ok=false;break;}so+=o[u];sp+=pin[u];}nxt.c+=o[a]*sp-pin[a]*so;}
if(!ok)continue;
int pre=at(i-1),post=at(i+1),left=i<j?at(j):at(j-1),right=i<j?at(j+1):at(j);
nxt.g+=-s(pre,a)-s(a,post)+s(pre,post)-s(left,right)+s(left,a)+s(a,right);
nxt.e+=-rr(pre,a)-rr(a,post)+rr(pre,post)-rr(left,right)+rr(left,a)+rr(a,right);
}else{
if(i>j){std::swap(i,j);std::swap(a,b);}if(i<l[b]||i>r[b]||j<l[a]||j>r[a]||edge[a][b])continue;
if(m){for(int v:out[a])if(positions[v]<=j){ok=false;break;}
for(int u:in[b])if(positions[u]>=i){ok=false;break;}if(!ok)continue;}
if(unconstrained||fastLegal){so=prefixO[j]-prefixO[i+1];sp=prefixP[j]-prefixP[i+1];}else for(int k=i+1;k<j;k++){int u=p[k];if(edge[a][u]||edge[u][b]){ok=false;break;}so+=o[u];sp+=pin[u];}if(!ok)continue;
nxt.c+=(o[b]-o[a])*sp+(pin[a]-pin[b])*so+o[b]*pin[a]-o[a]*pin[b];
array<int,4> ks={i-1,i,j-1,j};sort(ks.begin(),ks.end());
auto newAt=[&](int k){return k==i?b:k==j?a:at(k);};int last=-2;
for(int k:ks){if(k==last||k<0||k>=n-1)continue;last=k;nxt.g+=s(newAt(k),newAt(k+1))-s(at(k),at(k+1));nxt.e+=rr(newAt(k),newAt(k+1))-rr(at(k),at(k+1));}
}
legal++;if(found&&nxt.c>Bsoft)continue;
double delta=obj(nxt,!found)-obj(cur,!found);
if(delta>=0||(temp>0&&unif()<exp(delta/temp))){
if(swapMove)std::swap(p[i],p[j]);else if(i<j)rotate(p.begin()+i,p.begin()+i+1,p.begin()+j+1);else rotate(p.begin()+j,p.begin()+i,p.begin()+i+1);
cur=nxt;refresh(min(i,j),max(i,j));accepted++;
remember();
}
}
gSaScore=score(bestE);
if(fbHave&&(!found||score(fbE)>score(bestE)+1e-12)){best=fbBest;bestE=fbE;found=true;fbWon=1;p=best;cur=bestE;refresh(0,n-1);}
if(found&&n>22){
struct BeamState{array<int,500> order;Eval e;uint64_t hash;};
struct Proposal{int parent,j,len;Eval e;double merit;uint64_t hash,key;};
vector<array<uint64_t,8>> predecessorBits(n),successorBits(n);
for(int a=0;a<n;a++){
for(int u:in[a])predecessorBits[a][u/64]|=1ULL<<(u%64);
for(int u:out[a])successorBits[a][u/64]|=1ULL<<(u%64);
}
array<uint64_t,500> nodeHash;uint64_t h=0x243f6a8885a308d3ULL;
for(int u=0;u<n;u++){h^=h<<7;h^=h>>9;h^=h<<8;nodeHash[u]=h;}
const uint64_t base=0x9e3779b97f4a7c15ULL;uint64_t invBase=base;
for(int i=0;i<6;i++)invBase*=2-base*invBase;
array<uint64_t,501> power;power[0]=1;for(int i=1;i<=n;i++)power[i]=power[i-1]*base;
double deadline=limit-min(.12,limit*.08);int pass=0;
int exchangeRange=32;
exchangeRange=clamp(exchangeRange,0,128);if(sparseGain)exchangeRange=0;
vector<int> proposalIndex;vector<uint64_t> proposalKey;vector<BeamState> beam,next;vector<Proposal> proposals;
while(elapsed()<deadline){
bool backward=pass++%2;beamPasses++;const double beamLam=sparseGain?min(LAMC,SPBEAMLAM):pathFam?LAMC:(elapsed()>limit-TRUETAIL)?min(LAMC,TAILLAM):LAMC;int width=BEAMW;
int horizon=12+(pass%3)*6;
int maxBlock=3;
width=clamp(width,1,1024);horizon=clamp(horizon,1,64);maxBlock=clamp(maxBlock,1,4);
int tableSize=1;while(tableSize<2*width*(horizon*maxBlock+2*exchangeRange))tableSize*=2;
proposalIndex.resize(tableSize);proposalKey.resize(tableSize);
BeamState initialState{};copy(best.begin(),best.end(),initialState.order.begin());initialState.e=eval(best);
for(int d=0;d<n;d++)initialState.hash+=nodeHash[best[backward?n-1-d:d]]*power[d];
beam.assign(1,initialState);double alpha=1./max(1.,Q+initialState.e.g);
for(int step=0;step<n&&elapsed()<deadline;step++){
fill(proposalIndex.begin(),proposalIndex.end(),-1);
int k=backward?n-1-step:step;proposals.clear();
for(int parent=0;parent<int(beam.size());parent++){
const auto& state=beam[parent];const auto& order=state.order;
auto node=[&](int t){return t<0||t>=n?-1:order[t];};
ll so=0,sp=0;array<uint64_t,8> crossedBits{};uint64_t prefixHash=0;int crossingSlack=n;
for(int dist=0;dist<horizon;dist++){
int j=k+(backward?-dist:dist);if(j<0||j>=n)break;int a=order[j];
if(dist){
int t=j+(backward?1:-1),crossed=order[t];so+=o[crossed];sp+=pin[crossed];
crossingSlack=min(crossingSlack,backward?t-l[crossed]:r[crossed]-t);
if(crossingSlack<1)break;
crossedBits[crossed/64]|=1ULL<<(crossed%64);
prefixHash+=nodeHash[crossed]*power[dist-1];
}
ll blockO=0,blockP=0;uint64_t selectedHash=0,extrasHash=0;
for(int len=1;len<=(dist?maxBlock:1);len++){
int t=j+(backward?1-len:len-1),destination=k+(backward?1-len:len-1);
if(t<0||t>=n||len>crossingSlack)break;
int u=order[t];if(destination<l[u]||destination>r[u])break;
bool ok=true;
if(m){const auto& bits=backward?successorBits[u]:predecessorBits[u];
for(int word=0;word<(n+63)/64;word++)if(bits[word]&crossedBits[word]){ok=false;break;}}
if(!ok)break;
blockO+=o[u];blockP+=pin[u];selectedHash+=nodeHash[u]*power[dist+len-1];
if(len>1)extrasHash+=nodeHash[u]*power[len-2];
Eval z=state.e;
if(dist){
z.c+=(backward?1:-1)*(blockP*so-blockO*sp);if(z.c>B)continue;
int lo=backward?j-len+1:k,cut=backward?j+1:j,hi=backward?k+1:j+len;
int pre=node(lo-1),af=node(lo),al=node(cut-1),bf=node(cut),bl=node(hi-1),post=node(hi);
z.g+=s(pre,bf)+s(bl,af)+s(al,post)-s(pre,af)-s(al,bf)-s(bl,post);
z.e+=rr(pre,bf)+rr(bl,af)+rr(al,post)-rr(pre,af)-rr(al,bf)-rr(bl,post);
}
uint64_t hash=extrasHash+power[len-1]*prefixHash+(state.hash-prefixHash-selectedHash)*invBase;
uint64_t key=hash^(nodeHash[a]*base);
double merit=alpha*z.g-LAMR*.002*z.e-beamLam*double(z.c)/B;
int bucket=int((key^(key>>32))&uint64_t(tableSize-1));
while(proposalIndex[bucket]>=0&&proposalKey[bucket]!=key)bucket=(bucket+1)&(tableSize-1);
int index=proposalIndex[bucket];
if(index<0){proposalIndex[bucket]=int(proposals.size());proposalKey[bucket]=key;proposals.push_back({parent,j,len,z,merit,hash,key});}
else if(merit>proposals[index].merit)proposals[index]={parent,j,len,z,merit,hash,key};
trials++;legal++;beamTrials++;
}
}
ll crossedO=0,crossedP=0;array<uint64_t,8> crossed{};
int range=exchangeRange;
for(int dist=1;dist<range&&step+dist<n;dist++){
int before=k+(backward?1-dist:dist-1),bnode=order[before];
crossedO+=o[bnode];crossedP+=pin[bnode];crossed[bnode/64]|=1ULL<<(bnode%64);
int j=k+(backward?-dist:dist);ll of=0,pf=0,oa=0,pa=0;
uint64_t change=0;array<uint64_t,8> frontBits{},chosenBits{};
for(int length=1;length<=2&&length<=dist&&step+dist+length<=n;length++){
int offset=length-1,fp=k+(backward?-offset:offset),ap=j+(backward?-offset:offset);
int f=order[fp],a=order[ap];
of+=o[f];pf+=pin[f];oa+=o[a];pa+=pin[a];
frontBits[f/64]|=1ULL<<(f%64);chosenBits[a/64]|=1ULL<<(a%64);
change+=(nodeHash[a]-nodeHash[f])*(power[offset]-power[dist+offset]);
bool ok=true;
for(int t=0;t<length;t++){
int x=k+(backward?-t:t),y=j+(backward?-t:t),u=order[x],v=order[y];
if(y<l[u]||y>r[u]||x<l[v]||x>r[v]){ok=false;break;}
if(m){const auto& reqChosen=backward?successorBits[v]:predecessorBits[v];
const auto& reqFront=backward?predecessorBits[u]:successorBits[u];
for(int w=0;w<(n+63)/64;w++){
if((reqChosen[w]&crossed[w])||
(reqFront[w]&((crossed[w]&~frontBits[w])|chosenBits[w]))){ok=false;break;}
}
}
}
if(!ok)continue;
ll middleO=crossedO-of,middleP=crossedP-pf;
ll oleft=backward?oa:of,pleft=backward?pa:pf;
ll oright=backward?of:oa,pright=backward?pf:pa;
Eval z=state.e;z.c+=(oright-oleft)*middleP+(pleft-pright)*middleO+oright*pleft-oleft*pright;
if(z.c>B)continue;
int lo=backward?j-length+1:k,hi=backward?k-length+1:j;
auto newNode=[&](int t){return t>=lo&&t<lo+length?node(t+hi-lo):t>=hi&&t<hi+length?node(t-hi+lo):node(t);};
int indices[4]={lo-1,lo+length-1,hi-1,hi+length-1},previous=-2;
for(int t:indices){if(t==previous||t<0||t>=n-1)continue;previous=t;
z.g+=s(newNode(t),newNode(t+1))-s(node(t),node(t+1));
z.e+=rr(newNode(t),newNode(t+1))-rr(node(t),node(t+1));
}
uint64_t hash=(state.hash+change-nodeHash[order[j]])*invBase;
uint64_t key=hash^(nodeHash[order[j]]*base);
double merit=alpha*z.g-LAMR*.002*z.e-beamLam*double(z.c)/B;
int bucket=int((key^(key>>32))&uint64_t(tableSize-1));
while(proposalIndex[bucket]>=0&&proposalKey[bucket]!=key)bucket=(bucket+1)&(tableSize-1);
int index=proposalIndex[bucket];
if(index<0){proposalIndex[bucket]=int(proposals.size());proposalKey[bucket]=key;proposals.push_back({parent,j,-length,z,merit,hash,key});}
else if(merit>proposals[index].merit)proposals[index]={parent,j,-length,z,merit,hash,key};
trials++;legal++;beamTrials++;
}
}
}
int keep=min(width,int(proposals.size()));
partial_sort(proposals.begin(),proposals.begin()+keep,proposals.end(),[](const Proposal&a,const Proposal&b){return a.merit!=b.merit?a.merit>b.merit:a.key<b.key;});
next.clear();next.reserve(keep);
for(int choice=0;choice<keep;choice++){
const auto& proposal=proposals[choice];
BeamState state=beam[proposal.parent];int j=proposal.j,len=proposal.len;
if(len<0){for(int t=0;t< -len;t++)swap(state.order[k+(backward?-t:t)],state.order[j+(backward?-t:t)]);}
else if(j>k)rotate(state.order.begin()+k,state.order.begin()+j,state.order.begin()+j+len);
if(len>0&&j<k)rotate(state.order.begin()+j-len+1,state.order.begin()+j+1,state.order.begin()+k+1);
state.e=proposal.e;state.hash=proposal.hash;
if(score(state.e)>score(bestE)+1e-12){p.assign(state.order.begin(),state.order.begin()+n);cur=state.e;accepted++;beamGains++;remember();}
next.push_back(state);
}
if(next.empty())break;beam.swap(next);
}
}
}
p=found?best:minP;cur=eval(p);refresh(0,n-1);
while(n>=4&&elapsed()<limit-min(.035,limit*.04)){
int k=min(n,10+int(int(rb(uint32_t(3))))),first=int(rb(uint32_t((n-k+1)))),count=1<<k;
vector<int> nodes(p.begin()+first,p.begin()+first+k),maskPred(k),sums(count);
for(int u=0;u<k;u++)for(int v=0;v<k;v++)if(edge[nodes[v]][nodes[u]])maskPred[u]|=1<<v;
for(int mask=1;mask<count;mask++){int bit=mask&-mask;sums[mask]=sums[mask^bit]+o[nodes[__builtin_ctz(unsigned(bit))]];}
const double NEG=-1e100;vector<double> dp(count*k,NEG);vector<signed char> parent(count*k,-1);
double weight=found?1./max(1.,Q+cur.g):0.;
int left=at(first-1),right=at(first+k);ll tokens=L+prefixO[first];
auto reward=[&](int u,int v){return weight*s(u,v)-(found?.002*rr(u,v):0.);};
for(int u=0;u<k;u++)if(!maskPred[u]&&l[nodes[u]]<=first&&first<=r[nodes[u]])dp[(1<<u)*k+u]=reward(left,nodes[u])-double(pin[nodes[u]]*tokens+pout[nodes[u]]*o[nodes[u]])/B;
for(int mask=1;mask<count;mask++){
int place=first+__builtin_popcount(unsigned(mask));
for(int u=0;u<k;u++)if(dp[mask*k+u]>NEG/2){
for(unsigned rem=(count-1)^mask;rem;rem&=rem-1){int v=__builtin_ctz(rem),id=nodes[v];if((maskPred[v]&mask)!=maskPred[v]||place<l[id]||place>r[id])continue;
int index=(mask|(1<<v))*k+v;double val=dp[mask*k+u]+reward(nodes[u],id)-double(pin[id]*(tokens+sums[mask])+pout[id]*o[id])/B;
if(val>dp[index]){dp[index]=val;parent[index]=u;}
}
}
}
int last=-1;double value=NEG;
for(int u=0;u<k;u++){double v=dp[(count-1)*k+u]+reward(nodes[u],right);if(v>value){value=v;last=u;}}
if(last<0)continue;vector<int> candidate=p;int mask=count-1;
for(int place=first+k-1;place>=first;place--){candidate[place]=nodes[last];int next=parent[mask*k+last];mask^=1<<last;last=next;}
Eval z=eval(candidate);trials++;legal++;
if((!found||z.c<=B)&&obj(z,!found)>obj(cur,!found)+1e-12){p=candidate;cur=z;refresh(first,first+k-1);accepted++;remember();}
}
p=found?best:minP;cur=eval(p);refresh(0,n-1);
bool changed=true;
while(changed&&elapsed()<limit){
changed=false;
for(int i=0;i<n;i++){
if((i&7)==0&&elapsed()>limit)break;
int a=p[i],destination=i;Eval chosen=cur;double chosenObj=obj(cur,!found);
for(int dir:{-1,1}){
ll so=0,sp=0;
for(int j=i+dir;j>=0&&j<n;j+=dir){
int u=p[j];if(j<l[a]||j>r[a])break;
if(dir==1?(l[u]>j-1||edge[a][u]):(r[u]<j+1||edge[u][a]))break;
so+=o[u];sp+=pin[u];Eval z=cur;
z.c+=(dir==1?1:-1)*(pin[a]*so-o[a]*sp);if(found&&z.c>B)continue;
int pre=at(i-1),post=at(i+1),left=dir==1?at(j):at(j-1),right=dir==1?at(j+1):at(j);
z.g+=-s(pre,a)-s(a,post)+s(pre,post)-s(left,right)+s(left,a)+s(a,right);
z.e+=-rr(pre,a)-rr(a,post)+rr(pre,post)-rr(left,right)+rr(left,a)+rr(a,right);
trials++;legal++;double v=obj(z,!found);
if(v>chosenObj+1e-12){chosenObj=v;chosen=z;destination=j;}
}
}
if(destination!=i){int j=destination;if(i<j)rotate(p.begin()+i,p.begin()+i+1,p.begin()+j+1);else rotate(p.begin()+j,p.begin()+i,p.begin()+i+1);
cur=chosen;refresh(min(i,j),max(i,j));accepted++;changed=true;
remember();
}
}
}
}
if(!found){best=minP;bestE=eval(best);}else bestE=eval(best);
vector<int> pos(n);for(int k=0;k<n;k++)pos[best[k]]=k;
bool valid=bestE.c<=B;for(int u=0;u<n;u++){valid&=l[u]<=pos[u]&&pos[u]<=r[u];for(int v:out[u])valid&=pos[u]<pos[v];}
for(int k=0;k<n;k++)cout<<best[k]+1<<(k+1==n?'\n':' ');
cerr<<"{\"valid\":"<<(valid?"true":"false")<<",\"score\":"<<score(bestE)<<",\"initial_score\":"<<initial<<",\"construction_score\":"<<constructionScore<<",\"cost\":"<<bestE.c<<",\"budget\":"<<B<<",\"spread\":"<<gSpread<<",\"flat\":"<<gFlat<<",\"ch_trials\":"<<chTrials<<",\"rv_trials\":"<<rvTrials<<",\"rv_acc\":"<<rvAcc<<",\"sa\":"<<gSaScore<<",\"or_trials\":"<<orTrials<<",\"or_acc\":"<<orAcc<<",\"trials\":"<<trials<<",\"legal\":"<<legal<<",\"accepted\":"<<accepted<<",\"improvements\":"<<updates<<",\"beam_passes\":"<<beamPasses<<",\"beam_trials\":"<<beamTrials<<",\"beam_gains\":"<<beamGains<<",\"cost_optimal_start\":"<<(exactCost?"true":"false")<<",\"nnw\":"<<nnwBuilt<<",\"cb\":"<<cbUsed<<",\"cbScore\":"<<cbScore<<",\"exact\":"<<(exact?"true":"false")<<",\"seconds\":"<<elapsed()<<"}\n";
return 0;
}
