#include <vector>
#include <algorithm>
#include <numeric>
#include <cstdint>
#include <cmath>
#include <cstring>
#include <functional>
struct FBIn{int n;long long L0,B;double Q;const long long*o,*pin,*pout;const double*S,*R;const std::vector<std::vector<int>>*preds;const int*l,*r;};
struct FBStat{double bestObj=-1e300;int steps=0;long long props=0;int dead=0;};
static double fbDyn=0;static int fbDynPeriod=8;
static double fbAuction=0;static int fbAuctionIterations=4;static bool fbDag=true;static bool fbMandatory=false;
static double fbHR=0,fbHG=0,fbHS=0;static double fbHT=0;static int fbHK=12,fbHB=128,fbHM=0;
static const std::vector<std::vector<int>>* fbAllow=nullptr;
static double fbLT=0;
static long long fbCostOff=0;
static int fbFC=0,fbFM=1,fbFP=4;
static double fbDK=1.0;
static int fbPC=0,fbLC=0;
static int fbInc=1,fbAG=8;
// width controller: with fbSoft>0 the beam starts at fbW0 states and re-fits its width every 4 steps so that it ends at time fbSoft (capacity W)
#define FBKMIN 8
static double fbKill=1e9;
static int fbSelA=1;static double fbSoft=0,fbWavg=0;static int fbW0=0,fbCtl=1;static std::function<double()> fbClock;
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
vector<double> dAl(n,0),dBe(n,0);
vector<double> pIn(n,0),pRg(n,0);if(potIn)for(int t=0;t<n;t++)pIn[t]=potIn[sm[t]];if(potReg)for(int t=0;t<n;t++)pRg[t]=potReg[sm[t]];
const bool useGood=K>0&&D2>D1;vector<uint64_t> good;
if(useGood){good.assign((size_t)n*WD,0);vector<int> id(n);for(int a=0;a<n;a++){int c=0;for(int b=0;b<n;b++)if(b!=a)id[c++]=b;int kk=min(K,c);const float*w=Wt.data()+(size_t)a*n;
partial_sort(id.begin(),id.begin()+kk,id.begin()+c,[&](int x,int y){return w[x]>w[y];});for(int i=0;i<kk;i++)good[(size_t)a*WD+(id[i]>>6)]|=1ULL<<(id[i]&63);}}
vector<unsigned char> adjacency((size_t)n*n,1);
if(fbDag&&I.preds){vector<vector<uint64_t>> reach(n,vector<uint64_t>(WD,0));
for(int v=0;v<n;v++)for(int u:(*I.preds)[v])reach[rk[u]][rk[v]>>6]|=1ULL<<(rk[v]&63);
for(int z=0;z<n;z++)for(int x=0;x<n;x++)if((reach[x][z>>6]>>(z&63))&1)for(int w=0;w<WD;w++)reach[x][w]|=reach[z][w];
if(fbMandatory)for(int t=0;t<n;t++)for(int u=0;u<t;u++)if((reach[t][u>>6]>>(u&63))&1)pRg[t]+=(double)(oR[t]*pR[u]-pR[t]*oR[u]);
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
vector<short> dynMid((size_t)n*n);vector<double> dynO(n+1),dynP(n+1);
if(fbDyn>0){for(int a=0;a<n;a++)for(int b=a+1;b<n;b++){int lo=a,hi=b;while(lo+1<hi){int mid=(lo+hi)/2;if((__int128)oR[mid]*(pR[a]+pR[b])<=(__int128)pR[mid]*(oR[a]+oR[b]))lo=mid;else hi=mid;}dynMid[(size_t)a*n+b]=(short)lo;}}
const bool useAllow=fbAllow&&!fbAllow->empty();vector<uint64_t> allowB,allowF;
if(useAllow){allowB.assign((size_t)n*WD,0);allowF.assign(WD,0);for(const auto&od:*fbAllow){if((int)od.size()!=n)continue;allowF[rk[od[0]]>>6]|=1ULL<<(rk[od[0]]&63);
for(int k=0;k+1<n;k++){const int a=rk[od[k]],b=rk[od[k+1]];allowB[(size_t)a*WD+(b>>6)]|=1ULL<<(b&63);}}}
bool anyPred=false;vector<uint64_t> predB((size_t)n*WD,0);vector<char> hasPred(n,0);
if(I.preds)for(int v=0;v<n;v++)for(int u:(*I.preds)[v]){int a=rk[v],b=rk[u];predB[(size_t)a*WD+(b>>6)]|=1ULL<<(b&63);hasPred[a]=1;anyPred=true;}
vector<int> rord(n);iota(rord.begin(),rord.end(),0);stable_sort(rord.begin(),rord.end(),[&](int a,int b){return rR[a]<rR[b];});
vector<int> startJ(n+2,n);{int j=0;for(int k=0;k<=n;k++){while(j<n&&rR[rord[j]]<k)j++;startJ[k]=j;}}
vector<int> cntR(n,0);for(int t=0;t<n;t++)cntR[rR[t]]++;for(int d=1;d<n;d++)cntR[d]+=cntR[d-1];
vector<int> slack(n),sufMin(n+1,1<<29);for(int d=0;d<n;d++)slack[d]=d+1-cntR[d];for(int d=n-2;d>=0;d--)sufMin[d]=min(sufMin[d+1],slack[d]);
int maxW=0;for(int t=0;t<n;t++)if(rR[t]<n-1)maxW=max(maxW,rR[t]-lR[t]+1);
long long Csm=fbCostOff;{long long ctx=I.L0;for(int t=0;t<n;t++){Csm+=pR[t]*ctx+I.pout[sm[t]]*oR[t];ctx+=oR[t];}}
struct St{uint64_t pl[8];uint64_t h;long long cost;double val;int hist;short last,minRank,dcrit,U;};
auto placed=[&](const St&s,int t){return (s.pl[t>>6]>>(t&63))&1;};
auto computeD=[&](const St&s,int kN)->int{
int j=startJ[kN],c=0;const int nearEnd=min(n-1,kN+maxW);
while(j<n){int a=rord[j],rv=rR[a];if(rv>=nearEnd)break;if(!placed(s,a))c++;
if(j+1==n||rR[rord[j+1]]!=rv){int cap=rv-kN+1;if(c>cap)return -1;if(c==cap)return rv;}j++;}
if(nearEnd<=n-2){int mn=sufMin[nearEnd];if(mn<s.U)return -1;if(mn==s.U){for(int d=nearEnd;d<=n-2;d++)if(slack[d]==s.U)return d;}}
return n-1;};
uint64_t zs=0x243F6A8885A308D3ULL;vector<uint64_t> zh(n),zl(n+1);
auto zr=[&](){zs^=zs<<13;zs^=zs>>7;zs^=zs<<17;return zs;};for(auto&x:zh)x=zr();for(auto&x:zl)x=zr();
vector<St> cur,nxt;cur.reserve(W);nxt.reserve(W);
{St s;memset(&s,0,sizeof s);for(int t=n;t<WD*64;t++)s.pl[t>>6]|=1ULL<<(t&63);for(int w=WD;w<8;w++)s.pl[w]=~0ULL;s.cost=Csm;s.last=-1;s.hist=-1;s.dcrit=(short)computeD(s,0);if(s.dcrit<0||Csm>I.B)return {};cur.push_back(s);}
vector<int> hp((size_t)n*W);vector<short> ha((size_t)n*W);
struct Pr{long long reg;int parent;short t;};vector<Pr> props;vector<double> pm;props.reserve((size_t)W*min(n,D2+8));pm.reserve((size_t)W*min(n,D2+8));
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
auto fullAux=[&](const St&s,uint8_t*b,float*lo,double*d){double A=0,HO=0;memset(lo,0,n*sizeof(float));uint8_t*qi=b,*q1=b+n;
for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
const int i=nxU(s.pl,hIC.data()+(size_t)x*HK,0);qi[x]=(uint8_t)i;A+=i<HK?hIV[(size_t)x*HK+i]:hIF[x];
const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;const int j=nxU(s.pl,oc,0);q1[x]=(uint8_t)j;
if(j<HK){const int j2=nxU(s.pl,oc,j+1);lo[oc[j]]+=ov[j]-(j2<HK?ov[j2]:hOF[x]);HO+=ov[j]+auction[x];}else HO+=hOF[x]+auction[x];}}
d[0]=A;d[1]=HO;};
auto updAux=[&](const St&c,int t,uint8_t*b,float*lo,double*d){uint8_t*qi=b,*q1=b+n;const uint64_t*pl=c.pl;
{const int i=qi[t];d[0]-=i<HK?hIV[(size_t)t*HK+i]:hIF[t];const short*oc=hOC.data()+(size_t)t*HK;const float*ov=hOV.data()+(size_t)t*HK;const int j=q1[t];
if(j<HK){const int j2=nxU(pl,oc,j+1);lo[oc[j]]-=ov[j]-(j2<HK?ov[j2]:hOF[t]);d[1]-=ov[j]+auction[t];}else d[1]-=hOF[t]+auction[t];}
for(int e=rIs[t];e<rIs[t+1];e++){const int x=rIx[e],idx=rIi[e];if((pl[x>>6]>>(x&63))&1)continue;if(qi[x]!=idx)continue;
const int ni=nxU(pl,hIC.data()+(size_t)x*HK,idx+1);d[0]+=(ni<HK?hIV[(size_t)x*HK+ni]:hIF[x])-hIV[(size_t)x*HK+idx];qi[x]=(uint8_t)ni;}
for(int e=rOs[t];e<rOs[t+1];e++){const int x=rOx[e],idx=rOi[e];if((pl[x>>6]>>(x&63))&1)continue;const int j=q1[x];const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;
if(idx==j){const int j2=nxU(pl,oc,j+1);if(j2<HK){const int j3=nxU(pl,oc,j2+1);lo[oc[j2]]+=ov[j2]-(j3<HK?ov[j3]:hOF[x]);d[1]+=ov[j2]-ov[j];}else d[1]+=hOF[x]-ov[j];q1[x]=(uint8_t)j2;}
else if(idx>j){const int j2=nxU(pl,oc,j+1);if(j2>idx)lo[oc[j]]+=ov[idx]-(j2<HK?ov[j2]:hOF[x]);}}};
bool sprint=false;double selMul=2;int We=(fbSoft>0&&fbW0>0)?min(W,fbW0):W;double ctT=0,weSum=0;int ctK=0;const bool ctl=fbSoft>0&&fbCtl&&(bool)fbClock;if(ctl)ctT=fbClock();
for(int k=0;k<n;k++){
if(timeUp()){if(!fbClock||fbClock()>fbKill)return {};sprint=true;We=min(We,64);}
if(!sprint&&ctl&&k>=8&&(k&7)==0){const double now=fbClock(),c=(now-ctT)/(k-ctK),want=(fbSoft-now)/(n-k);if(c>1e-9){const double f=min(1.25,max(0.6,want/c));We=(int)max(64.0,min((double)W,We*f));}ctT=now;ctK=k;}
weSum+=We;const int W2e=(int)(selMul*We);
bool dynRefresh=fbDyn>0&&useH&&hardH&&k%fbDynPeriod==0;
if(dynRefresh){
 fill(dynO.begin(),dynO.end(),0.);fill(dynP.begin(),dynP.end(),0.);int samples=min(4,(int)cur.size());
 for(int si=0;si<samples;si++){const St&st=cur[(size_t)si*cur.size()/samples];for(int x=0;x<n;x++)if(!placed(st,x)){dynO[x+1]+=(double)oR[x]/samples;dynP[x+1]+=(double)pR[x]/samples;}}
 for(int x=0;x<n;x++){dynO[x+1]+=dynO[x];dynP[x+1]+=dynP[x];}
 auto value=[&](int x,int y){int a=min(x,y),b=max(x,y),z=dynMid[(size_t)a*n+b];
 double j=(dynO[z+1]-dynO[a+1])*pR[a]-(dynP[z+1]-dynP[a+1])*oR[a]+(dynP[b]-dynP[z+1])*oR[b]-(dynO[b]-dynO[z+1])*pR[b];
 if(x>y)j+=(double)oR[x]*pR[y]-(double)pR[x]*oR[y];return float(Wt[(size_t)x*n+y]-fbDyn*max(0.,j)/(double)I.B);};
 vector<pair<float,short>> choices;choices.reserve(n);
 for(int x=0;x<n;x++){for(int side=0;side<2;side++){choices.clear();for(int y=0;y<n;y++){int a=side?x:y,b=side?y:x;if(a==b||!adjacency[(size_t)a*n+b]||abs(a-b)>fbHB||lR[a]+1>rR[b]||rR[a]+1<lR[b])continue;choices.emplace_back(value(a,b),(short)y);}
 int count=min(HK,(int)choices.size());partial_sort(choices.begin(),choices.begin()+count,choices.end(),[](auto a,auto b){return a.first>b.first;});
 auto&C=side?origOC:hIC;auto&V=side?origOV:hIV;auto&F=side?hOF:hIF;
 for(int i=0;i<HK;i++){C[(size_t)x*HK+i]=i<count?choices[i].second:-1;V[(size_t)x*HK+i]=i<count?choices[i].first:0;}
 F[x]=count?choices[count-1].first-(choices[0].first-choices[count-1].first)/count:0;
 }}hOC=origOC;hOV=origOV;
}
if(fbAuction>0&&useH&&hardH&&(k%fbAG==0||dynRefresh)){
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
if(inc&&(k==0||dynRefresh||(fbAuction>0&&k%fbAG==0))){buildRev(hOC,rOs,rOx,rOi);if(k==0||dynRefresh)buildRev(hIC,rIs,rIx,rIi);
for(size_t i=0;i<cur.size();i++)fullAux(cur[i],xB.data()+i*AB,xF.data()+i*n,xD.data()+i*2);}
props.clear();pm.clear();
for(int pi=0;pi<(int)cur.size();pi++){
const St&s=cur[pi];const int last=s.last,dc=s.dcrit;long long aO=0,aP=0;int cnt=0,found=0;const size_t ps=props.size();
const float*wrow=last>=0?Wt.data()+(size_t)last*n:nullptr;const uint64_t*grow=(useGood&&last>=0)?good.data()+(size_t)last*WD:nullptr;
const uint64_t*arow=useAllow?(last>=0?allowB.data()+(size_t)last*WD:allowF.data()):nullptr;
const bool restricted=dc<n-1;const double base=s.val-invB*(double)s.cost;const long long room=I.B-s.cost;
double stP=0,stO=0,frO=0,frP=0;
if(fbHS>0&&k+1<n){const int F=k+1;for(int ww=s.minRank>>6;ww<=(F-1)>>6&&ww<WD;ww++){uint64_t bb=~s.pl[ww];if(ww==(F>>6))bb&=(1ULL<<(F&63))-1;else if(ww>(F>>6))bb=0;
while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;stP+=(double)pR[x];stO+=(double)oR[x];}}
int c=0;for(int x=F;x<n&&c<8;x++,c++){frO+=(double)oR[x];frP+=(double)pR[x];}if(c){frO/=c;frP/=c;}}
double Hb=0;const uint8_t*aPI=nullptr;const float*aLO=nullptr;
if(inc){aPI=xB.data()+(size_t)pi*AB;aLO=xF.data()+(size_t)pi*n;Hb=fbHT*(xD[(size_t)pi*2]+xD[(size_t)pi*2+1]);}else
if(useH&&hardH){double HIn=0,HOut=0,LIn=0;memset(hLO.data(),0,n*sizeof(float));
for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
const short*ic=hIC.data()+(size_t)x*HK;const float*iv=hIV.data()+(size_t)x*HK;float a1=hIF[x],a2=hIF[x];bool viaLast=false;int i=0;
for(;i<HK;i++){const int y=ic[i];if(y<0)break;if(y==last){a1=iv[i];viaLast=true;i++;break;}if(!((s.pl[y>>6]>>(y&63))&1)){a1=iv[i];i++;break;}}
if(viaLast){for(;i<HK;i++){const int y=ic[i];if(y<0)break;if(!((s.pl[y>>6]>>(y&63))&1)){a2=iv[i];break;}}hDI[x]=a1-a2;LIn+=a1-a2;}else hDI[x]=0;
hA1[x]=a1;HIn+=a1;
const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;float b1=hOF[x],b2=hOF[x];int s1=-1;i=0;
for(;i<HK;i++){const int y=oc[i];if(y<0)break;if(!((s.pl[y>>6]>>(y&63))&1)){b1=ov[i];s1=y;i++;break;}}
if(s1>=0){for(;i<HK;i++){const int y=oc[i];if(y<0)break;if(!((s.pl[y>>6]>>(y&63))&1)){b2=ov[i];break;}}hLO[s1]+=b1-b2;}
HOut+=b1+auction[x];}}
Hb=fbHT*(HIn-LIn+HOut);}
long long regCap=0;int w=s.minRank>>6;if(w>=WD)continue;uint64_t bits=~s.pl[w]&(~0ULL<<(s.minRank&63));
while(true){
while(!bits){if(++w>=WD)break;bits=~s.pl[w];}
if(w>=WD)break;
const int t=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;
const long long regT=oR[t]*aP-pR[t]*aO;if(cnt<D1){if(regT>regCap)regCap=regT;}
const bool cons=cnt<D1||found<FBKMIN||(grow&&((grow[t>>6]>>(t&63))&1))||restricted||(fbLT>0&&(double)regT<=fbLT*(double)regCap);
if(cons&&lR[t]<=k&&rR[t]<=dc&&(!arow||((arow[t>>6]>>(t&63))&1))){
bool ok=true;if(anyPred&&hasPred[t]){const uint64_t*pb=predB.data()+(size_t)t*WD;for(int x=0;x<WD;x++)if(pb[x]&~s.pl[x]){ok=false;break;}}
if(ok){found++;const long long reg=regT;
if(reg<=room){pm.push_back(base+(wrow?(double)wrow[t]:-dBe[t])-pIn[t]-invB*((double)reg-pRg[t])+(inc?Hb-fbHT*(double)(hwi*(aPI[t]<HK?hIV[(size_t)t*HK+aPI[t]]:hIF[t])+hwo*(aLO[t]+auction[t])):useH?Hb+fbHT*(double)(hwi*(hDI[t]-hA1[t])-hwo*(hLO[t]+auction[t])):0.0)-(fbHS>0?fbHS*invB*std::max(0.0,frO*(stP-(t<=k?(double)pR[t]:0.0))-frP*(stO-(t<=k?(double)oR[t]:0.0))):0.0));props.push_back(Pr{reg,pi,(short)t});}}}
aO+=oR[t];aP+=pR[t];cnt++;if(cnt>=D2&&found>=FBKMIN)break;}
if(fbPC>0&&props.size()-ps>(size_t)fbPC){const int c=(int)(props.size()-ps);pcI.resize(c);for(int i=0;i<c;i++)pcI[i]=i;
nth_element(pcI.begin(),pcI.begin()+fbPC,pcI.end(),[&](int x,int y){return pm[ps+x]>pm[ps+y];});
pcP.assign(props.begin()+ps,props.end());pcM.assign(pm.begin()+ps,pm.end());for(int i=0;i<fbPC;i++){props[ps+i]=pcP[pcI[i]];pm[ps+i]=pcM[pcI[i]];}props.resize(ps+fbPC);pm.resize(ps+fbPC);}
}
const size_t P=props.size();totalProps+=P;
if(!P)return {};
sel.clear();
if((int)P<=W2e){sel.resize(P);iota(sel.begin(),sel.end(),0);}
else{
const size_t SN=4096;size_t stride=max<size_t>(1,P/SN);samp.clear();for(size_t i=stride/2;i<P;i+=stride)samp.push_back(pm[i]);
size_t want=(size_t)min<double>(samp.size()-1,(double)samp.size()*(1.2*W2e/(double)P)+8);
nth_element(samp.begin(),samp.begin()+want,samp.end(),[](double a,double b){return a>b;});const double thr=samp[want];
for(size_t i=0;i<P;i++)if(pm[i]>=thr)sel.push_back((int)i);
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
for(int id:uniq){const Pr&q=props[id];St c=cur[q.parent];const int t=q.t;
c.pl[t>>6]|=1ULL<<(t&63);c.h^=zh[t];c.cost+=q.reg;if(c.last>=0)c.val+=Wt[(size_t)c.last*n+t];else c.val-=dBe[t];c.val+=invB*pRg[t]-pIn[t];c.last=(short)t;if(rR[t]==n-1)c.U++;
int mr=c.minRank;while(mr<n&&((c.pl[mr>>6]>>(mr&63))&1))mr++;c.minRank=(short)mr;
if(k+1<n){int d=computeD(c,k+1);if(d<0){deadCount++;continue;}c.dcrit=(short)d;}
const int idx=(int)nxt.size();hp[(size_t)k*W+idx]=q.parent;ha[(size_t)k*W+idx]=(short)t;c.hist=idx;
if(inc&&k+1<n&&!((fbAuction>0&&(k+1)%fbAG==0)||(fbDyn>0&&(k+1)%fbDynPeriod==0))){uint8_t*b=yB.data()+(size_t)idx*AB;float*lo=yF.data()+(size_t)idx*n;double*d=yD.data()+(size_t)idx*2;
{const int m0=cur[q.parent].minRank,ml=n-m0;const uint8_t*sb=xB.data()+(size_t)q.parent*AB;memcpy(b+m0,sb+m0,ml);memcpy(b+n+m0,sb+n+m0,ml);memcpy(lo+m0,xF.data()+(size_t)q.parent*n+m0,ml*sizeof(float));}d[0]=xD[(size_t)q.parent*2];d[1]=xD[(size_t)q.parent*2+1];updAux(c,t,b,lo,d);}
nxt.push_back(c);}
if(nxt.empty())return {};
cur.swap(nxt);if(inc){xB.swap(yB);xF.swap(yF);xD.swap(yD);}
}
int bi=-1;double bo=-1e300;for(int i=0;i<(int)cur.size();i++){if(cur[i].cost>I.B)continue;double v=cur[i].val-dAl[cur[i].last]-(double)cur[i].cost/(double)I.B;if(v>bo){bo=v;bi=i;}}
if(bi<0)return {};
vector<int> order(n);int idx=bi;for(int k=n-1;k>=0;k--){order[k]=sm[ha[(size_t)k*W+idx]];idx=hp[(size_t)k*W+idx];}
fbWavg=weSum/n;
if(stat){stat->bestObj=bo;stat->steps=n;stat->props=totalProps;stat->dead=deadCount;}
return order;
}
