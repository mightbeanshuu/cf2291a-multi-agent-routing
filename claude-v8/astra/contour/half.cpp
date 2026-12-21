// Slot posterior beam with finite link memory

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
#define Xf for(int
#define Xv vector
#define Xd double
#define Xz (size_t)
#define Xk continue;
#define Xc const
#define Xr return
#define Xu uint64_t
#define Xa __restrict
#define Xl long long
#define Xb begin
#define Xp push_back
#define Xg float
#define Xq break;
#define Xs static
#define Xy uint8_t
#define Xt size_t
#define Xw auto
#define Xo bool
#define Xe elapsed
#define FBKMIN 8
Xs Xd fbKill=1e9;Xs Xd Ya=0,fbWavg=0;Xs int Y3=0,fbCtl=1;Xs std::function<Xd()>Yb;Xs std::Xv<Xg>gARC;Xs Xd gASR=0;Xs int gASM=0,Yy=7;Xs std::Xv<std::Xv<Xg>> DL,DR,DP;
Xs std::Xv<Xg> YA,rankP;Xs std::Xv<int>YV(int n,Xc std::Xv<Xl>&o,Xc std::Xv<Xl>&pin,Xc std::Xv<std::Xv<Xd>>&S,Xc std::Xv<std::Xv<Xd>>&R,Xc std::Xv<std::Xv<int>>&out,Xc std::Xv<std::Xv<int>>&in,Xc std::Xv<int>&l,Xc std::Xv<int>&r,Xd Y6,Xd kap,Xl B,int band,std::Xv<int>&srk){using namespace std;Xv<int>so(n);iota(so. Xb(),so.end(),0);sort(so. Xb(),so.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];Xr x!=y?x<y:a<b;});srk.assign(n,0);Xf k=0;k<n;k++)srk[so[k]]=k;Xw reg=[&](int x,int y)->Xd{Xr max(0.0,(Xd)pin[so[x]]*o[so[y]]-(Xd)o[so[x]]*pin[so[y]]);};Xc int N1=n+1,WD=(n+63)>>6;Xv<Xd>C(Xz N1*N1,0);Xc Xd BIG=10;Xv<Xu>rc(Xz n*WD,0);{Xv<int>dg(n),tp;Xf i=0;i<n;i++){dg[i]=in[i].size();if(!dg[i])tp. Xp(i);}for(Xt t=0;t<tp.size();t++)Xf v:out[tp[t]])if(!--dg[v])tp. Xp(v);Xf t=(int)tp.size()-1;t>=0;t--){int u=tp[t];Xf v:out[u]){rc[Xz u*WD+(v>>6)]|=1ULL<<(v&63);Xf w=0;w<WD;w++)rc[Xz u*WD+w]|=rc[Xz v*WD+w];}}}Xw rch=[&](int a,int b){Xr(rc[Xz a*WD+(b>>6)]>>(b&63))&1;};Xo YG=n>=180&&gStar<0;
Xc Xd mix=gK0?.55:1.;
Xd temp=(gK0?14.:8.)*(gK0?1.2:1.);
Xd wid=1,eff=gK0?(.75):0,tempC=(.6)*13,update=(.45);
if(eff>0)temp*=(1.3);
YA.assign(n*n,0);
if(YG){
Xv<Xv<Xg>> YF(n,Xv<Xg>(n)),YC=YF;
Xv<Xg> YE(n,1),YD(n,1);
Xf i=0;i<n;i++){
int a=so[i];
Xd d=wid*(gK0?.131:.079)*n;
Xf k=l[a];k<=r[a];k++){
Xd z=(k-i)/d;
YC[a][k]=exp(-min(36.,.5*z*z*(o[a]+5*pin[a])/50000.));
}
}
Xw initp=YC;
Xv<Xd>mtO(n),mtP(n),dis(n);
Xf k=0;k<n;k++){mtO[k]=o[so[k]];mtP[k]=pin[so[k]];}
Xw refreshP=[&](){
Xf i=0;i<n;i++){
int a=so[i];
Xd mn=1e99,d=0;
Xf k=0;k<n;k++){
Xd q=(mtO[k]*pin[a]-mtP[k]*o[a])/(Y6*B*tempC);
dis[k]=d+.5*q;d+=q;
if(l[a]<=k&&k<=r[a])mn=min(mn,dis[k]);
}
Xf k=l[a];k<=r[a];k++)YC[a][k]=exp(max(-36.,log(initp[a][k])*(1-eff)-eff*(dis[k]-mn)));
}
};
if(eff>0)refreshP();
int ne=0;
for(Xw& row:out)ne+=row.size();
Xv<Xv<Xg>> YH(2*ne,Xv<Xg>(n,1));
Xf it=0;it<6;it++){
YF=YC;
fill(YE.Xb(),YE.end(),0);
int e=0;
Xf a=0;a<n;a++)Xf b:out[a]){
Xf k=0;k<n;k++){
YF[a][k]*=YH[e][k];
YF[b][k]*=YH[e+1][k];
}
e+=2;
}
for(Xw& row:YF){
Xd z=0;
Xf k=0;k<n;k++)z+=(row[k]*=YD[k]);
Xg inv=1./max(1e-28,z);
Xf k=0;k<n;k++)YE[k]+=(row[k]*=inv);
}
Xf k=0;k<n;k++){
YD[k]/=sqrt(.05f+.95f*YE[k]);
if(eff>0&&update>0){
Xd a=0,b=0;
Xf i=0;i<n;i++){a+=YF[i][k]*o[i];b+=YF[i][k]*pin[i];}
Xd f=update*min(1.,Xd(YE[k]));
mtO[k]+=f*(a/max(.00001f,YE[k])-mtO[k]);mtP[k]+=f*(b/max(.00001f,YE[k])-mtP[k]);
}
}
if(eff>0&&update>0)refreshP();
e=0;
Xv<Xg> old(n);
Xf a=0;a<n;a++)Xf b:out[a]){
old=YH[e+1];
Xw send=[&](int i,int j,int k,int step){
Xg z=.0001f;
for(;k>=0&&k<n;k+=step){
YH[j][k]=z;
z+=YF[i][k]/(j==e?old[k]:YH[e][k]);
}
z=1/z;
for(Xg &p:YH[j])p=max(.0001f,p*z);
};
send(a,e+1,0,1);
send(b,e,n-1,-1);
e+=2;
}
}
Xw leftD=YF,rightD=YF;
struct Link{int a,b;Xg w;};
Xv<Link> links;
Xd ht=(gK0?8.5:6.);
Xf a=0;a<n;a++)Xf b=0;b<n;b++)if(a!=b&&!rch(b,a)&&l[a]<r[b]&&l[b]<=r[a]+1){
Xd x=S[a][b]-.002*R[a][b]/Y6;
if(x>100-5.5*ht)links.Xp({a,b,(Xg)exp((x-100)/ht)});
}
Xg wt=.72;
Xf it=0;it<3;it++){
Xv<Xv<Xg>> ld(n,Xv<Xg>(n,.00035f)),rd=ld;
for(Link z:links){
int a=z.a,b=z.b;
int hi=min(r[a],r[b]-1);
Xf k=max(l[a],l[b]-1);k<=hi;k++){
ld[b][k+1]+=leftD[a][k]*z.w;
rd[a][k]+=rightD[b][k+1]*z.w;
}
}
Xw norm=[&](Xw &m,Xw &buf){
Xf i=0;i<n;i++){
Xd d=0;
Xf t=0;t<n;t++)d+=(buf[i][t]*=YF[i][t]);
Xg a=wt/max(1e-24,d);
Xf t=0;t<n;t++)m[i][t]=(1-wt)*YF[i][t]+a*buf[i][t];
}
};
norm(leftD,ld);norm(rightD,rd);
}
rankP.resize(n);
Xd beta=(gK0?.55:1.);
Xd path=(0);
Xf i=0;i<n;i++){
Xd m=0,p=0,d=0;
Xf k=0;k<n;k++){Xd q=YF[i][k]*(1-path)+path*(leftD[i][k]+rightD[i][k])*.5;m+=q*k;d+=q;}
rankP[i]=(1-beta)*srk[i]+beta*(d>1e-6?m/d:srk[i]);
}
DP=YF;
for(Xw& row:leftD)for(Xg &p:row)p=sqrt(p);
for(Xw& row:rightD)for(Xg &p:row)p=sqrt(p);
Xf a=0;a<n;a++)Xf b=0;b<n;b++){
int lo=max(l[a],l[b]-1),hi=min(r[a],r[b]-1);
Xd mass=0;
Xf k=lo;k<=hi;k++)mass+=leftD[a][k]*rightD[b][k+1];
YA[a*n+b]=min(50.,-temp*log(min(1.,mass+1e-8)));
}
DL.swap(leftD);DR.swap(rightD);
}
Xf i=0;i<n;i++)Xf j=0;j<n;j++){Xc int a=so[i],b=so[j];Xd c=BIG;if(i!=j&&abs(i-j)<=band){Xo ok=!rch(b,a)&&l[b]-1<=r[a]&&l[a]+1<=r[b];if(ok&&rch(a,b)){Xf v:out[a])if(v!=b&&rch(v,b)){ok=false;Xq}}if(ok){Xd sc=0;if(YG&&mix==1){}else if(i<j){Xf k=i+1;k<j;k++)sc+=min(reg(i,k),reg(k,j));}else{sc=reg(j,i);Xf k=j+1;k<i;k++)sc+=min(reg(j,k),reg(k,i));}c=-(Y6*S[a][b]-.002*R[a][b]-(YG?(1-mix)*kap*sc/(Xd)B+mix*Y6*YA[a*n+b]:kap*sc/(Xd)B));}}C[Xz a*N1+b]=c;}C[Xz n*N1+n]=BIG;Xv<Xd>u(N1+1,0),v(N1+1,0);Xv<int>pp(N1+1,0),way(N1+1,0);Xf i=1;i<=N1;i++){pp[0]=i;int j0=0;Xv<Xd>mv(N1+1,1e18);Xv<char>us(N1+1,0);do{us[j0]=1;int i0=pp[j0],j1=0;Xd d=1e18;Xc Xd*cr=C.data()+Xz(i0-1)*N1;Xf j=1;j<=N1;j++)if(!us[j]){Xd cu=cr[j-1]-u[i0]-v[j];if(cu<mv[j]){mv[j]=cu;way[j]=j0;}if(mv[j]<d){d=mv[j];j1=j;}}Xf j=0;j<=N1;j++)if(us[j]){u[pp[j]]+=d;v[j]-=d;}else mv[j]-=d;j0=j1;}while(pp[j0]!=0);do{int j1=way[j0];pp[j0]=pp[j1];j0=j1;}while(j0);}Xv<int>succ(N1);Xf j=1;j<=N1;j++)succ[pp[j]-1]=j-1;gARC.assign(Xz n*n,0);Xf a=0;a<n;a++)Xf b=0;b<n;b++)gARC[Xz a*n+b]=(Xg)max(0.0,C[Xz a*N1+b]-u[a+1]-v[b+1]);Xr succ;}struct FBQ{int YP,t;};Xs inline FBQ fbQ(U4 v){Xr FBQ{(int)(v>>9),(int)(v&511)};}
#define FBGP Xc Xu*Xa pl,int YK,Xc int WD,Xc Xl*Xa oR,Xc Xl*Xa pR,Xc Xu*Xa em,Xc Xu*Xa fm,Xc Xl*Xa cO2,Xc Xl*Xa cP2,Xc Xl*Xa OP,Xc int*Xa pS,Xc Xy*Xa pW,Xc Xu*Xa pM,Xc Xg*Xa wrow,Xc short*Xa aG,Xc Xd Y8,Xc Xd Hb,Xc Xd invB,Xc Xd ht,Xc Xl room,Xc int D2,Xc int pi,Xg*Xa PM,U4*Xa PP,Xl*Xa PR,Xt np,Xl*cf
template<int F> Xs Xt Yd(FBGP){
Xl aO=0,aP=0;int cnt=0,Kq3=0,w=YK>>6;
#define FBEMIT {Xo ok=true;if((F&2)&&!(F&8))ok=(fm[t>>6]>>(t&63))&1;if((F&4)&&ok){Xf j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;Xq}}if(ok){Kq3++;if(reg<=room){PM[np]=Y8+(Xd)wrow[t]+fee[t]-invB*(Xd)reg+((F&1)?Hb-ht*(Xd)aG[t]:0.0);PR[np]=reg;PP[np++]=(U4)pi<<9|t;}}}
if(F&8){int p=YK;Xf ww=w;ww<WD;ww++){Xu eb=~pl[ww]&em[ww]&fm[ww];if(ww==w)eb&=~0ULL<<(YK&63);while(eb){Xc int t=(ww<<6)+__builtin_ctzll(eb);eb&=eb-1;aO+=cO2[t]-cO2[p];aP+=cP2[t]-cP2[p];cnt+=t-p;Xf v=p>>6;v<=(t-1)>>6&&p<t;v++){Xu x=pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;while(x){Xc int y=(v<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}if(cnt>=D2&&Kq3>=FBKMIN)goto done;{Xc Xl reg=oR[t]*aP-pR[t]*aO;FBEMIT}aO+=oR[t];aP+=pR[t];cnt++;p=t+1;}}}else{Xu bits=~pl[w]&(~0ULL<<(YK&63));while(true){while(!bits){if(++w>=WD)goto done;bits=~pl[w];}Xc int t=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;Xc Xl o=OP[2*t],q=OP[2*t+1],reg=o*aP-q*aO;FBEMIT aO+=o;aP+=q;cnt++;if(cnt>=D2&&Kq3>=FBKMIN)Xq}}
#undef FBEMIT
done:cf[0]+=cnt;cf[1]+=Kq3;Xr np;}
template<int G> Xs Xt fbGW(FBGP){Xc int F=G|gF;Xl dO=0,dP=0;int cnt=0,found=0;Xc U4 ph=(U4)pi<<9;Xc Xl cOm=cO2[YK],cPm=cP2[YK];Xu mlo=~0ULL<<(YK&63);Xf ww=YK>>6;ww<WD;ww++){Xu un=~pl[ww]&mlo,plc=pl[ww]&mlo,el=un,bm=0;mlo=~0ULL;Xc int pc=__builtin_popcountll(un);if(F&8)el&=em[ww]&fm[ww];else if(F&2)el&=fm[ww];Xc Xu e0=el;if(cnt>=gK0)el&=gTM[ww];else if(cnt+pc>gK0){Xu u=un;Xf i=gK0-cnt;i>0;i--)u&=u-1;Xc Xu l=(u&(0-u))-1;el=(el&l)|(el&~l&gTM[ww]);}if(cnt>=D2)bm=~0ULL,el=e0;else if(cnt+pc>=D2){Xu u=un;Xf i=D2-cnt;i>0;i--)u&=u-1;if(u){Xc Xu l=(u&(0-u))-1;el=(el&l)|(e0&~l);bm=~l;}}while(el){Xc int b=__builtin_ctzll(el);if((bm>>b&1)&&found>=FBKMIN)Xr np;el&=el-1;for(Xu x=plc&((1ULL<<b)-1);x;x&=x-1){Xc int y=(ww<<6)+__builtin_ctzll(x);dO+=oR[y];dP+=pR[y];}plc&=~0ULL<<b;Xc int t=(ww<<6)+b;Xc Xl reg=oR[t]*(cP2[t]-cPm-dP)-pR[t]*(cO2[t]-cOm-dO);Xo ok=true;if(F&4)Xf j=pS[t];j<pS[t+1];j++)if(pM[j]&~pl[pW[j]]){ok=false;Xq}if(ok){found++;if(reg<=room){PM[np]=Y8+(Xd)wrow[t]+fee[t]-invB*(Xd)reg+((F&1)?Hb-ht*(Xd)aG[t]:0.0);PR[np]=reg;PP[np++]=ph|(U4)t;}}}cnt+=pc;if(ww+1<WD)for(Xu x=plc;x;x&=x-1){Xc int y=(ww<<6)+__builtin_ctzll(x);dO+=oR[y];dP+=pR[y];}}Xr np;}
struct FBR{short i,a,b,d;Xg h,s;};
struct FBX{Xc short*hIC,*hOC;Xc Xg*hOV,*hV,*hOF,*auc;Xc int*rIs,*rOs;Xc short*rIx,*rOx;Xc Xy*rIi,*rOi;Xc FBR*r;Xc short*g0;Xc int*qV,*qO,*qF;Xd q;int n,HK,H1,WD;};
Xs inline int fbNx(Xc Xu*Xa pl,Xc short*Xa c,int i,Xc int HK){for(;i<HK;i++){Xc int y=c[i];if(y<0)Xr HK;if(!((pl[y>>6]>>(y&63))&1))Xr i;}Xr HK;}
#define FBPL(y) ((pl[(y)>>6]>>((y)&63))&1)
Xs void fbFull(Xc FBX&X,Xc Xu*Xa pl,Xc int YK,short*Xa G,Xd*Xa d){
Xc int n=X.n,HK=X.HK,H1=X.H1,WD=X.WD;Xc short*Xa hIC=X.hIC,*Xa hOC=X.hOC;Xc Xg*Xa hV=X.hV,*Xa hOV=X.hOV,*Xa hOF=X.hOF,*Xa auc=X.auc;
Xc int*Xa qV=X.qV,*Xa qO=X.qO,*Xa qF=X.qF;Xd A=0,HO=0;memcpy(G+YK,X.g0+YK,(n-YK)*2);
Xf ww=YK>>6;ww<WD;ww++){Xu bb=~pl[ww];while(bb){Xc int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
Xc FBR r=X.r[x];if(r.i<0||FBPL(r.i)){Xc int i=fbNx(pl,hIC+Xz x*HK,0,HK);A+=hV[x*H1+i];G[x]+=qV[x*H1+i]-qV[x*H1];}else A+=r.h;
Xc int a0=r.a,a1=r.b;
if(a0<0)HO+=r.s;
else if(!FBPL(a0)&&(a1<0||!FBPL(a1))){G[a0]+=r.d;HO+=r.s;}
else{Xc short*oc=hOC+Xz x*HK;Xc Xg*ov=hOV+Xz x*HK;Xc int j=fbNx(pl,oc,0,HK);if(j<HK){Xc int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}}d[0]=A;d[1]=HO;}
Xs void Ye(Xc FBX&X,Xc Xu*Xa pl,Xc int t,short*Xa G,Xd*Xa d){Xc int*Xa qV=X.qV,*Xa qO=X.qO,*Xa qF=X.qF;
Xc int HK=X.HK,H1=X.H1;Xc short*Xa hIC=X.hIC,*Xa hOC=X.hOC,*Xa rIx=X.rIx,*Xa rOx=X.rOx;Xc Xg*Xa hV=X.hV,*Xa hOV=X.hOV,*Xa hOF=X.hOF,*Xa auc=X.auc;Xc int*Xa rIs=X.rIs,*Xa rOs=X.rOs;Xc Xy*Xa rIi=X.rIi,*Xa rOi=X.rOi;Xd d0=d[0],d1=d[1];
{d0-=hV[Xz t*H1+fbNx(pl,hIC+Xz t*HK,0,HK)];{Xc short*oc=hOC+Xz t*HK;Xc Xg*ov=hOV+Xz t*HK;Xc int j=fbNx(pl,oc,0,HK);
if(j<HK){Xc int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]-=qO[t*HK+j]-(j2<HK?qO[t*HK+j2]:qF[t]);d1-=ov[j]+auc[t];}else d1-=hOF[t]+auc[t];}}
Xf e=rIs[t],ee=rIs[t+1];e<ee;e++){Xc short*r=rIx+3*e;Xc int x=r[0],idx=rIi[e];if(FBPL(x)|!(FBPL(r[1])|FBPL(r[2])))Xk Xc int ni=fbNx(pl,hIC+Xz x*HK,0,HK);if(ni<idx)Xk
d0+=hV[Xz x*H1+ni]-hV[Xz x*H1+idx];G[x]+=qV[x*H1+ni]-qV[x*H1+idx];}
Xf e=rOs[t],ee=rOs[t+1];e<ee;e++){Xc short*r=rOx+3*e;Xc int x=r[0],idx=rOi[e];if(FBPL(x)|!(FBPL(r[1])|FBPL(r[2])))Xk Xc short*oc=hOC+Xz x*HK;Xc Xg*ov=hOV+Xz x*HK;Xc int jn=fbNx(pl,oc,0,HK);
if(jn>idx){if(jn<HK){Xc int j3=fbNx(pl,oc,jn+1,HK);G[oc[jn]]+=qO[x*HK+jn]-(j3<HK?qO[x*HK+j3]:qF[x]);d1+=ov[jn]-ov[idx];}else d1+=hOF[x]-ov[idx];}else{Xc int j2=fbNx(pl,oc,jn+1,HK);if(j2>idx)G[oc[jn]]+=qO[x*HK+idx]-(j2<HK?qO[x*HK+j2]:qF[x]);}}d[0]=d0;d[1]=d1;}template<class TU>Xs std::Xv<int>Yc(Xc FBIn&I,int W,int D1,int D2,int K,Xd LAM,Xd Gest,TU timeUp){using namespace std;Xc int n=I.n,WD=(n+63)>>6;if(n<2||n>512)Xr{};Xv<int>sm(n);iota(sm. Xb(),sm.end(),0);stable_sort(sm. Xb(),sm.end(),[&](int a,int b){Xr(__int128)I.o[a]*I.pin[b]<(__int128)I.o[b]*I.pin[a];});
if(n>=180&&gStar<0&&Yy<2&&!rankP.empty()){
Xw so=sm;
stable_sort(sm.Xb(),sm.end(),[&](int a,int b){Xr rankP[a]<rankP[b];});
Xl total=0,tokens=I.L0;
Xf a:sm){total+=I.pin[a]*tokens+I.o[a]*I.pout[a];tokens+=I.o[a];}
if(total>I.B)sm=so;
}
Xv<int>rk(n);Xf t=0;t<n;t++)rk[sm[t]]=t;Xv<Xl>oR(n),pR(n),OPv(2*n);Xv<int>lR(n),rR(n);Xf t=0;t<n;t++){int a=sm[t];OPv[2*t]=oR[t]=I.o[a];OPv[2*t+1]=pR[t]=I.pin[a];lR[t]=I.l[a];rR[t]=I.r[a];}Xc Xd Y6=1.0/max(1.0,I.Q+Gest);Xv<Xg>Wt(Xz n*n);Xf a=0;a<n;a++){Xc Xd*sr=I.S+Xz sm[a]*n,*rr=I.R+Xz sm[a]*n;Xg*w=Wt.data()+Xz a*n;Xf b=0;b<n;b++)w[b]=(Xg)(Y6*sr[sm[b]]-.002*rr[sm[b]]);}Xc Xo steer=!gARC.empty()&&((gASM>>Yy)&1)&&gASR>0;Xv<Xg>W0;if(steer){W0=Wt;Xc Xg Yt=(Xg)(100*Y6);Xf a=0;a<n;a++){Xg*w=Wt.data()+Xz a*n;Xc Xg*rc=gARC.data()+Xz sm[a]*n;Xf b=0;b<n;b++)if(b!=a)w[b]-=(Xg)gASR*std::min(rc[sm[b]],Yt);}}if(D1<D2||K>0)Xr{};Xv<Xu>TM;if(gK0){TM.assign(Xz n*WD,0);Xf a=0;a<n;a++){Xc Xg*w=&Wt[Xz a*n];int id[32],m=0;Xf x=0;x<n;x++){int j=m<gHM?m++:gHM;if(j==gHM&&!(w[x]>w[id[gHM-1]]))Xk if(j==gHM)j=gHM-1;while(j>0&&w[x]>w[id[j-1]]){id[j]=id[j-1];j--;}id[j]=x;}Xf r=0;r<m;r++)TM[Xz a*WD+(id[r]>>6)]|=1ULL<<(id[r]&63);}}Xv<unsigned char>adjacency(Xz n*n,1);if(I.preds){Xv<Xv<Xu>>reach(n,Xv<Xu>(WD,0));Xf v=0;v<n;v++)Xf u:(*I.preds)[v])reach[rk[u]][rk[v]>>6]|=1ULL<<(rk[v]&63);Xf z=0;z<n;z++)Xf x=0;x<n;x++)if((reach[x][z>>6]>>(z&63))&1)Xf w=0;w<WD;w++)reach[x][w]|=reach[z][w];Xv<Xv<Xu>>back(n,Xv<Xu>(WD,0));Xf x=0;x<n;x++)Xf y=0;y<n;y++)if((reach[x][y>>6]>>(y&63))&1)back[y][x>>6]|=1ULL<<(x&63);Xf x=0;x<n;x++)Xf y=0;y<n;y++){Xo ok=!((reach[y][x>>6]>>(x&63))&1);Xf w=0;ok&&w<WD;w++)if(reach[x][w]&back[y][w])ok=false;adjacency[Xz x*n+y]=ok;}}Xc Xo useH=Yx>0;Xc Xo hardH=(fbHM==0||fbHM>=4);Xc int HK=max(2,fbHK);Xv<short>hIC,hOC;Xv<Xg>hIV,hOV,hIF,hOF;if(useH){hIC.assign(Xz n*HK,-1);hOC.assign(Xz n*HK,-1);hIV.assign(Xz n*HK,0);hOV.assign(Xz n*HK,0);hIF.assign(n,0);hOF.assign(n,0);Xv<int>id(n);Xv<Xd>cO(n+1,0),cP(n+1,0);Xf t=0;t<n;t++){cO[t+1]=cO[t]+(Xd)oR[t];cP[t+1]=cP[t]+(Xd)pR[t];}Xc Xd hg=fbHG/(Xd)I.B;Xv<Xg>hv(n);Xw lv=[&](int y,int x)->Xg{Xd v=Wt[Xz y*n+x];if(steer&&n>=180&&gStar<0)v-=Y6*YA[sm[y]*n+sm[x]];else if(hg>0&&x>y+1)v-=hg*((Xd)oR[x]*(cP[x]-cP[y+1])-(Xd)pR[x]*(cO[x]-cO[y+1]));else if(hg>0&&fbHM>=4&&x<y-1)v-=hg*((Xd)pR[x]*(cO[y]-cO[x+1])-(Xd)oR[x]*(cP[y]-cP[x+1]));Xr(Xg)v;};Xf x=0;x<n;x++){int c=0;Xf y=0;y<n;y++)if(y!=x&&adjacency[Xz y*n+x]&&abs(y-x)<=Yw&&lR[y]+1<=rR[x]&&rR[y]+1>=lR[x]){hv[y]=lv(y,x);id[c++]=y;}int kk=min(HK,c);partial_sort(id. Xb(),id. Xb()+kk,id. Xb()+c,[&](int p,int q){Xr hv[p]>hv[q];});Xf i=0;i<kk;i++){hIC[Xz x*HK+i]=(short)id[i];hIV[Xz x*HK+i]=hv[id[i]];}hIF[x]=kk?hIV[Xz x*HK+kk-1]-(hIV[Xz x*HK]-hIV[Xz x*HK+kk-1])/kk:0;c=0;Xf y=0;y<n;y++)if(y!=x&&adjacency[Xz x*n+y]&&abs(y-x)<=Yw&&lR[x]+1<=rR[y]&&rR[x]+1>=lR[y]){hv[y]=lv(x,y);id[c++]=y;}kk=min(HK,c);partial_sort(id. Xb(),id. Xb()+kk,id. Xb()+c,[&](int p,int q){Xr hv[p]>hv[q];});Xf i=0;i<kk;i++){hOC[Xz x*HK+i]=(short)id[i];hOV[Xz x*HK+i]=hv[id[i]];}hOF[x]=kk?hOV[Xz x*HK+kk-1]-(hOV[Xz x*HK]-hOV[Xz x*HK+kk-1])/kk:0;}}Xc int H1=HK+1;Xv<Xg>hV;if(useH){hV.resize(Xz n*H1);Xf x=0;x<n;x++){Xf i=0;i<HK;i++)hV[Xz x*H1+i]=hIV[Xz x*HK+i];hV[Xz x*H1+HK]=hIF[x];}}Xo anyPred=false;Xv<Xu>predB(Xz n*WD,0);if(I.preds)Xf v=0;v<n;v++)Xf u:(*I.preds)[v]){int a=rk[v],b=rk[u];predB[Xz a*WD+(b>>6)]|=1ULL<<(b&63);anyPred=true;}Xv<int>pS(n+1,0);Xv<Xy>pW;Xv<Xu>pM;Xf t=0;t<n;t++){Xf x=0;x<WD;x++)if(predB[Xz t*WD+x]){pW. Xp(x);pM. Xp(predB[Xz t*WD+x]);}pS[t+1]=(int)pW.size();}Xv<int>rord(n);iota(rord. Xb(),rord.end(),0);stable_sort(rord. Xb(),rord.end(),[&](int a,int b){Xr rR[a]<rR[b];});Xv<Xu>EM(Xz n*WD,0),FM(Xz n*WD,0);Xv<Xl>cO2(n+1,0),cP2(n+1,0);Xf t=0;t<n;t++){cO2[t+1]=cO2[t]+oR[t];cP2[t+1]=cP2[t]+pR[t];Xf d=max(0,rR[t]);d<n;d++)EM[Xz d*WD+(t>>6)]|=1ULL<<(t&63);Xf d=max(0,lR[t]);d<n;d++)FM[Xz d*WD+(t>>6)]|=1ULL<<(t&63);}Xv<int>rrv(n+1,-1),posR(n);Xf j=0;j<n;j++){rrv[j]=rR[rord[j]];posR[rord[j]]=j;}Xv<int>startJ(n+2,n);{int j=0;Xf k=0;k<=n;k++){while(j<n&&rR[rord[j]]<k)j++;startJ[k]=j;}}Xv<int>cntR(n,0);Xf t=0;t<n;t++)cntR[rR[t]]++;Xf d=1;d<n;d++)cntR[d]+=cntR[d-1];Xv<int>slack(n),sufMin(n+1,1<<29);Xf d=0;d<n;d++)slack[d]=d+1-cntR[d];Xf d=n-2;d>=0;d--)sufMin[d]=min(sufMin[d+1],slack[d]);int maxL=0;Xf t=0;t<n;t++)maxL=max(maxL,lR[t]);int maxW=0;Xf t=0;t<n;t++)if(rR[t]<n-1)maxW=max(maxW,rR[t]-lR[t]+1);Xl Csm=fbCostOff;{Xl ctx=I.L0;Xf t=0;t<n;t++){Csm+=pR[t]*ctx+I.pout[sm[t]]*oR[t];ctx+=oR[t];}}struct St{Xu pl[8],pq[8];Xu h;Xl YN;Xd val,aging;int hist;short YO,YK,dcrit,U;};Xw placed=[&](Xc St&s,int t){Xr(s.pl[t>>6]>>(t&63))&1;};struct CG{int e,rv,sg,ms;};Xv<CG>cg;int cgK=-1,cgD=-1;Xw computeD=[&](Xc St&s,int kN)->int{Xc int nearEnd=min(n-1,kN+maxW);if(cgK!=kN){cgK=kN;cg.clear();Xc int tau=kN-startJ[kN];Xf j=startJ[kN];j<n;j++){Xc int rv=rrv[j];if(rv>=nearEnd)Xq if(rrv[j+1]!=rv&&rv-j<=tau)cg. Xp(CG{j,rv,rv-j-tau,0});}Xf i=(int)cg.size()-1,m=1<<29;i>=0;i--)cg[i].ms=m=min(m,cg[i].sg);cgD=-1;if(nearEnd<=n-2)Xf d=nearEnd;d<=n-2;d++)if(slack[d]==sufMin[nearEnd]){cgD=d;Xq}}int p=startJ[kN],pc=0;for(Xc CG&g:cg){if(g.ms+pc>0)Xq for(Xc int e=g.e+1;p<e;){Xc int b=p&63,m=min(64-b,e-p);Xu x=s.pq[p>>6]>>b;if(m<64)x&=(1ULL<<m)-1;x-=(x>>1)&0x5555555555555555ULL;x=(x&0x3333333333333333ULL)+((x>>2)&0x3333333333333333ULL);pc+=(int)((((x+(x>>4))&0x0F0F0F0F0F0F0F0FULL)*0x0101010101010101ULL)>>56);p+=m;}Xc int f=g.sg+pc;if(f<=0)Xr f<0?-1:g.rv;}if(nearEnd<=n-2){int mn=sufMin[nearEnd];if(mn<s.U)Xr-1;if(mn==s.U)Xr cgD;}Xr n-1;};Xu zs=0x243F6A8885A308D3ULL;Xv<Xu>zh(n),zl(n+1);Xw zr=[&](){zs^=zs<<13;zs^=zs>>7;zs^=zs<<17;Xr zs;};for(Xw&x:zh)x=zr();for(Xw&x:zl)x=zr();Xv<St>Y4,Y5;Y4.reserve(W);Y5.reserve(W);{St s;memset(&s,0,sizeof s);Xf t=n;t<WD*64;t++)s.pl[t>>6]|=1ULL<<(t&63);Xf w=WD;w<8;w++)s.pl[w]=~0ULL;s.YN=Csm;s.YO=-1;s.hist=0;s.dcrit=(short)computeD(s,0);if(s.dcrit<0||Csm>I.B)Xr{};Y4. Xp(s);}Xv<int>hp(Xz n*W);Xv<short>ha(Xz n*W);
Xv<U4> props;Xv<Xg> pm;Xv<Xl> pr;props.resize(Xz W*min(n,D2+8));pm.resize(props.size());pr.reserve(props.size());Xv<Xg> Z(n,0.f);
Xc int W2=2*W;int hb=8;while((1<<hb)<4*W2&&hb<22)hb++;Xc Xt HT=Xz 1<<hb;struct HE{Xu key;int stamp;int val;};Xv<HE>ht(HT,HE{0,-1,0});Xv<int>sel,uniq,sB;Xv<Xd>samp;Xc Xd invB=LAM/(Xd)I.B;Xv<Xg>Y9(n),bidMax(n),bidSecond(n);Xw origOC=hOC;Xw origOV=hOV;Xc Xo inc=useH&&hardH;Xv<short>xF;Xv<Xd>xD;Xv<int>fr,pc;Xv<int>rIs,rOs;Xv<short>rIx,rOx;Xv<Xy>rIi,rOi;if(inc){xF.resize(Xz 2*W*n);xD.resize(Xz 4*W);Xf i=2*W-1;i>0;i--)fr. Xp(i);}
Xw buildRev=[&](Xc Xv<short>&C,Xv<int>&st,Xv<short>&rx,Xv<Xy>&ri,int m){st.assign(n+1,0);for(Xt i=0;i<C.size();i++)if(C[i]>=0)st[C[i]+1]++;Xf i=0;i<n;i++)st[i+1]+=st[i];rx.resize(3*st[n]);ri.resize(st[n]);Xv<int> fp(st.Xb(),st.Xb()+n);
Xf x=0;x<n;x++)Xf i=0;i<HK;i++){Xc int y=C[Xz x*HK+i];if(y<0)Xq short*r=&rx[3*fp[y]];r[0]=(short)x;r[1]=i<m?n:C[Xz x*HK];r[2]=i<m?n:C[Xz x*HK+m-1];ri[fp[y]++]=(Xy)i;}};
Xv<FBR> xr(n);Xv<short> xg(n);Xv<int> qV(Xz n*H1),qO(Xz n*HK),qF(n);Xv<Xd> qB(n);Xw mkX=[&](){Xd q=0;fill(qB.Xb(),qB.end(),0.);Xf x=0;x<n;x++){Xg a=hOF[x],b=a;Xf i=0;i<HK&&hOC[Xz x*HK+i]>=0;i++){a=min(a,hOV[Xz x*HK+i]);b=max(b,hOV[Xz x*HK+i]);}Xf i=0;i<HK&&hOC[Xz x*HK+i]>=0;i++)qB[hOC[Xz x*HK+i]]+=b-a;}Xf x=0;x<n;x++){Xd m=0;Xf i=0;i<H1;i++)m=max(m,(Xd)fabs(hV[Xz x*H1+i]));q=max(q,qB[x]+m+fabs(Y9[x]));}q=max(q,1e-30)/30000;Xw Q=[&](Xg v){Xr (int)lrint(v/q);};for(Xt i=0;i<qV.size();i++)qV[i]=Q(hV[i]);for(Xt i=0;i<qO.size();i++)qO[i]=Q(hOV[i]);Xf x=0;x<n;x++){Xc short*oc=hOC.data()+Xz x*HK;qF[x]=Q(hOF[x]);xg[x]=(short)(Q(Y9[x])+qV[Xz x*H1]);xr[x]=FBR{hIC[Xz x*HK],oc[0],(short)(HK>1?oc[1]:-1),(short)(qO[Xz x*HK]-(HK>1&&oc[1]>=0?qO[Xz x*HK+1]:qF[x])),hV[Xz x*H1],(oc[0]<0?hOF[x]:hOV[Xz x*HK])+Y9[x]};}Xr FBX{hIC.data(),hOC.data(),hOV.data(),hV.data(),hOF.data(),Y9.data(),rIs.data(),rOs.data(),rIx.data(),rOx.data(),rIi.data(),rOi.data(),xr.data(),xg.data(),qV.data(),qO.data(),qF.data(),q,n,HK,H1,WD};};FBX X;
Xc Xo awake=steer&&n>=180&&gStar<0;
Xc Xd ds=awake&&!gK0?(1):0,df=(1),dd=(0),ft=(1),de=awake?(0):0,dc=awake?(0):0;
Xv<Xg>leftT(n),rightT(n);
Xd ct=gK0?16.8:8;
fill(fee,fee+n,0.f);
Xg gain=Y6*(gK0?35:18)*1;
Xd carry=.90;
Xd refund=awake?(.5):0;
Xo sprint=false;Xd selMul=2;int We=(Ya>0&&Y3>0)?min(W,Y3):W;Xd ctT=0,weSum=0;int ctK=0;
Xc Xo ctl=Ya>0&&fbCtl&&(Xo)Yb;
if(ctl)ctT=Yb();
Xf k=0;k<n;k++){if(timeUp()){if(!Yb||Yb()>fbKill)Xr{};sprint=true;We=min(We,64);}if(!sprint&&ctl&&k>=8&&(k&7)==0){Xc Xd now=Yb(),c=(now-ctT)/(k-ctK),want=(Ya-now)/(n-k);if(c>1e-9){Xc Xd f=min(1.25,max(0.6,want/c));We=(int)max(64.0,min((Xd)W,We*f));}ctT=now;ctK=k;}weSum+=We;Xc int W2e=(int)(selMul*We);if(ds&&k&&k%fbAG==0&&YU>0){
int u=min(n-2,k+int(dd*fbAG));
int S=min(32,int(Y4.size()));
Xv<Xg> alive(n);
Xf a=0;a<n;a++){
int i=rk[a],v=0;
Xf h=0;h<S;h++)v+=!placed(Y4[h*Y4.size()/S],i);
alive[a]=Xg(v)/S;
}
Xw Lp=DL,Rp=DR;
Xg sharp=.65f;
Xf b=0;b<n;b++)if(alive[b]>0){
Xf a:(*I.preds)[b]){
Xg c=0;
Xf j=0;j<k;j++)c+=DP[a][j];
Xg z=0;
if(c<.025f&&alive[a]>.97)Xk
Xf j=k;j<n;j++){
Xg m=((1-alive[a])+alive[a]*min(1.f,z/max(.0001f,1-c))+.015f)/(c+z+.015f);
Xg v=sqrtf(1-sharp+sharp*min(m,10.f));
Lp[b][j]*=v;Rp[b][j]*=v;z+=DP[a][j];
}
}
}
Xf a=0;a<n;a++){
Xd L=1e-12,R=1e-12;
Xf j=u;j<n-1;j++){
L+=Lp[a][j]*Lp[a][j];R+=Rp[a][j+1]*Rp[a][j+1];
}
leftT[a]=sqrt(L);rightT[a]=sqrt(R);
}
Xw reprice=[&](int i,int j){
int a=sm[i],b=sm[j];
Xd z=1e-12;
if(rR[i]>=k&&rR[j]>k)Xf v=u;v<n-1;v++)z+=Lp[a][v]*Rp[b][v+1];
Xd pen=min(50.,-ct*log(min(1.,z/(1.-df+df*leftT[a]*rightT[b]))));
Xr Xg(Wt[i*n+j]-Y6*(YA[a*n+b]+ds*(pen-YA[a*n+b])));
};
Xf i=0;i<n;i++)if(rR[i]>=k){
Xf h=0;h<HK;h++){
int e=i*HK+h,j=origOC[e];
if(j>=0&&rR[j]>=k)origOV[e]=reprice(i,j);
j=hIC[e];
if(j>=0&&rR[j]>=k){
Xg w=reprice(j,i);
int p=h;
while(p>0&&hV[i*H1+p-1]<w){
hV[i*H1+p]=hV[i*H1+p-1];hIC[i*HK+p]=hIC[i*HK+p-1];p--;
}
hIC[i*HK+p]=j;hV[i*H1+p]=w;
}
}
}
}
if(YU>0&&useH&&hardH&&k%fbAG==0){fill(Y9. Xb(),Y9.end(),0.f);int samples=min(4,(int)Y4.size());Xv<Xg>increments(n);Xf iteration=0;iteration<fbAuctionIterations;iteration++){fill(increments. Xb(),increments.end(),0.f);Xf si=0;si<samples;si++){Xc St&s=Y4[Xz si*Y4.size()/samples];fill(bidMax. Xb(),bidMax.end(),0.f);fill(bidSecond. Xb(),bidSecond.end(),0.f);Xf ww=s.YK>>6;ww<WD;ww++){Xu bb=~s.pl[ww];while(bb){int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;Xc short*oc=origOC.data()+Xz x*HK;Xc Xg*ov=origOV.data()+Xz x*HK;int first=-1;Xg b1=-1e10f,b2=-1e10f;Xf i=0;i<HK;i++){int y=oc[i];if(y<0)Xq if(placed(s,y))Xk Xg v=ov[i]-Y9[y];if(v>b1){b2=b1;b1=v;first=y;}else b2=max(b2,v);}if(first>=0&&b2>-1e9f){Xg gap=max(0.f,b1-b2);if(gap>bidMax[first]){bidSecond[first]=bidMax[first];bidMax[first]=gap;}else bidSecond[first]=max(bidSecond[first],gap);}}}Xf x=0;x<n;x++)increments[x]+=Xg(YU/samples)*bidSecond[x];}Xf x=0;x<n;x++)Y9[x]+=increments[x];}Xv<pair<Xg,short>>tmp;tmp.reserve(HK);Xf x=0;x<n;x++){tmp.clear();Xf j=0;j<HK;j++){int y=origOC[Xz x*HK+j];if(y<0)Xq tmp.emplace_back(origOV[Xz x*HK+j]-Y9[y],(short)y);}sort(tmp. Xb(),tmp.end(),[](Xw a,Xw b){Xr a.first>b.first;});Xf j=0;j<(int)tmp.size();j++){hOV[Xz x*HK+j]=tmp[j].first;hOC[Xz x*HK+j]=tmp[j].second;}}}
if(inc&&(k==0||(YU>0&&k%fbAG==0))){buildRev(hOC,rOs,rOx,rOi,2);if(k==0||ds)buildRev(hIC,rIs,rIx,rIi,1);X=mkX();
for(Xt i=0;i<Y4.size();i++){Xc Xt z=Y4[i].hist;fbFull(X,Y4[i].pl,Y4[i].YK,xF.data()+z*n,xD.data()+z*2);}}
Xs decltype(&Yd<0>) gTH[16]={fbGW<0>,fbGW<0>,fbGW<2>,fbGW<2>,fbGW<0>,fbGW<0>,fbGW<2>,fbGW<2>,fbGW<8>,fbGW<8>,fbGW<8>,fbGW<8>,fbGW<8>,fbGW<8>,fbGW<8>,fbGW<8>},gTab[16]={Yd<0>,Yd<1>,Yd<2>,Yd<3>,Yd<4>,Yd<5>,Yd<6>,Yd<7>,Yd<8>,Yd<9>,Yd<10>,Yd<11>,Yd<12>,Yd<13>,Yd<14>,Yd<15>};
int keys[512],amt=0;
if(steer&&n>=180){
Xf j=startJ[k];j<startJ[min(n-1,k+22)];j++){
int y=rord[j];if(lR[y]>k)Xk
int cnt=0;
Xf h=0;h<32;h++)cnt+=placed(Y4[h*Y4.size()/32],y);
fee[y]=gain*max(0.f,1.f-(rR[y]-k)/22.f-cnt/32.f);
if(fee[y]>0)keys[amt++]=y;
}
}
Xc Xd pOff=Y4[0].val-invB*(Xd)Y4[0].YN;Xt np=0;Xc Xo useF=fbSF<.45*fbSC;fbSC=fbSF=0;Xf pi=0;pi<(int)Y4.size();pi++){if(inc&&pi+2<(int)Y4.size()){Xc St&f=Y4[pi+2];Xc Xt z=f.hist;__builtin_prefetch(xF.data()+z*n+f.YK);__builtin_prefetch(xF.data()+z*n+f.YK+32);__builtin_prefetch(xF.data()+z*n+f.YK+64);}Xc St&s=Y4[pi];Xc int YO=s.YO,dc=s.dcrit;Xc Xg*wrow=YO>=0?Wt.data()+Xz YO*n:Z.data();Xc Xo restricted=dc<n-1;Xd Y8=s.val-invB*(Xd)s.YN-pOff+s.aging*(1-carry);
Xf j=0;j<amt;j++)if(!placed(s,keys[j]))Y8-=fee[keys[j]];Xc Xl room=I.B-s.YN;Xd Hb=0;Xc short*aLO=nullptr;if(inc){Xc Xt z=s.hist;aLO=xF.data()+z*n;Hb=Yx*(xD[z*2]+xD[z*2+1]);}if((s.YK>>6)>=WD)Xk 
if(np+n>pr.size()){pr.resize((np+n)*5/4);if(pr.size()>pm.size()){props.resize(pr.size());pm.resize(pr.size());}}
{Xc Xo R=restricted||useF;Xc int F=(inc?1:0)|(R?8:(maxL>k?2:0))|(anyPred?4:0);Xl cf[2]={0,0};
Xc Xo hy=gK0&&YO>=0;if(hy)gTM=&TM[Xz YO*WD],gF=F&5;np=(hy?gTH[F]:gTab[F])(s.pl,s.YK,WD,oR.data(),pR.data(),R?EM.data()+Xz(restricted?dc:n-1)*WD:nullptr,FM.data()+Xz k*WD,cO2.data(),cP2.data(),OPv.data(),pS.data(),pW.data(),pM.data(),wrow,aLO,Y8,Hb,invB,Yx*X.q,room,D2,pi,pm.data(),props.data(),pr.data(),np,cf);
if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}
}
}Xc Xt P=np;if(!P)Xr{};sel.clear();if((int)P<=W2e){sel.resize(P);iota(sel. Xb(),sel.end(),0);}else{Xc Xt SN=4096;Xt stride=max<Xt>(1,P/SN);samp.clear();for(Xt i=stride/2;i<P;i+=stride)samp. Xp(pm[i]);Xt want=Xz min<Xd>(samp.size()-1,samp.size()*(1.3*We/(Xd)P));
nth_element(samp.Xb(),samp.Xb()+want,samp.end(),[](Xd a,Xd b){Xr a>b;});Xc Xg thr=samp[want];
{if(sB.size()<P)sB.resize(P);int*q=sB.data();Xc Xg*pp=pm.data();Xt m=0;for(Xt i=0;i<P;i++){q[m]=(int)i;m+=pp[i]>=thr;}sel.assign(q,q+m);}if((int)sel.size()<.9*We){sel.resize(P);iota(sel. Xb(),sel.end(),0);}if((int)sel.size()>W2e){nth_element(sel. Xb(),sel. Xb()+W2e,sel.end(),[&](int a,int b){Xr pm[a]>pm[b];});sel.resize(W2e);}
}
int hl=8;while((1<<hl)<4*W2e&&hl<hb)hl++;
uniq.clear();
Xf id:sel){Xc FBQ q=fbQ(props[id]);Xc Xu key=((Y4[q.YP].h^zh[q.t])+zl[q.t])*0x9E3779B97F4A7C15ULL;Xt YQ=key>>(64-hl);
while(ht[YQ].stamp==k&&ht[YQ].key!=key)YQ=(YQ+1)&((1<<hl)-1);
if(ht[YQ].stamp!=k){ht[YQ]=HE{key,k,(int)uniq.size()};uniq. Xp(id);}else{int&u=uniq[ht[YQ].val];if(pm[u]<pm[id])u=id;}}Y5.clear();if((int)uniq.size()<We&&(int)P>W2e)selMul=min(4.0,selMul*1.25);else selMul=max(2.0,selMul*.97);Xc int Wu=min(W,int(1.3*We));if((int)uniq.size()>Wu){nth_element(uniq. Xb(),uniq. Xb()+Wu,uniq.end(),[&](int a,int b){Xr pm[a]>pm[b];});uniq.resize(Wu);}if(inc){pc.assign(Y4.size(),0);Xf id:uniq)pc[props[id]>>9]++;for(Xt i=0;i<Y4.size();i++)if(!pc[i])fr. Xp(Y4[i].hist);}for(Xt ui=0;ui<uniq.size();ui++){Xc int id=uniq[ui];if(ui+6<uniq.size()){Xc St&f=Y4[props[uniq[ui+6]]>>9];__builtin_prefetch(&f);__builtin_prefetch((Xc char*)&f+64);__builtin_prefetch((Xc char*)&f+128);if(inc){Xc Xt z=f.hist;__builtin_prefetch(xF.data()+z*n+f.YK);__builtin_prefetch(xF.data()+z*n+f.YK+32);}}Xc FBQ q=fbQ(props[id]);Y5. Xp(Y4[q.YP]);St&c=Y5.back();Xc int t=q.t;Xc Xo own=inc&&--pc[q.YP]==0;
c.pl[t>>6]|=1ULL<<(t&63);c.pq[posR[t]>>6]|=1ULL<<(posR[t]&63);c.h^=zh[t];c.YN+=pr[id];if(c.YO>=0){
int ix=c.YO*n+t;c.val+=Wt[ix]+c.aging*(1-carry);
if(refund)c.aging=c.aging*carry+refund*(W0[ix]-Wt[ix]);
}c.YO=(short)t;if(rR[t]==n-1)c.U++;
int mr=c.YK;while(mr<n&&((c.pl[mr>>6]>>(mr&63))&1))mr++;c.YK=(short)mr;if(k+1<n){int d=computeD(c,k+1);if(d<0){Y5.pop_back();if(own)fr. Xp(Y4[q.YP].hist);Xk}c.dcrit=(short)d;}Xc int idx=(int)Y5.size()-1;hp[Xz k*W+idx]=q.YP;ha[Xz k*W+idx]=(short)t;if(inc&&k+1<n){Xc Xo o=!(YU>0&&(k+1)%fbAG==0);Xc Xt z0=Y4[q.YP].hist;Xt z=z0;if(!own){z=fr.back();fr.pop_back();}c.hist=(int)z;short*lo=xF.data()+z*n;Xd*d=xD.data()+z*2;
if(o){if(!own){Xc int m0=c.YK;memcpy(lo+m0,xF.data()+z0*n+m0,(n-m0)*sizeof(short));d[0]=xD[z0*2];d[1]=xD[z0*2+1];}Ye(X,c.pl,t,lo,d);}}
}if(Y5.empty())Xr{};Y4.swap(Y5);}if(steer){Xf i=0;i<(int)Y4.size();i++){int idx=i,nx=-1;Xd v=0;Xf k=n-1;k>=0;k--){Xc int t=ha[Xz k*W+idx];if(nx>=0)v+=W0[Xz t*n+nx];nx=t;idx=hp[Xz k*W+idx];}Y4[i].val=v;}}int bi=-1;Xd bo=-1e300;Xf i=0;i<(int)Y4.size();i++){if(Y4[i].YN>I.B)Xk Xd v=Y4[i].val-(Xd)Y4[i].YN/(Xd)I.B;if(v>bo){bo=v;bi=i;}}if(bi<0)Xr{};Xv<int>YM(n);int idx=bi;Xf k=n-1;k>=0;k--){YM[k]=sm[ha[Xz k*W+idx]];idx=hp[Xz k*W+idx];}fbWavg=weSum/n;Xr YM;}typedef unsigned Xl ull;typedef Xg F8 __attribute__((vector_size(4*4)));typedef int I8 __attribute__((vector_size(4*4)));Xs std::Xv<int>hbLS(int n,Xl L0,Xl Bl,Xd Q,Xc std::Xv<Xl> &o,Xc std::Xv<Xl> &pn,Xc std::Xv<Xl> &po,Xc std::Xv<std::Xv<Xd>> &S0,Xc std::Xv<std::Xv<Xd>> &R0,Xc std::Xv<std::Xv<int>> &sc,Xc std::Xv<std::Xv<int>> &pr,Xc std::Xv<int> &l,Xc std::Xv<int> &r,Xc std::function<Xd()> &el,Xd lim,unsigned Xl sd,std::Xv<int>p){using namespace std;Xc Xd B=(Xd)Bl;Xc Xt N=n,M=n+1;Xv<Xg>S(N*N),R(N*N),W(M*M,0.f),WT(M*M,0.f);Xf a=0;a<n;a++)Xf b=0;b<n;b++)S[a*N+b]=(Xg)S0[a][b],R[a*N+b]=(Xg)R0[a][b];Xo hasE=false;Xf i=0;i<n;i++)if(!sc[i].empty())hasE=true;Xu x=88172645463325252ULL^(sd*0x9E3779B97F4A7C15ULL);Xw rn=[&](){x^=x<<7;x^=x>>9;Xr(U4)(x>>11);};Xw ri=[&](int m){Xr(int)(((Xu)rn()*(U4)m)>>32);};Xc int PF=16,Z=n+2*PF;Xv<int>ps(n),NS(n,n),PS(n,-1),v1(Z,n),v2(Z,1<<29),v3(Z,1<<29);Xv<Xd>PO(n+1,0),PP(n+1,0);Xv<Xg>v4(Z,0.f),v5(Z,0.f),v6(Z,0.f);int*P4= &v1[PF],*FL= &v2[PF],*FR= &v3[PF];Xg*lk= &v4[PF],*Of= &v5[PF],*Pf= &v6[PF];Xd C=0,G=0,E=0;Xw fN=[&](int y){int m=n;Xf v:sc[y])m=min(m,ps[v]);NS[ps[y]]=m;};Xw fP=[&](int y){int m= -1;Xf u:pr[y])m=max(m,ps[u]);PS[ps[y]]=m;};Xw rb=[&](int a,int b){Xf k=a;k<b;k++){Xc int y=p[k];P4[k]=y;ps[y]=k;FL[k]=k-l[y];FR[k]=r[y]-k;PO[k+1]=PO[k]+o[y];PP[k+1]=PP[k]+pn[y];Of[k+1]=(Xg)PO[k+1];Pf[k+1]=(Xg)PP[k+1];}Xf k=max(0,a-1);k<min(n-1,b);k++)lk[k]=W[p[k]*M+p[k+1]];if(hasE){if(b-a>=n)Xf y=0;y<n;y++)fN(y),fP(y);else Xf k=a;k<b;k++){Xc int y=p[k];fN(y);fP(y);Xf u:pr[y])fN(u);Xf v:sc[y])fP(v);}}};Xd Dq=0;Xf i=0;i<n;i++){Xg mx=0;Xf j=0;j<n;j++)if(i!=j)mx=max(mx,S[i*N+j]);Dq+=mx;}Dq=Q+.85*Dq;Xw bw=[&](){Xg lm=(Xg)(.002*Dq);for(Xt a=0;a<N;a++)for(Xt b=0;b<N;b++)WT[b*M+a]=W[a*M+b]=S[a*N+b]-lm*R[a*N+b];};bw();rb(0,n);Xf k=0;k<n;k++){C+=pn[p[k]]*(L0+PO[k])+po[p[k]]*o[p[k]];if(k)G+=S[p[k-1]*N+p[k]],E+=R[p[k-1]*N+p[k]];}if(C>B)Xr Xv<int>();Xw w=[&](int a,int b){Xr W[a*M+b];};Xc Xd T0=15,T1=6;Xc int DM=120,K=8;Xv<int>rk(n),so(n),co(N*K);iota(so.Xb(),so.end(),0);sort(so.Xb(),so.end(),[&](int a,int b){Xd u=(Xd)o[a]*pn[b],v=(Xd)o[b]*pn[a];Xr u!=v?u<v:a<b;});Xf i=0;i<n;i++)rk[so[i]]=i;{Xv<int>id(n);Xf u=0;u<n;u++){int c=0;Xf v=0;v<n;v++)if(v!=u&&abs(rk[u]-rk[v])<=120)id[c++]=v;int k=min(K,c);partial_sort(id.Xb(),id.Xb()+k,id.Xb()+c,[&](int a,int b){Xr w(u,a)>w(u,b);});Xf t=0;t<K;t++)co[u*K+t]=id[min(t,k-1)];}}Xc int GM=16383;Xv<Xg>gu(GM+65),lg(65536);{Xu y=12345;Xf i=0;i<=GM;i++){y^=y<<13;y^=y>>7;y^=y<<17;gu[i]=(Xg)(-log(-log(((y>>11)+.5)/9007199254740992.0)));}Xf i=0;i<64;i++)gu[GM+1+i]=gu[i];Xf i=0;i<65536;i++)lg[i]=(Xg)log((i+.5)/65536.);}Xv<int>bs=p;Xd bo=C<=B?log(Q+G)-C/B-.002*E:-1e300;Xd T=T0,kap=Dq/B;Xl it=0;Xc Xd t0=el();Xw rl=[&](int Lb,int Mb,int Rb,Xc Xg*F,Xt s){int a=Lb?p[Lb-1]:-1,b1=p[Lb],b2=p[Mb-1],c1=p[Mb],c2=p[Rb-1],d=Rb<n?p[Rb]:-1;Xd v=(Xd)F[c2*s+b1]-F[b2*s+c1];if(a>=0)v+=(Xd)F[a*s+c1]-F[a*s+b1];if(d>=0)v+=(Xd)F[b2*s+d]-F[c2*s+d];Xr v;};Xw ap=[&](int Lb,int Mb,int Rb,Xd dC){G+=rl(Lb,Mb,Rb,S.data(),N);E+=rl(Lb,Mb,Rb,R.data(),N);C+=dC;rotate(p.Xb()+Lb,p.Xb()+Mb,p.Xb()+Rb);rb(Lb,Rb);if(C<=B){Xd t=log(Q+G)-C/B-.002*E;if(t>bo)bo=t,bs=p;}};Xc Xg*Wp=W.data(),*WTp=WT.data(),*gp=gu.data();Xc F8 IO={0,1,2,3};Xc F8 Z8={},NG=Z8-1e30f;Xw ga=[](Xc Xg*r,Xc int*q){Xr(F8){r[q[0]],r[q[1]],r[q[2]],r[q[3]]};};Xw ld=[](F8&v,Xc Xg*s){memcpy(&v,s,4*4);};Xw any=[](I8 c){Xu q[4/2];memcpy(q,&c,4*4);Xf t=1;t<4/2;t++)q[0]|=q[t];Xr q[0]!=0;};for(;;){if((it&255)==0){Xd e=el();if(e>=lim)Xq Xd f=(e-t0)/max(1e-9,lim-t0);T=T0*pow(T1/T0,f);if((it&65535)==0)Dq=Q+G,bw(),rb(0,n);kap=Dq/B;}it++;int len=1;while(len<4&&(rn()&1))len++;if(rn()<1288490188u){int u=ri(n),v=co[u*K+ri(K)];int a=ps[u],b=ps[v];if(b==a+1)Xk int Lb,Mb,Rb;Xo s2=rn()&1;if(b>a){if(s2)Lb=a+1,Mb=b,Rb=min(n,b+len);else Lb=max(0,a-len+1),Mb=a+1,Rb=b;}else{if(s2)Lb=b,Mb=min(a,b+len),Rb=a+1;else Lb=b,Mb=max(b+1,a-len+1),Rb=a+1;}if(!(Lb<Mb&&Mb<Rb))Xk Xd dC=(PO[Rb]-PO[Mb])*(PP[Mb]-PP[Lb])-(PO[Mb]-PO[Lb])*(PP[Rb]-PP[Mb]),d=rl(Lb,Mb,Rb,Wp,M)-kap*dC;if(d<0&&d<T*lg[rn()&65535])Xk int lb=Mb-Lb,lc=Rb-Mb,ok=1;Xf k=Lb;k<Mb&&ok;k++)ok=k+lc<=r[p[k]];Xf k=Mb;k<Rb&&ok;k++)ok=k-lb>=l[p[k]];if(ok&&hasE){if(lb<=lc){Xf k=Lb;k<Mb&&ok;k++)Xf v:sc[p[k]])ok&=!(ps[v]>=Mb&&ps[v]<Rb);}else Xf k=Mb;k<Rb&&ok;k++)Xf u:pr[p[k]])ok&=!(ps[u]>=Lb&&ps[u]<Mb);}if(ok)ap(Lb,Mb,Rb,dC);Xk}int i;if(rn()<1288490188u){int a= -1,b= -1;Xg av=1e30f,bv=1e30f;Xf t=0;t<6;t++){int q=1+ri(n-1);if(lk[q-1]<av)av=lk[q-1],a=q;}Xf t=0;t<6;t++){int q=a+5+ri(56);if(q>n)Xk Xg v=q<n?lk[q-1]:0.f;if(v<bv)bv=v,b=q;}if(b<0)Xk i=a;len=b-a;}else{i=ri(n-len+1);int j=ri(n-len+1);Xw sv=[&](int q){Xr(q?lk[q-1]:0.f)+lk[q+len-1];};if(sv(j)<sv(i))i=j;}Xc int x1=p[i],xl=p[i+len-1],b0=i+len;Xg rm=0;if(i)rm-=w(p[i-1],x1);if(b0<n)rm-=w(xl,p[b0]);if(i&&b0<n)rm+=w(p[i-1],p[b0]);Xc Xd OX=PO[b0]-PO[i],PX=PP[b0]-PP[i];int lo= -n,hi=n,nm=n,pm= -1,nf=0,pf=0;Xf k=i;k<b0;k++){lo=max(lo,-FL[k]);hi=min(hi,FR[k]);nf|=NS[k]<b0;pf|=PS[k]>=i;nm=min(nm,NS[k]);pm=max(pm,PS[k]);}Xc Xg*r1=WTp+x1*M,*r2=Wp+xl*M,Tf=(Xg)T,bv=gp[rn()&GM]*Tf;Xc U4 g0=rn();Xc Xg a1=(Xg)(kap*PX),a2=(Xg)(kap*OX),c0=a2*Pf[b0]-a1*Of[b0];Xc I8 LN=(I8){}+len;Xc F8 A1=Z8+a1,A2=Z8+a2,TF=Z8+Tf;F8 mx=NG,mi=Z8;Xw val=[&](int g,U4 go){F8 k8,o8,p8,g8;ld(k8,lk+g);ld(o8,Of+g+1);ld(p8,Pf+g+1);ld(g8,gp+(go&GM));Xr ga(r1,P4+g)+ga(r2,P4+g+1)-k8-(A1*o8-A2*p8)+g8*TF;};{int je=min(min(n,b0+DM),hi+b0),js=max(b0,lo+b0-1);if(hasE){if(!nf)je=min(je,nm);else Xf k=i;k<b0;k++)Xf v:sc[p[k]])if(ps[v]>=b0)je=min(je,ps[v]);}Xf j=b0;j<min(js,je);j++)if(FL[j]<len){je=j;Xq}F8 lm=Z8+(Xg)je;Xf j=js;j<je;j+=4){I8 fl;memcpy(&fl,FL+j,4*4);I8 bl=fl<LN;if(any(bl)){int t=0;while(!bl[t])t++;lm=Z8+(Xg)min(je,j+t);je=j;}F8 jj=IO+(Xg)j,v=jj<lm?val(j,g0+j):NG;I8 m=v>mx;mx=m?v:mx;mi=m?jj:mi;}}{int je=max(max(-1,i-DM-1),lo+i-1),js=min(i-1,hi+i);if(hasE){if(!pf)je=max(je,pm);else Xf k=i;k<b0;k++)Xf u:pr[p[k]])if(ps[u]<i)je=max(je,ps[u]);}Xf j=i-1;j>max(js,je);j--)if(FR[j]<len){je=j;Xq}F8 fo=Z8+(Xg)je;Xf j=js-4+1;j+4-1>je;j-=4){I8 fr;memcpy(&fr,FR+j,4*4);F8 jj=IO+(Xg)j;I8 bl=(fr<LN)&(jj>fo);if(any(bl)){int t=4-1;while(!bl[t])t--;fo=Z8+(Xg)(j+t);je=j+4-1;}F8 v=jj>fo?val(j-1,g0+7919u+j):NG;I8 m=v>mx;mx=m?v:mx;mi=m?jj:mi;}}Xg bt=mx[0];Xf t=1;t<4;t++)bt=max(bt,mx[t]);if(bt< -1e29f||rm+bt-c0<=bv)Xk int bj=0;Xf t=0;t<4;t++)if(mx[t]==bt){bj=(int)mi[t];Xq}if(bj>=b0)ap(i,b0,bj+1,(PO[bj+1]-PO[b0])*PX-OX*(PP[bj+1]-PP[b0]));else ap(bj,i,b0,OX*(PP[i]-PP[bj])-(PO[i]-PO[bj])*PX);}Xr bo> -1e299?bs:Xv<int>();}__attribute__((optimize("O1"))) int main(){Xw start=Clock::now();Xd Y1=4.75;if(Xc char*s=getenv("ROUTE_SECONDS"))Y1=max(0.001,atof(s));Xc Xd cpu0=processCpuSeconds(),wallCap=Y1*1.4;Xw Xe=[&](){Xd Ys=chrono::duration<Xd>(Clock::now()-start).count();Xr max(processCpuSeconds()-cpu0,Ys*Y1/wallCap);};Xd tuEnd=0;Xw tuF=[&](){Xr Xe()>tuEnd;};Yb=[&](){Xr Xe();};ios::sync_with_stdio(false);cin.tie(nullptr);FastInput fi;int n=fi.number();ll L=fi.number(),B=fi.number();if(n<1||n>500)Xr 1;Xv<ll>o(n),pin(n),pout(n);Xd Q=0;Xf i=0;i<n;i++){Q+=fi.number();o[i]=fi.number();pin[i]=fi.number();pout[i]=fi.number();}Xv<Xv<Xd>>S(n,Xv<Xd>(n)),R=S;for(Xw&row:S)for(Xw&x:row)x=fi.number();for(Xw&row:R)for(Xw&x:row)x=fi.number();int m=fi.number();Xv<Xv<int>>out(n),in(n);Xv<Xv<Xo>>Yr(n,Xv<Xo>(n));Xf k=0,u,v;k<m;k++){u=fi.number()-1;v=fi.number()-1;out[u]. Xp(v);in[v]. Xp(u);Yr[u][v]=true;}Xv<int>l(n),r(n);Xf i=0;i<n;i++){l[i]=fi.number()-1;r[i]=fi.number()-1;}Xv<int>deg(n),top;Xf i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top. Xp(i);}Xf t=0;t<n;t++)Xf v:out[top[t]])if(!--deg[v])top. Xp(v);Xf u:top)Xf v:out[u])l[v]=max(l[v],l[u]+1);Xf t=n-1;t>=0;t--)Xf v:out[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);Xv<int>p;Xv<Xo>used(n);Xf t=0;t<n;t++){int a=-1;Xf u=0;u<n;u++)if(!used[u]&&l[u]<=t&&(a<0||r[u]<r[a]||(r[u]==r[a]&&o[u]*pin[a]<o[a]*pin[u])))a=u;if(a<0||r[a]<t){cerr<<"{\"error\":\"interval construction failed\"}\n";Xr 2;}used[a]=true;p. Xp(a);}if(n>40&&!getenv("ROUTE_NOLS")){Xd a1=0,a2=0,a3=0,a4=0,a5=0,np=Xd(n)*(n-1);Xf a=0;a<n;a++)Xf b=0;b<n;b++)if(a!=b){Xd x=S[a][b],y=S[b][a];a1+=x;a2+=y;a3+=x*x;a4+=y*y;a5+=x*y;}Xd vx=a3/np-(a1/np)*(a1/np),vy=a4/np-(a2/np)*(a2/np);if(vx>1e-9&&vy>1e-9&&(a5/np-(a1/np)*(a2/np))/sqrt(vx*vy)>.3){Xv<int>hb=hbLS(n,L,B,Q,o,pin,pout,S,R,out,in,l,r,Xe,Y1-.02,getenv("ROUTE_SEED")?strtoull(getenv("ROUTE_SEED"),nullptr,10):2291ULL,p);if(!hb.empty()){string s;Xf k=0;k<n;k++){s+=to_string(hb[k]+1);s+=(k+1==n?'\n':' ');}fputs(s.c_str(),stdout);Xr 0;}}}struct Eval{ll c=0;Xd g=0,e=0;};Xw eval=[&](Xc Xv<int>&a){Eval z;ll tok=L;Xf k=0;k<n;k++){int u=a[k];z.c+=pin[u]*tok+pout[u]*o[u];tok+=o[u];if(k){z.g+=S[a[k-1]][u];z.e+=R[a[k-1]][u];}}Xr z;};Xd U=Q+100*(n-1);Xw YJ=[&](Eval z){Xr z.c>B?0.:100*(U>0?(Q+z.g)/U:1.)*exp(-Xd(z.c)/B-.002*z.e);};Xw obj=[&](Eval z,Xo costOnly){Xr costOnly?-Xd(z.c)/B:log(max(1e-100,Q+z.g))-LAMC*Xd(z.c)/B-LAMR*.002*z.e-(z.c>B?(30.)*Xd(z.c-B)/B:0.);};Xc ll Bsoft=B+ll(Xd(B)*(0.));Eval Y4=eval(p),YL=Y4,minE=Y4;Xv<int>Y7=p,minP=p;Xo Kq3=Y4.c<=B;Xd initial=YJ(Y4);Xu Yo=0,Yp=0,Yl=0,updates=0,beamPasses=0,beamTrials=0,beamGains=0;Xw Ym=[&](){if(Y4.c<minE.c){minE=Y4;minP=p;}if(Y4.c<=B&&(!Kq3||YJ(Y4)>YJ(YL)+1e-12)){Kq3=true;Y7=p;YL=Y4;updates++;}};Xo unconstrained=m==0;Xf u=0;u<n;u++)unconstrained&=l[u]==0&&r[u]==n-1;Xo YW=false;{Xd sm=0,mx=0;Xf a=0;a<n;a++){Xd rm=0;Xf b=0;b<n;b++)if(a!=b){sm+=S[a][b];rm=max(rm,S[a][b]);}mx+=rm;}YW=n>1&&sm/(Xd(n)*(n-1))<.3*mx/n;if(YW){Xd gm=0;Xf a=0;a<n;a++)Xf b=0;b<n;b++)if(a!=b)gm=max(gm,(Xd)S[a][b]);Xl cnt=0;Xf a=0;a<n;a++)Xf b=0;b<n;b++)if(a!=b&&S[a][b]>=.5*gm)cnt++;gStrongRow=Xd(cnt)/n;}if(YW&&SPNEW0&&gStrongRow>=SPMINROW0&&Q<=10.*n)LAMC=2.0;}if(!unconstrained&&n>10&&1&&YW){Xv<int>rem;rem.reserve(n);Xv<int>heap;heap.reserve(n);Xv<int>byL(n);iota(byL. Xb(),byL.end(),0);sort(byL. Xb(),byL.end(),[&](int a,int b){Xr l[a]<l[b];});Xv<char>done(n);Xw feasibleRest=[&](int k,int skip)->Xo{heap.clear();Xt ptr=0;Xf pos=k;pos<n;pos++){while(ptr<byL.size()&&l[byL[ptr]]<=pos){int u=byL[ptr++];if(!done[u]&&u!=skip){heap. Xp(u);push_heap(heap. Xb(),heap.end(),[&](int a,int b){Xr r[a]>r[b];});}}if(heap.empty())Xr false;pop_heap(heap. Xb(),heap.end(),[&](int a,int b){Xr r[a]>r[b];});int u=heap.back();heap.pop_back();if(r[u]<pos)Xr false;}Xr true;};Xv<int>starts(n);iota(starts. Xb(),starts.end(),0);mt19937 startRng(2291);shuffle(starts. Xb(),starts.end(),startRng);Xc Xd weights[]={0.,.0625,.125,.25,.5,1.,2.};Xc Xd nnEnd=Y1*.03;Xf seed=0;seed<min(192,n*7)&&Xe()<nnEnd;seed++){Xd invQuality=1./max(1.,Q+YL.g),costPressure=weights[seed%7];Xv<int>a;fill(done. Xb(),done.end(),0);ll remO=accumulate(o. Xb(),o.end(),0LL),remP=accumulate(pin. Xb(),pin.end(),0LL);int first=starts[seed%n];Xo fail=false;Xv<pair<Xd,int>>cand;cand.reserve(n);Xf k=0;k<n;k++){cand.clear();int urgent=-1;Xf u=0;u<n;u++)if(!done[u]&&l[u]<=k){if(r[u]<k){fail=true;Xq}if(r[u]==k)urgent=u;Xd v=(k?S[a.back()][u]*invQuality-.002*R[a.back()][u]:0);v-=costPressure*(Xd(o[u])*remP-Xd(pin[u])*remO)/B;if(k==0&&u==first)v=1e50;cand. Xp({v,u});}if(fail)Xq int pick=-1;if(urgent>=0)pick=urgent;else{sort(cand. Xb(),cand.end(),[](Xc pair<Xd,int>&x,Xc pair<Xd,int>&y){Xr x.first>y.first;});for(Xt t=0;t<cand.size()&&t<8;t++){int u=cand[t].second;done[u]=1;Xo ok=feasibleRest(k+1,-1);done[u]=0;if(ok){pick=u;Xq}}if(pick<0){int best_=-1;for(Xw&x:cand){int u=x.second;if(best_<0||r[u]<r[best_])best_=u;}pick=best_;}}if(pick<0){fail=true;Xq}done[pick]=1;a. Xp(pick);remO-=o[pick];remP-=pin[pick];}if(fail||int(a.size())!=n)Xk Xv<int>ps(n);Xf k=0;k<n;k++)ps[a[k]]=k;Xo ok=true;Xf u=0;u<n&&ok;u++){if(ps[u]<l[u]||ps[u]>r[u])ok=false;Xf v:out[u])if(ps[u]>=ps[v])ok=false;}if(!ok)Xk p=a;Y4=eval(p);Ym();}}Xo exactCost=false;if(n>10&&n<=22&&Xe()<Y1*.3){unsigned count=1u<<n;Xc ll INF=(1LL<<62);Xv<ll>dp(count,INF);Xv<int>sums(count);Xv<unsigned char>YP(count,255);Xv<unsigned>pred(n);Xf u=0;u<n;u++)Xf v:in[u])pred[u]|=1u<<v;for(unsigned Y0=1;Y0<count;Y0++){unsigned bit=Y0&-Y0;sums[Y0]=sums[Y0^bit]+o[__builtin_ctz(bit)];}dp[0]=0;Xo complete=true;for(unsigned Y0=0;Y0<count;Y0++){if((Y0&4095)==0&&Xe()>Y1*.45){complete=false;Xq}if(dp[Y0]>B)Xk int k=__builtin_popcount(Y0);ll tok=L+sums[Y0];for(unsigned rem=(count-1)^Y0;rem;rem&=rem-1){int u=__builtin_ctz(rem);if((pred[u]&Y0)!=pred[u]||k<l[u]||k>r[u])Xk unsigned next=Y0|(1u<<u);ll value=dp[Y0]+pin[u]*tok+pout[u]*o[u];if(value<dp[next]){dp[next]=value;YP[next]=u;}}}if(dp.back()<=B){Xv<int>a;for(unsigned Y0=count-1;Y0;){int u=YP[Y0];a. Xp(u);Y0^=1u<<u;}reverse(a. Xb(),a.end());p=a;Y4=eval(p);Ym();exactCost=complete;}}Xd constructionScore=YJ(YL);Xo exact=false;if(n<=10){Xv<int>a;Xv<Xo>done(n);Xo timeout=false;function<void(ll,ll,Xd,Xd)>dfs=[&](ll tok,ll YN,Xd g,Xd e){if((++Yo&1023)==0&&Xe()>Y1){timeout=true;Xr;}if(timeout)Xr;int k=a.size();if(k==n){p=a;Y4={YN,g,e};Ym();Xr;}Xf u=0;u<n;u++)if(!done[u]&&r[u]<k)Xr;Xf u=0;u<n;u++)if(!done[u]&&l[u]<=k&&k<=r[u]){Xo ok=true;Xf v:in[u])if(!done[v]){ok=false;Xq}if(!ok)Xk ll nc=YN+pin[u]*tok+pout[u]*o[u];if(nc>B)Xk Xd ng=g+(k?S[a.back()][u]:0),ne=e+(k?R[a.back()][u]:0);done[u]=true;a. Xp(u);dfs(tok+o[u],nc,ng,ne);a.pop_back();done[u]=false;}};dfs(L,0,0,0);exact=!timeout;}if(!exact&&n>1){struct XS{Xu x;U4 operator()(){x^=x>>12;x^=x<<25;x^=x>>27;Xr U4((x*2685821657736338717ULL)>>32);}};XS rng{0x9E3779B97F4A7C15ULL^(getenv("ROUTE_SEED")?strtoull(getenv("ROUTE_SEED"),nullptr,10):2291ULL)};Xf w=0;w<8;w++)rng();Xw rb=[&](U4 k){Xr U4((Xu(rng())*k)>>32);};Xw unif=[&](){Xr(rng()+.5)/4294967296.;};Xv<Xv<int>>Yg(n);Xv<int>Kq2(n);Xv<ll>YS(n+1),YR(n+1);Xc Xo fastLegal=!unconstrained;Xv<int>TL(n+1,0),TR(n+1,0);int revDirty=0;Xw Yk=[&](int lo,int hi){revDirty=min(revDirty,max(0,lo-1));Xf k=lo;k<=hi;k++){int u=p[k];Kq2[u]=k;YS[k+1]=YS[k]+o[u];YR[k+1]=YR[k]+pin[u];}if(fastLegal)Xf k=lo;k<n;k++){int u=p[k];TL[k+1]=TL[k]+(l[u]>=k);TR[k+1]=TR[k]+(r[u]<=k);}};Xv<Xv<int>>Yh(n);int GP=3,GQ=1,GK=12,GT=4,GPRED=0;Xo YX=false;if(1&&n>40){ll hi=0;Xf a=0;a<n;a++)Xf b=0;b<n;b++)if(a!=b&&S[a][b]>=50)hi++;YX=Xd(hi)<.05*Xd(n)*(n-1)&&Q>10.*n;Xd sx=0,sy=0,sxx=0,syy=0,sxy=0;ll np=0;Xf a=0;a<n;a++)Xf b=a+1;b<n;b++){Xd x=S[a][b],y=S[b][a];sx+=x;sy+=y;sxx+=x*x;syy+=y*y;sxy+=x*y;np++;}Xd cxy=sxy/np-(sx/np)*(sy/np),vx=sxx/np-(sx/np)*(sx/np),vy=syy/np-(sy/np)*(sy/np);Xd sym=(vx>1e-12&&vy>1e-12)?cxy/sqrt(vx*vy):0;if(sym>.3)YX=true;}if(YX){GP=2;GPRED=1;LAMC=2.0;}Xc int GD=([&]{Xd gf=0.0;Xr gf>0?max(6,int(gf*n)):0;})();Xc Xd GDN=70;Xf u=0;u<n;u++){Yg[u].resize(n);iota(Yg[u]. Xb(),Yg[u].end(),0);sort(Yg[u]. Xb(),Yg[u].end(),[&](int a,int b){Xr S[u][a]/max(1.,Q+GDN*n)-.002*R[u][a]>S[u][b]/max(1.,Q+GDN*n)-.002*R[u][b];});}Xf u=0;u<n;u++){Yh[u].resize(n);iota(Yh[u]. Xb(),Yh[u].end(),0);sort(Yh[u]. Xb(),Yh[u].end(),[&](int a,int b){Xr S[a][u]/max(1.,Q+GDN*n)-.002*R[a][u]>S[b][u]/max(1.,Q+GDN*n)-.002*R[b][u];});}int fbUsed=0;Xd fbScore=0,fbSecUsed=0;int fbWUsed=0;Xv<int>fbBest;Eval fbE;Xo fbHave=false;Xc int FBMODE=1;Xo corrFam=false;if(n>40){Xd sx=0,sy=0,sxx=0,syy=0,sxy=0,np=Xd(n)*(n-1);Xf a=0;a<n;a++)Xf b=0;b<n;b++)if(a!=b){Xc Xd x=S[a][b],y=R[a][b];sx+=x;sy+=y;sxx+=x*x;syy+=y*y;sxy+=x*y;}Xc Xd vx=sxx/np-(sx/np)*(sx/np),vy=syy/np-(sy/np)*(sy/np);corrFam=vx>1e-12&&vy>1e-12&&(sxy/np-(sx/np)*(sy/np))/sqrt(vx*vy)>.5;if(corrFam){Xd g=500.0*vx/(sxy/np-(sx/np)*(sy/np))-Q;if(g>=15.0*(n-1)&&g<=90.0*(n-1))gStar=g;}}Xc Xo YY=YW&&!YX;gK0=YY?16:0;gHM=YY?32:16;if(n>22&&(!corrFam||gStar>0)&&((!YW&&!YX)||1)){Xc Xo Yv=!YW&&!YX;Xc int FBR=(Yv&&gStar>0?2:1);Xc Xd FBSEC=(Yv&&FBR>1?min<Xd>(4.55,Y1-Xe()-.15):YY||Yv?min<Xd>(4.5,Y1-Xe()-.2):min<Xd>(4.2,Y1-Xe()-.4));Xc int FBD=(YY?200:128),FBCAL=300;Xc int FBD1=(YY?200:FBD),FBD2=(YY?200:FBD),FBK=(YY?0:0);Xc int FBDUAL=0;Xc int FBWMAX=12000;Xv<Xd>SFb(Xz n*n),RFb(Xz n*n);Xf a=0;a<n;a++)Xf b=0;b<n;b++){SFb[Xz a*n+b]=S[a][b];RFb[Xz a*n+b]=R[a][b];}Xv<int>lt(l. Xb(),l.end()),rt(r. Xb(),r.end());{Xv<int>deg(n),top;Xf i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top. Xp(i);}for(Xt t=0;t<top.size();t++)Xf v:out[top[t]])if(!--deg[v])top. Xp(v);if((int)top.size()==n){Xf u:top)Xf v:out[u])lt[v]=max(lt[v],lt[u]+1);Xf t=n-1;t>=0;t--)Xf v:out[top[t]])rt[top[t]]=min(rt[top[t]],rt[v]-1);}}FBIn FI{n,L,B,Q,o.data(),pin.data(),pout.data(),SFb.data(),RFb.data(),&in,lt.data(),rt.data()};Yx=FBHT0;Yw=(YY?FBHBSP0:64);fbHK=12;Xc Xd fb0=Xe(),YZ=fb0+FBSEC;Xl lastC=0;Xw take=[&](Xc Xv<int>&cp)->Xd{if((int)cp.size()!=n)Xr-1.;Xv<int>ps(n,-1);Xf k=0;k<n;k++){if(cp[k]<0||cp[k]>=n||ps[cp[k]]>=0)Xr-1.;ps[cp[k]]=k;}Xf u=0;u<n;u++){if(ps[u]<l[u]||ps[u]>r[u])Xr-1.;Xf v:out[u])if(ps[u]>=ps[v])Xr-1.;}Eval z=eval(cp);if(z.c>B)Xr-1.;lastC=z.c;gLast=z.g;fbScore=max(fbScore,YJ(z));if(!fbHave||YJ(z)>YJ(fbE)){fbBest=cp;fbE=z;fbHave=true;}if(FBMODE==0&&(!Kq3||YJ(z)>YJ(YL))){Y7=cp;YL=z;Kq3=true;fbUsed=1;}Xr YJ(z);};YU=Yv?0.0:1.0;if(!Yv&&!YY){fbHG=FBHG10;fbHM=4;Yw=FBHB10;}Xd Gest=gStar>0?gStar:.92*100*(n-1);{gASM=3;gASR=.5;if(gASR>0){Xv<int>sk;YV(n,o,pin,S,R,out,in,l,r,1.0/max(1.0,Q+Gest),1,B,n,sk);}}if(gStar>0){Xd e1=-1,r1=-1,sl=-.76;Xf it=0;it<3;it++){gLast=-1;take((tuEnd=YZ,Yc(FI,60,FBD1,FBD2,FBK,1.0,gStar,tuF)));if(gLast<0)Xq Xc Xd e=gStar,rr=gLast;if(e1>0&&fabs(e-e1)>1.0*(n-1)){sl=(rr-r1)/(e-e1);sl=min(-.1,max(-3.,sl));}e1=e;r1=rr;gStar=(rr-sl*e)/(1-sl);gStar=min(100.0*(n-1),max(5.0*(n-1),gStar));}gLast=-1;gK=-sl;Gest=gStar;{Xv<int>sk;YV(n,o,pin,S,R,out,in,l,r,1.0/max(1.0,Q+Gest),1,B,n,sk);}}Xd t1=Xe();Xd s1=take((tuEnd=YZ,Yc(FI,FBCAL,FBD1,FBD2,FBK,1.0,Gest,tuF)));if(s1<0&&gK0){gK0=0;t1=Xe();s1=take((tuEnd=YZ,Yc(FI,FBCAL,FBD1,FBD2,FBK,1.0,Gest,tuF)));}Xd tc=max(1e-4,Xe()-t1);int rounds=FBR;Xc int SPR=1;if(YY&&SPR>1)rounds=SPR;Xc Xd fbHard=min(YZ+.3,Y1-.12);fbKill=Y1-.06;Xd Yz=1.3;Xo Ys=false;{Xv<int>so(n);iota(so. Xb(),so.end(),0);sort(so. Xb(),so.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];Xr x!=y?x<y:a<b;});Xc Xl csm=eval(so).c;Ys=s1<0||Xd(B-lastC)<0.5*Xd(lastC-csm);
if(Ys){Xc int PW=100;
Xc Xd lamEnd=fb0+FBSEC*.45;
Xd tcA=0;Xw probe=[&](Xd lam){if(fbHave){if(gStar>0&&gLast>=0){gStar=(gK*gStar+gLast)/(1+gK);gLast=-1;}Gest=gStar>0?gStar:fbE.g;}Xc Xd tp=Xe();Xc Xd sc=take((tuEnd=YZ,Yc(FI,PW,FBD1,FBD2,FBK,lam,Gest,tuF)));if(sc>=0)tcA=max(tcA,(Xe()-tp)*FBCAL/(Xd)PW);Xr sc;};Xd bS=s1;int worse=0;Xd lam=1.0;Xf it=0;it<16&&Xe()<lamEnd;it++){lam*=1.6;Xc Xd sc=probe(lam);if(sc>bS){bS=sc;Yz=lam;worse=0;}else if(sc>=0&&++worse>=(Yz>1?1:2))Xq}for(Xd e:{.5,.25}){Xc Xd Y8=Yz;for(Xd sg:{-1.,1.}){if(Xe()>lamEnd)Xq Xc Xd l2=Y8*pow(1.6,sg*e);if(l2<1)Xk Xc Xd sc=probe(l2);if(sc>bS){bS=sc;Yz=l2;}}}if(tcA>0)tc=max(tc,tcA);if(rounds<2)rounds=2;}}Xc Xd R0F=0.5;Xf rd=0;rd<rounds;rd++){Xd remain=YZ-Xe();if(remain<.05)Xq Xc Xd shr=(rounds==2&&!YY&&!Ys&&rd==0)?2*R0F:1.0;Xc Xd Wp=FBCAL*(remain/(rounds-rd))*shr/tc;int Wm=(int)min<Xd>(FBWMAX,Wp*(rd>0&&!YY?.74:.85));if(Wm<=FBCAL&&rd==0&&!fbCtl)Xq Wm=max(Wm,200);if(fbCtl){Y3=Wm;Wm=(int)min<Xd>(FBWMAX,max(200.0,Wp*3));Ya=Xe()+remain/(rounds-rd)*shr*.96;}fbWUsed=Wm;if(fbHave){if(gStar>0&&gLast>=0){gStar=(gK*gStar+gLast)/(1+gK);gLast=-1;}Gest=gStar>0?gStar:fbE.g;}if((rd>0||(Yv&&gStar<0))&&!YY){YU=1.0;fbHG=FBHG10;fbHM=4;Yw=FBHB10;}if(YY){Yx=FBHT0;Yw=FBHBSP0;YU=1.0;fbAG=32;}Yy=rd;Xc Xd tr0=Xe();Xc Xd sr=take((tuEnd=fbHard,Yc(FI,Wm,FBD1,FBD2,FBK,Yz,Gest,tuF)));if(Ys&&sr<0)Yz*=1.3;if(Ya>0){if(sr>=0&&fbWavg>=4*FBCAL)tc=(Xe()-tr0)*FBCAL/fbWavg;Ya=0;}else if(Wm>=4*FBCAL)tc=max(tc,(Xe()-tr0)*FBCAL/(Xd)Wm);}Yy=7;fbHG=0;fbHM=0;fbSecUsed=Xe()-fb0;}p=Kq3?Y7:minP;Y4=eval(p);Yk(0,n-1);Xw at=[&](int k){Xr k<0||k>=n?-1:p[k];};Xv<Xd>SF(Xt(n)*n),RF(Xt(n)*n);Xf a=0;a<n;a++)Xf b=0;b<n;b++){SF[Xt(a)*n+b]=S[a][b];RF[Xt(a)*n+b]=R[a][b];}Xc Xd*SFp=SF.data();Xc Xd*RFp=RF.data();Xw s=[&](int a,int b){Xr a<0||b<0?0.:SFp[a*n+b];};Xw rr=[&](int a,int b){Xr a<0||b<0?0.:RFp[a*n+b];};Xd finishReserve=3.2;if(n<=22)finishReserve=.65;{Xv<int>so(n);iota(so. Xb(),so.end(),0);sort(so. Xb(),so.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];Xr x!=y?x<y:a<b;});long Xd cs=0,cr=0,t=0;Xf k=0;k<n;k++){cs+=t*pin[so[k]];t+=o[so[k]];}t=0;Xf k=n-1;k>=0;k--){cr+=t*pin[so[k]];t+=o[so[k]];}gSpread=Xd((cr-cs)/(long Xd)B);Xd fl=0.0;if(fl>0&&gSpread<0.6&&!YX&&!YW){LAMC=fl;gFlat=1;}}Xv<Xv<int>>nb2(n),pnb2(n);{Xd df=1.0;int KK=min(n-1,(16));Xv<int>smo(n);iota(smo. Xb(),smo.end(),0);sort(smo. Xb(),smo.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];Xr x!=y?x<y:a<b;});Xv<int>srk(n);Xf k=0;k<n;k++)srk[smo[k]]=k;int D=df>=1?n:max(4,int(df*n));Xf u=0;u<n;u++){Xf v:Yg[u]){if(v==u)Xk int d=srk[v]-srk[u];if(d<-D||d>D)Xk if(r[v]<l[u]+1)Xk nb2[u]. Xp(v);if((int)nb2[u].size()>=KK)Xq}Xf v:Yh[u]){if(v==u)Xk int d=srk[v]-srk[u];if(d<-D||d>D)Xk if(l[v]>r[u]-1)Xk pnb2[u]. Xp(v);if((int)pnb2[u].size()>=KK)Xq}if(nb2[u].empty())nb2[u]. Xp(Yg[u][0]==u?Yg[u][1%n]:Yg[u][0]);if(pnb2[u].empty())pnb2[u]. Xp(Yh[u][0]==u?Yh[u][1%n]:Yh[u][0]);}}Xc Xo spFam=YW&&!YX;Xc int SPNEW=(SPNEW0&&gStrongRow>=SPMINROW0);Xc int CHP=(4),CHQ=((spFam&&SPNEW)?2:0),CT=(3),CHMAX=(64);Xv<char>Yq;if(CHQ){Yq.assign(Xt(n)*n,0);Xf u=0;u<n;u++){int c=0;Xf v:Yg[u]){if(v==u)Xk if(c++>=CT)Xq Yq[Xt(u)*n+v]=1;}c=0;Xf v:Yh[u]){if(v==u)Xk if(c++>=CT)Xq Yq[Xt(v)*n+u]=1;}}}Xc int ORP=(4),ORQ=(spFam&&!SPNEW)?0:(3),ORL=max(1,(6)),ORD=max(1,(12)),ORGP=(2),ORGQ=(2),ORK=(5);Xd epochStart=Xe(),temp=1;Xo mode=!Kq3;Xc Xo spNew=spFam&&SPNEW;if((YX||spNew))finishReserve=.6;Xd epochLength=((YX||spNew)?max(.8,Y1-finishReserve-Xe()):.8);Xc Xd TRATIO=1e-4;Xd startTemp=(spNew?3.0:.5);while(true){if((Yo++&511)==0){Xd t=Xe();if(t>Y1-min((!Kq3||n<=22)?.65:finishReserve,Y1*((!Kq3||n<=22)?.30:(.8))))Xq if(t-epochStart>epochLength||mode!=!Kq3){epochStart=t;p=Kq3?Y7:minP;Y4=eval(p);Yk(0,n-1);mode=!Kq3;}Xd f=min(1.,(t-epochStart)/epochLength);temp=(mode?.025:startTemp/n)*pow(TRATIO,f);if(Y1-t<.10)temp=0;}{int a=-1,b=-1,c=-1;if(n>=4&&ORQ&&int(rb(U4(ORP)))<ORQ){int len=1+min(int(rb(U4(ORL))),int(rb(U4(ORL))));if(int(rb(U4(ORGP)))>=ORGQ){int d=1+min(int(rb(U4(ORD))),int(rb(U4(ORD))));a=int(rb(U4(n)));b=a+len;c=b+d;if(c>n)Xk if(rb(2)){int t=b;b=a+d;(void)t;}}else{int i=int(rb(U4(n))),x=p[i];int kind=int(rb(4));Xc Xw&nb=(kind<2)?nb2[x]:pnb2[x];int u=nb[int(rb(U4(min(ORK,(int)nb.size()))))];if(u==x)Xk int q=Kq2[u];if(CHQ&&int(rb(U4(CHP)))<CHQ){Xw Yf=[&](int st,int lim){int e=st+1;while(e<lim&&e-st<CHMAX&&Yq[Xt(p[e-1])*n+p[e]])e++;Xr e;};Xw bwd=[&](int en,int lim){int b0=en;while(b0>lim&&en-b0+1<CHMAX&&Yq[Xt(p[b0-1])*n+p[b0]])b0--;Xr b0;};if(kind==0){if(q>i){if(q==i+1)Xk a=i+1;b=q;c=Yf(q,n);}else{a=q;b=Yf(q,i);c=i+1;}}else if(kind==1){if(q>i){if(q==i+1)Xk a=bwd(i,0);b=i+1;c=q;}else{a=q;b=bwd(i,q+1);c=i+1;}}else if(kind==2){if(q<i){if(q==i-1)Xk a=bwd(q,0);b=q+1;c=i;}else{a=i;b=bwd(q,i+1);c=q+1;}}else{if(q<i){if(q==i-1)Xk a=q+1;b=i;c=Yf(i,n);}else{a=i;b=Yf(i,q);c=q+1;}}}else if(kind==0){if(q>i){if(q==i+1)Xk a=i+1;b=q;c=min(n,q+len);}else{a=q;b=min(i,q+len);c=i+1;}}else if(kind==1){if(q>i){if(q==i+1)Xk a=max(0,i-len+1);b=i+1;c=q;}else{a=q;b=max(q+1,i-len+1);c=i+1;}}else if(kind==2){if(q<i){if(q==i-1)Xk a=max(0,q-len+1);b=q+1;c=i;}else{a=i;b=max(i+1,q-len+1);c=q+1;}}else{if(q<i){if(q==i-1)Xk a=q+1;b=i;c=min(n,i+len);}else{a=i;b=min(q,i+len);c=q+1;}}if(!(a<b&&b<c))Xk}}else if(n>=4&&int(rb(U4(8)))==0){a=int(rb(U4((n-2))));b=min(n-1,a+2+int(int(rb(U4(min(12,n-2))))));c=b+1+int(rb(U4((n-b))));if(int(rb(U4(2)))){c=2+int(rb(U4((n-1))));b=max(1,c-2-int(int(rb(U4(min(12,c-1))))));a=int(rb(U4(b)));}}if(a>=0){ll oa=YS[b]-YS[a],pa=YR[b]-YR[a],ob=YS[c]-YS[b],pb=YR[c]-YR[b];Eval Y5=Y4;Y5.c+=ob*pa-oa*pb;if(Kq3&&Y5.c>Bsoft)Xk int x=at(a-1),af=at(a),al=at(b-1),bf=at(b),bl=at(c-1),y=at(c);Y5.g+=s(x,bf)+s(bl,af)+s(al,y)-s(x,af)-s(al,bf)-s(bl,y);Y5.e+=rr(x,bf)+rr(bl,af)+rr(al,y)-rr(x,af)-rr(al,bf)-rr(bl,y);Xd Yj=obj(Y5,!Kq3)-obj(Y4,!Kq3);if(!(Yj>=0||(temp>0&&unif()<exp(Yj/temp))))Xk Xo ok=true;if(!unconstrained){Xf k=a;k<b;k++){int u=p[k],dest=k+c-b;if(dest<l[u]||dest>r[u]){ok=false;Xq}}if(ok)Xf k=b;k<c;k++){int u=p[k],dest=k-(b-a);if(dest<l[u]||dest>r[u]){ok=false;Xq}}if(ok&&m){if(b-a<=c-b){Xf k=a;k<b&&ok;k++)Xf v:out[p[k]])if(Kq2[v]>=b&&Kq2[v]<c){ok=false;Xq}}else{Xf k=b;k<c&&ok;k++)Xf v:in[p[k]])if(Kq2[v]>=a&&Kq2[v]<b){ok=false;Xq}}}}if(!ok)Xk Yp++;rotate(p. Xb()+a,p. Xb()+b,p. Xb()+c);Y4=Y5;Yk(a,c-1);Yl++;Ym();Xk}}int i=int(rb(U4(n))),j=int(rb(U4(n)));if(i==j)Xk if(rb(2)==0){int a=p[i],lo=l[a],hi=r[a];Xf u:in[a])lo=max(lo,Kq2[u]+1);Xf v:out[a])hi=min(hi,Kq2[v]-1);if(lo>hi)Xk j=lo+int(rb(hi-lo+1));if(i==j)Xk}if(int(rb(U4(3)))==0){j=clamp(i+int(int(rb(U4(21))))-10,0,n-1);if(i==j)Xk}if(int(rb(U4(GP)))<GQ){int anchor=int(rb(U4(n)));Xo predMove=GPRED&&int(rb(2));Xc Xw&nb=predMove?Yh[p[anchor]]:Yg[p[anchor]];int u=-1;if(GD>0){Xf t=0;t<GT;t++){int c=nb[int(rb(U4(min(GK,n-1))))];int d=Kq2[c]-anchor;if(d<=GD&&d>=-GD){u=c;Xq}}}if(u<0)u=nb[int(rb(U4(min(12,n-1))))];i=Kq2[u];if(predMove)j=anchor-(i<anchor);else j=anchor+(i>anchor);if(j>=n||j<0||i==j)Xk}Xo swapMove=int(rb(U4(4)))==0;int a=p[i],b=p[j];if(j<l[a]||j>r[a])Xk Eval Y5=Y4;Xo ok=true;ll so=0,sp=0;if(!swapMove){if(m){if(i<j){Xf v:out[a])if(Kq2[v]<=j){ok=false;Xq}}else{Xf u:in[a])if(Kq2[u]>=j){ok=false;Xq}}if(!ok)Xk}if(i<j){if(unconstrained||fastLegal){if(fastLegal&&TL[j+1]-TL[i+1]){Xk}so=YS[j+1]-YS[i+1];sp=YR[j+1]-YR[i+1];}else Xf k=i+1;k<=j;k++){int u=p[k];if(l[u]>k-1||Yr[a][u]){ok=false;Xq}so+=o[u];sp+=pin[u];}Y5.c+=pin[a]*so-o[a]*sp;}else{if(unconstrained||fastLegal){if(fastLegal&&TR[i]-TR[j]){Xk}so=YS[i]-YS[j];sp=YR[i]-YR[j];}else Xf k=j;k<i;k++){int u=p[k];if(r[u]<k+1||Yr[u][a]){ok=false;Xq}so+=o[u];sp+=pin[u];}Y5.c+=o[a]*sp-pin[a]*so;}if(!ok)Xk int pre=at(i-1),post=at(i+1),left=i<j?at(j):at(j-1),right=i<j?at(j+1):at(j);Y5.g+=-s(pre,a)-s(a,post)+s(pre,post)-s(left,right)+s(left,a)+s(a,right);Y5.e+=-rr(pre,a)-rr(a,post)+rr(pre,post)-rr(left,right)+rr(left,a)+rr(a,right);}else{if(i>j){std::swap(i,j);std::swap(a,b);}if(i<l[b]||i>r[b]||j<l[a]||j>r[a]||Yr[a][b])Xk if(m){Xf v:out[a])if(Kq2[v]<=j){ok=false;Xq}Xf u:in[b])if(Kq2[u]>=i){ok=false;Xq}if(!ok)Xk}if(unconstrained||fastLegal){so=YS[j]-YS[i+1];sp=YR[j]-YR[i+1];}else Xf k=i+1;k<j;k++){int u=p[k];if(Yr[a][u]||Yr[u][b]){ok=false;Xq}so+=o[u];sp+=pin[u];}if(!ok)Xk Y5.c+=(o[b]-o[a])*sp+(pin[a]-pin[b])*so+o[b]*pin[a]-o[a]*pin[b];array<int,4>ks={i-1,i,j-1,j};sort(ks. Xb(),ks.end());Xw newAt=[&](int k){Xr k==i?b:k==j?a:at(k);};int YO=-2;Xf k:ks){if(k==YO||k<0||k>=n-1)Xk YO=k;Y5.g+=s(newAt(k),newAt(k+1))-s(at(k),at(k+1));Y5.e+=rr(newAt(k),newAt(k+1))-rr(at(k),at(k+1));}}Yp++;if(Kq3&&Y5.c>Bsoft)Xk Xd Yj=obj(Y5,!Kq3)-obj(Y4,!Kq3);if(Yj>=0||(temp>0&&unif()<exp(Yj/temp))){if(swapMove)std::swap(p[i],p[j]);else if(i<j)rotate(p. Xb()+i,p. Xb()+i+1,p. Xb()+j+1);else rotate(p. Xb()+j,p. Xb()+i,p. Xb()+i+1);Y4=Y5;Yk(min(i,j),max(i,j));Yl++;Ym();}}if(fbHave&&(!Kq3||YJ(fbE)>YJ(YL)+1e-12)){Y7=fbBest;YL=fbE;Kq3=true;p=Y7;Y4=YL;Yk(0,n-1);}if(Kq3&&n>22){struct BeamState{array<int,500>YM;Eval e;Xu hash;};struct Proposal{int YP,j,len;Eval e;Xd merit;Xu hash,key;};Xv<array<Xu,8>>predecessorBits(n),successorBits(n);Xf a=0;a<n;a++){Xf u:in[a])predecessorBits[a][u/64]|=1ULL<<(u%64);Xf u:out[a])successorBits[a][u/64]|=1ULL<<(u%64);}array<Xu,500>nodeHash;Xu h=0x243f6a8885a308d3ULL;Xf u=0;u<n;u++){h^=h<<7;h^=h>>9;h^=h<<8;nodeHash[u]=h;}Xc Xu Y8=0x9e3779b97f4a7c15ULL;Xu invBase=Y8;Xf i=0;i<6;i++)invBase*=2-Y8*invBase;array<Xu,501>power;power[0]=1;Xf i=1;i<=n;i++)power[i]=power[i-1]*Y8;Xd deadline=Y1-min(.12,Y1*.08);int pass=0;int exchangeRange=32;exchangeRange=clamp(exchangeRange,0,128);if(YW)exchangeRange=0;Xv<int>proposalIndex;Xv<Xu>proposalKey;Xv<BeamState>beam,next;Xv<Proposal>Yi;while(Xe()<deadline){Xo Kq1=pass++%2;beamPasses++;Xc Xd beamLam=YW?min(LAMC,(1.0)):YX?LAMC:(Xe()>Y1-(1.0))?min(LAMC,(1.0)):LAMC;int width=256;int horizon=12+(pass%3)*6;int maxBlock=3;width=clamp(width,1,1024);horizon=clamp(horizon,1,64);maxBlock=clamp(maxBlock,1,4);int tableSize=1;while(tableSize<2*width*(horizon*maxBlock+2*exchangeRange))tableSize*=2;proposalIndex.resize(tableSize);proposalKey.resize(tableSize);BeamState initialState{};copy(Y7. Xb(),Y7.end(),initialState.YM. Xb());initialState.e=eval(Y7);Xf d=0;d<n;d++)initialState.hash+=nodeHash[Y7[Kq1?n-1-d:d]]*power[d];beam.assign(1,initialState);Xd Y6=1./max(1.,Q+initialState.e.g);Xf step=0;step<n&&Xe()<deadline;step++){fill(proposalIndex. Xb(),proposalIndex.end(),-1);int k=Kq1?n-1-step:step;Yi.clear();Xf YP=0;YP<int(beam.size());YP++){Xc Xw&state=beam[YP];Xc Xw&YM=state.YM;Xw node=[&](int t){Xr t<0||t>=n?-1:YM[t];};ll so=0,sp=0;array<Xu,8>crossedBits{};Xu prefixHash=0;int crossingSlack=n;Xf dist=0;dist<horizon;dist++){int j=k+(Kq1?-dist:dist);if(j<0||j>=n)Xq int a=YM[j];if(dist){int t=j+(Kq1?1:-1),crossed=YM[t];so+=o[crossed];sp+=pin[crossed];crossingSlack=min(crossingSlack,Kq1?t-l[crossed]:r[crossed]-t);if(crossingSlack<1)Xq crossedBits[crossed/64]|=1ULL<<(crossed%64);prefixHash+=nodeHash[crossed]*power[dist-1];}ll blockO=0,blockP=0;Xu selectedHash=0,extrasHash=0;Xf len=1;len<=(dist?maxBlock:1);len++){int t=j+(Kq1?1-len:len-1),YT=k+(Kq1?1-len:len-1);if(t<0||t>=n||len>crossingSlack)Xq int u=YM[t];if(YT<l[u]||YT>r[u])Xq Xo ok=true;if(m){Xc Xw&bits=Kq1?successorBits[u]:predecessorBits[u];Xf word=0;word<(n+63)/64;word++)if(bits[word]&crossedBits[word]){ok=false;Xq}}if(!ok)Xq blockO+=o[u];blockP+=pin[u];selectedHash+=nodeHash[u]*power[dist+len-1];if(len>1)extrasHash+=nodeHash[u]*power[len-2];Eval z=state.e;if(dist){z.c+=(Kq1?1:-1)*(blockP*so-blockO*sp);if(z.c>B)Xk int lo=Kq1?j-len+1:k,cut=Kq1?j+1:j,hi=Kq1?k+1:j+len;int pre=node(lo-1),af=node(lo),al=node(cut-1),bf=node(cut),bl=node(hi-1),post=node(hi);z.g+=s(pre,bf)+s(bl,af)+s(al,post)-s(pre,af)-s(al,bf)-s(bl,post);z.e+=rr(pre,bf)+rr(bl,af)+rr(al,post)-rr(pre,af)-rr(al,bf)-rr(bl,post);}Xu hash=extrasHash+power[len-1]*prefixHash+(state.hash-prefixHash-selectedHash)*invBase;Xu key=hash^(nodeHash[a]*Y8);Xd merit=Y6*z.g-LAMR*.002*z.e-beamLam*Xd(z.c)/B;int bucket=int((key^(key>>32))&Xu(tableSize-1));while(proposalIndex[bucket]>=0&&proposalKey[bucket]!=key)bucket=(bucket+1)&(tableSize-1);int index=proposalIndex[bucket];if(index<0){proposalIndex[bucket]=int(Yi.size());proposalKey[bucket]=key;Yi. Xp({YP,j,len,z,merit,hash,key});}else if(merit>Yi[index].merit)Yi[index]={YP,j,len,z,merit,hash,key};Yo++;Yp++;beamTrials++;}}ll crossedO=0,crossedP=0;array<Xu,8>crossed{};int range=exchangeRange;Xf dist=1;dist<range&&step+dist<n;dist++){int before=k+(Kq1?1-dist:dist-1),bnode=YM[before];crossedO+=o[bnode];crossedP+=pin[bnode];crossed[bnode/64]|=1ULL<<(bnode%64);int j=k+(Kq1?-dist:dist);ll of=0,pf=0,oa=0,pa=0;Xu change=0;array<Xu,8>frontBits{},chosenBits{};Xf length=1;length<=2&&length<=dist&&step+dist+length<=n;length++){int offset=length-1,fp=k+(Kq1?-offset:offset),ap=j+(Kq1?-offset:offset);int f=YM[fp],a=YM[ap];of+=o[f];pf+=pin[f];oa+=o[a];pa+=pin[a];frontBits[f/64]|=1ULL<<(f%64);chosenBits[a/64]|=1ULL<<(a%64);change+=(nodeHash[a]-nodeHash[f])*(power[offset]-power[dist+offset]);Xo ok=true;Xf t=0;t<length;t++){int x=k+(Kq1?-t:t),y=j+(Kq1?-t:t),u=YM[x],v=YM[y];if(y<l[u]||y>r[u]||x<l[v]||x>r[v]){ok=false;Xq}if(m){Xc Xw&reqChosen=Kq1?successorBits[v]:predecessorBits[v];Xc Xw&reqFront=Kq1?predecessorBits[u]:successorBits[u];Xf w=0;w<(n+63)/64;w++){if((reqChosen[w]&crossed[w])||(reqFront[w]&((crossed[w]&~frontBits[w])|chosenBits[w]))){ok=false;Xq}}}}if(!ok)Xk ll middleO=crossedO-of,middleP=crossedP-pf;ll oleft=Kq1?oa:of,pleft=Kq1?pa:pf;ll oright=Kq1?of:oa,pright=Kq1?pf:pa;Eval z=state.e;z.c+=(oright-oleft)*middleP+(pleft-pright)*middleO+oright*pleft-oleft*pright;if(z.c>B)Xk int lo=Kq1?j-length+1:k,hi=Kq1?k-length+1:j;Xw newNode=[&](int t){Xr t>=lo&&t<lo+length?node(t+hi-lo):t>=hi&&t<hi+length?node(t-hi+lo):node(t);};int indices[4]={lo-1,lo+length-1,hi-1,hi+length-1},previous=-2;Xf t:indices){if(t==previous||t<0||t>=n-1)Xk previous=t;z.g+=s(newNode(t),newNode(t+1))-s(node(t),node(t+1));z.e+=rr(newNode(t),newNode(t+1))-rr(node(t),node(t+1));}Xu hash=(state.hash+change-nodeHash[YM[j]])*invBase;Xu key=hash^(nodeHash[YM[j]]*Y8);Xd merit=Y6*z.g-LAMR*.002*z.e-beamLam*Xd(z.c)/B;int bucket=int((key^(key>>32))&Xu(tableSize-1));while(proposalIndex[bucket]>=0&&proposalKey[bucket]!=key)bucket=(bucket+1)&(tableSize-1);int index=proposalIndex[bucket];if(index<0){proposalIndex[bucket]=int(Yi.size());proposalKey[bucket]=key;Yi. Xp({YP,j,-length,z,merit,hash,key});}else if(merit>Yi[index].merit)Yi[index]={YP,j,-length,z,merit,hash,key};Yo++;Yp++;beamTrials++;}}}int keep=min(width,int(Yi.size()));partial_sort(Yi. Xb(),Yi. Xb()+keep,Yi.end(),[](Xc Proposal&a,Xc Proposal&b){Xr a.merit!=b.merit?a.merit>b.merit:a.key<b.key;});next.clear();next.reserve(keep);Xf choice=0;choice<keep;choice++){Xc Xw&proposal=Yi[choice];BeamState state=beam[proposal.YP];int j=proposal.j,len=proposal.len;if(len<0){Xf t=0;t<-len;t++)swap(state.YM[k+(Kq1?-t:t)],state.YM[j+(Kq1?-t:t)]);}else if(j>k)rotate(state.YM. Xb()+k,state.YM. Xb()+j,state.YM. Xb()+j+len);if(len>0&&j<k)rotate(state.YM. Xb()+j-len+1,state.YM. Xb()+j+1,state.YM. Xb()+k+1);state.e=proposal.e;state.hash=proposal.hash;if(YJ(state.e)>YJ(YL)+1e-12){p.assign(state.YM. Xb(),state.YM. Xb()+n);Y4=state.e;Yl++;beamGains++;Ym();}next. Xp(state);}if(next.empty())Xq beam.swap(next);}}}p=Kq3?Y7:minP;Y4=eval(p);Yk(0,n-1);while(n>=4&&Xe()<Y1-min(.035,Y1*.04)){int k=min(n,10+int(int(rb(U4(3))))),first=int(rb(U4((n-k+1)))),count=1<<k;Xv<int>nodes(p. Xb()+first,p. Xb()+first+k),maskPred(k),sums(count);Xf u=0;u<k;u++)Xf v=0;v<k;v++)if(Yr[nodes[v]][nodes[u]])maskPred[u]|=1<<v;Xf Y0=1;Y0<count;Y0++){int bit=Y0&-Y0;sums[Y0]=sums[Y0^bit]+o[nodes[__builtin_ctz(unsigned(bit))]];}Xc Xd NEG=-1e100;Xv<Xd>dp(count*k,NEG);Xv<signed char>YP(count*k,-1);Xd weight=Kq3?1./max(1.,Q+Y4.g):0.;int left=at(first-1),right=at(first+k);ll tokens=L+YS[first];Xw reward=[&](int u,int v){Xr weight*s(u,v)-(Kq3?.002*rr(u,v):0.);};Xf u=0;u<k;u++)if(!maskPred[u]&&l[nodes[u]]<=first&&first<=r[nodes[u]])dp[(1<<u)*k+u]=reward(left,nodes[u])-Xd(pin[nodes[u]]*tokens+pout[nodes[u]]*o[nodes[u]])/B;Xf Y0=1;Y0<count;Y0++){int place=first+__builtin_popcount(unsigned(Y0));Xf u=0;u<k;u++)if(dp[Y0*k+u]>NEG/2){for(unsigned rem=(count-1)^Y0;rem;rem&=rem-1){int v=__builtin_ctz(rem),id=nodes[v];if((maskPred[v]&Y0)!=maskPred[v]||place<l[id]||place>r[id])Xk int index=(Y0|(1<<v))*k+v;Xd val=dp[Y0*k+u]+reward(nodes[u],id)-Xd(pin[id]*(tokens+sums[Y0])+pout[id]*o[id])/B;if(val>dp[index]){dp[index]=val;YP[index]=u;}}}}int YO=-1;Xd value=NEG;Xf u=0;u<k;u++){Xd v=dp[(count-1)*k+u]+reward(nodes[u],right);if(v>value){value=v;YO=u;}}if(YO<0)Xk Xv<int>candidate=p;int Y0=count-1;Xf place=first+k-1;place>=first;place--){candidate[place]=nodes[YO];int next=YP[Y0*k+YO];Y0^=1<<YO;YO=next;}Eval z=eval(candidate);Yo++;Yp++;if((!Kq3||z.c<=B)&&obj(z,!Kq3)>obj(Y4,!Kq3)+1e-12){p=candidate;Y4=z;Yk(first,first+k-1);Yl++;Ym();}}p=Kq3?Y7:minP;Y4=eval(p);Yk(0,n-1);Xo changed=true;while(changed&&Xe()<Y1){changed=false;Xf i=0;i<n;i++){if((i&7)==0&&Xe()>Y1)Xq int a=p[i],YT=i;Eval chosen=Y4;Xd chosenObj=obj(Y4,!Kq3);Xf dir:{-1,1}){ll so=0,sp=0;Xf j=i+dir;j>=0&&j<n;j+=dir){int u=p[j];if(j<l[a]||j>r[a])Xq if(dir==1?(l[u]>j-1||Yr[a][u]):(r[u]<j+1||Yr[u][a]))Xq so+=o[u];sp+=pin[u];Eval z=Y4;z.c+=(dir==1?1:-1)*(pin[a]*so-o[a]*sp);if(Kq3&&z.c>B)Xk int pre=at(i-1),post=at(i+1),left=dir==1?at(j):at(j-1),right=dir==1?at(j+1):at(j);z.g+=-s(pre,a)-s(a,post)+s(pre,post)-s(left,right)+s(left,a)+s(a,right);z.e+=-rr(pre,a)-rr(a,post)+rr(pre,post)-rr(left,right)+rr(left,a)+rr(a,right);Yo++;Yp++;Xd v=obj(z,!Kq3);if(v>chosenObj+1e-12){chosenObj=v;chosen=z;YT=j;}}}if(YT!=i){int j=YT;if(i<j)rotate(p. Xb()+i,p. Xb()+i+1,p. Xb()+j+1);else rotate(p. Xb()+j,p. Xb()+i,p. Xb()+i+1);Y4=chosen;Yk(min(i,j),max(i,j));Yl++;changed=true;Ym();}}}}if(!Kq3){Y7=minP;YL=eval(Y7);}else YL=eval(Y7);Xv<int>pos(n);Xf k=0;k<n;k++)pos[Y7[k]]=k;Xo valid=YL.c<=B;Xf u=0;u<n;u++){valid&=l[u]<=pos[u]&&pos[u]<=r[u];Xf v:out[u])valid&=pos[u]<pos[v];}Xf k=0;k<n;k++)cout<<Y7[k]+1<<(k+1==n?'\n':' ');cerr<<"{\"valid\":"<<(valid?"true":"false")<<",\"score\":"<<YJ(YL)<<"}\n";Xr 0;}
