// v14a1: v14s4 + cost-aware assignment relaxation (surrogate regret c, kappa 1) solved by Hungarian; beam rounds rank links by W - .5*min(reduced cost,100 S-pts) (dual-guided beam)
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
static double fbBackup=0;static int fbBackupSide=3;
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
struct FBQ{int parent,t;};static inline FBQ fbQ(uint32_t v){return FBQ{(int)(v>>9),(int)(v&511)};}
template<int F> static size_t fbGen(const uint64_t*__restrict pl,int minRank,const int WD,const long long*__restrict oR,const long long*__restrict pR,const uint64_t*__restrict em,const uint64_t*__restrict fm,const long long*__restrict cO2,const long long*__restrict cP2,const long long*__restrict OP,const int*__restrict pS,const uint8_t*__restrict pW,const uint64_t*__restrict pM,const float*__restrict wrow,const short*__restrict aG,const double base,const double Hb,const double invB,const double ht,const long long room,const int D2,const int pi,float*__restrict PM,uint32_t*__restrict PP,size_t np,long long*cf){
long long aO=0,aP=0;int cnt=0,found=0,w=minRank>>6;
#define FBEMIT {bool ok=true;if((F&2)&&!(F&8))ok=(fm[t>>6]>>(t&63))&1;if((F&4)&&ok){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PP[np++]=(uint32_t)pi<<9|t;}}}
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
struct FBX{const short*hIC,*hOC;const float*hOV,*hV,*hOF,*auc;const int*rIs,*rOs;const short*rIx,*rOx;const uint8_t*rIi,*rOi;const short*c0,*c1;const float*s0;const int*qV,*qO,*qF,*qA,*qD;double q;int n,HK,H1,WD;};
static inline int fbNx(const uint64_t*__restrict pl,const short*__restrict c,int i,const int HK){for(;i<HK;i++){const int y=c[i];if(y<0)return HK;if(!((pl[y>>6]>>(y&63))&1))return i;}return HK;}
#define FBPL(y) ((pl[(y)>>6]>>((y)&63))&1)
static void fbFullBase(const FBX&X,const uint64_t*__restrict pl,const int minRank,short*__restrict G,double*__restrict d){
const int n=X.n,HK=X.HK,H1=X.H1,WD=X.WD;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc,*__restrict s0=X.s0;const short*__restrict c0=X.c0,*__restrict c1=X.c1;
const int*__restrict qV=X.qV,*__restrict qO=X.qO,*__restrict qF=X.qF,*__restrict qA=X.qA,*__restrict qD=X.qD;double A=0,HO=0;for(int x=minRank;x<n;x++)G[x]=(short)qA[x];
for(int ww=minRank>>6;ww<WD;ww++){uint64_t bb=~pl[ww];while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
const int hi=x*H1+fbNx(pl,hIC+(size_t)x*HK,0,HK);A+=hV[hi];G[x]+=qV[hi];
const int a0=c0[x],a1=c1[x];
if(a0<0)HO+=s0[x];
else if(!FBPL(a0)&&(a1<0||!FBPL(a1))){G[a0]+=qD[x];HO+=s0[x];}
else{const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;const int j=fbNx(pl,oc,0,HK);
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}}
d[0]=A;d[1]=HO;}
static void fbUpdBase(const FBX&X,const uint64_t*__restrict pl,const int t,short*__restrict G,double*__restrict d,const bool o){const int*__restrict qV=X.qV,*__restrict qO=X.qO,*__restrict qF=X.qF;
const int HK=X.HK,H1=X.H1;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC,*__restrict rIx=X.rIx,*__restrict rOx=X.rOx;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc;
const int*__restrict rIs=X.rIs,*__restrict rOs=X.rOs;const uint8_t*__restrict rIi=X.rIi,*__restrict rOi=X.rOi;double d0=d[0],d1=d[1];
{d0-=hV[(size_t)t*H1+fbNx(pl,hIC+(size_t)t*HK,0,HK)];if(o){const short*oc=hOC+(size_t)t*HK;const float*ov=hOV+(size_t)t*HK;const int j=fbNx(pl,oc,0,HK);
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]-=qO[t*HK+j]-(j2<HK?qO[t*HK+j2]:qF[t]);d1-=ov[j]+auc[t];}else d1-=hOF[t]+auc[t];}}
for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[e],idx=rIi[e];if(FBPL(x))continue;const int ni=fbNx(pl,hIC+(size_t)x*HK,0,HK);if(ni<idx)continue;
d0+=hV[(size_t)x*H1+ni]-hV[(size_t)x*H1+idx];G[x]+=qV[x*H1+ni]-qV[x*H1+idx];}
if(o)for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const int x=rOx[e],idx=rOi[e];if(FBPL(x))continue;const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;const int jn=fbNx(pl,oc,0,HK);
if(jn>idx){if(jn<HK){const int j3=fbNx(pl,oc,jn+1,HK);G[oc[jn]]+=qO[x*HK+jn]-(j3<HK?qO[x*HK+j3]:qF[x]);d1+=ov[jn]-ov[idx];}else d1+=hOF[x]-ov[idx];}
else{const int j2=fbNx(pl,oc,jn+1,HK);if(j2>idx)G[oc[jn]]+=qO[x*HK+idx]-(j2<HK?qO[x*HK+j2]:qF[x]);}}
d[0]=d0;d[1]=d1;}

static inline void backupTop(const uint64_t*pl,const short*c,int hk,int allow,int*ix,int take=3){
    int count=0;for(int i=0;i<hk&&count<take;i++){int y=c[i];if(y<0)break;
    if(y==allow||!((pl[y>>6]>>(y&63))&1))ix[count++]=i;}
    while(count<3)ix[count++]=hk;
}
static inline double backupMix(double a,double b,double w){return a+w*(b-a);}
static inline int backupQ(int a,int b,double w){
    if(w==0)return a;const int iw=(int)(w*1024+.5);const long long v=(long long)a*(1024-iw)+(long long)b*iw;
    return v>=0?(int)((v+512)/1024):-(int)((-v+512)/1024);
}
static inline float backupOV(const FBX&X,int x,int j){return j<X.HK?X.hOV[(size_t)x*X.HK+j]:X.hOF[x];}
static inline int backupOQ(const FBX&X,int x,int j){return j<X.HK?X.qO[(size_t)x*X.HK+j]:X.qF[x];}
static inline void backupOut(const FBX&X,int x,const int*ix,double w,short*G,int sign,const uint64_t*pl){
    int q1=backupOQ(X,x,ix[0]),q2=backupOQ(X,x,ix[1]),q3=backupOQ(X,x,ix[2]);
    int v=backupQ(q1,q2,w);const short*oc=X.hOC+(size_t)x*X.HK;
    if(ix[0]<X.HK){int t=oc[ix[0]];if(!((pl[t>>6]>>(t&63))&1))G[t]+=sign*(v-backupQ(q2,q3,w));}
    if(ix[1]<X.HK&&w>0){int t=oc[ix[1]];if(!((pl[t>>6]>>(t&63))&1))G[t]+=sign*(v-backupQ(q1,q3,w));}
}
static void fbFull(const FBX&X,const uint64_t*pl,int minRank,short*G,double*d){
    if(fbBackup==0){fbFullBase(X,pl,minRank,G,d);return;}
    if(fbBackupSide==1){
        fbFullBase(X,pl,minRank,G,d);const int hk=X.HK,h1=X.H1;int ii[3];
        for(int ww=minRank>>6;ww<X.WD;ww++){uint64_t bits=~pl[ww];while(bits){
            int x=(ww<<6)+__builtin_ctzll(bits);bits&=bits-1;
            backupTop(pl,X.hIC+(size_t)x*hk,hk,-1,ii,2);
            const float*v=X.hV+(size_t)x*h1;const int*q=X.qV+(size_t)x*h1;
            d[0]+=fbBackup*((double)v[ii[1]]-v[ii[0]]);
            G[x]+=backupQ(q[ii[0]],q[ii[1]],fbBackup)-q[ii[0]];
        }}return;
    }

    const int n=X.n,hk=X.HK,h1=X.H1;const double wi=(fbBackupSide&1)?fbBackup:0,wo=(fbBackupSide&2)?fbBackup:0;
    double a=0,b=0;for(int x=minRank;x<n;x++)G[x]=(short)X.qA[x];
    for(int ww=minRank>>6;ww<X.WD;ww++){uint64_t bits=~pl[ww];while(bits){
        int x=(ww<<6)+__builtin_ctzll(bits);bits&=bits-1;int ii[3],jj[3];
        backupTop(pl,X.hIC+(size_t)x*hk,hk,-1,ii,2);backupTop(pl,X.hOC+(size_t)x*hk,hk,-1,jj);
        a+=backupMix(X.hV[(size_t)x*h1+ii[0]],X.hV[(size_t)x*h1+ii[1]],wi);
        G[x]+=backupQ(X.qV[(size_t)x*h1+ii[0]],X.qV[(size_t)x*h1+ii[1]],wi);
        b+=backupMix(backupOV(X,x,jj[0]),backupOV(X,x,jj[1]),wo)+X.auc[x];
        backupOut(X,x,jj,wo,G,1,pl);
    }}d[0]=a;d[1]=b;
}
static void fbUpd(const FBX&X,const uint64_t*pl,int t,short*G,double*d,bool outgoing){
    if(fbBackup==0){fbUpdBase(X,pl,t,G,d,outgoing);return;}
    if(fbBackupSide==1){
        fbUpdBase(X,pl,t,G,d,outgoing);const int hk=X.HK,h1=X.H1;int ii[3],jj[3];
        backupTop(pl,X.hIC+(size_t)t*hk,hk,-1,ii,2);const float*vt=X.hV+(size_t)t*h1;
        d[0]-=fbBackup*((double)vt[ii[1]]-vt[ii[0]]);
        for(int e=X.rIs[t];e<X.rIs[t+1];e++){
            const int x=X.rIx[e],idx=X.rIi[e];if((pl[x>>6]>>(x&63))&1)continue;
            backupTop(pl,X.hIC+(size_t)x*hk,hk,-1,jj,2);if(idx>jj[1])continue;
            if(idx<jj[0]){ii[0]=idx;ii[1]=jj[0];}else{ii[0]=jj[0];ii[1]=idx;}
            const float*v=X.hV+(size_t)x*h1;const int*q=X.qV+(size_t)x*h1;
            d[0]+=fbBackup*(((double)v[jj[1]]-v[jj[0]])-((double)v[ii[1]]-v[ii[0]]));
            G[x]+=backupQ(q[jj[0]],q[jj[1]],fbBackup)-q[jj[0]]
                 -backupQ(q[ii[0]],q[ii[1]],fbBackup)+q[ii[0]];
        }
#ifdef BACKUP_AUDIT
        if(outgoing){std::vector<short> check(X.n);double vals[2];fbFull(X,pl,0,check.data(),vals);
            for(int x=0;x<X.n;x++)if(!((pl[x>>6]>>(x&63))&1)&&G[x]!=check[x]){fprintf(stderr,"incoming cache mismatch %d\n",x);abort();}
            if(fabs(vals[0]-d[0])>1e-6||fabs(vals[1]-d[1])>1e-6)abort();}
#endif
        return;
    }

    const int hk=X.HK,h1=X.H1;const double wi=(fbBackupSide&1)?fbBackup:0,wo=(fbBackupSide&2)?fbBackup:0;
    int ii[3],jj[3];double a=d[0],b=d[1];
    backupTop(pl,X.hIC+(size_t)t*hk,hk,-1,ii,2);
    a-=backupMix(X.hV[(size_t)t*h1+ii[0]],X.hV[(size_t)t*h1+ii[1]],wi);
    if(outgoing){backupTop(pl,X.hOC+(size_t)t*hk,hk,-1,jj);
        b-=backupMix(backupOV(X,t,jj[0]),backupOV(X,t,jj[1]),wo)+X.auc[t];backupOut(X,t,jj,wo,G,-1,pl);}
    for(int e=X.rIs[t];e<X.rIs[t+1];e++){
        const int x=X.rIx[e],idx=X.rIi[e];if((pl[x>>6]>>(x&63))&1)continue;
        backupTop(pl,X.hIC+(size_t)x*hk,hk,-1,jj,2);
        if(idx>jj[wi>0?1:0])continue;
        if(idx<jj[0]){ii[0]=idx;ii[1]=jj[0];}else{ii[0]=jj[0];ii[1]=idx;}
        const float*v=X.hV+(size_t)x*h1;const int*q=X.qV+(size_t)x*h1;
        a+=backupMix(v[jj[0]],v[jj[1]],wi)-backupMix(v[ii[0]],v[ii[1]],wi);
        G[x]+=backupQ(q[jj[0]],q[jj[1]],wi)-backupQ(q[ii[0]],q[ii[1]],wi);
    }
    if(outgoing)for(int e=X.rOs[t];e<X.rOs[t+1];e++){
        const int x=X.rOx[e],idx=X.rOi[e];if((pl[x>>6]>>(x&63))&1)continue;
        backupTop(pl,X.hOC+(size_t)x*hk,hk,-1,jj,wo>0?3:2);
        if(idx>jj[wo>0?2:1])continue;
        if(idx<jj[0]){ii[0]=idx;ii[1]=jj[0];ii[2]=jj[1];}
        else if(idx<jj[1]){ii[0]=jj[0];ii[1]=idx;ii[2]=jj[1];}
        else{ii[0]=jj[0];ii[1]=jj[1];ii[2]=idx;}
        backupOut(X,x,ii,wo,G,-1,pl);backupOut(X,x,jj,wo,G,1,pl);
        b+=backupMix(backupOV(X,x,jj[0]),backupOV(X,x,jj[1]),wo)
          -backupMix(backupOV(X,x,ii[0]),backupOV(X,x,ii[1]),wo);
    }
    d[0]=a;d[1]=b;
#ifdef BACKUP_AUDIT
    if(outgoing){std::vector<short> check(X.n);double vals[2];fbFull(X,pl,0,check.data(),vals);
        for(int x=0;x<X.n;x++)if(!((pl[x>>6]>>(x&63))&1)&&G[x]!=check[x]){fprintf(stderr,"backup cache mismatch node %d: %d %d\n",x,G[x],check[x]);abort();}
        if(fabs(vals[0]-a)>1e-6||fabs(vals[1]-b)>1e-6){fprintf(stderr,"backup sum mismatch\n");abort();}}
#endif
}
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
struct St{uint64_t pl[8],pq[8];uint64_t h;long long cost;double val;int hist;short last,minRank,dcrit,U;};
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
vector<int> hp((size_t)n*W);vector<short> ha((size_t)n*W);
vector<uint32_t> props;vector<float> pm;props.resize((size_t)W*min(n,D2+8));pm.resize((size_t)W*min(n,D2+8));vector<float> Z(n,0.f);
const int W2=2*W;int hb=8;while((1<<hb)<4*W2&&hb<22)hb++;const size_t HT=(size_t)1<<hb;
struct HE{uint64_t key;int stamp;int val;};vector<HE> ht(HT,HE{0,-1,0});vector<int> sel,uniq,sB;vector<double> samp;
const double invB=LAM/(double)I.B;long long totalProps=0;int deadCount=0;
vector<float> auction(n),bidMax(n),bidSecond(n);auto origOC=hOC;auto origOV=hOV;

const bool inc=useH&&hardH&&fbInc;
vector<short> xF;vector<double> xD;vector<int> fr,pc;vector<int> rIs,rOs;vector<short> rIx,rOx;vector<uint8_t> rIi,rOi;
if(inc){xF.resize((size_t)2*W*n);xD.resize((size_t)4*W);for(int i=2*W-1;i>0;i--)fr.push_back(i);}
auto buildRev=[&](const vector<short>&C,vector<int>&st,vector<short>&rx,vector<uint8_t>&ri){st.assign(n+1,0);for(size_t i=0;i<C.size();i++)if(C[i]>=0)st[C[i]+1]++;for(int i=0;i<n;i++)st[i+1]+=st[i];rx.resize(st[n]);ri.resize(st[n]);vector<int> fp(st.begin(),st.begin()+n);
for(int x=0;x<n;x++)for(int i=0;i<HK;i++){const int y=C[(size_t)x*HK+i];if(y<0)break;rx[fp[y]]=(short)x;ri[fp[y]++]=(uint8_t)i;}};
vector<short> xc0(n),xc1(n);vector<float> xs0(n);vector<int> qV((size_t)n*H1),qO((size_t)n*HK),qF(n),qA(n),qD(n);vector<double> qB(n);auto mkX=[&](){double q=0;fill(qB.begin(),qB.end(),0.);for(int x=0;x<n;x++){float a=hOF[x],b=a;for(int i=0;i<HK&&hOC[(size_t)x*HK+i]>=0;i++){a=min(a,hOV[(size_t)x*HK+i]);b=max(b,hOV[(size_t)x*HK+i]);}for(int i=0;i<HK&&hOC[(size_t)x*HK+i]>=0;i++)qB[hOC[(size_t)x*HK+i]]+=b-a;}for(int x=0;x<n;x++){double m=0;for(int i=0;i<H1;i++)m=max(m,(double)fabs(hV[(size_t)x*H1+i]));q=max(q,qB[x]+m+fabs(auction[x]));}q=max(q,1e-30)/30000;auto Q=[&](float v){return (int)lrint(v/q);};for(size_t i=0;i<qV.size();i++)qV[i]=Q(hV[i]);for(size_t i=0;i<qO.size();i++)qO[i]=Q(hOV[i]);for(int x=0;x<n;x++){qF[x]=Q(hOF[x]);qA[x]=Q(auction[x]);qD[x]=qO[(size_t)x*HK]-(HK>1&&hOC[(size_t)x*HK+1]>=0?qO[(size_t)x*HK+1]:qF[x]);}for(int x=0;x<n;x++){const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;xc0[x]=oc[0];xc1[x]=HK>1?oc[1]:-1;if(oc[0]<0)xs0[x]=hOF[x]+auction[x];else xs0[x]=ov[0]+auction[x];}return FBX{hIC.data(),hOC.data(),hOV.data(),hV.data(),hOF.data(),auction.data(),rIs.data(),rOs.data(),rIx.data(),rOx.data(),rIi.data(),rOi.data(),xc0.data(),xc1.data(),xs0.data(),qV.data(),qO.data(),qF.data(),qA.data(),qD.data(),q,n,HK,H1,WD};};FBX X;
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
for(size_t i=0;i<cur.size();i++){const size_t z=cur[i].hist;fbFull(X,cur[i].pl,cur[i].minRank,xF.data()+z*n,xD.data()+z*2);}}
typedef size_t(*GF)(const uint64_t*,int,int,const long long*,const long long*,const uint64_t*,const uint64_t*,const long long*,const long long*,const long long*,const int*,const uint8_t*,const uint64_t*,const float*,const short*,double,double,double,double,long long,int,int,float*,uint32_t*,size_t,long long*);
static const GF gTab[16]={fbGen<0>,fbGen<1>,fbGen<2>,fbGen<3>,fbGen<4>,fbGen<5>,fbGen<6>,fbGen<7>,fbGen<8>,fbGen<9>,fbGen<10>,fbGen<11>,fbGen<12>,fbGen<13>,fbGen<14>,fbGen<15>};
const double pOff=cur[0].val-invB*(double)cur[0].cost;size_t np=0;const bool useF=fbSF<.45*fbSC;fbSC=fbSF=0;
for(int pi=0;pi<(int)cur.size();pi++){if(inc&&pi+2<(int)cur.size()){const St&f=cur[pi+2];const size_t z=f.hist;__builtin_prefetch(xF.data()+z*n+f.minRank);__builtin_prefetch(xF.data()+z*n+f.minRank+32);__builtin_prefetch(xF.data()+z*n+f.minRank+64);}
const St&s=cur[pi];const int last=s.last,dc=s.dcrit;
const float*wrow=last>=0?Wt.data()+(size_t)last*n:Z.data();
const bool restricted=dc<n-1;const double base=s.val-invB*(double)s.cost-pOff;const long long room=I.B-s.cost;
double Hb=0;const short*aLO=nullptr;
if(inc){const size_t z=s.hist;aLO=xF.data()+z*n;Hb=fbHT*(xD[z*2]+xD[z*2+1]);}
if((s.minRank>>6)>=WD)continue;
if(np+n>props.size()){props.resize(2*(np+n));pm.resize(2*(np+n));}
{const bool R=restricted||useF;const int F=(inc?1:0)|(R?8:(maxL>k?2:0))|(anyPred?4:0);long long cf[2]={0,0};
np=gTab[F](s.pl,s.minRank,WD,oR.data(),pR.data(),R?EM.data()+(size_t)(restricted?dc:n-1)*WD:nullptr,FM.data()+(size_t)k*WD,cO2.data(),cP2.data(),OPv.data(),pS.data(),pW.data(),pM.data(),wrow,aLO,base,Hb,invB,fbHT*X.q,room,D2,pi,pm.data(),props.data(),np,cf);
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
{if(sB.size()<P)sB.resize(P);int*q=sB.data();const float*pp=pm.data();size_t m=0;for(size_t i=0;i<P;i++){q[m]=(int)i;m+=pp[i]>=thr;}sel.assign(q,q+m);}
if((int)sel.size()<W2e){sel.resize(P);iota(sel.begin(),sel.end(),0);}
if((int)sel.size()>W2e){nth_element(sel.begin(),sel.begin()+W2e,sel.end(),[&](int a,int b){return pm[a]>pm[b];});sel.resize(W2e);}
}
uniq.clear();
for(int id:sel){const FBQ q=fbQ(props[id]);const uint64_t key=((cur[q.parent].h^zh[q.t])+zl[q.t])*0x9E3779B97F4A7C15ULL;size_t slot=key>>(64-hb);
while(ht[slot].stamp==k&&ht[slot].key!=key)slot=(slot+1)&(HT-1);
if(ht[slot].stamp!=k){ht[slot]=HE{key,k,(int)uniq.size()};uniq.push_back(id);}
else{int&u=uniq[ht[slot].val];if(pm[u]<pm[id])u=id;}}
nxt.clear();
if(fbSelA){if((int)uniq.size()<We&&(int)P>W2e)selMul=min(4.0,selMul*1.25);else selMul=max(2.0,selMul*.97);}
if((int)uniq.size()>We){nth_element(uniq.begin(),uniq.begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(We);}
if(inc){pc.assign(cur.size(),0);for(int id:uniq)pc[props[id]>>9]++;for(size_t i=0;i<cur.size();i++)if(!pc[i])fr.push_back(cur[i].hist);}
for(size_t ui=0;ui<uniq.size();ui++){const int id=uniq[ui];if(ui+6<uniq.size()){const St&f=cur[props[uniq[ui+6]]>>9];__builtin_prefetch(&f);__builtin_prefetch((const char*)&f+64);__builtin_prefetch((const char*)&f+128);if(inc){const size_t z=f.hist;__builtin_prefetch(xF.data()+z*n+f.minRank);__builtin_prefetch(xF.data()+z*n+f.minRank+32);}}const FBQ q=fbQ(props[id]);nxt.push_back(cur[q.parent]);St&c=nxt.back();const int t=q.t;const bool own=inc&&--pc[q.parent]==0;
c.pl[t>>6]|=1ULL<<(t&63);c.pq[posR[t]>>6]|=1ULL<<(posR[t]&63);c.h^=zh[t];{const St&s=cur[q.parent];long long aO=0,aP=0;const int m=s.minRank;for(int w=m>>6;w<=(t>>6);w++){uint64_t x=~s.pl[w];if(w==(m>>6))x&=~0ULL<<(m&63);if(w==(t>>6))x&=(1ULL<<(t&63))-1;while(x){const int y=(w<<6)+__builtin_ctzll(x);x&=x-1;aO+=oR[y];aP+=pR[y];}}c.cost+=oR[t]*aP-pR[t]*aO;}if(c.last>=0)c.val+=Wt[(size_t)c.last*n+t];c.last=(short)t;if(rR[t]==n-1)c.U++;
int mr=c.minRank;while(mr<n&&((c.pl[mr>>6]>>(mr&63))&1))mr++;c.minRank=(short)mr;
if(k+1<n){int d=computeD(c,k+1);if(d<0){deadCount++;nxt.pop_back();if(own)fr.push_back(cur[q.parent].hist);continue;}c.dcrit=(short)d;}
const int idx=(int)nxt.size()-1;hp[(size_t)k*W+idx]=q.parent;ha[(size_t)k*W+idx]=(short)t;
if(inc&&k+1<n){const bool o=!(fbAuction>0&&(k+1)%fbAG==0);const size_t z0=cur[q.parent].hist;size_t z=z0;if(!own){z=fr.back();fr.pop_back();}c.hist=(int)z;short*lo=xF.data()+z*n;double*d=xD.data()+z*2;
if(!own){const int m0=c.minRank;if(o)memcpy(lo+m0,xF.data()+z0*n+m0,(n-m0)*sizeof(short));d[0]=xD[z0*2];d[1]=xD[z0*2+1];}fbUpd(X,c.pl,t,lo,d,o);}
}
if(nxt.empty())return {};
cur.swap(nxt);
}
if(steer){for(int i=0;i<(int)cur.size();i++){int idx=i,nx=-1;double v=0;for(int k=n-1;k>=0;k--){const int t=ha[(size_t)k*W+idx];if(nx>=0)v+=W0[(size_t)t*n+nx];nx=t;idx=hp[(size_t)k*W+idx];}cur[i].val=v;}}
int bi=-1;double bo=-1e300;for(int i=0;i<(int)cur.size();i++){if(cur[i].cost>I.B)continue;double v=cur[i].val-(double)cur[i].cost/(double)I.B;if(v>bo){bo=v;bi=i;}}
if(bi<0)return {};
vector<int> order(n);int idx=bi;for(int k=n-1;k>=0;k--){order[k]=sm[ha[(size_t)k*W+idx]];idx=hp[(size_t)k*W+idx];}
fbWavg=weSum/n;
if(stat){stat->bestObj=bo;stat->steps=n;stat->props=totalProps;stat->dead=deadCount;}
return order;
}
