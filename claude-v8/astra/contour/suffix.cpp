//

static float fee[512];static double gStar=-1,gLast=-1,gK=.76;
#define FBHT0 0.5
static double gSpread=0;static int gFlat=0;
#define SPNEW0 1
#define SPMINROW0 2.0
static double gStrongRow=0;
static double LAMC=3.0;
#define LAMR 1.0
#include <unordered_set>
#ifdef _WIN32
extern "C" int GetProcessTimes(void*,unsigned long long*,unsigned long long*,unsigned long long*,unsigned long long*);extern "C" void*GetCurrentProcess();
static double processCpuSeconds(){unsigned long long c,e,k,u;if(!GetProcessTimes(GetCurrentProcess(),&c,&e,&k,&u))return 0;return double(k+u)*1e-7;}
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
using namespace std;using ll=long long;using Clock=chrono::steady_clock;struct FastInput{char b[1<<16];int p=0,z=0;int get(){if(p==z){z=fread(b,1,sizeof(b),stdin);p=0;if(!z)return-1;}return b[p++];}double number(){int c;do{c=get();}while(c>=0&&c<=32);long long v=0;while(c>='0'&&c<='9'){v=v*10+c-'0';c=get();}double x=v;if(c=='.'){double d=.1;while((c=get())>='0'&&c<='9'){x+=(c-'0')*d;d*=.1;}}return x;}};
#define FBHG10 0.6
#define FBHB10 96
#define FBHBSP0 128
#include <cstdint>
#include <cstring>
typedef uint32_t U4;
struct FBIn{int n;long long L0,B;double Q;const long long*o,*pin,*pout;const double*S,*R;const std::vector<std::vector<int>>*preds;const int*l,*r;};static double YU=0;static int fbAuctionIterations=4;static double fbHG=0;static double Yx=0;static int fbHK=12,Yw=128,fbHM=0;static int gK0=0,gF,gHM=16;static const uint64_t*gTM;static long long fbCostOff=0;static int fbAG=32;static double fbSC=0,fbSF=0;
#define FBKMIN 8
static double fbKill=1e9;static double Ya=0,fbWavg=0;static int Y3=0,fbCtl=1;static std::function<double()>Yb;static std::vector<float>gARC;static double gASR=0;static int gASM=0,Yy=7;static std::vector<std::vector<float>> DL,DR,DP;
static std::vector<float> YA,rankP;static std::vector<int>YV(int n,const std::vector<long long>&o,const std::vector<long long>&pin,const std::vector<std::vector<double>>&S,const std::vector<std::vector<double>>&R,const std::vector<std::vector<int>>&out,const std::vector<std::vector<int>>&in,const std::vector<int>&l,const std::vector<int>&r,double Y6,double kap,long long B,int band,std::vector<int>&srk){using namespace std;vector<int>so(n);iota(so. begin(),so.end(),0);sort(so. begin(),so.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});srk.assign(n,0);for(int k=0;k<n;k++)srk[so[k]]=k;auto reg=[&](int x,int y)->double{return max(0.0,(double)pin[so[x]]*o[so[y]]-(double)o[so[x]]*pin[so[y]]);};const int N1=n+1,WD=(n+63)>>6;vector<double>C((size_t) N1*N1,0);const double BIG=10;vector<uint64_t>rc((size_t) n*WD,0);{vector<int>dg(n),tp;for(int i=0;i<n;i++){dg[i]=in[i].size();if(!dg[i])tp. push_back(i);}for(size_t t=0;t<tp.size();t++)for(int v:out[tp[t]])if(!--dg[v])tp. push_back(v);for(int t=(int)tp.size()-1;t>=0;t--){int u=tp[t];for(int v:out[u]){rc[(size_t) u*WD+(v>>6)]|=1ULL<<(v&63);for(int w=0;w<WD;w++)rc[(size_t) u*WD+w]|=rc[(size_t) v*WD+w];}}}auto rch=[&](int a,int b){return(rc[(size_t) a*WD+(b>>6)]>>(b&63))&1;};bool YG=n>=180&&gStar<0;
const double mix=gK0?.55:1.;
double temp=(gK0?14.:8.)*(gK0?1.2:1.);

double wid=1,eff=gK0?(.75):0,tempC=(.6)*13,update=(.45);
if(eff>0)temp*=(1.3);
YA.assign(n*n,0);
if(YG){
vector<vector<float>> YF(n,vector<float>(n)),YC=YF;
vector<float> YE(n,1),YD(n,1);
for(int i=0;i<n;i++){
int a=so[i];
double d=wid*(gK0?.131:.079)*n;
for(int k=l[a];k<=r[a];k++){
double z=(k-i)/d;
YC[a][k]=exp(-min(36.,.5*z*z*(o[a]+5*pin[a])/50000.));
}
}


auto initp=YC;
vector<double>mtO(n),mtP(n),dis(n);
for(int k=0;k<n;k++){mtO[k]=o[so[k]];mtP[k]=pin[so[k]];}
auto refreshP=[&](){
for(int i=0;i<n;i++){
int a=so[i];
double mn=1e99,d=0;
for(int k=0;k<n;k++){
double q=(mtO[k]*pin[a]-mtP[k]*o[a])/(Y6*B*tempC);
dis[k]=d+.5*q;d+=q;
if(l[a]<=k&&k<=r[a])mn=min(mn,dis[k]);
}
for(int k=l[a];k<=r[a];k++)YC[a][k]=exp(max(-36.,log(initp[a][k])*(1-eff)-eff*(dis[k]-mn)));
}
};
if(eff>0)refreshP();
int ne=0;
for(auto& row:out)ne+=row.size();
vector<vector<float>> YH(2*ne,vector<float>(n,1));
for(int it=0;it<6;it++){
YF=YC;
fill(YE.begin(),YE.end(),0);
int e=0;
for(int a=0;a<n;a++)for(int b:out[a]){
for(int k=0;k<n;k++){
YF[a][k]*=YH[e][k];
YF[b][k]*=YH[e+1][k];
}
e+=2;
}
for(auto& row:YF){
double z=0;
for(int k=0;k<n;k++)z+=(row[k]*=YD[k]);
float inv=1./max(1e-28,z);
for(int k=0;k<n;k++)YE[k]+=(row[k]*=inv);
}
for(int k=0;k<n;k++){
YD[k]/=sqrt(.05f+.95f*YE[k]);
if(eff>0&&update>0){
double a=0,b=0;
for(int i=0;i<n;i++){a+=YF[i][k]*o[i];b+=YF[i][k]*pin[i];}
double f=update*min(1.,double(YE[k]));
mtO[k]+=f*(a/max(.00001f,YE[k])-mtO[k]);mtP[k]+=f*(b/max(.00001f,YE[k])-mtP[k]);
}
}
if(eff>0&&update>0)refreshP();

e=0;
vector<float> old(n);
for(int a=0;a<n;a++)for(int b:out[a]){
old=YH[e+1];
auto send=[&](int i,int j,int k,int step){
float z=.0001f;
for(;k>=0&&k<n;k+=step){
YH[j][k]=z;
z+=YF[i][k]/(j==e?old[k]:YH[e][k]);
}
z=1/z;
for(float &p:YH[j])p=max(.0001f,p*z);
};
send(a,e+1,0,1);
send(b,e,n-1,-1);
e+=2;
}
}


auto leftD=YF,rightD=YF;
struct Link{int a,b;float w;};
vector<Link> links;
double ht=(gK0?8.5:6.);
for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b&&!rch(b,a)&&l[a]<r[b]&&l[b]<=r[a]+1){
double x=S[a][b]-.002*R[a][b]/Y6;
if(x>100-5.5*ht)links.push_back({a,b,(float)exp((x-100)/ht)});
}
float wt=.72;
for(int it=0;it<3;it++){
vector<vector<float>> ld(n,vector<float>(n,.00035f)),rd=ld;
for(Link z:links){
int a=z.a,b=z.b;
int hi=min(r[a],r[b]-1);
for(int k=max(l[a],l[b]-1);k<=hi;k++){
ld[b][k+1]+=leftD[a][k]*z.w;
rd[a][k]+=rightD[b][k+1]*z.w;
}
}
auto norm=[&](auto &m,auto &buf){
for(int i=0;i<n;i++){
double d=0;
for(int t=0;t<n;t++)d+=(buf[i][t]*=YF[i][t]);
float a=wt/max(1e-24,d);
for(int t=0;t<n;t++)m[i][t]=(1-wt)*YF[i][t]+a*buf[i][t];
}
};
norm(leftD,ld);norm(rightD,rd);
}
rankP.resize(n);
double beta=(gK0?.55:1.);
double path=(0);
for(int i=0;i<n;i++){
double m=0,p=0,d=0;
for(int k=0;k<n;k++){double q=YF[i][k]*(1-path)+path*(leftD[i][k]+rightD[i][k])*.5;m+=q*k;d+=q;}
rankP[i]=(1-beta)*srk[i]+beta*(d>1e-6?m/d:srk[i]);
}
DP=YF;
for(auto& row:leftD)for(float &p:row)p=sqrt(p);
for(auto& row:rightD)for(float &p:row)p=sqrt(p);

for(int a=0;a<n;a++)for(int b=0;b<n;b++){
int lo=max(l[a],l[b]-1),hi=min(r[a],r[b]-1);
double mass=0;
for(int k=lo;k<=hi;k++)mass+=leftD[a][k]*rightD[b][k+1];
YA[a*n+b]=min(50.,-temp*log(min(1.,mass+1e-8)));
}
DL.swap(leftD);DR.swap(rightD);
}
for(int i=0;i<n;i++)for(int j=0;j<n;j++){const int a=so[i],b=so[j];double c=BIG;if(i!=j&&abs(i-j)<=band){bool ok=!rch(b,a)&&l[b]-1<=r[a]&&l[a]+1<=r[b];if(ok&&rch(a,b)){for(int v:out[a])if(v!=b&&rch(v,b)){ok=false;break;}}if(ok){double sc=0;if(YG&&mix==1){}else if(i<j){for(int k=i+1;k<j;k++)sc+=min(reg(i,k),reg(k,j));}else{sc=reg(j,i);for(int k=j+1;k<i;k++)sc+=min(reg(j,k),reg(k,i));}c=-(Y6*S[a][b]-.002*R[a][b]-(YG?(1-mix)*kap*sc/(double)B+mix*Y6*YA[a*n+b]:kap*sc/(double)B));}}C[(size_t) a*N1+b]=c;}C[(size_t) n*N1+n]=BIG;vector<double>u(N1+1,0),v(N1+1,0);vector<int>pp(N1+1,0),way(N1+1,0);for(int i=1;i<=N1;i++){pp[0]=i;int j0=0;vector<double>mv(N1+1,1e18);vector<char>us(N1+1,0);do{us[j0]=1;int i0=pp[j0],j1=0;double d=1e18;const double*cr=C.data()+(size_t)(i0-1)*N1;for(int j=1;j<=N1;j++)if(!us[j]){double cu=cr[j-1]-u[i0]-v[j];if(cu<mv[j]){mv[j]=cu;way[j]=j0;}if(mv[j]<d){d=mv[j];j1=j;}}for(int j=0;j<=N1;j++)if(us[j]){u[pp[j]]+=d;v[j]-=d;}else mv[j]-=d;j0=j1;}while(pp[j0]!=0);do{int j1=way[j0];pp[j0]=pp[j1];j0=j1;}while(j0);}vector<int>succ(N1);for(int j=1;j<=N1;j++)succ[pp[j]-1]=j-1;gARC.assign((size_t) n*n,0);for(int a=0;a<n;a++)for(int b=0;b<n;b++)gARC[(size_t) a*n+b]=(float)max(0.0,C[(size_t) a*N1+b]-u[a+1]-v[b+1]);return succ;}struct FBQ{int YP,t;};static inline FBQ fbQ(U4 v){return FBQ{(int)(v>>9),(int)(v&511)};}
#define FBGP const uint64_t*__restrict pl,int YK,const int WD,const long long*__restrict oR,const long long*__restrict pR,const uint64_t*__restrict em,const uint64_t*__restrict fm,const long long*__restrict cO2,const long long*__restrict cP2,const long long*__restrict OP,const int*__restrict pS,const uint8_t*__restrict pW,const uint64_t*__restrict pM,const float*__restrict wrow,const short*__restrict aG,const double Y8,const double Hb,const double invB,const double ht,const long long room,const int D2,const int pi,float*__restrict PM,U4*__restrict PP,long long*__restrict PR,size_t np,long long*cf
template<int F> static size_t Yd(FBGP){
long long aO=0,aP=0;int cnt=0,Kq3=0,w=YK>>6;

#define FBEMIT {bool ok=true;if((F&2)&&!(F&8))ok=(fm[t>>6]>>(t&63))&1;if((F&4)&&ok){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}if(ok){Kq3++;if(reg<=room){PM[np]=Y8+(double)wrow[t]+fee[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=(U4)pi<<9|t;}}}

if(F&8){int p=YK;for(int ww=w;ww<WD;ww++){uint64_t eb=~pl[ww]&em[ww]&fm[ww];if(ww==w)eb&=~0ULL<<(YK&63);while(eb){const int t=(ww<<6)+__builtin_ctzll(eb);eb&=eb-1;aO+=cO2[t]-cO2[p];aP+=cP2[t]-cP2[p];cnt+=t-p;for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;while(x){const int y=(v<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}if(cnt>=D2&&Kq3>=FBKMIN)goto done;{const long long reg=oR[t]*aP-pR[t]*aO;FBEMIT}aO+=oR[t];aP+=pR[t];cnt++;p=t+1;}}}else{uint64_t bits=~pl[w]&(~0ULL<<(YK&63));while(true){while(!bits){if(++w>=WD)goto done;bits=~pl[w];}const int t=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;const long long o=OP[2*t],q=OP[2*t+1],reg=o*aP-q*aO;FBEMIT aO+=o;aP+=q;cnt++;if(cnt>=D2&&Kq3>=FBKMIN)break;}}
#undef FBEMIT
done:cf[0]+=cnt;cf[1]+=Kq3;return np;}
template<int G> static size_t fbGW(FBGP){const int F=G|gF;long long dO=0,dP=0;int cnt=0,found=0;const U4 ph=(U4)pi<<9;const long long cOm=cO2[YK],cPm=cP2[YK];uint64_t mlo=~0ULL<<(YK&63);for(int ww=YK>>6;ww<WD;ww++){uint64_t un=~pl[ww]&mlo,plc=pl[ww]&mlo,el=un,bm=0;mlo=~0ULL;const int pc=__builtin_popcountll(un);if(F&8)el&=em[ww]&fm[ww];else if(F&2)el&=fm[ww];const uint64_t e0=el;if(cnt>=gK0)el&=gTM[ww];else if(cnt+pc>gK0){uint64_t u=un;for(int i=gK0-cnt;i>0;i--)u&=u-1;const uint64_t l=(u&(0-u))-1;el=(el&l)|(el&~l&gTM[ww]);}if(cnt>=D2)bm=~0ULL,el=e0;else if(cnt+pc>=D2){uint64_t u=un;for(int i=D2-cnt;i>0;i--)u&=u-1;if(u){const uint64_t l=(u&(0-u))-1;el=(el&l)|(e0&~l);bm=~l;}}while(el){const int b=__builtin_ctzll(el);if((bm>>b&1)&&found>=FBKMIN)return np;el&=el-1;for(uint64_t x=plc&((1ULL<<b)-1);x;x&=x-1){const int y=(ww<<6)+__builtin_ctzll(x);dO+=oR[y];dP+=pR[y];}plc&=~0ULL<<b;const int t=(ww<<6)+b;const long long reg=oR[t]*(cP2[t]-cPm-dP)-pR[t]*(cO2[t]-cOm-dO);bool ok=true;if(F&4)for(int j=pS[t];j<pS[t+1];j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}if(ok){found++;if(reg<=room){PM[np]=Y8+(double)wrow[t]+fee[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=ph|(U4)t;}}}cnt+=pc;if(ww+1<WD)for(uint64_t x=plc;x;x&=x-1){const int y=(ww<<6)+__builtin_ctzll(x);dO+=oR[y];dP+=pR[y];}}return np;}
struct FBR{short i,a,b,d;float h,s;};
struct FBX{const short*hIC,*hOC;const float*hOV,*hV,*hOF,*auc;const int*rIs,*rOs;const short*rIx,*rOx;const uint8_t*rIi,*rOi;const FBR*r;const short*g0;const int*qV,*qO,*qF;double q;int n,HK,H1,WD;};
static inline int fbNx(const uint64_t*__restrict pl,const short*__restrict c,int i,const int HK){for(;i<HK;i++){const int y=c[i];if(y<0)return HK;if(!((pl[y>>6]>>(y&63))&1))return i;}return HK;}
#define FBPL(y) ((pl[(y)>>6]>>((y)&63))&1)
static void fbFull(const FBX&X,const uint64_t*__restrict pl,const int YK,short*__restrict G,double*__restrict d){
const int n=X.n,HK=X.HK,H1=X.H1,WD=X.WD;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc;
const int*__restrict qV=X.qV,*__restrict qO=X.qO,*__restrict qF=X.qF;double A=0,HO=0;memcpy(G+YK,X.g0+YK,(n-YK)*2);
for(int ww=YK>>6;ww<WD;ww++){uint64_t bb=~pl[ww];while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
const FBR r=X.r[x];if(r.i<0||FBPL(r.i)){const int i=fbNx(pl,hIC+(size_t)x*HK,0,HK);A+=hV[x*H1+i];G[x]+=qV[x*H1+i]-qV[x*H1];}else A+=r.h;
const int a0=r.a,a1=r.b;
if(a0<0)HO+=r.s;
else if(!FBPL(a0)&&(a1<0||!FBPL(a1))){G[a0]+=r.d;HO+=r.s;}
else{const short*oc=hOC+(size_t) x*HK;const float*ov=hOV+(size_t) x*HK;const int j=fbNx(pl,oc,0,HK);if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}}d[0]=A;d[1]=HO;}
static void Ye(const FBX&X,const uint64_t*__restrict pl,const int t,short*__restrict G,double*__restrict d){const int*__restrict qV=X.qV,*__restrict qO=X.qO,*__restrict qF=X.qF;
const int HK=X.HK,H1=X.H1;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC,*__restrict rIx=X.rIx,*__restrict rOx=X.rOx;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc;const int*__restrict rIs=X.rIs,*__restrict rOs=X.rOs;const uint8_t*__restrict rIi=X.rIi,*__restrict rOi=X.rOi;double d0=d[0],d1=d[1];
{d0-=hV[(size_t)t*H1+fbNx(pl,hIC+(size_t)t*HK,0,HK)];{const short*oc=hOC+(size_t)t*HK;const float*ov=hOV+(size_t)t*HK;const int j=fbNx(pl,oc,0,HK);
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]-=qO[t*HK+j]-(j2<HK?qO[t*HK+j2]:qF[t]);d1-=ov[j]+auc[t];}else d1-=hOF[t]+auc[t];}}
for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const short*r=rIx+3*e;const int x=r[0],idx=rIi[e];if(FBPL(x)|!(FBPL(r[1])|FBPL(r[2])))continue;const int ni=fbNx(pl,hIC+(size_t)x*HK,0,HK);if(ni<idx)continue;
d0+=hV[(size_t) x*H1+ni]-hV[(size_t) x*H1+idx];G[x]+=qV[x*H1+ni]-qV[x*H1+idx];}
for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const short*r=rOx+3*e;const int x=r[0],idx=rOi[e];if(FBPL(x)|!(FBPL(r[1])|FBPL(r[2])))continue;const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;const int jn=fbNx(pl,oc,0,HK);
if(jn>idx){if(jn<HK){const int j3=fbNx(pl,oc,jn+1,HK);G[oc[jn]]+=qO[x*HK+jn]-(j3<HK?qO[x*HK+j3]:qF[x]);d1+=ov[jn]-ov[idx];}else d1+=hOF[x]-ov[idx];}else{const int j2=fbNx(pl,oc,jn+1,HK);if(j2>idx)G[oc[jn]]+=qO[x*HK+idx]-(j2<HK?qO[x*HK+j2]:qF[x]);}}d[0]=d0;d[1]=d1;}template<class TU>static std::vector<int>Yc(const FBIn&I,int W,int D1,int D2,int K,double LAM,double Gest,TU timeUp){using namespace std;const int n=I.n,WD=(n+63)>>6;if(n<2||n>512)return{};vector<int>sm(n);iota(sm. begin(),sm.end(),0);stable_sort(sm. begin(),sm.end(),[&](int a,int b){return(__int128)I.o[a]*I.pin[b]<(__int128)I.o[b]*I.pin[a];});
if(n>=180&&gStar<0&&Yy<2&&!rankP.empty()){
auto so=sm;
stable_sort(sm.begin(),sm.end(),[&](int a,int b){return rankP[a]<rankP[b];});
long long total=0,tokens=I.L0;
for(int a:sm){total+=I.pin[a]*tokens+I.o[a]*I.pout[a];tokens+=I.o[a];}
if(total>I.B)sm=so;
}
vector<int>rk(n);for(int t=0;t<n;t++)rk[sm[t]]=t;vector<long long>oR(n),pR(n),OPv(2*n);vector<int>lR(n),rR(n);for(int t=0;t<n;t++){int a=sm[t];OPv[2*t]=oR[t]=I.o[a];OPv[2*t+1]=pR[t]=I.pin[a];lR[t]=I.l[a];rR[t]=I.r[a];}const double Y6=1.0/max(1.0,I.Q+Gest);vector<float>Wt((size_t) n*n);for(int a=0;a<n;a++){const double*sr=I.S+(size_t) sm[a]*n,*rr=I.R+(size_t) sm[a]*n;float*w=Wt.data()+(size_t) a*n;for(int b=0;b<n;b++)w[b]=(float)(Y6*sr[sm[b]]-.002*rr[sm[b]]);}const bool steer=!gARC.empty()&&((gASM>>Yy)&1)&&gASR>0;vector<float>W0;if(steer){W0=Wt;const float Yt=(float)(100*Y6);for(int a=0;a<n;a++){float*w=Wt.data()+(size_t) a*n;const float*rc=gARC.data()+(size_t) sm[a]*n;for(int b=0;b<n;b++)if(b!=a)w[b]-=(float)gASR*std::min(rc[sm[b]],Yt);}}if(D1<D2||K>0)return{};vector<uint64_t>TM;if(gK0){TM.assign((size_t)n*WD,0);for(int a=0;a<n;a++){const float*w=&Wt[(size_t)a*n];int id[32],m=0;for(int x=0;x<n;x++){int j=m<gHM?m++:gHM;if(j==gHM&&!(w[x]>w[id[gHM-1]]))continue;if(j==gHM)j=gHM-1;while(j>0&&w[x]>w[id[j-1]]){id[j]=id[j-1];j--;}id[j]=x;}for(int r=0;r<m;r++)TM[(size_t)a*WD+(id[r]>>6)]|=1ULL<<(id[r]&63);}}vector<unsigned char>adjacency((size_t) n*n,1);if(I.preds){vector<vector<uint64_t>>reach(n,vector<uint64_t>(WD,0));for(int v=0;v<n;v++)for(int u:(*I.preds)[v])reach[rk[u]][rk[v]>>6]|=1ULL<<(rk[v]&63);for(int z=0;z<n;z++)for(int x=0;x<n;x++)if((reach[x][z>>6]>>(z&63))&1)for(int w=0;w<WD;w++)reach[x][w]|=reach[z][w];vector<vector<uint64_t>>back(n,vector<uint64_t>(WD,0));for(int x=0;x<n;x++)for(int y=0;y<n;y++)if((reach[x][y>>6]>>(y&63))&1)back[y][x>>6]|=1ULL<<(x&63);for(int x=0;x<n;x++)for(int y=0;y<n;y++){bool ok=!((reach[y][x>>6]>>(x&63))&1);for(int w=0;ok&&w<WD;w++)if(reach[x][w]&back[y][w])ok=false;adjacency[(size_t) x*n+y]=ok;}}const bool useH=Yx>0;const bool hardH=(fbHM==0||fbHM>=4);const int HK=max(2,fbHK);vector<short>hIC,hOC;vector<float>hIV,hOV,hIF,hOF;if(useH){hIC.assign((size_t) n*HK,-1);hOC.assign((size_t) n*HK,-1);hIV.assign((size_t) n*HK,0);hOV.assign((size_t) n*HK,0);hIF.assign(n,0);hOF.assign(n,0);vector<int>id(n);vector<double>cO(n+1,0),cP(n+1,0);for(int t=0;t<n;t++){cO[t+1]=cO[t]+(double)oR[t];cP[t+1]=cP[t]+(double)pR[t];}const double hg=fbHG/(double)I.B;vector<float>hv(n);auto lv=[&](int y,int x)->float{double v=Wt[(size_t) y*n+x];if(steer&&n>=180&&gStar<0)v-=Y6*YA[sm[y]*n+sm[x]];else if(hg>0&&x>y+1)v-=hg*((double)oR[x]*(cP[x]-cP[y+1])-(double)pR[x]*(cO[x]-cO[y+1]));else if(hg>0&&fbHM>=4&&x<y-1)v-=hg*((double)pR[x]*(cO[y]-cO[x+1])-(double)oR[x]*(cP[y]-cP[x+1]));return(float)v;};for(int x=0;x<n;x++){int c=0;for(int y=0;y<n;y++)if(y!=x&&adjacency[(size_t) y*n+x]&&abs(y-x)<=Yw&&lR[y]+1<=rR[x]&&rR[y]+1>=lR[x]){hv[y]=lv(y,x);id[c++]=y;}int kk=min(HK,c);partial_sort(id. begin(),id. begin()+kk,id. begin()+c,[&](int p,int q){return hv[p]>hv[q];});for(int i=0;i<kk;i++){hIC[(size_t) x*HK+i]=(short)id[i];hIV[(size_t) x*HK+i]=hv[id[i]];}hIF[x]=kk?hIV[(size_t) x*HK+kk-1]-(hIV[(size_t) x*HK]-hIV[(size_t) x*HK+kk-1])/kk:0;c=0;for(int y=0;y<n;y++)if(y!=x&&adjacency[(size_t) x*n+y]&&abs(y-x)<=Yw&&lR[x]+1<=rR[y]&&rR[x]+1>=lR[y]){hv[y]=lv(x,y);id[c++]=y;}kk=min(HK,c);partial_sort(id. begin(),id. begin()+kk,id. begin()+c,[&](int p,int q){return hv[p]>hv[q];});for(int i=0;i<kk;i++){hOC[(size_t) x*HK+i]=(short)id[i];hOV[(size_t) x*HK+i]=hv[id[i]];}hOF[x]=kk?hOV[(size_t) x*HK+kk-1]-(hOV[(size_t) x*HK]-hOV[(size_t) x*HK+kk-1])/kk:0;}}const int H1=HK+1;vector<float>hV;if(useH){hV.resize((size_t) n*H1);for(int x=0;x<n;x++){for(int i=0;i<HK;i++)hV[(size_t) x*H1+i]=hIV[(size_t) x*HK+i];hV[(size_t) x*H1+HK]=hIF[x];}}bool anyPred=false;vector<uint64_t>predB((size_t) n*WD,0);if(I.preds)for(int v=0;v<n;v++)for(int u:(*I.preds)[v]){int a=rk[v],b=rk[u];predB[(size_t) a*WD+(b>>6)]|=1ULL<<(b&63);anyPred=true;}vector<int>pS(n+1,0);vector<uint8_t>pW;vector<uint64_t>pM;for(int t=0;t<n;t++){for(int x=0;x<WD;x++)if(predB[(size_t) t*WD+x]){pW. push_back(x);pM. push_back(predB[(size_t) t*WD+x]);}pS[t+1]=(int)pW.size();}vector<int>rord(n);iota(rord. begin(),rord.end(),0);stable_sort(rord. begin(),rord.end(),[&](int a,int b){return rR[a]<rR[b];});vector<uint64_t>EM((size_t) n*WD,0),FM((size_t) n*WD,0);vector<long long>cO2(n+1,0),cP2(n+1,0);for(int t=0;t<n;t++){cO2[t+1]=cO2[t]+oR[t];cP2[t+1]=cP2[t]+pR[t];for(int d=max(0,rR[t]);d<n;d++)EM[(size_t) d*WD+(t>>6)]|=1ULL<<(t&63);for(int d=max(0,lR[t]);d<n;d++)FM[(size_t) d*WD+(t>>6)]|=1ULL<<(t&63);}vector<int>rrv(n+1,-1),posR(n);for(int j=0;j<n;j++){rrv[j]=rR[rord[j]];posR[rord[j]]=j;}vector<int>startJ(n+2,n);{int j=0;for(int k=0;k<=n;k++){while(j<n&&rR[rord[j]]<k)j++;startJ[k]=j;}}vector<int>cntR(n,0);for(int t=0;t<n;t++)cntR[rR[t]]++;for(int d=1;d<n;d++)cntR[d]+=cntR[d-1];vector<int>slack(n),sufMin(n+1,1<<29);for(int d=0;d<n;d++)slack[d]=d+1-cntR[d];for(int d=n-2;d>=0;d--)sufMin[d]=min(sufMin[d+1],slack[d]);int maxL=0;for(int t=0;t<n;t++)maxL=max(maxL,lR[t]);int maxW=0;for(int t=0;t<n;t++)if(rR[t]<n-1)maxW=max(maxW,rR[t]-lR[t]+1);long long Csm=fbCostOff;{long long ctx=I.L0;for(int t=0;t<n;t++){Csm+=pR[t]*ctx+I.pout[sm[t]]*oR[t];ctx+=oR[t];}}struct St{uint64_t pl[8],pq[8];uint64_t h;long long YN;double val;int hist;short YO,YK,dcrit,U;};auto placed=[&](const St&s,int t){return(s.pl[t>>6]>>(t&63))&1;};struct CG{int e,rv,sg,ms;};vector<CG>cg;int cgK=-1,cgD=-1;auto computeD=[&](const St&s,int kN)->int{const int nearEnd=min(n-1,kN+maxW);if(cgK!=kN){cgK=kN;cg.clear();const int tau=kN-startJ[kN];for(int j=startJ[kN];j<n;j++){const int rv=rrv[j];if(rv>=nearEnd)break; if(rrv[j+1]!=rv&&rv-j<=tau)cg. push_back(CG{j,rv,rv-j-tau,0});}for(int i=(int)cg.size()-1,m=1<<29;i>=0;i--)cg[i].ms=m=min(m,cg[i].sg);cgD=-1;if(nearEnd<=n-2)for(int d=nearEnd;d<=n-2;d++)if(slack[d]==sufMin[nearEnd]){cgD=d;break;}}int p=startJ[kN],pc=0;for(const CG&g:cg){if(g.ms+pc>0)break; for(const int e=g.e+1;p<e;){const int b=p&63,m=min(64-b,e-p);uint64_t x=s.pq[p>>6]>>b;if(m<64)x&=(1ULL<<m)-1;x-=(x>>1)&0x5555555555555555ULL;x=(x&0x3333333333333333ULL)+((x>>2)&0x3333333333333333ULL);pc+=(int)((((x+(x>>4))&0x0F0F0F0F0F0F0F0FULL)*0x0101010101010101ULL)>>56);p+=m;}const int f=g.sg+pc;if(f<=0)return f<0?-1:g.rv;}if(nearEnd<=n-2){int mn=sufMin[nearEnd];if(mn<s.U)return-1;if(mn==s.U)return cgD;}return n-1;};uint64_t zs=0x243F6A8885A308D3ULL;vector<uint64_t>zh(n),zl(n+1);auto zr=[&](){zs^=zs<<13;zs^=zs>>7;zs^=zs<<17;return zs;};for(auto&x:zh)x=zr();for(auto&x:zl)x=zr();vector<St>Y4,Y5;Y4.reserve(W);Y5.reserve(W);{St s;memset(&s,0,sizeof s);for(int t=n;t<WD*64;t++)s.pl[t>>6]|=1ULL<<(t&63);for(int w=WD;w<8;w++)s.pl[w]=~0ULL;s.YN=Csm;s.YO=-1;s.hist=0;s.dcrit=(short)computeD(s,0);if(s.dcrit<0||Csm>I.B)return{};Y4. push_back(s);}vector<int>hp((size_t) n*W);vector<short>ha((size_t) n*W);
vector<U4> props;vector<float> pm;vector<long long> pr;props.resize((size_t)W*min(n,D2+8));pm.resize(props.size());pr.reserve(props.size());vector<float> Z(n,0.f);
const int W2=2*W;int hb=8;while((1<<hb)<4*W2&&hb<22)hb++;const size_t HT=(size_t) 1<<hb;struct HE{uint64_t key;int stamp;int val;};vector<HE>ht(HT,HE{0,-1,0});vector<int>sel,uniq,sB;vector<double>samp;const double invB=LAM/(double)I.B;vector<float>Y9(n),bidMax(n),bidSecond(n);auto origOC=hOC;auto origOV=hOV;const bool inc=useH&&hardH;vector<short>xF;vector<double>xD;vector<int>fr,pc;vector<int>rIs,rOs;vector<short>rIx,rOx;vector<uint8_t>rIi,rOi;if(inc){xF.resize((size_t) 2*W*n);xD.resize((size_t) 4*W);for(int i=2*W-1;i>0;i--)fr. push_back(i);}
auto buildRev=[&](const vector<short>&C,vector<int>&st,vector<short>&rx,vector<uint8_t>&ri,int m){st.assign(n+1,0);for(size_t i=0;i<C.size();i++)if(C[i]>=0)st[C[i]+1]++;for(int i=0;i<n;i++)st[i+1]+=st[i];rx.resize(3*st[n]);ri.resize(st[n]);vector<int> fp(st.begin(),st.begin()+n);
for(int x=0;x<n;x++)for(int i=0;i<HK;i++){const int y=C[(size_t)x*HK+i];if(y<0)break;short*r=&rx[3*fp[y]];r[0]=(short)x;r[1]=i<m?n:C[(size_t)x*HK];r[2]=i<m?n:C[(size_t)x*HK+m-1];ri[fp[y]++]=(uint8_t)i;}};
vector<FBR> xr(n);vector<short> xg(n);vector<int> qV((size_t)n*H1),qO((size_t)n*HK),qF(n);vector<double> qB(n);auto mkX=[&](){double q=0;fill(qB.begin(),qB.end(),0.);for(int x=0;x<n;x++){float a=hOF[x],b=a;for(int i=0;i<HK&&hOC[(size_t)x*HK+i]>=0;i++){a=min(a,hOV[(size_t)x*HK+i]);b=max(b,hOV[(size_t)x*HK+i]);}for(int i=0;i<HK&&hOC[(size_t)x*HK+i]>=0;i++)qB[hOC[(size_t)x*HK+i]]+=b-a;}for(int x=0;x<n;x++){double m=0;for(int i=0;i<H1;i++)m=max(m,(double)fabs(hV[(size_t)x*H1+i]));q=max(q,qB[x]+m+fabs(Y9[x]));}q=max(q,1e-30)/30000;auto Q=[&](float v){return (int)lrint(v/q);};for(size_t i=0;i<qV.size();i++)qV[i]=Q(hV[i]);for(size_t i=0;i<qO.size();i++)qO[i]=Q(hOV[i]);for(int x=0;x<n;x++){const short*oc=hOC.data()+(size_t)x*HK;qF[x]=Q(hOF[x]);xg[x]=(short)(Q(Y9[x])+qV[(size_t)x*H1]);xr[x]=FBR{hIC[(size_t)x*HK],oc[0],(short)(HK>1?oc[1]:-1),(short)(qO[(size_t)x*HK]-(HK>1&&oc[1]>=0?qO[(size_t)x*HK+1]:qF[x])),hV[(size_t)x*H1],(oc[0]<0?hOF[x]:hOV[(size_t)x*HK])+Y9[x]};}return FBX{hIC.data(),hOC.data(),hOV.data(),hV.data(),hOF.data(),Y9.data(),rIs.data(),rOs.data(),rIx.data(),rOx.data(),rIi.data(),rOi.data(),xr.data(),xg.data(),qV.data(),qO.data(),qF.data(),q,n,HK,H1,WD};};FBX X;
const bool awake=steer&&n>=180&&gStar<0;

const double ds=awake&&!gK0?(1):0,df=(1),dd=(0),ft=(1),de=awake?(0):0,dc=awake?(0):0;
vector<float>leftT(n),rightT(n);
double ct=gK0?16.8:8;
fill(fee,fee+n,0.f);
float gain=Y6*(gK0?35:18)*1;

if(getenv("HISTORIES")){
if(!awake)exit(7);
char path[1024];FILE* index=fopen(getenv("HISTORIES"),"r");
vector<double> cdf(n*n),ld(n*n),rd(n*n);
for(int t=0;t<n;t++){
 int a=sm[t];
 double x=0,y=0,z=0;
 for(int k=n-1;k>=0;k--){
 cdf[t*n+k]=x+=DP[a][k];ld[t*n+k]=y+=DL[a][k]*DL[a][k];rd[t*n+k]=z+=DR[a][k]*DR[a][k];
 }
}
int id=0;
while(fscanf(index,"%1023s",path)==1){
 FILE*f=fopen(path,"r");if(!f)exit(5);
 vector<int> ord(n),pos(n);int ii=0;
 for(int &t:ord){if(fscanf(f,"%d",&t)!=1)exit(6);t=rk[t-1];pos[t]=ii++;}fclose(f);
 vector<double> suffix(n+1),drift(n+1),paid(n+1);
 for(int k=n-1;k>=0;k--){
 int i=ord[k],e=(k?ord[k-1]*n+i:0);
 double reg=0;
 for(int t=0;t<i;t++)if(pos[t]>k)reg+=(oR[i]*pR[t]-pR[i]*oR[t])/(Y6*I.B);
 suffix[k]=suffix[k+1]+(k?W0[e]/Y6:0)-reg;
 }
 for(int k=1;k<n;k++){
 int i=ord[k],e=ord[k-1]*n+i;
 drift[k+1]=drift[k]+(Wt[e]-W0[e])/Y6;
 double reg=0;
 for(int t=0;t<i;t++)if(pos[t]>k)reg+=(oR[i]*pR[t]-pR[i]*oR[t])/(Y6*I.B);
 paid[k+1]=paid[k]+reg;
 }
 for(int k=4;k<n-4;k+=4){
 double F[32]={};int prev=ord[k-1];F[0]=suffix[k];F[1]=drift[k];F[2]=paid[k];
 double demand[512]={},peak[512]={},maxBid[512]={};int supporters[512]={};
 for(int j=k;j<n;j++){
 int t=ord[j],a=sm[t];double i1=hIF[t]/Y6,i2=i1,u1=hOF[t]/Y6,u2=u1,mi=0,mo=0;
 int first=-1,c=0;
 for(int h=0;h<HK;h++){
 int y=hIC[t*HK+h];if(y<0)break;
 if(pos[y]<k-1)continue;
 double w=hIV[t*HK+h]/Y6;
 if(c==0){i1=w;first=y;}if(c==1)i2=w;
 mi+=exp((w-i1)/(gK0?10:6));++c;
 }
 if(first>=0){demand[first]+=i1-i2;peak[first]=max(peak[first],i1-i2);supporters[first]++;}
 c=0;
 for(int h=0;h<HK;h++){
 int y=hOC[t*HK+h];if(y<0)break;if(pos[y]<k)continue;
 double w=hOV[t*HK+h]/Y6;
 if(c==0)u1=w;if(c==1)u2=w;
 mo+=exp((w-u1)/(gK0?10:6));++c;
 }
 F[3]+=i1;F[4]+=u1;F[5]+=i1-i2;F[6]+=u1-u2;
 F[7]+=log(.2+mi);F[8]+=log(.2+mo);
 double age=(k-rankP[a])/(n*.10),tail=cdf[t*n+k];
 F[9]+=max(0.,age);F[10]+=1-tail;F[11]-=log(.01+tail);
 F[12]+=log((.01+ld[t*n+k])/(.01+tail));F[13]+=log((.01+rd[t*n+k])/(.01+tail));
 F[14]+=max(0.,1.-(rR[t]-k)/22.);
 F[15]+=exp(-(rR[t]-k)/5.);
 int miss=0;for(int u:(*I.preds)[a])miss+=pos[rk[u]]>=k;
 F[16]+=miss;F[17]+=miss>0;F[18]+=miss*(1-tail);
 F[19]+=(miss==0&&lR[t]<=k);
 F[20]+=max(0.,1.-(rR[t]-k)/22.)*(i1+u1-148.);
 F[21]+=max(0.,1.-(rR[t]-k)/22.)*(miss>0);
 F[22]+=max(0.f,rankP[a]-k)*(1-tail)/n;
 F[23]+=(1-tail)*(i1+u1-148.);
 }
 for(int j=k-1;j<n;j++){int t=ord[j];F[24]+=demand[t]-peak[t];F[25]+=supporters[t]==0;}
 double best=-200,can=-200;
 for(int h=0;h<HK;h++){
 int y=hOC[prev*HK+h];if(y<0)break;if(pos[y]<k)continue;
 double w=hOV[prev*HK+h]/Y6;best=max(best,w);
 if(lR[y]>k)continue;
 bool ok=true;for(int a:(*I.preds)[sm[y]])if(pos[rk[a]]>=k)ok=false;
 if(ok)can=max(can,w);
 }
 F[26]=max(20.,best);F[27]=max(-30.,can-best);
 printf("%d %d",id,k);
 for(int q=0;q<28;q++)printf(" %.9g",F[q]);
 puts("");
 }
 id++;
}
exit(0);
}
bool sprint=false;double selMul=2;int We=(Ya>0&&Y3>0)?min(W,Y3):W;double ctT=0,weSum=0;int ctK=0;
const bool ctl=Ya>0&&fbCtl&&(bool)Yb;
if(ctl)ctT=Yb();
for(int k=0;k<n;k++){if(timeUp()){if(!Yb||Yb()>fbKill)return{};sprint=true;We=min(We,64);}if(!sprint&&ctl&&k>=8&&(k&7)==0){const double now=Yb(),c=(now-ctT)/(k-ctK),want=(Ya-now)/(n-k);if(c>1e-9){const double f=min(1.25,max(0.6,want/c));We=(int)max(64.0,min((double)W,We*f));}ctT=now;ctK=k;}weSum+=We;const int W2e=(int)(selMul*We);if(ds&&k&&k%fbAG==0&&YU>0){
int u=min(n-2,k+int(dd*fbAG));
int S=min(32,int(Y4.size()));
vector<float> alive(n);
for(int a=0;a<n;a++){
int i=rk[a],v=0;
for(int h=0;h<S;h++)v+=!placed(Y4[h*Y4.size()/S],i);
alive[a]=float(v)/S;
}
auto Lp=DL,Rp=DR;
float sharp=.65f;
for(int b=0;b<n;b++)if(alive[b]>0){
for(int a:(*I.preds)[b]){
float c=0;
for(int j=0;j<k;j++)c+=DP[a][j];
float z=0;
if(c<.025f&&alive[a]>.97)continue;
for(int j=k;j<n;j++){
float m=((1-alive[a])+alive[a]*min(1.f,z/max(.0001f,1-c))+.015f)/(c+z+.015f);
float v=sqrtf(1-sharp+sharp*min(m,10.f));
Lp[b][j]*=v;Rp[b][j]*=v;z+=DP[a][j];
}
}
}

for(int a=0;a<n;a++){
double L=1e-12,R=1e-12;
for(int j=u;j<n-1;j++){
L+=Lp[a][j]*Lp[a][j];R+=Rp[a][j+1]*Rp[a][j+1];
}
leftT[a]=sqrt(L);rightT[a]=sqrt(R);
}
auto reprice=[&](int i,int j){
int a=sm[i],b=sm[j];
double z=1e-12;
if(rR[i]>=k&&rR[j]>k)for(int v=u;v<n-1;v++)z+=Lp[a][v]*Rp[b][v+1];
double pen=min(50.,-ct*log(min(1.,z/(1.-df+df*leftT[a]*rightT[b]))));
return float(Wt[i*n+j]-Y6*(YA[a*n+b]+ds*(pen-YA[a*n+b])));
};
for(int i=0;i<n;i++)if(rR[i]>=k){
for(int h=0;h<HK;h++){
int e=i*HK+h,j=origOC[e];
if(j>=0&&rR[j]>=k)origOV[e]=reprice(i,j);
j=hIC[e];
if(j>=0&&rR[j]>=k){
float w=reprice(j,i);
int p=h;
while(p>0&&hV[i*H1+p-1]<w){
hV[i*H1+p]=hV[i*H1+p-1];hIC[i*HK+p]=hIC[i*HK+p-1];p--;
}
hIC[i*HK+p]=j;hV[i*H1+p]=w;
}
}
}
}
if(YU>0&&useH&&hardH&&k%fbAG==0){fill(Y9. begin(),Y9.end(),0.f);int samples=min(4,(int)Y4.size());vector<float>increments(n);for(int iteration=0;iteration<fbAuctionIterations;iteration++){fill(increments. begin(),increments.end(),0.f);for(int si=0;si<samples;si++){const St&s=Y4[(size_t) si*Y4.size()/samples];fill(bidMax. begin(),bidMax.end(),0.f);fill(bidSecond. begin(),bidSecond.end(),0.f);for(int ww=s.YK>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;const short*oc=origOC.data()+(size_t) x*HK;const float*ov=origOV.data()+(size_t) x*HK;int first=-1;float b1=-1e10f,b2=-1e10f;for(int i=0;i<HK;i++){int y=oc[i];if(y<0)break; if(placed(s,y))continue; float v=ov[i]-Y9[y];if(v>b1){b2=b1;b1=v;first=y;}else b2=max(b2,v);}if(first>=0&&b2>-1e9f){float gap=max(0.f,b1-b2);if(gap>bidMax[first]){bidSecond[first]=bidMax[first];bidMax[first]=gap;}else bidSecond[first]=max(bidSecond[first],gap);}}}for(int x=0;x<n;x++)increments[x]+=float(YU/samples)*bidSecond[x];}for(int x=0;x<n;x++)Y9[x]+=increments[x];}vector<pair<float,short>>tmp;tmp.reserve(HK);for(int x=0;x<n;x++){tmp.clear();for(int j=0;j<HK;j++){int y=origOC[(size_t) x*HK+j];if(y<0)break; tmp.emplace_back(origOV[(size_t) x*HK+j]-Y9[y],(short)y);}sort(tmp. begin(),tmp.end(),[](auto a,auto b){return a.first>b.first;});for(int j=0;j<(int)tmp.size();j++){hOV[(size_t) x*HK+j]=tmp[j].first;hOC[(size_t) x*HK+j]=tmp[j].second;}}}
if(inc&&(k==0||(YU>0&&k%fbAG==0))){buildRev(hOC,rOs,rOx,rOi,2);if(k==0||ds)buildRev(hIC,rIs,rIx,rIi,1);X=mkX();
for(size_t i=0;i<Y4.size();i++){const size_t z=Y4[i].hist;fbFull(X,Y4[i].pl,Y4[i].YK,xF.data()+z*n,xD.data()+z*2);}}
static decltype(&Yd<0>) gTH[16]={fbGW<0>,fbGW<0>,fbGW<2>,fbGW<2>,fbGW<0>,fbGW<0>,fbGW<2>,fbGW<2>,fbGW<8>,fbGW<8>,fbGW<8>,fbGW<8>,fbGW<8>,fbGW<8>,fbGW<8>,fbGW<8>},gTab[16]={Yd<0>,Yd<1>,Yd<2>,Yd<3>,Yd<4>,Yd<5>,Yd<6>,Yd<7>,Yd<8>,Yd<9>,Yd<10>,Yd<11>,Yd<12>,Yd<13>,Yd<14>,Yd<15>};
int keys[512],amt=0;
if(steer&&n>=180){
for(int j=startJ[k];j<startJ[min(n-1,k+22)];j++){
int y=rord[j];if(lR[y]>k)continue;
int cnt=0;
for(int h=0;h<32;h++)cnt+=placed(Y4[h*Y4.size()/32],y);
fee[y]=gain*max(0.f,1.f-(rR[y]-k)/22.f-cnt/32.f);
if(fee[y]>0)keys[amt++]=y;
}
}
const double pOff=Y4[0].val-invB*(double)Y4[0].YN;size_t np=0;const bool useF=fbSF<.45*fbSC;fbSC=fbSF=0;for(int pi=0;pi<(int)Y4.size();pi++){if(inc&&pi+2<(int)Y4.size()){const St&f=Y4[pi+2];const size_t z=f.hist;__builtin_prefetch(xF.data()+z*n+f.YK);__builtin_prefetch(xF.data()+z*n+f.YK+32);__builtin_prefetch(xF.data()+z*n+f.YK+64);}const St&s=Y4[pi];const int YO=s.YO,dc=s.dcrit;const float*wrow=YO>=0?Wt.data()+(size_t) YO*n:Z.data();const bool restricted=dc<n-1;double Y8=s.val-invB*(double)s.YN-pOff;
for(int j=0;j<amt;j++)if(!placed(s,keys[j]))Y8-=fee[keys[j]];const long long room=I.B-s.YN;double Hb=0;const short*aLO=nullptr;if(inc){const size_t z=s.hist;aLO=xF.data()+z*n;Hb=Yx*(xD[z*2]+xD[z*2+1]);}if((s.YK>>6)>=WD)continue; 
if(np+n>pr.size()){pr.resize((np+n)*5/4);if(pr.size()>pm.size()){props.resize(pr.size());pm.resize(pr.size());}}
{const bool R=restricted||useF;const int F=(inc?1:0)|(R?8:(maxL>k?2:0))|(anyPred?4:0);long long cf[2]={0,0};
const bool hy=gK0&&YO>=0;if(hy)gTM=&TM[(size_t)YO*WD],gF=F&5;np=(hy?gTH[F]:gTab[F])(s.pl,s.YK,WD,oR.data(),pR.data(),R?EM.data()+(size_t)(restricted?dc:n-1)*WD:nullptr,FM.data()+(size_t)k*WD,cO2.data(),cP2.data(),OPv.data(),pS.data(),pW.data(),pM.data(),wrow,aLO,Y8,Hb,invB,Yx*X.q,room,D2,pi,pm.data(),props.data(),pr.data(),np,cf);
if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}
}
}const size_t P=np;if(!P)return{};sel.clear();if((int)P<=W2e){sel.resize(P);iota(sel. begin(),sel.end(),0);}else{const size_t SN=4096;size_t stride=max<size_t>(1,P/SN);samp.clear();for(size_t i=stride/2;i<P;i+=stride)samp. push_back(pm[i]);size_t want=(size_t) min<double>(samp.size()-1,samp.size()*(1.3*We/(double)P));
nth_element(samp.begin(),samp.begin()+want,samp.end(),[](double a,double b){return a>b;});const float thr=samp[want];
{if(sB.size()<P)sB.resize(P);int*q=sB.data();const float*pp=pm.data();size_t m=0;for(size_t i=0;i<P;i++){q[m]=(int)i;m+=pp[i]>=thr;}sel.assign(q,q+m);}if((int)sel.size()<.9*We){sel.resize(P);iota(sel. begin(),sel.end(),0);}if((int)sel.size()>W2e){nth_element(sel. begin(),sel. begin()+W2e,sel.end(),[&](int a,int b){return pm[a]>pm[b];});sel.resize(W2e);}
}
int hl=8;while((1<<hl)<4*W2e&&hl<hb)hl++;
uniq.clear();

for(int id:sel){const FBQ q=fbQ(props[id]);const uint64_t key=((Y4[q.YP].h^zh[q.t])+zl[q.t])*0x9E3779B97F4A7C15ULL;size_t YQ=key>>(64-hl);
while(ht[YQ].stamp==k&&ht[YQ].key!=key)YQ=(YQ+1)&((1<<hl)-1);
if(ht[YQ].stamp!=k){ht[YQ]=HE{key,k,(int)uniq.size()};uniq. push_back(id);}else{int&u=uniq[ht[YQ].val];if(pm[u]<pm[id])u=id;}}Y5.clear();if((int)uniq.size()<We&&(int)P>W2e)selMul=min(4.0,selMul*1.25);else selMul=max(2.0,selMul*.97);const int Wu=min(W,int(1.3*We));if((int)uniq.size()>Wu){nth_element(uniq. begin(),uniq. begin()+Wu,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(Wu);}if(inc){pc.assign(Y4.size(),0);for(int id:uniq)pc[props[id]>>9]++;for(size_t i=0;i<Y4.size();i++)if(!pc[i])fr. push_back(Y4[i].hist);}for(size_t ui=0;ui<uniq.size();ui++){const int id=uniq[ui];if(ui+6<uniq.size()){const St&f=Y4[props[uniq[ui+6]]>>9];__builtin_prefetch(&f);__builtin_prefetch((const char*)&f+64);__builtin_prefetch((const char*)&f+128);if(inc){const size_t z=f.hist;__builtin_prefetch(xF.data()+z*n+f.YK);__builtin_prefetch(xF.data()+z*n+f.YK+32);}}const FBQ q=fbQ(props[id]);Y5. push_back(Y4[q.YP]);St&c=Y5.back();const int t=q.t;const bool own=inc&&--pc[q.YP]==0;
c.pl[t>>6]|=1ULL<<(t&63);c.pq[posR[t]>>6]|=1ULL<<(posR[t]&63);c.h^=zh[t];c.YN+=pr[id];if(c.YO>=0)c.val+=Wt[(size_t)c.YO*n+t];c.YO=(short)t;if(rR[t]==n-1)c.U++;
int mr=c.YK;while(mr<n&&((c.pl[mr>>6]>>(mr&63))&1))mr++;c.YK=(short)mr;if(k+1<n){int d=computeD(c,k+1);if(d<0){Y5.pop_back();if(own)fr. push_back(Y4[q.YP].hist);continue;}c.dcrit=(short)d;}const int idx=(int)Y5.size()-1;hp[(size_t) k*W+idx]=q.YP;ha[(size_t) k*W+idx]=(short)t;if(inc&&k+1<n){const bool o=!(YU>0&&(k+1)%fbAG==0);const size_t z0=Y4[q.YP].hist;size_t z=z0;if(!own){z=fr.back();fr.pop_back();}c.hist=(int)z;short*lo=xF.data()+z*n;double*d=xD.data()+z*2;
if(o){if(!own){const int m0=c.YK;memcpy(lo+m0,xF.data()+z0*n+m0,(n-m0)*sizeof(short));d[0]=xD[z0*2];d[1]=xD[z0*2+1];}Ye(X,c.pl,t,lo,d);}}
}if(Y5.empty())return{};Y4.swap(Y5);}if(steer){for(int i=0;i<(int)Y4.size();i++){int idx=i,nx=-1;double v=0;for(int k=n-1;k>=0;k--){const int t=ha[(size_t) k*W+idx];if(nx>=0)v+=W0[(size_t) t*n+nx];nx=t;idx=hp[(size_t) k*W+idx];}Y4[i].val=v;}}int bi=-1;double bo=-1e300;for(int i=0;i<(int)Y4.size();i++){if(Y4[i].YN>I.B)continue; double v=Y4[i].val-(double)Y4[i].YN/(double)I.B;if(v>bo){bo=v;bi=i;}}if(bi<0)return{};vector<int>YM(n);int idx=bi;for(int k=n-1;k>=0;k--){YM[k]=sm[ha[(size_t) k*W+idx]];idx=hp[(size_t) k*W+idx];}fbWavg=weSum/n;return YM;}typedef unsigned long long ull;typedef float F8 __attribute__((vector_size(4*4)));typedef int I8 __attribute__((vector_size(4*4)));static std::vector<int>hbLS(int n,long long L0,long long Bl,double Q,const std::vector<long long> &o,const std::vector<long long> &pn,const std::vector<long long> &po,const std::vector<std::vector<double>> &S0,const std::vector<std::vector<double>> &R0,const std::vector<std::vector<int>> &sc,const std::vector<std::vector<int>> &pr,const std::vector<int> &l,const std::vector<int> &r,const std::function<double()> &el,double lim,unsigned long long sd,std::vector<int>p){using namespace std;const double B=(double)Bl;const size_t N=n,M=n+1;vector<float>S(N*N),R(N*N),W(M*M,0.f),WT(M*M,0.f);for(int a=0;a<n;a++)for(int b=0;b<n;b++)S[a*N+b]=(float)S0[a][b],R[a*N+b]=(float)R0[a][b];bool hasE=false;for(int i=0;i<n;i++)if(!sc[i].empty())hasE=true;uint64_t x=88172645463325252ULL^(sd*0x9E3779B97F4A7C15ULL);auto rn=[&](){x^=x<<7;x^=x>>9;return(U4)(x>>11);};auto ri=[&](int m){return(int)(((uint64_t)rn()*(U4)m)>>32);};const int PF=16,Z=n+2*PF;vector<int>ps(n),NS(n,n),PS(n,-1),v1(Z,n),v2(Z,1<<29),v3(Z,1<<29);vector<double>PO(n+1,0),PP(n+1,0);vector<float>v4(Z,0.f),v5(Z,0.f),v6(Z,0.f);int*P4= &v1[PF],*FL= &v2[PF],*FR= &v3[PF];float*lk= &v4[PF],*Of= &v5[PF],*Pf= &v6[PF];double C=0,G=0,E=0;auto fN=[&](int y){int m=n;for(int v:sc[y])m=min(m,ps[v]);NS[ps[y]]=m;};auto fP=[&](int y){int m= -1;for(int u:pr[y])m=max(m,ps[u]);PS[ps[y]]=m;};auto rb=[&](int a,int b){for(int k=a;k<b;k++){const int y=p[k];P4[k]=y;ps[y]=k;FL[k]=k-l[y];FR[k]=r[y]-k;PO[k+1]=PO[k]+o[y];PP[k+1]=PP[k]+pn[y];Of[k+1]=(float)PO[k+1];Pf[k+1]=(float)PP[k+1];}for(int k=max(0,a-1);k<min(n-1,b);k++)lk[k]=W[p[k]*M+p[k+1]];if(hasE){if(b-a>=n)for(int y=0;y<n;y++)fN(y),fP(y);else for(int k=a;k<b;k++){const int y=p[k];fN(y);fP(y);for(int u:pr[y])fN(u);for(int v:sc[y])fP(v);}}};double Dq=0;for(int i=0;i<n;i++){float mx=0;for(int j=0;j<n;j++)if(i!=j)mx=max(mx,S[i*N+j]);Dq+=mx;}Dq=Q+.85*Dq;auto bw=[&](){float lm=(float)(.002*Dq);for(size_t a=0;a<N;a++)for(size_t b=0;b<N;b++)WT[b*M+a]=W[a*M+b]=S[a*N+b]-lm*R[a*N+b];};bw();rb(0,n);for(int k=0;k<n;k++){C+=pn[p[k]]*(L0+PO[k])+po[p[k]]*o[p[k]];if(k)G+=S[p[k-1]*N+p[k]],E+=R[p[k-1]*N+p[k]];}if(C>B)return vector<int>();auto w=[&](int a,int b){return W[a*M+b];};const double T0=15,T1=6;const int DM=120,K=8;vector<int>rk(n),so(n),co(N*K);iota(so.begin(),so.end(),0);sort(so.begin(),so.end(),[&](int a,int b){double u=(double)o[a]*pn[b],v=(double)o[b]*pn[a];return u!=v?u<v:a<b;});for(int i=0;i<n;i++)rk[so[i]]=i;{vector<int>id(n);for(int u=0;u<n;u++){int c=0;for(int v=0;v<n;v++)if(v!=u&&abs(rk[u]-rk[v])<=120)id[c++]=v;int k=min(K,c);partial_sort(id.begin(),id.begin()+k,id.begin()+c,[&](int a,int b){return w(u,a)>w(u,b);});for(int t=0;t<K;t++)co[u*K+t]=id[min(t,k-1)];}}const int GM=16383;vector<float>gu(GM+65),lg(65536);{uint64_t y=12345;for(int i=0;i<=GM;i++){y^=y<<13;y^=y>>7;y^=y<<17;gu[i]=(float)(-log(-log(((y>>11)+.5)/9007199254740992.0)));}for(int i=0;i<64;i++)gu[GM+1+i]=gu[i];for(int i=0;i<65536;i++)lg[i]=(float)log((i+.5)/65536.);}vector<int>bs=p;double bo=C<=B?log(Q+G)-C/B-.002*E:-1e300;double T=T0,kap=Dq/B;long long it=0;const double t0=el();auto rl=[&](int Lb,int Mb,int Rb,const float*F,size_t s){int a=Lb?p[Lb-1]:-1,b1=p[Lb],b2=p[Mb-1],c1=p[Mb],c2=p[Rb-1],d=Rb<n?p[Rb]:-1;double v=(double)F[c2*s+b1]-F[b2*s+c1];if(a>=0)v+=(double)F[a*s+c1]-F[a*s+b1];if(d>=0)v+=(double)F[b2*s+d]-F[c2*s+d];return v;};auto ap=[&](int Lb,int Mb,int Rb,double dC){G+=rl(Lb,Mb,Rb,S.data(),N);E+=rl(Lb,Mb,Rb,R.data(),N);C+=dC;rotate(p.begin()+Lb,p.begin()+Mb,p.begin()+Rb);rb(Lb,Rb);if(C<=B){double t=log(Q+G)-C/B-.002*E;if(t>bo)bo=t,bs=p;}};const float*Wp=W.data(),*WTp=WT.data(),*gp=gu.data();const F8 IO={0,1,2,3};const F8 Z8={},NG=Z8-1e30f;auto ga=[](const float*r,const int*q){return(F8){r[q[0]],r[q[1]],r[q[2]],r[q[3]]};};auto ld=[](F8&v,const float*s){memcpy(&v,s,4*4);};auto any=[](I8 c){uint64_t q[4/2];memcpy(q,&c,4*4);for(int t=1;t<4/2;t++)q[0]|=q[t];return q[0]!=0;};for(;;){if((it&255)==0){double e=el();if(e>=lim)break;double f=(e-t0)/max(1e-9,lim-t0);T=T0*pow(T1/T0,f);if((it&65535)==0)Dq=Q+G,bw(),rb(0,n);kap=Dq/B;}it++;int len=1;while(len<4&&(rn()&1))len++;if(rn()<1288490188u){int u=ri(n),v=co[u*K+ri(K)];int a=ps[u],b=ps[v];if(b==a+1)continue;int Lb,Mb,Rb;bool s2=rn()&1;if(b>a){if(s2)Lb=a+1,Mb=b,Rb=min(n,b+len);else Lb=max(0,a-len+1),Mb=a+1,Rb=b;}else{if(s2)Lb=b,Mb=min(a,b+len),Rb=a+1;else Lb=b,Mb=max(b+1,a-len+1),Rb=a+1;}if(!(Lb<Mb&&Mb<Rb))continue;double dC=(PO[Rb]-PO[Mb])*(PP[Mb]-PP[Lb])-(PO[Mb]-PO[Lb])*(PP[Rb]-PP[Mb]),d=rl(Lb,Mb,Rb,Wp,M)-kap*dC;if(d<0&&d<T*lg[rn()&65535])continue;int lb=Mb-Lb,lc=Rb-Mb,ok=1;for(int k=Lb;k<Mb&&ok;k++)ok=k+lc<=r[p[k]];for(int k=Mb;k<Rb&&ok;k++)ok=k-lb>=l[p[k]];if(ok&&hasE){if(lb<=lc){for(int k=Lb;k<Mb&&ok;k++)for(int v:sc[p[k]])ok&=!(ps[v]>=Mb&&ps[v]<Rb);}else for(int k=Mb;k<Rb&&ok;k++)for(int u:pr[p[k]])ok&=!(ps[u]>=Lb&&ps[u]<Mb);}if(ok)ap(Lb,Mb,Rb,dC);continue;}int i;if(rn()<1288490188u){int a= -1,b= -1;float av=1e30f,bv=1e30f;for(int t=0;t<6;t++){int q=1+ri(n-1);if(lk[q-1]<av)av=lk[q-1],a=q;}for(int t=0;t<6;t++){int q=a+5+ri(56);if(q>n)continue;float v=q<n?lk[q-1]:0.f;if(v<bv)bv=v,b=q;}if(b<0)continue;i=a;len=b-a;}else{i=ri(n-len+1);int j=ri(n-len+1);auto sv=[&](int q){return(q?lk[q-1]:0.f)+lk[q+len-1];};if(sv(j)<sv(i))i=j;}const int x1=p[i],xl=p[i+len-1],b0=i+len;float rm=0;if(i)rm-=w(p[i-1],x1);if(b0<n)rm-=w(xl,p[b0]);if(i&&b0<n)rm+=w(p[i-1],p[b0]);const double OX=PO[b0]-PO[i],PX=PP[b0]-PP[i];int lo= -n,hi=n,nm=n,pm= -1,nf=0,pf=0;for(int k=i;k<b0;k++){lo=max(lo,-FL[k]);hi=min(hi,FR[k]);nf|=NS[k]<b0;pf|=PS[k]>=i;nm=min(nm,NS[k]);pm=max(pm,PS[k]);}const float*r1=WTp+x1*M,*r2=Wp+xl*M,Tf=(float)T,bv=gp[rn()&GM]*Tf;const U4 g0=rn();const float a1=(float)(kap*PX),a2=(float)(kap*OX),c0=a2*Pf[b0]-a1*Of[b0];const I8 LN=(I8){}+len;const F8 A1=Z8+a1,A2=Z8+a2,TF=Z8+Tf;F8 mx=NG,mi=Z8;auto val=[&](int g,U4 go){F8 k8,o8,p8,g8;ld(k8,lk+g);ld(o8,Of+g+1);ld(p8,Pf+g+1);ld(g8,gp+(go&GM));return ga(r1,P4+g)+ga(r2,P4+g+1)-k8-(A1*o8-A2*p8)+g8*TF;};{int je=min(min(n,b0+DM),hi+b0),js=max(b0,lo+b0-1);if(hasE){if(!nf)je=min(je,nm);else for(int k=i;k<b0;k++)for(int v:sc[p[k]])if(ps[v]>=b0)je=min(je,ps[v]);}for(int j=b0;j<min(js,je);j++)if(FL[j]<len){je=j;break;}F8 lm=Z8+(float)je;for(int j=js;j<je;j+=4){I8 fl;memcpy(&fl,FL+j,4*4);I8 bl=fl<LN;if(any(bl)){int t=0;while(!bl[t])t++;lm=Z8+(float)min(je,j+t);je=j;}F8 jj=IO+(float)j,v=jj<lm?val(j,g0+j):NG;I8 m=v>mx;mx=m?v:mx;mi=m?jj:mi;}}{int je=max(max(-1,i-DM-1),lo+i-1),js=min(i-1,hi+i);if(hasE){if(!pf)je=max(je,pm);else for(int k=i;k<b0;k++)for(int u:pr[p[k]])if(ps[u]<i)je=max(je,ps[u]);}for(int j=i-1;j>max(js,je);j--)if(FR[j]<len){je=j;break;}F8 fo=Z8+(float)je;for(int j=js-4+1;j+4-1>je;j-=4){I8 fr;memcpy(&fr,FR+j,4*4);F8 jj=IO+(float)j;I8 bl=(fr<LN)&(jj>fo);if(any(bl)){int t=4-1;while(!bl[t])t--;fo=Z8+(float)(j+t);je=j+4-1;}F8 v=jj>fo?val(j-1,g0+7919u+j):NG;I8 m=v>mx;mx=m?v:mx;mi=m?jj:mi;}}float bt=mx[0];for(int t=1;t<4;t++)bt=max(bt,mx[t]);if(bt< -1e29f||rm+bt-c0<=bv)continue;int bj=0;for(int t=0;t<4;t++)if(mx[t]==bt){bj=(int)mi[t];break;}if(bj>=b0)ap(i,b0,bj+1,(PO[bj+1]-PO[b0])*PX-OX*(PP[bj+1]-PP[b0]));else ap(bj,i,b0,OX*(PP[i]-PP[bj])-(PO[i]-PO[bj])*PX);}return bo> -1e299?bs:vector<int>();}__attribute__((optimize("O1"))) int main(){auto start=Clock::now();double Y1=4.75;if(const char*s=getenv("ROUTE_SECONDS"))Y1=max(0.001,atof(s));const double cpu0=processCpuSeconds(),wallCap=Y1*1.4;auto elapsed=[&](){double Ys=chrono::duration<double>(Clock::now()-start).count();return max(processCpuSeconds()-cpu0,Ys*Y1/wallCap);};double tuEnd=0;auto tuF=[&](){return elapsed()>tuEnd;};Yb=[&](){return elapsed();};ios::sync_with_stdio(false);cin.tie(nullptr);FastInput fi;int n=fi.number();ll L=fi.number(),B=fi.number();if(n<1||n>500)return 1;vector<ll>o(n),pin(n),pout(n);double Q=0;for(int i=0;i<n;i++){Q+=fi.number();o[i]=fi.number();pin[i]=fi.number();pout[i]=fi.number();}vector<vector<double>>S(n,vector<double>(n)),R=S;for(auto&row:S)for(auto&x:row)x=fi.number();for(auto&row:R)for(auto&x:row)x=fi.number();int m=fi.number();vector<vector<int>>out(n),in(n);vector<vector<bool>>Yr(n,vector<bool>(n));for(int k=0,u,v;k<m;k++){u=fi.number()-1;v=fi.number()-1;out[u]. push_back(v);in[v]. push_back(u);Yr[u][v]=true;}vector<int>l(n),r(n);for(int i=0;i<n;i++){l[i]=fi.number()-1;r[i]=fi.number()-1;}vector<int>deg(n),top;for(int i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top. push_back(i);}for(int t=0;t<n;t++)for(int v:out[top[t]])if(!--deg[v])top. push_back(v);for(int u:top)for(int v:out[u])l[v]=max(l[v],l[u]+1);for(int t=n-1;t>=0;t--)for(int v:out[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);vector<int>p;vector<bool>used(n);for(int t=0;t<n;t++){int a=-1;for(int u=0;u<n;u++)if(!used[u]&&l[u]<=t&&(a<0||r[u]<r[a]||(r[u]==r[a]&&o[u]*pin[a]<o[a]*pin[u])))a=u;if(a<0||r[a]<t){cerr<<"{\"error\":\"interval construction failed\"}\n";return 2;}used[a]=true;p. push_back(a);}if(n>40&&!getenv("ROUTE_NOLS")){double a1=0,a2=0,a3=0,a4=0,a5=0,np=double(n)*(n-1);for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b){double x=S[a][b],y=S[b][a];a1+=x;a2+=y;a3+=x*x;a4+=y*y;a5+=x*y;}double vx=a3/np-(a1/np)*(a1/np),vy=a4/np-(a2/np)*(a2/np);if(vx>1e-9&&vy>1e-9&&(a5/np-(a1/np)*(a2/np))/sqrt(vx*vy)>.3){vector<int>hb=hbLS(n,L,B,Q,o,pin,pout,S,R,out,in,l,r,elapsed,Y1-.02,getenv("ROUTE_SEED")?strtoull(getenv("ROUTE_SEED"),nullptr,10):2291ULL,p);if(!hb.empty()){string s;for(int k=0;k<n;k++){s+=to_string(hb[k]+1);s+=(k+1==n?'\n':' ');}fputs(s.c_str(),stdout);return 0;}}}struct Eval{ll c=0;double g=0,e=0;};auto eval=[&](const vector<int>&a){Eval z;ll tok=L;for(int k=0;k<n;k++){int u=a[k];z.c+=pin[u]*tok+pout[u]*o[u];tok+=o[u];if(k){z.g+=S[a[k-1]][u];z.e+=R[a[k-1]][u];}}return z;};double U=Q+100*(n-1);auto YJ=[&](Eval z){return z.c>B?0.:100*(U>0?(Q+z.g)/U:1.)*exp(-double(z.c)/B-.002*z.e);};auto obj=[&](Eval z,bool costOnly){return costOnly?-double(z.c)/B:log(max(1e-100,Q+z.g))-LAMC*double(z.c)/B-LAMR*.002*z.e-(z.c>B?(30.)*double(z.c-B)/B:0.);};const ll Bsoft=B+ll(double(B)*(0.));Eval Y4=eval(p),YL=Y4,minE=Y4;vector<int>Y7=p,minP=p;bool Kq3=Y4.c<=B;double initial=YJ(Y4);uint64_t Yo=0,Yp=0,Yl=0,updates=0,beamPasses=0,beamTrials=0,beamGains=0;auto Ym=[&](){if(Y4.c<minE.c){minE=Y4;minP=p;}if(Y4.c<=B&&(!Kq3||YJ(Y4)>YJ(YL)+1e-12)){Kq3=true;Y7=p;YL=Y4;updates++;}};bool unconstrained=m==0;for(int u=0;u<n;u++)unconstrained&=l[u]==0&&r[u]==n-1;bool YW=false;{double sm=0,mx=0;for(int a=0;a<n;a++){double rm=0;for(int b=0;b<n;b++)if(a!=b){sm+=S[a][b];rm=max(rm,S[a][b]);}mx+=rm;}YW=n>1&&sm/(double(n)*(n-1))<.3*mx/n;if(YW){double gm=0;for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b)gm=max(gm,(double)S[a][b]);long long cnt=0;for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b&&S[a][b]>=.5*gm)cnt++;gStrongRow=double(cnt)/n;}if(YW&&SPNEW0&&gStrongRow>=SPMINROW0&&Q<=10.*n)LAMC=2.0;}if(!unconstrained&&n>10&&1&&YW){vector<int>rem;rem.reserve(n);vector<int>heap;heap.reserve(n);vector<int>byL(n);iota(byL. begin(),byL.end(),0);sort(byL. begin(),byL.end(),[&](int a,int b){return l[a]<l[b];});vector<char>done(n);auto feasibleRest=[&](int k,int skip)->bool{heap.clear();size_t ptr=0;for(int pos=k;pos<n;pos++){while(ptr<byL.size()&&l[byL[ptr]]<=pos){int u=byL[ptr++];if(!done[u]&&u!=skip){heap. push_back(u);push_heap(heap. begin(),heap.end(),[&](int a,int b){return r[a]>r[b];});}}if(heap.empty())return false;pop_heap(heap. begin(),heap.end(),[&](int a,int b){return r[a]>r[b];});int u=heap.back();heap.pop_back();if(r[u]<pos)return false;}return true;};vector<int>starts(n);iota(starts. begin(),starts.end(),0);mt19937 startRng(2291);shuffle(starts. begin(),starts.end(),startRng);const double weights[]={0.,.0625,.125,.25,.5,1.,2.};const double nnEnd=Y1*.03;for(int seed=0;seed<min(192,n*7)&&elapsed()<nnEnd;seed++){double invQuality=1./max(1.,Q+YL.g),costPressure=weights[seed%7];vector<int>a;fill(done. begin(),done.end(),0);ll remO=accumulate(o. begin(),o.end(),0LL),remP=accumulate(pin. begin(),pin.end(),0LL);int first=starts[seed%n];bool fail=false;vector<pair<double,int>>cand;cand.reserve(n);for(int k=0;k<n;k++){cand.clear();int urgent=-1;for(int u=0;u<n;u++)if(!done[u]&&l[u]<=k){if(r[u]<k){fail=true;break;}if(r[u]==k)urgent=u;double v=(k?S[a.back()][u]*invQuality-.002*R[a.back()][u]:0);v-=costPressure*(double(o[u])*remP-double(pin[u])*remO)/B;if(k==0&&u==first)v=1e50;cand. push_back({v,u});}if(fail)break; int pick=-1;if(urgent>=0)pick=urgent;else{sort(cand. begin(),cand.end(),[](const pair<double,int>&x,const pair<double,int>&y){return x.first>y.first;});for(size_t t=0;t<cand.size()&&t<8;t++){int u=cand[t].second;done[u]=1;bool ok=feasibleRest(k+1,-1);done[u]=0;if(ok){pick=u;break;}}if(pick<0){int best_=-1;for(auto&x:cand){int u=x.second;if(best_<0||r[u]<r[best_])best_=u;}pick=best_;}}if(pick<0){fail=true;break;}done[pick]=1;a. push_back(pick);remO-=o[pick];remP-=pin[pick];}if(fail||int(a.size())!=n)continue; vector<int>ps(n);for(int k=0;k<n;k++)ps[a[k]]=k;bool ok=true;for(int u=0;u<n&&ok;u++){if(ps[u]<l[u]||ps[u]>r[u])ok=false;for(int v:out[u])if(ps[u]>=ps[v])ok=false;}if(!ok)continue; p=a;Y4=eval(p);Ym();}}bool exactCost=false;if(n>10&&n<=22&&elapsed()<Y1*.3){unsigned count=1u<<n;const ll INF=(1LL<<62);vector<ll>dp(count,INF);vector<int>sums(count);vector<unsigned char>YP(count,255);vector<unsigned>pred(n);for(int u=0;u<n;u++)for(int v:in[u])pred[u]|=1u<<v;for(unsigned Y0=1;Y0<count;Y0++){unsigned bit=Y0&-Y0;sums[Y0]=sums[Y0^bit]+o[__builtin_ctz(bit)];}dp[0]=0;bool complete=true;for(unsigned Y0=0;Y0<count;Y0++){if((Y0&4095)==0&&elapsed()>Y1*.45){complete=false;break;}if(dp[Y0]>B)continue; int k=__builtin_popcount(Y0);ll tok=L+sums[Y0];for(unsigned rem=(count-1)^Y0;rem;rem&=rem-1){int u=__builtin_ctz(rem);if((pred[u]&Y0)!=pred[u]||k<l[u]||k>r[u])continue; unsigned next=Y0|(1u<<u);ll value=dp[Y0]+pin[u]*tok+pout[u]*o[u];if(value<dp[next]){dp[next]=value;YP[next]=u;}}}if(dp.back()<=B){vector<int>a;for(unsigned Y0=count-1;Y0;){int u=YP[Y0];a. push_back(u);Y0^=1u<<u;}reverse(a. begin(),a.end());p=a;Y4=eval(p);Ym();exactCost=complete;}}double constructionScore=YJ(YL);bool exact=false;if(n<=10){vector<int>a;vector<bool>done(n);bool timeout=false;function<void(ll,ll,double,double)>dfs=[&](ll tok,ll YN,double g,double e){if((++Yo&1023)==0&&elapsed()>Y1){timeout=true;return;}if(timeout)return;int k=a.size();if(k==n){p=a;Y4={YN,g,e};Ym();return;}for(int u=0;u<n;u++)if(!done[u]&&r[u]<k)return;for(int u=0;u<n;u++)if(!done[u]&&l[u]<=k&&k<=r[u]){bool ok=true;for(int v:in[u])if(!done[v]){ok=false;break;}if(!ok)continue; ll nc=YN+pin[u]*tok+pout[u]*o[u];if(nc>B)continue; double ng=g+(k?S[a.back()][u]:0),ne=e+(k?R[a.back()][u]:0);done[u]=true;a. push_back(u);dfs(tok+o[u],nc,ng,ne);a.pop_back();done[u]=false;}};dfs(L,0,0,0);exact=!timeout;}if(!exact&&n>1){struct XS{uint64_t x;U4 operator()(){x^=x>>12;x^=x<<25;x^=x>>27;return U4((x*2685821657736338717ULL)>>32);}};XS rng{0x9E3779B97F4A7C15ULL^(getenv("ROUTE_SEED")?strtoull(getenv("ROUTE_SEED"),nullptr,10):2291ULL)};for(int w=0;w<8;w++)rng();auto rb=[&](U4 k){return U4((uint64_t(rng())*k)>>32);};auto unif=[&](){return(rng()+.5)/4294967296.;};vector<vector<int>>Yg(n);vector<int>Kq2(n);vector<ll>YS(n+1),YR(n+1);const bool fastLegal=!unconstrained;vector<int>TL(n+1,0),TR(n+1,0);int revDirty=0;auto Yk=[&](int lo,int hi){revDirty=min(revDirty,max(0,lo-1));for(int k=lo;k<=hi;k++){int u=p[k];Kq2[u]=k;YS[k+1]=YS[k]+o[u];YR[k+1]=YR[k]+pin[u];}if(fastLegal)for(int k=lo;k<n;k++){int u=p[k];TL[k+1]=TL[k]+(l[u]>=k);TR[k+1]=TR[k]+(r[u]<=k);}};vector<vector<int>>Yh(n);int GP=3,GQ=1,GK=12,GT=4,GPRED=0;bool YX=false;if(1&&n>40){ll hi=0;for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b&&S[a][b]>=50)hi++;YX=double(hi)<.05*double(n)*(n-1)&&Q>10.*n;double sx=0,sy=0,sxx=0,syy=0,sxy=0;ll np=0;for(int a=0;a<n;a++)for(int b=a+1;b<n;b++){double x=S[a][b],y=S[b][a];sx+=x;sy+=y;sxx+=x*x;syy+=y*y;sxy+=x*y;np++;}double cxy=sxy/np-(sx/np)*(sy/np),vx=sxx/np-(sx/np)*(sx/np),vy=syy/np-(sy/np)*(sy/np);double sym=(vx>1e-12&&vy>1e-12)?cxy/sqrt(vx*vy):0;if(sym>.3)YX=true;}if(YX){GP=2;GPRED=1;LAMC=2.0;}const int GD=([&]{double gf=0.0;return gf>0?max(6,int(gf*n)):0;})();const double GDN=70;for(int u=0;u<n;u++){Yg[u].resize(n);iota(Yg[u]. begin(),Yg[u].end(),0);sort(Yg[u]. begin(),Yg[u].end(),[&](int a,int b){return S[u][a]/max(1.,Q+GDN*n)-.002*R[u][a]>S[u][b]/max(1.,Q+GDN*n)-.002*R[u][b];});}for(int u=0;u<n;u++){Yh[u].resize(n);iota(Yh[u]. begin(),Yh[u].end(),0);sort(Yh[u]. begin(),Yh[u].end(),[&](int a,int b){return S[a][u]/max(1.,Q+GDN*n)-.002*R[a][u]>S[b][u]/max(1.,Q+GDN*n)-.002*R[b][u];});}int fbUsed=0;double fbScore=0,fbSecUsed=0;int fbWUsed=0;vector<int>fbBest;Eval fbE;bool fbHave=false;const int FBMODE=1;bool corrFam=false;if(n>40){double sx=0,sy=0,sxx=0,syy=0,sxy=0,np=double(n)*(n-1);for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b){const double x=S[a][b],y=R[a][b];sx+=x;sy+=y;sxx+=x*x;syy+=y*y;sxy+=x*y;}const double vx=sxx/np-(sx/np)*(sx/np),vy=syy/np-(sy/np)*(sy/np);corrFam=vx>1e-12&&vy>1e-12&&(sxy/np-(sx/np)*(sy/np))/sqrt(vx*vy)>.5;if(corrFam){double g=500.0*vx/(sxy/np-(sx/np)*(sy/np))-Q;if(g>=15.0*(n-1)&&g<=90.0*(n-1))gStar=g;}}const bool YY=YW&&!YX;gK0=YY?16:0;gHM=YY?32:16;if(n>22&&(!corrFam||gStar>0)&&((!YW&&!YX)||1)){const bool Yv=!YW&&!YX;const int FBR=(Yv&&gStar>0?2:1);const double FBSEC=(Yv&&FBR>1?min<double>(4.55,Y1-elapsed()-.15):YY||Yv?min<double>(4.5,Y1-elapsed()-.2):min<double>(4.2,Y1-elapsed()-.4));const int FBD=(YY?200:128),FBCAL=300;const int FBD1=(YY?200:FBD),FBD2=(YY?200:FBD),FBK=(YY?0:0);const int FBDUAL=0;const int FBWMAX=12000;vector<double>SFb((size_t) n*n),RFb((size_t) n*n);for(int a=0;a<n;a++)for(int b=0;b<n;b++){SFb[(size_t) a*n+b]=S[a][b];RFb[(size_t) a*n+b]=R[a][b];}vector<int>lt(l. begin(),l.end()),rt(r. begin(),r.end());{vector<int>deg(n),top;for(int i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top. push_back(i);}for(size_t t=0;t<top.size();t++)for(int v:out[top[t]])if(!--deg[v])top. push_back(v);if((int)top.size()==n){for(int u:top)for(int v:out[u])lt[v]=max(lt[v],lt[u]+1);for(int t=n-1;t>=0;t--)for(int v:out[top[t]])rt[top[t]]=min(rt[top[t]],rt[v]-1);}}FBIn FI{n,L,B,Q,o.data(),pin.data(),pout.data(),SFb.data(),RFb.data(),&in,lt.data(),rt.data()};Yx=FBHT0;Yw=(YY?FBHBSP0:64);fbHK=12;const double fb0=elapsed(),YZ=fb0+FBSEC;long long lastC=0;auto take=[&](const vector<int>&cp)->double{if((int)cp.size()!=n)return-1.;vector<int>ps(n,-1);for(int k=0;k<n;k++){if(cp[k]<0||cp[k]>=n||ps[cp[k]]>=0)return-1.;ps[cp[k]]=k;}for(int u=0;u<n;u++){if(ps[u]<l[u]||ps[u]>r[u])return-1.;for(int v:out[u])if(ps[u]>=ps[v])return-1.;}Eval z=eval(cp);if(z.c>B)return-1.;lastC=z.c;gLast=z.g;fbScore=max(fbScore,YJ(z));if(!fbHave||YJ(z)>YJ(fbE)){fbBest=cp;fbE=z;fbHave=true;}if(FBMODE==0&&(!Kq3||YJ(z)>YJ(YL))){Y7=cp;YL=z;Kq3=true;fbUsed=1;}return YJ(z);};YU=Yv?0.0:1.0;if(!Yv&&!YY){fbHG=FBHG10;fbHM=4;Yw=FBHB10;}double Gest=gStar>0?gStar:.92*100*(n-1);{gASM=3;gASR=.5;if(gASR>0){vector<int>sk;YV(n,o,pin,S,R,out,in,l,r,1.0/max(1.0,Q+Gest),1,B,n,sk);}}if(gStar>0){double e1=-1,r1=-1,sl=-.76;for(int it=0;it<3;it++){gLast=-1;take((tuEnd=YZ,Yc(FI,60,FBD1,FBD2,FBK,1.0,gStar,tuF)));if(gLast<0)break;const double e=gStar,rr=gLast;if(e1>0&&fabs(e-e1)>1.0*(n-1)){sl=(rr-r1)/(e-e1);sl=min(-.1,max(-3.,sl));}e1=e;r1=rr;gStar=(rr-sl*e)/(1-sl);gStar=min(100.0*(n-1),max(5.0*(n-1),gStar));}gLast=-1;gK=-sl;Gest=gStar;{vector<int>sk;YV(n,o,pin,S,R,out,in,l,r,1.0/max(1.0,Q+Gest),1,B,n,sk);}}
if(getenv("HISTORIES")){
 YU=1;fbHG=FBHG10;fbHM=4;Yw=YY?FBHBSP0:FBHB10;Yy=0;
 Yc(FI,1,n,n,0,1.3,Gest,[](){return false;});
 exit(0);
}
double t1=elapsed();double s1=take((tuEnd=YZ,Yc(FI,FBCAL,FBD1,FBD2,FBK,1.0,Gest,tuF)));if(s1<0&&gK0){gK0=0;t1=elapsed();s1=take((tuEnd=YZ,Yc(FI,FBCAL,FBD1,FBD2,FBK,1.0,Gest,tuF)));}double tc=max(1e-4,elapsed()-t1);int rounds=FBR;const int SPR=1;if(YY&&SPR>1)rounds=SPR;const double fbHard=min(YZ+.3,Y1-.12);fbKill=Y1-.06;double Yz=1.3;bool Ys=false;{vector<int>so(n);iota(so. begin(),so.end(),0);sort(so. begin(),so.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});const long long csm=eval(so).c;Ys=s1<0||double(B-lastC)<0.5*double(lastC-csm);
if(Ys){const int PW=100;
const double lamEnd=fb0+FBSEC*.45;
double tcA=0;auto probe=[&](double lam){if(fbHave){if(gStar>0&&gLast>=0){gStar=(gK*gStar+gLast)/(1+gK);gLast=-1;}Gest=gStar>0?gStar:fbE.g;}const double tp=elapsed();const double sc=take((tuEnd=YZ,Yc(FI,PW,FBD1,FBD2,FBK,lam,Gest,tuF)));if(sc>=0)tcA=max(tcA,(elapsed()-tp)*FBCAL/(double)PW);return sc;};double bS=s1;int worse=0;double lam=1.0;for(int it=0;it<16&&elapsed()<lamEnd;it++){lam*=1.6;const double sc=probe(lam);if(sc>bS){bS=sc;Yz=lam;worse=0;}else if(sc>=0&&++worse>=(Yz>1?1:2))break;}for(double e:{.5,.25}){const double Y8=Yz;for(double sg:{-1.,1.}){if(elapsed()>lamEnd)break; const double l2=Y8*pow(1.6,sg*e);if(l2<1)continue; const double sc=probe(l2);if(sc>bS){bS=sc;Yz=l2;}}}if(tcA>0)tc=max(tc,tcA);if(rounds<2)rounds=2;}}const double R0F=0.5;for(int rd=0;rd<rounds;rd++){double remain=YZ-elapsed();if(remain<.05)break; const double shr=(rounds==2&&!YY&&!Ys&&rd==0)?2*R0F:1.0;const double Wp=FBCAL*(remain/(rounds-rd))*shr/tc;int Wm=(int)min<double>(FBWMAX,Wp*(rd>0&&!YY?.74:.85));if(Wm<=FBCAL&&rd==0&&!fbCtl)break; Wm=max(Wm,200);if(fbCtl){Y3=Wm;Wm=(int)min<double>(FBWMAX,max(200.0,Wp*3));Ya=elapsed()+remain/(rounds-rd)*shr*.96;}fbWUsed=Wm;if(fbHave){if(gStar>0&&gLast>=0){gStar=(gK*gStar+gLast)/(1+gK);gLast=-1;}Gest=gStar>0?gStar:fbE.g;}if((rd>0||(Yv&&gStar<0))&&!YY){YU=1.0;fbHG=FBHG10;fbHM=4;Yw=FBHB10;}if(YY){Yx=FBHT0;Yw=FBHBSP0;YU=1.0;fbAG=32;}Yy=rd;const double tr0=elapsed();const double sr=take((tuEnd=fbHard,Yc(FI,Wm,FBD1,FBD2,FBK,Yz,Gest,tuF)));if(Ys&&sr<0)Yz*=1.3;if(Ya>0){if(sr>=0&&fbWavg>=4*FBCAL)tc=(elapsed()-tr0)*FBCAL/fbWavg;Ya=0;}else if(Wm>=4*FBCAL)tc=max(tc,(elapsed()-tr0)*FBCAL/(double)Wm);}Yy=7;fbHG=0;fbHM=0;fbSecUsed=elapsed()-fb0;}p=Kq3?Y7:minP;Y4=eval(p);Yk(0,n-1);auto at=[&](int k){return k<0||k>=n?-1:p[k];};vector<double>SF(size_t(n)*n),RF(size_t(n)*n);for(int a=0;a<n;a++)for(int b=0;b<n;b++){SF[size_t(a)*n+b]=S[a][b];RF[size_t(a)*n+b]=R[a][b];}const double*SFp=SF.data();const double*RFp=RF.data();auto s=[&](int a,int b){return a<0||b<0?0.:SFp[a*n+b];};auto rr=[&](int a,int b){return a<0||b<0?0.:RFp[a*n+b];};double finishReserve=3.2;if(n<=22)finishReserve=.65;{vector<int>so(n);iota(so. begin(),so.end(),0);sort(so. begin(),so.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});long double cs=0,cr=0,t=0;for(int k=0;k<n;k++){cs+=t*pin[so[k]];t+=o[so[k]];}t=0;for(int k=n-1;k>=0;k--){cr+=t*pin[so[k]];t+=o[so[k]];}gSpread=double((cr-cs)/(long double)B);double fl=0.0;if(fl>0&&gSpread<0.6&&!YX&&!YW){LAMC=fl;gFlat=1;}}vector<vector<int>>nb2(n),pnb2(n);{double df=1.0;int KK=min(n-1,(16));vector<int>smo(n);iota(smo. begin(),smo.end(),0);sort(smo. begin(),smo.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});vector<int>srk(n);for(int k=0;k<n;k++)srk[smo[k]]=k;int D=df>=1?n:max(4,int(df*n));for(int u=0;u<n;u++){for(int v:Yg[u]){if(v==u)continue; int d=srk[v]-srk[u];if(d<-D||d>D)continue; if(r[v]<l[u]+1)continue; nb2[u]. push_back(v);if((int)nb2[u].size()>=KK)break;}for(int v:Yh[u]){if(v==u)continue; int d=srk[v]-srk[u];if(d<-D||d>D)continue; if(l[v]>r[u]-1)continue; pnb2[u]. push_back(v);if((int)pnb2[u].size()>=KK)break;}if(nb2[u].empty())nb2[u]. push_back(Yg[u][0]==u?Yg[u][1%n]:Yg[u][0]);if(pnb2[u].empty())pnb2[u]. push_back(Yh[u][0]==u?Yh[u][1%n]:Yh[u][0]);}}const bool spFam=YW&&!YX;const int SPNEW=(SPNEW0&&gStrongRow>=SPMINROW0);const int CHP=(4),CHQ=((spFam&&SPNEW)?2:0),CT=(3),CHMAX=(64);vector<char>Yq;if(CHQ){Yq.assign(size_t(n)*n,0);for(int u=0;u<n;u++){int c=0;for(int v:Yg[u]){if(v==u)continue; if(c++>=CT)break; Yq[size_t(u)*n+v]=1;}c=0;for(int v:Yh[u]){if(v==u)continue; if(c++>=CT)break; Yq[size_t(v)*n+u]=1;}}}const int ORP=(4),ORQ=(spFam&&!SPNEW)?0:(3),ORL=max(1,(6)),ORD=max(1,(12)),ORGP=(2),ORGQ=(2),ORK=(5);double epochStart=elapsed(),temp=1;bool mode=!Kq3;const bool spNew=spFam&&SPNEW;if((YX||spNew))finishReserve=.6;double epochLength=((YX||spNew)?max(.8,Y1-finishReserve-elapsed()):.8);const double TRATIO=1e-4;double startTemp=(spNew?3.0:.5);while(true){if((Yo++&511)==0){double t=elapsed();if(t>Y1-min((!Kq3||n<=22)?.65:finishReserve,Y1*((!Kq3||n<=22)?.30:(.8))))break; if(t-epochStart>epochLength||mode!=!Kq3){epochStart=t;p=Kq3?Y7:minP;Y4=eval(p);Yk(0,n-1);mode=!Kq3;}double f=min(1.,(t-epochStart)/epochLength);temp=(mode?.025:startTemp/n)*pow(TRATIO,f);if(Y1-t<.10)temp=0;}{int a=-1,b=-1,c=-1;if(n>=4&&ORQ&&int(rb(U4(ORP)))<ORQ){int len=1+min(int(rb(U4(ORL))),int(rb(U4(ORL))));if(int(rb(U4(ORGP)))>=ORGQ){int d=1+min(int(rb(U4(ORD))),int(rb(U4(ORD))));a=int(rb(U4(n)));b=a+len;c=b+d;if(c>n)continue; if(rb(2)){int t=b;b=a+d;(void)t;}}else{int i=int(rb(U4(n))),x=p[i];int kind=int(rb(4));const auto&nb=(kind<2)?nb2[x]:pnb2[x];int u=nb[int(rb(U4(min(ORK,(int)nb.size()))))];if(u==x)continue; int q=Kq2[u];if(CHQ&&int(rb(U4(CHP)))<CHQ){auto Yf=[&](int st,int lim){int e=st+1;while(e<lim&&e-st<CHMAX&&Yq[size_t(p[e-1])*n+p[e]])e++;return e;};auto bwd=[&](int en,int lim){int b0=en;while(b0>lim&&en-b0+1<CHMAX&&Yq[size_t(p[b0-1])*n+p[b0]])b0--;return b0;};if(kind==0){if(q>i){if(q==i+1)continue; a=i+1;b=q;c=Yf(q,n);}else{a=q;b=Yf(q,i);c=i+1;}}else if(kind==1){if(q>i){if(q==i+1)continue; a=bwd(i,0);b=i+1;c=q;}else{a=q;b=bwd(i,q+1);c=i+1;}}else if(kind==2){if(q<i){if(q==i-1)continue; a=bwd(q,0);b=q+1;c=i;}else{a=i;b=bwd(q,i+1);c=q+1;}}else{if(q<i){if(q==i-1)continue; a=q+1;b=i;c=Yf(i,n);}else{a=i;b=Yf(i,q);c=q+1;}}}else if(kind==0){if(q>i){if(q==i+1)continue; a=i+1;b=q;c=min(n,q+len);}else{a=q;b=min(i,q+len);c=i+1;}}else if(kind==1){if(q>i){if(q==i+1)continue; a=max(0,i-len+1);b=i+1;c=q;}else{a=q;b=max(q+1,i-len+1);c=i+1;}}else if(kind==2){if(q<i){if(q==i-1)continue; a=max(0,q-len+1);b=q+1;c=i;}else{a=i;b=max(i+1,q-len+1);c=q+1;}}else{if(q<i){if(q==i-1)continue; a=q+1;b=i;c=min(n,i+len);}else{a=i;b=min(q,i+len);c=q+1;}}if(!(a<b&&b<c))continue;}}else if(n>=4&&int(rb(U4(8)))==0){a=int(rb(U4((n-2))));b=min(n-1,a+2+int(int(rb(U4(min(12,n-2))))));c=b+1+int(rb(U4((n-b))));if(int(rb(U4(2)))){c=2+int(rb(U4((n-1))));b=max(1,c-2-int(int(rb(U4(min(12,c-1))))));a=int(rb(U4(b)));}}if(a>=0){ll oa=YS[b]-YS[a],pa=YR[b]-YR[a],ob=YS[c]-YS[b],pb=YR[c]-YR[b];Eval Y5=Y4;Y5.c+=ob*pa-oa*pb;if(Kq3&&Y5.c>Bsoft)continue; int x=at(a-1),af=at(a),al=at(b-1),bf=at(b),bl=at(c-1),y=at(c);Y5.g+=s(x,bf)+s(bl,af)+s(al,y)-s(x,af)-s(al,bf)-s(bl,y);Y5.e+=rr(x,bf)+rr(bl,af)+rr(al,y)-rr(x,af)-rr(al,bf)-rr(bl,y);double Yj=obj(Y5,!Kq3)-obj(Y4,!Kq3);if(!(Yj>=0||(temp>0&&unif()<exp(Yj/temp))))continue; bool ok=true;if(!unconstrained){for(int k=a;k<b;k++){int u=p[k],dest=k+c-b;if(dest<l[u]||dest>r[u]){ok=false;break;}}if(ok)for(int k=b;k<c;k++){int u=p[k],dest=k-(b-a);if(dest<l[u]||dest>r[u]){ok=false;break;}}if(ok&&m){if(b-a<=c-b){for(int k=a;k<b&&ok;k++)for(int v:out[p[k]])if(Kq2[v]>=b&&Kq2[v]<c){ok=false;break;}}else{for(int k=b;k<c&&ok;k++)for(int v:in[p[k]])if(Kq2[v]>=a&&Kq2[v]<b){ok=false;break;}}}}if(!ok)continue; Yp++;rotate(p. begin()+a,p. begin()+b,p. begin()+c);Y4=Y5;Yk(a,c-1);Yl++;Ym();continue;}}int i=int(rb(U4(n))),j=int(rb(U4(n)));if(i==j)continue; if(rb(2)==0){int a=p[i],lo=l[a],hi=r[a];for(int u:in[a])lo=max(lo,Kq2[u]+1);for(int v:out[a])hi=min(hi,Kq2[v]-1);if(lo>hi)continue; j=lo+int(rb(hi-lo+1));if(i==j)continue;}if(int(rb(U4(3)))==0){j=clamp(i+int(int(rb(U4(21))))-10,0,n-1);if(i==j)continue;}if(int(rb(U4(GP)))<GQ){int anchor=int(rb(U4(n)));bool predMove=GPRED&&int(rb(2));const auto&nb=predMove?Yh[p[anchor]]:Yg[p[anchor]];int u=-1;if(GD>0){for(int t=0;t<GT;t++){int c=nb[int(rb(U4(min(GK,n-1))))];int d=Kq2[c]-anchor;if(d<=GD&&d>=-GD){u=c;break;}}}if(u<0)u=nb[int(rb(U4(min(12,n-1))))];i=Kq2[u];if(predMove)j=anchor-(i<anchor);else j=anchor+(i>anchor);if(j>=n||j<0||i==j)continue;}bool swapMove=int(rb(U4(4)))==0;int a=p[i],b=p[j];if(j<l[a]||j>r[a])continue; Eval Y5=Y4;bool ok=true;ll so=0,sp=0;if(!swapMove){if(m){if(i<j){for(int v:out[a])if(Kq2[v]<=j){ok=false;break;}}else{for(int u:in[a])if(Kq2[u]>=j){ok=false;break;}}if(!ok)continue;}if(i<j){if(unconstrained||fastLegal){if(fastLegal&&TL[j+1]-TL[i+1]){continue;}so=YS[j+1]-YS[i+1];sp=YR[j+1]-YR[i+1];}else for(int k=i+1;k<=j;k++){int u=p[k];if(l[u]>k-1||Yr[a][u]){ok=false;break;}so+=o[u];sp+=pin[u];}Y5.c+=pin[a]*so-o[a]*sp;}else{if(unconstrained||fastLegal){if(fastLegal&&TR[i]-TR[j]){continue;}so=YS[i]-YS[j];sp=YR[i]-YR[j];}else for(int k=j;k<i;k++){int u=p[k];if(r[u]<k+1||Yr[u][a]){ok=false;break;}so+=o[u];sp+=pin[u];}Y5.c+=o[a]*sp-pin[a]*so;}if(!ok)continue; int pre=at(i-1),post=at(i+1),left=i<j?at(j):at(j-1),right=i<j?at(j+1):at(j);Y5.g+=-s(pre,a)-s(a,post)+s(pre,post)-s(left,right)+s(left,a)+s(a,right);Y5.e+=-rr(pre,a)-rr(a,post)+rr(pre,post)-rr(left,right)+rr(left,a)+rr(a,right);}else{if(i>j){std::swap(i,j);std::swap(a,b);}if(i<l[b]||i>r[b]||j<l[a]||j>r[a]||Yr[a][b])continue; if(m){for(int v:out[a])if(Kq2[v]<=j){ok=false;break;}for(int u:in[b])if(Kq2[u]>=i){ok=false;break;}if(!ok)continue;}if(unconstrained||fastLegal){so=YS[j]-YS[i+1];sp=YR[j]-YR[i+1];}else for(int k=i+1;k<j;k++){int u=p[k];if(Yr[a][u]||Yr[u][b]){ok=false;break;}so+=o[u];sp+=pin[u];}if(!ok)continue; Y5.c+=(o[b]-o[a])*sp+(pin[a]-pin[b])*so+o[b]*pin[a]-o[a]*pin[b];array<int,4>ks={i-1,i,j-1,j};sort(ks. begin(),ks.end());auto newAt=[&](int k){return k==i?b:k==j?a:at(k);};int YO=-2;for(int k:ks){if(k==YO||k<0||k>=n-1)continue; YO=k;Y5.g+=s(newAt(k),newAt(k+1))-s(at(k),at(k+1));Y5.e+=rr(newAt(k),newAt(k+1))-rr(at(k),at(k+1));}}Yp++;if(Kq3&&Y5.c>Bsoft)continue; double Yj=obj(Y5,!Kq3)-obj(Y4,!Kq3);if(Yj>=0||(temp>0&&unif()<exp(Yj/temp))){if(swapMove)std::swap(p[i],p[j]);else if(i<j)rotate(p. begin()+i,p. begin()+i+1,p. begin()+j+1);else rotate(p. begin()+j,p. begin()+i,p. begin()+i+1);Y4=Y5;Yk(min(i,j),max(i,j));Yl++;Ym();}}if(fbHave&&(!Kq3||YJ(fbE)>YJ(YL)+1e-12)){Y7=fbBest;YL=fbE;Kq3=true;p=Y7;Y4=YL;Yk(0,n-1);}if(Kq3&&n>22){struct BeamState{array<int,500>YM;Eval e;uint64_t hash;};struct Proposal{int YP,j,len;Eval e;double merit;uint64_t hash,key;};vector<array<uint64_t,8>>predecessorBits(n),successorBits(n);for(int a=0;a<n;a++){for(int u:in[a])predecessorBits[a][u/64]|=1ULL<<(u%64);for(int u:out[a])successorBits[a][u/64]|=1ULL<<(u%64);}array<uint64_t,500>nodeHash;uint64_t h=0x243f6a8885a308d3ULL;for(int u=0;u<n;u++){h^=h<<7;h^=h>>9;h^=h<<8;nodeHash[u]=h;}const uint64_t Y8=0x9e3779b97f4a7c15ULL;uint64_t invBase=Y8;for(int i=0;i<6;i++)invBase*=2-Y8*invBase;array<uint64_t,501>power;power[0]=1;for(int i=1;i<=n;i++)power[i]=power[i-1]*Y8;double deadline=Y1-min(.12,Y1*.08);int pass=0;int exchangeRange=32;exchangeRange=clamp(exchangeRange,0,128);if(YW)exchangeRange=0;vector<int>proposalIndex;vector<uint64_t>proposalKey;vector<BeamState>beam,next;vector<Proposal>Yi;while(elapsed()<deadline){bool Kq1=pass++%2;beamPasses++;const double beamLam=YW?min(LAMC,(1.0)):YX?LAMC:(elapsed()>Y1-(1.0))?min(LAMC,(1.0)):LAMC;int width=256;int horizon=12+(pass%3)*6;int maxBlock=3;width=clamp(width,1,1024);horizon=clamp(horizon,1,64);maxBlock=clamp(maxBlock,1,4);int tableSize=1;while(tableSize<2*width*(horizon*maxBlock+2*exchangeRange))tableSize*=2;proposalIndex.resize(tableSize);proposalKey.resize(tableSize);BeamState initialState{};copy(Y7. begin(),Y7.end(),initialState.YM. begin());initialState.e=eval(Y7);for(int d=0;d<n;d++)initialState.hash+=nodeHash[Y7[Kq1?n-1-d:d]]*power[d];beam.assign(1,initialState);double Y6=1./max(1.,Q+initialState.e.g);for(int step=0;step<n&&elapsed()<deadline;step++){fill(proposalIndex. begin(),proposalIndex.end(),-1);int k=Kq1?n-1-step:step;Yi.clear();for(int YP=0;YP<int(beam.size());YP++){const auto&state=beam[YP];const auto&YM=state.YM;auto node=[&](int t){return t<0||t>=n?-1:YM[t];};ll so=0,sp=0;array<uint64_t,8>crossedBits{};uint64_t prefixHash=0;int crossingSlack=n;for(int dist=0;dist<horizon;dist++){int j=k+(Kq1?-dist:dist);if(j<0||j>=n)break; int a=YM[j];if(dist){int t=j+(Kq1?1:-1),crossed=YM[t];so+=o[crossed];sp+=pin[crossed];crossingSlack=min(crossingSlack,Kq1?t-l[crossed]:r[crossed]-t);if(crossingSlack<1)break; crossedBits[crossed/64]|=1ULL<<(crossed%64);prefixHash+=nodeHash[crossed]*power[dist-1];}ll blockO=0,blockP=0;uint64_t selectedHash=0,extrasHash=0;for(int len=1;len<=(dist?maxBlock:1);len++){int t=j+(Kq1?1-len:len-1),YT=k+(Kq1?1-len:len-1);if(t<0||t>=n||len>crossingSlack)break; int u=YM[t];if(YT<l[u]||YT>r[u])break; bool ok=true;if(m){const auto&bits=Kq1?successorBits[u]:predecessorBits[u];for(int word=0;word<(n+63)/64;word++)if(bits[word]&crossedBits[word]){ok=false;break;}}if(!ok)break; blockO+=o[u];blockP+=pin[u];selectedHash+=nodeHash[u]*power[dist+len-1];if(len>1)extrasHash+=nodeHash[u]*power[len-2];Eval z=state.e;if(dist){z.c+=(Kq1?1:-1)*(blockP*so-blockO*sp);if(z.c>B)continue; int lo=Kq1?j-len+1:k,cut=Kq1?j+1:j,hi=Kq1?k+1:j+len;int pre=node(lo-1),af=node(lo),al=node(cut-1),bf=node(cut),bl=node(hi-1),post=node(hi);z.g+=s(pre,bf)+s(bl,af)+s(al,post)-s(pre,af)-s(al,bf)-s(bl,post);z.e+=rr(pre,bf)+rr(bl,af)+rr(al,post)-rr(pre,af)-rr(al,bf)-rr(bl,post);}uint64_t hash=extrasHash+power[len-1]*prefixHash+(state.hash-prefixHash-selectedHash)*invBase;uint64_t key=hash^(nodeHash[a]*Y8);double merit=Y6*z.g-LAMR*.002*z.e-beamLam*double(z.c)/B;int bucket=int((key^(key>>32))&uint64_t(tableSize-1));while(proposalIndex[bucket]>=0&&proposalKey[bucket]!=key)bucket=(bucket+1)&(tableSize-1);int index=proposalIndex[bucket];if(index<0){proposalIndex[bucket]=int(Yi.size());proposalKey[bucket]=key;Yi. push_back({YP,j,len,z,merit,hash,key});}else if(merit>Yi[index].merit)Yi[index]={YP,j,len,z,merit,hash,key};Yo++;Yp++;beamTrials++;}}ll crossedO=0,crossedP=0;array<uint64_t,8>crossed{};int range=exchangeRange;for(int dist=1;dist<range&&step+dist<n;dist++){int before=k+(Kq1?1-dist:dist-1),bnode=YM[before];crossedO+=o[bnode];crossedP+=pin[bnode];crossed[bnode/64]|=1ULL<<(bnode%64);int j=k+(Kq1?-dist:dist);ll of=0,pf=0,oa=0,pa=0;uint64_t change=0;array<uint64_t,8>frontBits{},chosenBits{};for(int length=1;length<=2&&length<=dist&&step+dist+length<=n;length++){int offset=length-1,fp=k+(Kq1?-offset:offset),ap=j+(Kq1?-offset:offset);int f=YM[fp],a=YM[ap];of+=o[f];pf+=pin[f];oa+=o[a];pa+=pin[a];frontBits[f/64]|=1ULL<<(f%64);chosenBits[a/64]|=1ULL<<(a%64);change+=(nodeHash[a]-nodeHash[f])*(power[offset]-power[dist+offset]);bool ok=true;for(int t=0;t<length;t++){int x=k+(Kq1?-t:t),y=j+(Kq1?-t:t),u=YM[x],v=YM[y];if(y<l[u]||y>r[u]||x<l[v]||x>r[v]){ok=false;break;}if(m){const auto&reqChosen=Kq1?successorBits[v]:predecessorBits[v];const auto&reqFront=Kq1?predecessorBits[u]:successorBits[u];for(int w=0;w<(n+63)/64;w++){if((reqChosen[w]&crossed[w])||(reqFront[w]&((crossed[w]&~frontBits[w])|chosenBits[w]))){ok=false;break;}}}}if(!ok)continue; ll middleO=crossedO-of,middleP=crossedP-pf;ll oleft=Kq1?oa:of,pleft=Kq1?pa:pf;ll oright=Kq1?of:oa,pright=Kq1?pf:pa;Eval z=state.e;z.c+=(oright-oleft)*middleP+(pleft-pright)*middleO+oright*pleft-oleft*pright;if(z.c>B)continue; int lo=Kq1?j-length+1:k,hi=Kq1?k-length+1:j;auto newNode=[&](int t){return t>=lo&&t<lo+length?node(t+hi-lo):t>=hi&&t<hi+length?node(t-hi+lo):node(t);};int indices[4]={lo-1,lo+length-1,hi-1,hi+length-1},previous=-2;for(int t:indices){if(t==previous||t<0||t>=n-1)continue; previous=t;z.g+=s(newNode(t),newNode(t+1))-s(node(t),node(t+1));z.e+=rr(newNode(t),newNode(t+1))-rr(node(t),node(t+1));}uint64_t hash=(state.hash+change-nodeHash[YM[j]])*invBase;uint64_t key=hash^(nodeHash[YM[j]]*Y8);double merit=Y6*z.g-LAMR*.002*z.e-beamLam*double(z.c)/B;int bucket=int((key^(key>>32))&uint64_t(tableSize-1));while(proposalIndex[bucket]>=0&&proposalKey[bucket]!=key)bucket=(bucket+1)&(tableSize-1);int index=proposalIndex[bucket];if(index<0){proposalIndex[bucket]=int(Yi.size());proposalKey[bucket]=key;Yi. push_back({YP,j,-length,z,merit,hash,key});}else if(merit>Yi[index].merit)Yi[index]={YP,j,-length,z,merit,hash,key};Yo++;Yp++;beamTrials++;}}}int keep=min(width,int(Yi.size()));partial_sort(Yi. begin(),Yi. begin()+keep,Yi.end(),[](const Proposal&a,const Proposal&b){return a.merit!=b.merit?a.merit>b.merit:a.key<b.key;});next.clear();next.reserve(keep);for(int choice=0;choice<keep;choice++){const auto&proposal=Yi[choice];BeamState state=beam[proposal.YP];int j=proposal.j,len=proposal.len;if(len<0){for(int t=0;t<-len;t++)swap(state.YM[k+(Kq1?-t:t)],state.YM[j+(Kq1?-t:t)]);}else if(j>k)rotate(state.YM. begin()+k,state.YM. begin()+j,state.YM. begin()+j+len);if(len>0&&j<k)rotate(state.YM. begin()+j-len+1,state.YM. begin()+j+1,state.YM. begin()+k+1);state.e=proposal.e;state.hash=proposal.hash;if(YJ(state.e)>YJ(YL)+1e-12){p.assign(state.YM. begin(),state.YM. begin()+n);Y4=state.e;Yl++;beamGains++;Ym();}next. push_back(state);}if(next.empty())break; beam.swap(next);}}}p=Kq3?Y7:minP;Y4=eval(p);Yk(0,n-1);while(n>=4&&elapsed()<Y1-min(.035,Y1*.04)){int k=min(n,10+int(int(rb(U4(3))))),first=int(rb(U4((n-k+1)))),count=1<<k;vector<int>nodes(p. begin()+first,p. begin()+first+k),maskPred(k),sums(count);for(int u=0;u<k;u++)for(int v=0;v<k;v++)if(Yr[nodes[v]][nodes[u]])maskPred[u]|=1<<v;for(int Y0=1;Y0<count;Y0++){int bit=Y0&-Y0;sums[Y0]=sums[Y0^bit]+o[nodes[__builtin_ctz(unsigned(bit))]];}const double NEG=-1e100;vector<double>dp(count*k,NEG);vector<signed char>YP(count*k,-1);double weight=Kq3?1./max(1.,Q+Y4.g):0.;int left=at(first-1),right=at(first+k);ll tokens=L+YS[first];auto reward=[&](int u,int v){return weight*s(u,v)-(Kq3?.002*rr(u,v):0.);};for(int u=0;u<k;u++)if(!maskPred[u]&&l[nodes[u]]<=first&&first<=r[nodes[u]])dp[(1<<u)*k+u]=reward(left,nodes[u])-double(pin[nodes[u]]*tokens+pout[nodes[u]]*o[nodes[u]])/B;for(int Y0=1;Y0<count;Y0++){int place=first+__builtin_popcount(unsigned(Y0));for(int u=0;u<k;u++)if(dp[Y0*k+u]>NEG/2){for(unsigned rem=(count-1)^Y0;rem;rem&=rem-1){int v=__builtin_ctz(rem),id=nodes[v];if((maskPred[v]&Y0)!=maskPred[v]||place<l[id]||place>r[id])continue; int index=(Y0|(1<<v))*k+v;double val=dp[Y0*k+u]+reward(nodes[u],id)-double(pin[id]*(tokens+sums[Y0])+pout[id]*o[id])/B;if(val>dp[index]){dp[index]=val;YP[index]=u;}}}}int YO=-1;double value=NEG;for(int u=0;u<k;u++){double v=dp[(count-1)*k+u]+reward(nodes[u],right);if(v>value){value=v;YO=u;}}if(YO<0)continue; vector<int>candidate=p;int Y0=count-1;for(int place=first+k-1;place>=first;place--){candidate[place]=nodes[YO];int next=YP[Y0*k+YO];Y0^=1<<YO;YO=next;}Eval z=eval(candidate);Yo++;Yp++;if((!Kq3||z.c<=B)&&obj(z,!Kq3)>obj(Y4,!Kq3)+1e-12){p=candidate;Y4=z;Yk(first,first+k-1);Yl++;Ym();}}p=Kq3?Y7:minP;Y4=eval(p);Yk(0,n-1);bool changed=true;while(changed&&elapsed()<Y1){changed=false;for(int i=0;i<n;i++){if((i&7)==0&&elapsed()>Y1)break; int a=p[i],YT=i;Eval chosen=Y4;double chosenObj=obj(Y4,!Kq3);for(int dir:{-1,1}){ll so=0,sp=0;for(int j=i+dir;j>=0&&j<n;j+=dir){int u=p[j];if(j<l[a]||j>r[a])break; if(dir==1?(l[u]>j-1||Yr[a][u]):(r[u]<j+1||Yr[u][a]))break; so+=o[u];sp+=pin[u];Eval z=Y4;z.c+=(dir==1?1:-1)*(pin[a]*so-o[a]*sp);if(Kq3&&z.c>B)continue; int pre=at(i-1),post=at(i+1),left=dir==1?at(j):at(j-1),right=dir==1?at(j+1):at(j);z.g+=-s(pre,a)-s(a,post)+s(pre,post)-s(left,right)+s(left,a)+s(a,right);z.e+=-rr(pre,a)-rr(a,post)+rr(pre,post)-rr(left,right)+rr(left,a)+rr(a,right);Yo++;Yp++;double v=obj(z,!Kq3);if(v>chosenObj+1e-12){chosenObj=v;chosen=z;YT=j;}}}if(YT!=i){int j=YT;if(i<j)rotate(p. begin()+i,p. begin()+i+1,p. begin()+j+1);else rotate(p. begin()+j,p. begin()+i,p. begin()+i+1);Y4=chosen;Yk(min(i,j),max(i,j));Yl++;changed=true;Ym();}}}}if(!Kq3){Y7=minP;YL=eval(Y7);}else YL=eval(Y7);vector<int>pos(n);for(int k=0;k<n;k++)pos[Y7[k]]=k;bool valid=YL.c<=B;for(int u=0;u<n;u++){valid&=l[u]<=pos[u]&&pos[u]<=r[u];for(int v:out[u])valid&=pos[u]<pos[v];}for(int k=0;k<n;k++)cout<<Y7[k]+1<<(k+1==n?'\n':' ');cerr<<"{\"valid\":"<<(valid?"true":"false")<<",\"score\":"<<YJ(YL)<<"}\n";return 0;}
