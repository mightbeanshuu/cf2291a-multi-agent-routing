static double LAMC=1.3;
#define LAMR 1.0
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
int main(){
 auto start=Clock::now(); double limit=4.45;
 if(const char* s=getenv("ROUTE_SECONDS")) limit=max(0.001,atof(s));
 // The judge charges CPU time, which on a busy machine can be far below wall time.
 // Budget by process CPU time, with a wall-clock cap so a starved run still stops.
 const double cpu0=processCpuSeconds(),wallCap=limit*1.4;
 auto elapsed=[&](){double wall=chrono::duration<double>(Clock::now()-start).count();return max(processCpuSeconds()-cpu0,wall*limit/wallCap);};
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
 const double totalLimit=limit;int windowed=0;for(int i=0;i<n;i++)windowed+=(l[i]>0||r[i]<n-1);
 const bool loose=n>22&&m<=n/2&&windowed<=n/4;
 const double fsaFrac=getenv("ROUTE_FSA_FRAC")?atof(getenv("ROUTE_FSA_FRAC")):.5;
 if(loose)limit=totalLimit*(1-fsaFrac);
 vector<int> deg(n),top;for(int i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top.push_back(i);}
 for(int t=0;t<n;t++)for(int v:out[top[t]])if(!--deg[v])top.push_back(v);
 // Necessary interval tightening; this makes releases and deadlines strictly
 // ordered along every precedence edge. Unit-job EDF then respects the DAG.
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
 auto obj=[&](Eval z,bool costOnly){return costOnly?-double(z.c)/B:log(max(1e-100,Q+z.g))-LAMC*double(z.c)/B-LAMR*.002*z.e;};
 Eval cur=eval(p),bestE=cur,minE=cur;vector<int> best=p,minP=p;bool found=cur.c<=B;
 double initial=score(cur);uint64_t trials=0,legal=0,accepted=0,updates=0,beamPasses=0,beamTrials=0,beamGains=0;
 auto remember=[&](){if(cur.c<minE.c){minE=cur;minP=p;}if(cur.c<=B&&(!found||score(cur)>score(bestE)+1e-12)){found=true;best=p;bestE=cur;updates++;}};
 // On unconstrained instances, nearest-neighbor starts preserve strong edges
 // immediately; Smith's ordering from EDF remains the minimum-cost fallback.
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
 // Directed assignment gives a global edge-quality start, complementing
 // nearest-neighbor construction. Patch disjoint cycles through edge exchanges.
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
 // Cost depends only on the set already executed, not its last node.
 // This DP supplies a provably minimum-cost feasible schedule when completed.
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
  mt19937 rng(getenv("ROUTE_SEED")?strtoul(getenv("ROUTE_SEED"),nullptr,10):2291);
  auto unif=[&](){return (rng()+.5)/4294967296.;};
  vector<vector<int>> neighbors(n);vector<int> positions(n);vector<ll> prefixO(n+1),prefixP(n+1);
  auto refresh=[&](int lo,int hi){for(int k=lo;k<=hi;k++){int u=p[k];positions[u]=k;prefixO[k+1]=prefixO[k]+o[u];prefixP[k+1]=prefixP[k]+pin[u];}};
  for(int u=0;u<n;u++){neighbors[u].resize(n);iota(neighbors[u].begin(),neighbors[u].end(),0);sort(neighbors[u].begin(),neighbors[u].end(),[&](int a,int b){return S[u][a]/max(1.,Q+70*n)-.002*R[u][a]>S[u][b]/max(1.,Q+70*n)-.002*R[u][b];});}
  p=found?best:minP;cur=eval(p);refresh(0,n-1);
  auto at=[&](int k){return k<0||k>=n?-1:p[k];};
  auto s=[&](int a,int b){return a<0||b<0?0.:S[a][b];};
  auto rr=[&](int a,int b){return a<0||b<0?0.:R[a][b];};
  double finishReserve=getenv("ROUTE_FINISH_SECONDS")?atof(getenv("ROUTE_FINISH_SECONDS")):2.5;
  if(n<=22)finishReserve=.65;
  double epochStart=elapsed(),temp=1;bool mode=!found;
  double epochLength=getenv("ROUTE_EPOCH")?atof(getenv("ROUTE_EPOCH")):.8;
  double startTemp=getenv("ROUTE_TEMP")?atof(getenv("ROUTE_TEMP")):.5;
  while(true){
   if((trials++&511)==0){double t=elapsed();if(t>limit-min((!found||n<=22)?.65:finishReserve,limit*((!found||n<=22)?.30:.65)))break;
    if(t-epochStart>epochLength||mode!=!found){epochStart=t;{static const double cyc[4]={1.3,1.6,1.0,2.0};static int ei=0;LAMC=cyc[ei++%4];}p=found?best:minP;cur=eval(p);refresh(0,n-1);mode=!found;}
    double f=min(1.,(t-epochStart)/epochLength);temp=(mode?.025:startTemp/n)*pow(1e-4,f);
    if(limit-t<.10)temp=0;
   }
   if(n>=4&&rng()%8==0){
    // Directed 3-edge exchange: swap adjacent blocks without reversing either.
    int a=rng()%(n-2),b=min(n-1,a+2+int(rng()%min(12,n-2))),c=b+1+rng()%(n-b);
    if(rng()%2){c=2+rng()%(n-1);b=max(1,c-2-int(rng()%min(12,c-1)));a=rng()%b;}
    bool ok=true;ll oa=0,pa=0,ob=0,pb=0;
    for(int k=a;k<b;k++){int u=p[k],dest=k+c-b;if(dest<l[u]||dest>r[u]){ok=false;break;}for(int v:out[u])if(positions[v]>=b&&positions[v]<c){ok=false;break;}if(!ok)break;oa+=o[u];pa+=pin[u];}
    if(!ok)continue;
    for(int k=b;k<c;k++){int u=p[k],dest=k-(b-a);if(dest<l[u]||dest>r[u]){ok=false;break;}ob+=o[u];pb+=pin[u];}
    if(!ok)continue;Eval nxt=cur;nxt.c+=ob*pa-oa*pb;if(found&&nxt.c>B)continue;
    int x=at(a-1),af=at(a),al=at(b-1),bf=at(b),bl=at(c-1),y=at(c);
    nxt.g+=s(x,bf)+s(bl,af)+s(al,y)-s(x,af)-s(al,bf)-s(bl,y);
    nxt.e+=rr(x,bf)+rr(bl,af)+rr(al,y)-rr(x,af)-rr(al,bf)-rr(bl,y);
    legal++;double delta=obj(nxt,!found)-obj(cur,!found);
    if(delta>=0||(temp>0&&unif()<exp(delta/temp))){rotate(p.begin()+a,p.begin()+b,p.begin()+c);cur=nxt;refresh(a,c-1);accepted++;
#ifdef LOCAL_CHECK
     Eval z=eval(p);if(z.c!=cur.c||abs(z.g-cur.g)>1e-6||abs(z.e-cur.e)>1e-6)abort();
     for(int k=0;k<n;k++)positions[p[k]]=k;for(int u=0;u<n;u++){if(positions[u]<l[u]||positions[u]>r[u])abort();for(int v:out[u])if(positions[u]>=positions[v])abort();}
#endif
     remember();}
    continue;
   }
   int i=rng()%n,j=rng()%n;if(i==j)continue;
   // A mix of short and global moves makes narrow windows cheap to explore.
   if(rng()%3==0){j=clamp(i+int(rng()%21)-10,0,n-1);if(i==j)continue;}
   if(rng()%3==0){int anchor=rng()%n;int u=neighbors[p[anchor]][rng()%min(12,n)];i=positions[u];j=anchor+(i>anchor);if(j>=n||i==j)continue;}
   bool swapMove=rng()%4==0;int a=p[i],b=p[j];
   if(j<l[a]||j>r[a])continue;
   Eval nxt=cur;bool ok=true;ll so=0,sp=0;
   if(!swapMove){
    if(i<j){if(unconstrained){so=prefixO[j+1]-prefixO[i+1];sp=prefixP[j+1]-prefixP[i+1];}else for(int k=i+1;k<=j;k++){int u=p[k];if(l[u]>k-1||edge[a][u]){ok=false;break;}so+=o[u];sp+=pin[u];}nxt.c+=pin[a]*so-o[a]*sp;}
    else {if(unconstrained){so=prefixO[i]-prefixO[j];sp=prefixP[i]-prefixP[j];}else for(int k=j;k<i;k++){int u=p[k];if(r[u]<k+1||edge[u][a]){ok=false;break;}so+=o[u];sp+=pin[u];}nxt.c+=o[a]*sp-pin[a]*so;}
    if(!ok)continue;
    int pre=at(i-1),post=at(i+1),left=i<j?at(j):at(j-1),right=i<j?at(j+1):at(j);
    nxt.g+=-s(pre,a)-s(a,post)+s(pre,post)-s(left,right)+s(left,a)+s(a,right);
    nxt.e+=-rr(pre,a)-rr(a,post)+rr(pre,post)-rr(left,right)+rr(left,a)+rr(a,right);
   }else{
    if(i>j){std::swap(i,j);std::swap(a,b);}if(i<l[b]||i>r[b]||j<l[a]||j>r[a]||edge[a][b])continue;
    if(unconstrained){so=prefixO[j]-prefixO[i+1];sp=prefixP[j]-prefixP[i+1];}else for(int k=i+1;k<j;k++){int u=p[k];if(edge[a][u]||edge[u][b]){ok=false;break;}so+=o[u];sp+=pin[u];}if(!ok)continue;
    nxt.c+=(o[b]-o[a])*sp+(pin[a]-pin[b])*so+o[b]*pin[a]-o[a]*pin[b];
    array<int,4> ks={i-1,i,j-1,j};sort(ks.begin(),ks.end());
    auto newAt=[&](int k){return k==i?b:k==j?a:at(k);};int last=-2;
    for(int k:ks){if(k==last||k<0||k>=n-1)continue;last=k;nxt.g+=s(newAt(k),newAt(k+1))-s(at(k),at(k+1));nxt.e+=rr(newAt(k),newAt(k+1))-rr(at(k),at(k+1));}
   }
   legal++;if(found&&nxt.c>B)continue;
   double delta=obj(nxt,!found)-obj(cur,!found);
   if(delta>=0||(temp>0&&unif()<exp(delta/temp))){
    if(swapMove)std::swap(p[i],p[j]);else if(i<j)rotate(p.begin()+i,p.begin()+i+1,p.begin()+j+1);else rotate(p.begin()+j,p.begin()+i,p.begin()+i+1);
    cur=nxt;refresh(min(i,j),max(i,j));accepted++;
#ifdef LOCAL_CHECK
    vector<int> dbgpos(n);for(int k=0;k<n;k++)dbgpos[p[k]]=k;
    for(int u=0;u<n;u++){if(dbgpos[u]<l[u]||dbgpos[u]>r[u])abort();for(int v:out[u])if(dbgpos[u]>=dbgpos[v])abort();}
    Eval z=eval(p);if(z.c!=cur.c||abs(z.g-cur.g)>1e-6||abs(z.e-cur.e)>1e-6){cerr<<"delta mismatch\n";return 3;}
#endif
    remember();
   }
  }
  LAMC=1.3;
  // Beam search can move a short, order-preserving block into the fixed
  // prefix/suffix. Hash the remaining sequence, since block moves alter it.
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
   while(elapsed()<deadline){
    bool backward=pass++%2;beamPasses++;int width=getenv("ROUTE_BEAM_WIDTH")?atoi(getenv("ROUTE_BEAM_WIDTH")):256;
    int horizon=getenv("ROUTE_BEAM_HORIZON")?atoi(getenv("ROUTE_BEAM_HORIZON")):12+(pass%3)*6;
    int maxBlock=getenv("ROUTE_BEAM_BLOCK")?atoi(getenv("ROUTE_BEAM_BLOCK")):3;
    width=clamp(width,1,256);horizon=clamp(horizon,1,64);maxBlock=clamp(maxBlock,1,4);
    int tableSize=1;while(tableSize<2*width*horizon*maxBlock)tableSize*=2;
    vector<int> proposalIndex(tableSize);vector<uint64_t> proposalKey(tableSize);
    BeamState initialState{};copy(best.begin(),best.end(),initialState.order.begin());initialState.e=eval(best);
    for(int d=0;d<n;d++)initialState.hash+=nodeHash[best[backward?n-1-d:d]]*power[d];
    vector<BeamState> beam(1,initialState);double alpha=1./max(1.,Q+initialState.e.g);
    for(int step=0;step<n&&elapsed()<deadline;step++){
     fill(proposalIndex.begin(),proposalIndex.end(),-1);
     int k=backward?n-1-step:step;vector<Proposal> proposals;proposals.reserve(beam.size()*horizon*maxBlock);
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
        double merit=alpha*z.g-LAMR*.002*z.e-LAMC*double(z.c)/B;
        int bucket=int((key^(key>>32))&uint64_t(tableSize-1));
        while(proposalIndex[bucket]>=0&&proposalKey[bucket]!=key)bucket=(bucket+1)&(tableSize-1);
        int index=proposalIndex[bucket];
        if(index<0){proposalIndex[bucket]=int(proposals.size());proposalKey[bucket]=key;proposals.push_back({parent,j,len,z,merit,hash,key});}
        else if(merit>proposals[index].merit)proposals[index]={parent,j,len,z,merit,hash,key};
        trials++;legal++;beamTrials++;
       }
      }
     }
     int keep=min(width,int(proposals.size()));
     partial_sort(proposals.begin(),proposals.begin()+keep,proposals.end(),[](const Proposal&a,const Proposal&b){return a.merit!=b.merit?a.merit>b.merit:a.key<b.key;});
     vector<BeamState> next;next.reserve(keep);
     for(int choice=0;choice<keep;choice++){
      const auto& proposal=proposals[choice];
      BeamState state=beam[proposal.parent];int j=proposal.j,len=proposal.len;
      if(j>k)rotate(state.order.begin()+k,state.order.begin()+j,state.order.begin()+j+len);
      if(j<k)rotate(state.order.begin()+j-len+1,state.order.begin()+j+1,state.order.begin()+k+1);
      state.e=proposal.e;state.hash=proposal.hash;
#ifdef LOCAL_CHECK
      vector<int> order(state.order.begin(),state.order.begin()+n);Eval actual=eval(order);
      if(actual.c!=state.e.c||abs(actual.g-state.e.g)>1e-6||abs(actual.e-state.e.e)>1e-6){cerr<<"beam delta mismatch\n";abort();}
      vector<int> cp(n);for(int t=0;t<n;t++)cp[state.order[t]]=t;
      for(int u=0;u<n;u++){if(cp[u]<l[u]||cp[u]>r[u])abort();for(int v:out[u])if(cp[u]>=cp[v])abort();}
      uint64_t referenceHash=0;
      for(int d=0;d<n-step-1;d++)referenceHash+=nodeHash[state.order[backward?k-1-d:k+1+d]]*power[d];
      if(referenceHash!=state.hash){cerr<<"beam hash mismatch\n";abort();}
#endif
      if(score(state.e)>score(bestE)+1e-12){p.assign(state.order.begin(),state.order.begin()+n);cur=state.e;accepted++;beamGains++;remember();}
      next.push_back(state);
     }
     if(next.empty())break;beam.swap(next);
    }
   }
  }
  // Optimize short consecutive windows by subset DP. The linearization
  // proposes a permutation; exact score and budget decide whether to keep it.
  p=found?best:minP;cur=eval(p);refresh(0,n-1);
  while(n>=4&&elapsed()<limit-min(.035,limit*.04)){
   int k=min(n,10+int(rng()%3)),first=rng()%(n-k+1),count=1<<k;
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
  // Finish with systematic relocation descent. Random proposals can miss
  // isolated improvements, especially under narrow position windows.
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
#ifdef LOCAL_CHECK
     Eval z=eval(p);if(z.c!=cur.c||abs(z.g-cur.g)>1e-6||abs(z.e-cur.e)>1e-6)abort();
     for(int u=0;u<n;u++){if(positions[u]<l[u]||positions[u]>r[u])abort();for(int v:out[u])if(positions[u]>=positions[v])abort();}
#endif
     remember();
    }
   }
  }
 }

 if(found&&loose&&!exact){
  // Phase 2: one long annealing schedule with O(1) deltas and partner-guided or-opt.
  vector<int> P=best;ll c=bestE.c;double g=bestE.g,e=bestE.e;
  vector<float> Sf((size_t)n*n),Rf((size_t)n*n),w((size_t)n*n);vector<char> bef((size_t)n*n);
  for(int a=0;a<n;a++)for(int b=0;b<n;b++){Sf[(size_t)a*n+b]=float(S[a][b]);Rf[(size_t)a*n+b]=float(R[a][b]);bef[(size_t)a*n+b]=edge[a][b];}
  bool windows=false;for(int i=0;i<n;i++)if(l[i]>0||r[i]<n-1)windows=true;bool prec=m>0;
  vector<int> ps(n);vector<ll> pO(n+1,0),pP(n+1,0);
  auto rebuild=[&](int from,int to){for(int k=from;k<to;k++){ps[P[k]]=k;pO[k+1]=pO[k]+o[P[k]];pP[k+1]=pP[k]+pin[P[k]];}};rebuild(0,n);
  double Gref=g;auto refreshW=[&](){float inv=float(1./(Q+g));for(size_t i=0;i<w.size();i++)w[i]=Sf[i]*inv-.002f*Rf[i];Gref=g;};refreshW();
  const int K=10;vector<int> succ((size_t)n*K),predl((size_t)n*K);
  {vector<int> idx(n);
   for(int u=0;u<n;u++){
    iota(idx.begin(),idx.end(),0);
    partial_sort(idx.begin(),idx.begin()+K+1,idx.end(),[&](int a,int b){float wa=a==u?-1e9f:w[(size_t)u*n+a],wb=b==u?-1e9f:w[(size_t)u*n+b];return wa>wb;});
    for(int k=0;k<K;k++)succ[(size_t)u*K+k]=idx[k];
    iota(idx.begin(),idx.end(),0);
    partial_sort(idx.begin(),idx.begin()+K+1,idx.end(),[&](int a,int b){float wa=a==u?-1e9f:w[(size_t)a*n+u],wb=b==u?-1e9f:w[(size_t)b*n+u];return wa>wb;});
    for(int k=0;k<K;k++)predl[(size_t)u*K+k]=idx[k];}}
  const int TB=1<<16;vector<float> logu(TB);for(int i=0;i<TB;i++)logu[i]=float(log((i+.5)/TB));
  uint64_t xs=88172645463325252ULL^(getenv("ROUTE_SEED")?strtoull(getenv("ROUTE_SEED"),nullptr,10):0);
  auto xr=[&](){xs^=xs<<7;xs^=xs>>9;return xs;};
  const double invB=1./B;const int W=min(60,n-1);
  const double t0m=getenv("ROUTE_FSA_T0")?atof(getenv("ROUTE_FSA_T0")):20,t1m=getenv("ROUTE_FSA_T1")?atof(getenv("ROUTE_FSA_T1")):.1;
  double scale=1./(Q+g),T0=t0m*scale,T1=t1m*scale,T=T0;
  double bestScore=score(bestE);
  auto Wf=[&](int a,int b)->float{return(a<0||b<0)?0.f:w[(size_t)a*n+b];};
  auto Sg=[&](int a,int b)->double{return(a<0||b<0)?0.:Sf[(size_t)a*n+b];};
  auto Rg=[&](int a,int b)->double{return(a<0||b<0)?0.:Rf[(size_t)a*n+b];};
  auto atP=[&](int k){return(k<0||k>=n)?-1:P[k];};
  auto check=[&](){Eval z{c,g,e};double sc=score(z);if(sc>bestScore){bestScore=sc;best=P;bestE=z;}};
  auto tryBlock=[&](int a,int b,int cp){
   if(a>=b||b>=cp||a<0||cp>n)return;
   ll oa=pO[b]-pO[a],pa=pP[b]-pP[a],ob=pO[cp]-pO[b],pb=pP[cp]-pP[b];
   ll nc=c+ob*pa-oa*pb;if(nc>B)return;
   int x0=atP(a-1),af=P[a],al=P[b-1],bf=P[b],bl=P[cp-1],y0=atP(cp);
   float dw=Wf(x0,bf)+Wf(bl,af)+Wf(al,y0)-Wf(x0,af)-Wf(al,bf)-Wf(bl,y0);
   double delta=dw-double(nc-c)*invB;
   if(delta<T*logu[xr()&(TB-1)])return;
   if(windows){int sA=cp-b,sB=b-a;for(int k=a;k<b;k++){int u=P[k],d=k+sA;if(d<l[u]||d>r[u])return;}for(int k=b;k<cp;k++){int u=P[k],d=k-sB;if(d<l[u]||d>r[u])return;}}
   if(prec)for(int x=a;x<b;x++){const char* row=&bef[(size_t)P[x]*n];for(int y=b;y<cp;y++)if(row[P[y]])return;}
   g+=Sg(x0,bf)+Sg(bl,af)+Sg(al,y0)-Sg(x0,af)-Sg(al,bf)-Sg(bl,y0);
   e+=Rg(x0,bf)+Rg(bl,af)+Rg(al,y0)-Rg(x0,af)-Rg(al,bf)-Rg(bl,y0);
   c=nc;rotate(P.begin()+a,P.begin()+b,P.begin()+cp);rebuild(a,cp);check();
  };
  auto trySwap=[&](int i,int j){
   if(i>j)std::swap(i,j);if(i==j)return;
   int A=P[i],Bb=P[j];ll so=pO[j]-pO[i+1],sp=pP[j]-pP[i+1];
   ll nc=c+(o[Bb]-o[A])*sp+(pin[A]-pin[Bb])*so+o[Bb]*pin[A]-o[A]*pin[Bb];if(nc>B)return;
   auto nA=[&](int k){return k==i?Bb:k==j?A:atP(k);};
   float dw=0;double dg=0,de=0;
   if(j==i+1){int x=atP(i-1),y=atP(j+1);dw=Wf(x,Bb)+Wf(Bb,A)+Wf(A,y)-Wf(x,A)-Wf(A,Bb)-Wf(Bb,y);
    dg=Sg(x,Bb)+Sg(Bb,A)+Sg(A,y)-Sg(x,A)-Sg(A,Bb)-Sg(Bb,y);de=Rg(x,Bb)+Rg(Bb,A)+Rg(A,y)-Rg(x,A)-Rg(A,Bb)-Rg(Bb,y);}
   else{int ks[4]={i-1,i,j-1,j};for(int t=0;t<4;t++){int k=ks[t];if(k<0||k>=n-1)continue;dw+=Wf(nA(k),nA(k+1))-Wf(atP(k),atP(k+1));
     dg+=Sg(nA(k),nA(k+1))-Sg(atP(k),atP(k+1));de+=Rg(nA(k),nA(k+1))-Rg(atP(k),atP(k+1));}}
   double delta=dw-double(nc-c)*invB;
   if(delta<T*logu[xr()&(TB-1)])return;
   if(windows){if(i<l[Bb]||i>r[Bb]||j<l[A]||j>r[A])return;}
   if(prec){if(bef[(size_t)A*n+Bb])return;for(int k=i+1;k<j;k++){int u=P[k];if(bef[(size_t)A*n+u]||bef[(size_t)u*n+Bb])return;}}
   g+=dg;e+=de;c=nc;std::swap(P[i],P[j]);rebuild(i,j+1);check();
  };
  const double fsaStart=elapsed(),fsaEnd=totalLimit-.03;
  for(long long it=0;;it++){
   if((it&4095)==0){double t=elapsed();if(t>fsaEnd)break;double f=(t-fsaStart)/max(1e-9,fsaEnd-fsaStart);T=T0*pow(T1/T0,f);if(fabs(g-Gref)>.002*(Q+Gref))refreshW();}
   uint64_t rr_=xr();int mv=rr_&7;rr_>>=3;
   if(mv<5){
    int u=rr_%n;rr_>>=9;int i=ps[u];int len=1+(rr_%3);rr_>>=2;
    if(rr_&1){int v=predl[(size_t)u*K+(rr_>>1)%K];int j=ps[v];if(abs(i-j)>W||i+len>n)continue;
     if(j<i-1)tryBlock(j+1,i,i+len);else if(j>=i+len)tryBlock(i,i+len,j+1);}
    else{int v=succ[(size_t)u*K+(rr_>>1)%K];int j=ps[v];int s0=i-len+1;if(abs(i-j)>W||s0<0)continue;
     if(j>i+1)tryBlock(s0,i+1,j);else if(j<s0)tryBlock(j,s0,i+1);}
   }else if(mv<7){
    int len=1+(rr_%3);rr_>>=2;int i=rr_%(n-len+1);rr_>>=9;int d=1+rr_%W;rr_>>=7;
    if(rr_&1){if(i+len+d<=n)tryBlock(i,i+len,i+len+d);}else{if(i-d>=0)tryBlock(i-d,i,i+len);}
   }else{int i=rr_%n;rr_>>=9;int d=1+rr_%W;int j=i+d;if(j<n)trySwap(i,j);}
  }
 }
 if(!found){best=minP;bestE=eval(best);}else bestE=eval(best);
 vector<int> pos(n);for(int k=0;k<n;k++)pos[best[k]]=k;
 bool valid=bestE.c<=B;for(int u=0;u<n;u++){valid&=l[u]<=pos[u]&&pos[u]<=r[u];for(int v:out[u])valid&=pos[u]<pos[v];}
 for(int k=0;k<n;k++)cout<<best[k]+1<<(k+1==n?'\n':' ');
 cerr<<"{\"valid\":"<<(valid?"true":"false")<<",\"score\":"<<score(bestE)<<",\"initial_score\":"<<initial<<",\"construction_score\":"<<constructionScore<<",\"cost\":"<<bestE.c<<",\"budget\":"<<B<<",\"trials\":"<<trials<<",\"legal\":"<<legal<<",\"accepted\":"<<accepted<<",\"improvements\":"<<updates<<",\"beam_passes\":"<<beamPasses<<",\"beam_trials\":"<<beamTrials<<",\"beam_gains\":"<<beamGains<<",\"cost_optimal_start\":"<<(exactCost?"true":"false")<<",\"exact\":"<<(exact?"true":"false")<<",\"seconds\":"<<elapsed()<<"}\n";
 return 0;
}
