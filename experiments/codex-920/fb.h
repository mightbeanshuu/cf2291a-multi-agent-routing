// fb.h: fast wide constructive beam over prefixes, in Smith-rank space.
// State = (set of placed agents, last agent). Cost is tracked as Smith minimum + regrets, where the regret of placing v now is
// sum over still-unplaced agents u that Smith puts before v of (o_v*pin_u - pin_v*o_u) >= 0: a lower bound on the final cost
// that becomes exact at the end. Window feasibility is exact through the first tight deadline (Hall condition), so on
// instances without precedence edges no state ever dies.
#include <vector>
#include <algorithm>
#include <numeric>
#include <cstdint>
#include <cmath>
#include <cstring>
struct FBIn{int n;long long L0,B;double Q;const long long*o,*pin,*pout;const double*S,*R;const std::vector<std::vector<int>>*preds;const int*l,*r;};
struct FBStat{double bestObj=-1e300;int steps=0;long long props=0;int dead=0;};
// max-weight assignment duals: returns al,be with w[a][b] <= al[a]+be[b], equality on an optimal assignment (a==b and banned pairs excluded)
static void fbDuals(int n,const std::vector<float>&w,int band,std::vector<double>&al,std::vector<double>&be){
 using namespace std;const double INF=1e18;vector<double> u(n+1,0),v(n+1,0),minv(n+1);vector<int> p(n+1,0),way(n+1,0);vector<char> used(n+1);
 auto cost=[&](int i,int j)->double{if(i==j||(band>0&&abs(i-j)>band))return 1e6;return -(double)w[(size_t)i*n+j];};
 for(int i=1;i<=n;i++){p[0]=i;int j0=0;fill(minv.begin(),minv.end(),INF);fill(used.begin(),used.end(),0);
  do{used[j0]=1;int i0=p[j0],j1=0;double delta=INF;for(int j=1;j<=n;j++)if(!used[j]){double cur=cost(i0-1,j-1)-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}if(minv[j]<delta){delta=minv[j];j1=j;}}
   for(int j=0;j<=n;j++)if(used[j]){u[p[j]]+=delta;v[j]-=delta;}else minv[j]-=delta;j0=j1;}while(p[j0]!=0);
  do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
 al.assign(n,0);be.assign(n,0);for(int i=0;i<n;i++){al[i]=-u[i+1];be[i]=-v[i+1];}
}
// potentials from a reference order: what each agent achieved there (value of its incoming edge, regret paid when placed)
static void fbPotentials(const FBIn&I,const std::vector<int>&ord,double Gest,double theta,std::vector<double>&potIn,std::vector<double>&potReg){
 using namespace std;const int n=I.n;potIn.assign(n,0);potReg.assign(n,0);if((int)ord.size()!=n)return;const double alpha=1.0/max(1.0,I.Q+Gest);
 vector<char> done(n,0);
 for(int k=0;k<n;k++){int v=ord[k];if(k)potIn[v]=theta*(alpha*I.S[(size_t)ord[k-1]*n+v]-.002*I.R[(size_t)ord[k-1]*n+v]);
  long long aO=0,aP=0;for(int u=0;u<n;u++)if(!done[u]&&u!=v){bool before=(__int128)I.o[u]*I.pin[v]<(__int128)I.o[v]*I.pin[u]||((__int128)I.o[u]*I.pin[v]==(__int128)I.o[v]*I.pin[u]&&u<v);if(before){aO+=I.o[u];aP+=I.pin[u];}}
  potReg[v]=theta*(double)(I.o[v]*aP-I.pin[v]*aO);done[v]=1;}
}
static double fbAuction=0,fbAuctionIn=0;static bool fbDag=false;
static double fbHR=0,fbHG=0,fbHS=0;static double fbHT=0;static int fbHK=12,fbHB=128,fbHM=0; // lookahead: weight, list length, rank band, mode
static const std::vector<std::vector<int>>* fbAllow=nullptr; // merge mode: successors restricted to the links of these orders
static double fbLT=0; // light candidates: beyond the first D1 unplaced ranks (up to D2), also take agents whose placement regret is <= fbLT * (largest regret among the first D1)
static long long fbCostOff=0; // constant added to every cost (window re-optimisation: cost of the fixed rest)
static int fbFC=0,fbFM=1,fbFP=4; // bucket diversity: at most fbFC states per first unplaced rank (fbFM=1) or per (first unplaced rank, last agent) (fbFM=2); pool = fbFP*W best proposals
static double fbDK=1.0; // dualMode 2: weight of the jump regret surrogate
static int fbPC=0,fbLC=0; // diversity: at most fbPC children per parent, at most fbLC states per last agent (0 = off)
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
#ifdef FBX
 if(dualMode==2){ // duals of the cost-aware assignment: link value minus the jump regret surrogate (agents ranked between the two ends are inverted with one of them)
  const int bd=dualBand>0?max(2,(int)(dualBand*n)):n;vector<float> Vt(Wt);const double kb=fbDK/(double)I.B;
  auto rg=[&](int x,int y)->double{return (double)oR[y]*(double)pR[x]-(double)oR[x]*(double)pR[y];}; // x<y: regret of y before x
  for(int i=0;i<n;i++)for(int j=max(0,i-bd);j<min(n,i+bd+1);j++){if(i==j)continue;double c=0;
   if(i<j){for(int m=i+1;m<j;m++)c+=min(rg(i,m),rg(m,j));}else{c=rg(j,i);for(int m=j+1;m<i;m++)c+=min(rg(j,m),rg(m,i));}
   Vt[(size_t)i*n+j]=(float)(Wt[(size_t)i*n+j]-kb*c);}
  fbDuals(n,Vt,bd<n?bd:0,dAl,dBe);for(int a=0;a<n;a++){dAl[a]*=dualMix;dBe[a]*=dualMix;}
  for(int a=0;a<n;a++){float*w=Wt.data()+(size_t)a*n;for(int b=0;b<n;b++)w[b]=(float)(w[b]-dAl[a]-dBe[b]);}}
 else
#endif
 if(dualMode){fbDuals(n,Wt,dualBand>0?max(2,(int)(dualBand*n)):0,dAl,dBe);for(int a=0;a<n;a++){dAl[a]*=dualMix;dBe[a]*=dualMix;}
  for(int a=0;a<n;a++){float*w=Wt.data()+(size_t)a*n;for(int b=0;b<n;b++)w[b]=(float)(w[b]-dAl[a]-dBe[b]);}}
 vector<double> pIn(n,0),pRg(n,0);if(potIn)for(int t=0;t<n;t++)pIn[t]=potIn[sm[t]];if(potReg)for(int t=0;t<n;t++)pRg[t]=potReg[sm[t]];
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
  // value of link y -> x for the lookahead: W minus the regret x pays when it jumps over the agents ranked between y and x
  auto lv=[&](int y,int x)->float{double v=Wt[(size_t)y*n+x];if(hg>0&&x>y+1)v-=hg*((double)oR[x]*(cP[x]-cP[y+1])-(double)pR[x]*(cO[x]-cO[y+1]));else if(hg>0&&fbHM>=4&&x<y-1)v-=hg*((double)pR[x]*(cO[y]-cO[x+1])-(double)oR[x]*(cP[y]-cP[x+1]));return (float)v;};
  for(int x=0;x<n;x++){
   int c=0;for(int y=0;y<n;y++)if(y!=x&&adjacency[(size_t)y*n+x]&&abs(y-x)<=fbHB&&lR[y]+1<=rR[x]&&rR[y]+1>=lR[x]){hv[y]=lv(y,x);id[c++]=y;} // y -> x possible
   int kk=min(HK,c);partial_sort(id.begin(),id.begin()+kk,id.begin()+c,[&](int p,int q){return hv[p]>hv[q];});
   for(int i=0;i<kk;i++){hIC[(size_t)x*HK+i]=(short)id[i];hIV[(size_t)x*HK+i]=hv[id[i]];}
   hIF[x]=kk?hIV[(size_t)x*HK+kk-1]-(hIV[(size_t)x*HK]-hIV[(size_t)x*HK+kk-1])/kk:0;
   c=0;for(int y=0;y<n;y++)if(y!=x&&adjacency[(size_t)x*n+y]&&abs(y-x)<=fbHB&&lR[x]+1<=rR[y]&&rR[x]+1>=lR[y]){hv[y]=lv(x,y);id[c++]=y;} // x -> y possible
   kk=min(HK,c);partial_sort(id.begin(),id.begin()+kk,id.begin()+c,[&](int p,int q){return hv[p]>hv[q];});
   for(int i=0;i<kk;i++){hOC[(size_t)x*HK+i]=(short)id[i];hOV[(size_t)x*HK+i]=hv[id[i]];}
   hOF[x]=kk?hOV[(size_t)x*HK+kk-1]-(hOV[(size_t)x*HK]-hOV[(size_t)x*HK+kk-1])/kk:0;}}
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
 auto computeD=[&](const St&s,int kN)->int{ // first tight deadline for filling position kN; -1 if infeasible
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
 vector<float> auction(n),bidMax(n),bidSecond(n);auto origOC=hOC;auto origOV=hOV;auto origIC=hIC;auto origIV=hIV;vector<float> auctionIn(n);
 vector<int> pcI,lcC(n,0);vector<Pr> pcP;vector<double> pcM;
#ifdef FBX
 vector<St> fcS;vector<double> fcM;vector<int> fcP,fcI;vector<char> fcT;vector<size_t> fcK;vector<int> fcB(fbFC>0?(size_t)(n+1)*(n+1)+1:1,0);
#endif
 for(int k=0;k<n;k++){
  if(timeUp())return {};
  if((fbAuction>0||fbAuctionIn>0)&&useH&&hardH){
   auto prices=[&](const vector<short>&origC,const vector<float>&origV,const vector<float>&fallback,vector<float>&price,double weight,bool incoming){
    fill(price.begin(),price.end(),0.f);int samples=min(4,(int)cur.size());
    if(weight<=0)return;
    for(int si=0;si<samples;si++){const St&s=cur[(size_t)si*cur.size()/samples];
     fill(bidMax.begin(),bidMax.end(),0.f);fill(bidSecond.begin(),bidSecond.end(),0.f);
     for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
      const short*oc=origC.data()+(size_t)x*HK;const float*ov=origV.data()+(size_t)x*HK;int first=-1;float b1=fallback[x],b2=fallback[x];
      for(int i=0;i<HK;i++){int y=oc[i];if(y<0)break;if(placed(s,y)&&!(incoming&&y==s.last))continue;if(first<0){first=y;b1=ov[i];}else{b2=ov[i];break;}}
      if(first>=0){float gap=max(0.f,b1-b2);if(gap>bidMax[first]){bidSecond[first]=bidMax[first];bidMax[first]=gap;}else bidSecond[first]=max(bidSecond[first],gap);}
     }}
     for(int x=0;x<n;x++)price[x]+=float(weight/samples)*bidSecond[x];
    }
   };
   prices(origOC,origOV,hOF,auction,fbAuction,false);prices(origIC,origIV,hIF,auctionIn,fbAuctionIn,true);
   vector<pair<float,short>> tmp;tmp.reserve(HK);
   auto reprice=[&](const vector<short>&origC,const vector<float>&origV,vector<short>&c,vector<float>&v,const vector<float>&price){
    for(int x=0;x<n;x++){tmp.clear();for(int j=0;j<HK;j++){int y=origC[(size_t)x*HK+j];if(y<0)break;tmp.emplace_back(origV[(size_t)x*HK+j]-price[y],(short)y);}
     sort(tmp.begin(),tmp.end(),[](auto a,auto b){return a.first>b.first;});for(int j=0;j<(int)tmp.size();j++){v[(size_t)x*HK+j]=tmp[j].first;c[(size_t)x*HK+j]=tmp[j].second;}}
   };
   reprice(origOC,origOV,hOC,hOV,auction);reprice(origIC,origIV,hIC,hIV,auctionIn);
  }
  props.clear();pm.clear();
  for(int pi=0;pi<(int)cur.size();pi++){
   const St&s=cur[pi];const int last=s.last,dc=s.dcrit;long long aO=0,aP=0;int cnt=0,found=0;const size_t ps=props.size();
   const float*wrow=last>=0?Wt.data()+(size_t)last*n:nullptr;const uint64_t*grow=(useGood&&last>=0)?good.data()+(size_t)last*WD:nullptr;
   const uint64_t*arow=useAllow?(last>=0?allowB.data()+(size_t)last*WD:allowF.data()):nullptr;
   const bool restricted=dc<n-1;const double base=s.val-invB*(double)s.cost;const long long room=I.B-s.cost;
   double stP=0,stO=0,frO=0,frP=0; // straggler load: unplaced agents ranked below the number of placed agents
   if(fbHS>0&&k+1<n){const int F=k+1;for(int ww=s.minRank>>6;ww<=(F-1)>>6&&ww<WD;ww++){uint64_t bb=~s.pl[ww];if(ww==(F>>6))bb&=(1ULL<<(F&63))-1;else if(ww>(F>>6))bb=0;
      while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;stP+=(double)pR[x];stO+=(double)oR[x];}}
    int c=0;for(int x=F;x<n&&c<8;x++,c++){frO+=(double)oR[x];frP+=(double)pR[x];}if(c){frO/=c;frP/=c;}}
   double Hb=0;
   if(useH&&hardH){double HIn=0,HOut=0,LIn=0;memset(hLO.data(),0,n*sizeof(float));
    for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
      const short*ic=hIC.data()+(size_t)x*HK;const float*iv=hIV.data()+(size_t)x*HK;float a1=hIF[x],a2=hIF[x];bool viaLast=false;int i=0;
      for(;i<HK;i++){const int y=ic[i];if(y<0)break;if(y==last){a1=iv[i];viaLast=true;i++;break;}if(!((s.pl[y>>6]>>(y&63))&1)){a1=iv[i];i++;break;}}
      if(viaLast){for(;i<HK;i++){const int y=ic[i];if(y<0)break;if(!((s.pl[y>>6]>>(y&63))&1)){a2=iv[i];break;}}hDI[x]=a1-a2;LIn+=a1-a2;}else hDI[x]=0;
      hA1[x]=a1;HIn+=a1+auctionIn[x];
      const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;float b1=hOF[x],b2=hOF[x];int s1=-1;i=0;
      for(;i<HK;i++){const int y=oc[i];if(y<0)break;if(!((s.pl[y>>6]>>(y&63))&1)){b1=ov[i];s1=y;i++;break;}}
      if(s1>=0){for(;i<HK;i++){const int y=oc[i];if(y<0)break;if(!((s.pl[y>>6]>>(y&63))&1)){b2=ov[i];break;}}hLO[s1]+=b1-b2;}
      HOut+=b1+auction[x];}}
    Hb=fbHT*(HIn-LIn+HOut);}
   else if(useH){double HIn=0,HOut=0,LIn=0;memset(hLO.data(),0,n*sizeof(float));
    for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
      { // predecessors of x: unplaced agents or the current last one
       const short*ic=hIC.data()+(size_t)x*HK;const float*iv=hIV.data()+(size_t)x*HK;float v[4];int c=0,jl=-1;
       for(int i=0;i<HK&&c<4;i++){const int y=ic[i];if(y<0)break;if(y==last){if(c<3)jl=c;v[c++]=iv[i];}else if(!((s.pl[y>>6]>>(y&63))&1))v[c++]=iv[i];}
       const float fl=hIF[x];for(;c<4;c++)v[c]=c?min(fl,v[c-1]):fl;
       const float h=hc0*v[0]+hc1*v[1]+hc2*v[2];float d=0;
       if(jl==0)d=hc0*(v[0]-v[1])+hc1*(v[1]-v[2])+hc2*(v[2]-v[3]);else if(jl==1)d=hc1*(v[1]-v[2])+hc2*(v[2]-v[3]);else if(jl==2)d=hc2*(v[2]-v[3]);
       hA1[x]=h;hDI[x]=d;HIn+=h;LIn+=d;}
      { // successors of x: unplaced agents
       const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;float v[4];int id[3]={-1,-1,-1};int c=0;
       for(int i=0;i<HK&&c<4;i++){const int y=oc[i];if(y<0)break;if(!((s.pl[y>>6]>>(y&63))&1)){if(c<3)id[c]=y;v[c++]=ov[i];}}
       const float fl=hOF[x];for(;c<4;c++)v[c]=c?min(fl,v[c-1]):fl;
       HOut+=hc0*v[0]+hc1*v[1]+hc2*v[2];
       const float d2=hc2*(v[2]-v[3]),d1=d2+hc1*(v[1]-v[2]),d0=d1+hc0*(v[0]-v[1]);
       if(id[0]>=0)hLO[id[0]]+=d0;if(id[1]>=0)hLO[id[1]]+=d1;if(id[2]>=0)hLO[id[2]]+=d2;}
      }}
    Hb=fbHT*(hwi*(HIn-LIn)+hwo*HOut);}
   long long regCap=0;int w=s.minRank>>6;if(w>=WD)continue;uint64_t bits=~s.pl[w]&(~0ULL<<(s.minRank&63));
   while(true){
    while(!bits){if(++w>=WD)break;bits=~s.pl[w];}
    if(w>=WD)break;
    const int t=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;
    const long long regT=oR[t]*aP-pR[t]*aO;if(cnt<D1){if(regT>regCap)regCap=regT;}
    const bool cons=cnt<D1||(grow&&((grow[t>>6]>>(t&63))&1))||restricted||(fbLT>0&&(double)regT<=fbLT*(double)regCap);
    if(cons&&lR[t]<=k&&rR[t]<=dc&&(!arow||((arow[t>>6]>>(t&63))&1))){
     bool ok=true;if(anyPred&&hasPred[t]){const uint64_t*pb=predB.data()+(size_t)t*WD;for(int x=0;x<WD;x++)if(pb[x]&~s.pl[x]){ok=false;break;}}
     if(ok){found++;const long long reg=regT;
      if(reg<=room){pm.push_back(base+(wrow?(double)wrow[t]:-dBe[t])-pIn[t]-invB*((double)reg-pRg[t])+(useH?Hb+fbHT*(double)(hwi*(hDI[t]-hA1[t])-hwo*(hLO[t]+auction[t])):0.0)-(fbHS>0?fbHS*invB*std::max(0.0,frO*(stP-(t<=k?(double)pR[t]:0.0))-frP*(stO-(t<=k?(double)oR[t]:0.0))):0.0));props.push_back(Pr{reg,pi,(short)t});}}}
    aO+=oR[t];aP+=pR[t];cnt++;if(cnt>=D2&&found>0)break;}
   if(fbPC>0&&props.size()-ps>(size_t)fbPC){const int c=(int)(props.size()-ps);pcI.resize(c);for(int i=0;i<c;i++)pcI[i]=i;
    nth_element(pcI.begin(),pcI.begin()+fbPC,pcI.end(),[&](int x,int y){return pm[ps+x]>pm[ps+y];});
    pcP.assign(props.begin()+ps,props.end());pcM.assign(pm.begin()+ps,pm.end());for(int i=0;i<fbPC;i++){props[ps+i]=pcP[pcI[i]];pm[ps+i]=pcM[pcI[i]];}props.resize(ps+fbPC);pm.resize(ps+fbPC);}
  }
  const size_t P=props.size();totalProps+=P;
  if(!P)return {};
  // select about W2 best proposals: sampled threshold, exact fallback
  sel.clear();
  if((int)P<=W2){sel.resize(P);iota(sel.begin(),sel.end(),0);}
  else{
   const size_t SN=4096;size_t stride=max<size_t>(1,P/SN);samp.clear();for(size_t i=stride/2;i<P;i+=stride)samp.push_back(pm[i]);
   size_t want=(size_t)min<double>(samp.size()-1,(double)samp.size()*(1.2*W2/(double)P)+8);
   nth_element(samp.begin(),samp.begin()+want,samp.end(),[](double a,double b){return a>b;});const double thr=samp[want];
   for(size_t i=0;i<P;i++)if(pm[i]>=thr)sel.push_back((int)i);
   if((int)sel.size()<W2){sel.resize(P);iota(sel.begin(),sel.end(),0);}
   if((int)sel.size()>W2){nth_element(sel.begin(),sel.begin()+W2,sel.end(),[&](int a,int b){return pm[a]>pm[b];});sel.resize(W2);}
  }
  // drop duplicates (same placed set and same last agent), keep the better one
  uniq.clear();skey.clear();
  for(int id:sel){const Pr&q=props[id];const uint64_t key=((cur[q.parent].h^zh[q.t])+zl[q.t])*0x9E3779B97F4A7C15ULL;size_t slot=key>>(64-hb);
   while(ht[slot].stamp==k&&ht[slot].key!=key)slot=(slot+1)&(HT-1);
   if(ht[slot].stamp!=k){ht[slot]=HE{key,k,(int)uniq.size()};uniq.push_back(id);}
   else{int&u=uniq[ht[slot].val];if(pm[u]<pm[id])u=id;}}
  if(fbLC>0&&(int)uniq.size()>W){sort(uniq.begin(),uniq.end(),[&](int a,int b){return pm[a]>pm[b];});fill(lcC.begin(),lcC.end(),0);int o2=0;vector<int> rest;
   for(int id:uniq){int t=props[id].t;if(lcC[t]<fbLC){lcC[t]++;uniq[o2++]=id;}else rest.push_back(id);if(o2>=W)break;}
   for(size_t i=0;i<rest.size()&&o2<W;i++)uniq[o2++]=rest[i];uniq.resize(o2);}
  nxt.clear();
#ifdef FBX
  if(fbFC>0){ // build every pooled child, then keep the best fbFC per bucket (first unplaced rank [, last agent]) and fill up to W by value
   fcS.clear();fcM.clear();fcP.clear();
   for(int id:uniq){const Pr&q=props[id];St c=cur[q.parent];const int t=q.t;
    c.pl[t>>6]|=1ULL<<(t&63);c.h^=zh[t];c.cost+=q.reg;if(c.last>=0)c.val+=Wt[(size_t)c.last*n+t];else c.val-=dBe[t];c.val+=invB*pRg[t]-pIn[t];c.last=(short)t;if(rR[t]==n-1)c.U++;
    int mr=c.minRank;while(mr<n&&((c.pl[mr>>6]>>(mr&63))&1))mr++;c.minRank=(short)mr;
    if(k+1<n){int d=computeD(c,k+1);if(d<0){deadCount++;continue;}c.dcrit=(short)d;}
    fcS.push_back(c);fcM.push_back(pm[id]);fcP.push_back(q.parent);}
   const int NC=(int)fcS.size();fcI.resize(NC);for(int i=0;i<NC;i++)fcI[i]=i;sort(fcI.begin(),fcI.end(),[&](int a,int b){return fcM[a]>fcM[b];});
   fcT.assign(NC,0);int taken=0;fcK.clear();
   for(int i:fcI){if(taken>=W)break;const size_t key=fbFM==2?(size_t)min<int>(fcS[i].minRank,n)*(n+1)+fcS[i].last:(size_t)min<int>(fcS[i].minRank,n);
    if(fcB[key]<fbFC){if(!fcB[key])fcK.push_back(key);fcB[key]++;fcT[i]=1;taken++;}}
   for(size_t key:fcK)fcB[key]=0;
   for(int i:fcI){if(taken>=W)break;if(!fcT[i]){fcT[i]=1;taken++;}}
   for(int i:fcI)if(fcT[i]){St&c=fcS[i];const int idx=(int)nxt.size();hp[(size_t)k*W+idx]=fcP[i];ha[(size_t)k*W+idx]=c.last;c.hist=idx;nxt.push_back(c);}
   if(nxt.empty())return {};
   cur.swap(nxt);continue;}
#endif
  if((int)uniq.size()>W){nth_element(uniq.begin(),uniq.begin()+W,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(W);}
  for(int id:uniq){const Pr&q=props[id];St c=cur[q.parent];const int t=q.t;
   c.pl[t>>6]|=1ULL<<(t&63);c.h^=zh[t];c.cost+=q.reg;if(c.last>=0)c.val+=Wt[(size_t)c.last*n+t];else c.val-=dBe[t];c.val+=invB*pRg[t]-pIn[t];c.last=(short)t;if(rR[t]==n-1)c.U++;
   int mr=c.minRank;while(mr<n&&((c.pl[mr>>6]>>(mr&63))&1))mr++;c.minRank=(short)mr;
   if(k+1<n){int d=computeD(c,k+1);if(d<0){deadCount++;continue;}c.dcrit=(short)d;}
   const int idx=(int)nxt.size();hp[(size_t)k*W+idx]=q.parent;ha[(size_t)k*W+idx]=(short)t;c.hist=idx;nxt.push_back(c);}
  if(nxt.empty())return {};
  cur.swap(nxt);
 }
 // choose the best finished state by the true objective (cost weight 1)
 int bi=-1;double bo=-1e300;for(int i=0;i<(int)cur.size();i++){if(cur[i].cost>I.B)continue;double v=cur[i].val-dAl[cur[i].last]-(double)cur[i].cost/(double)I.B;if(v>bo){bo=v;bi=i;}}
 if(bi<0)return {};
 vector<int> order(n);int idx=bi;for(int k=n-1;k>=0;k--){order[k]=sm[ha[(size_t)k*W+idx]];idx=hp[(size_t)k*W+idx];}
 if(stat){stat->bestObj=bo;stat->steps=n;stat->props=totalProps;stat->dead=deadCount;}
 return order;
}
