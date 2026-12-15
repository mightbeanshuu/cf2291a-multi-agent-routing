// Incumbent-preserving corridor beam. Research tool, not a contest submission.
// usage: corridor INSTANCE ORDER WIDTH DISCREPANCY GAP_WEIGHT [PASSES] [NOISE_S_UNITS]
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <unordered_map>
#include <vector>
using namespace std;
using ll=long long;using u64=uint64_t;
struct State {array<u64,8>set{};u64 hash=0;ll cost=0;double gain=0,risk=0,gap=0,noise=0;int last=-1,d=0,violation=0;};
struct Candidate {double rank,gain,risk,gap,noise;ll cost;u64 hash;int parent,t,d,violation;};
int main(int argc,char**argv){
 if(argc<6)return 1;
 ifstream f(argv[1]);int n;ll L,B;f>>n>>L>>B;if(!f||n<1||n>500)return 2;
 vector<ll>o(n),p(n),po(n);double Q=0;
 for(int i=0;i<n;i++){double q;f>>q>>o[i]>>p[i]>>po[i];Q+=q;}
 vector<double>S(n*n),R(n*n);for(auto&v:S)f>>v;for(auto&v:R)f>>v;
 int m;f>>m;vector<pair<int,int>>edges;for(int i=0;i<m;i++){int u,v;f>>u>>v;edges.emplace_back(u-1,v-1);}
 vector<int>lo(n),hi(n);for(int i=0;i<n;i++){f>>lo[i]>>hi[i];--lo[i];--hi[i];}
 if(!f)return 3;
 ifstream in(argv[2]);vector<int>order(n);for(int&v:order){in>>v;--v;}if(!in)return 4;
 auto evaluate=[&](const vector<int>&a,State&z){
  vector<int>pos(n,-1);z.cost=0;z.gain=z.risk=0;ll ctx=L;
  for(int k=0;k<n;k++){int x=a[k];if(x<0||x>=n||pos[x]>=0)return false;pos[x]=k;
   if(k<lo[x]||k>hi[x])return false;
   z.cost+=p[x]*ctx+po[x]*o[x];ctx+=o[x];
   if(k){z.gain+=S[a[k-1]*n+x];z.risk+=R[a[k-1]*n+x];}
  }
  for(auto [u,v]:edges)if(pos[u]>=pos[v])return false;
  return z.cost<=B;
 };
 auto objective=[&](const State&z){return log(max(1e-100,Q+z.gain))-double(z.cost)/B-.002*z.risk;};
 State original;if(!evaluate(order,original)){cerr<<"invalid reference\n";return 5;}
 const double startF=objective(original),beta=atof(argv[5]);const int width=atoi(argv[3]),D=atoi(argv[4]),passes=argc>6?atoi(argv[6]):1;
 const double noiseScale=argc>7?atof(argv[7]):0;
 const double windowPenalty=getenv("CORRIDOR_WINDOW")?atof(getenv("CORRIDOR_WINDOW")):0;
 vector<int>bestOrder=order;double globalBest=startF;
 const int words=(n+63)/64;clock_t started=clock();long long generated=0;int accepted=0;
 for(int pass=0;pass<passes;pass++){
  State initial;evaluate(order,initial);const double alpha=1/max(1.,Q+initial.gain);
  vector<double>noise(n*n,0);
  if(noiseScale){mt19937_64 generator(9131000+pass);normal_distribution<double>normal(0,alpha*noiseScale);
   for(auto&v:noise)v=normal(generator);for(int i=1;i<n;i++)initial.noise+=noise[(i-1)*n+i];
  }
  vector<int>position(n);for(int i=0;i<n;i++)position[order[i]]=i;
  vector<array<u64,8>>pred(n);
  for(auto [u,v]:edges)pred[position[v]][position[u]>>6]|=1ULL<<(position[u]&63);
  vector<double>w(n*n),bestOut(n,-1e100);vector<vector<int>>top(n);
  for(int i=0;i<n;i++)for(int j=0;j<n;j++){
   w[i*n+j]=alpha*S[order[i]*n+order[j]]-.002*R[order[i]*n+order[j]];
   if(i!=j&&abs(i-j)<=128){bestOut[i]=max(bestOut[i],w[i*n+j]);top[i].push_back(j);}
  }
  for(int i=0;i<n;i++){sort(top[i].begin(),top[i].end(),[&](int a,int b){return w[i*n+a]>w[i*n+b];});if(top[i].size()>24)top[i].resize(24);}
  auto gap=[&](int a,int b){return a<0||b<0||b==a+1?0.:max(0.,bestOut[a]-w[a*n+b]);};
  mt19937_64 rng(913);vector<u64>zh(n),zl(n);for(auto&v:zh)v=rng();for(auto&v:zl)v=rng();
  vector<State>cur{initial},next;vector<vector<int>>parents(n);vector<vector<short>>choices(n);
  int ghost=0;
  for(int k=0;k<n;k++){
   vector<Candidate>cand;cand.reserve(size_t(cur.size())*min(n,64));int ghostId=-1;
   for(int si=0;si<(int)cur.size();si++){
    const State&s=cur[si];auto placed=[&](int x){return (s.set[x>>6]>>(x&63))&1;};
    vector<int>remaining;remaining.reserve(n-k);for(int t=0;t<n;t++)if(!placed(t))remaining.push_back(t);
    const int head=remaining[0];ll beforeO=0,beforeP=0;int beforeWindowDelta=0;
    int expired=-1,deadlineCount=0;for(int t:remaining)if(hi[order[t]]<=k){expired=t;deadlineCount++;}
    if(deadlineCount>1)continue;
    for(int j=0;j<(int)remaining.size();j++){
     const int t=remaining[j],x=order[t],a=j?remaining[j-1]:-1,b=j+1<(int)remaining.size()?remaining[j+1]:-1;
     auto violationAt=[&](int pos){return max({0,lo[x]-pos,pos-hi[x]});};
     const int violation=s.violation+beforeWindowDelta-violationAt(k+j);
     beforeWindowDelta+=violationAt(k+j+1)-violationAt(k+j);
     const ll delta=o[x]*beforeP-p[x]*beforeO;beforeO+=o[x];beforeP+=p[x];
     const int nd=s.d+(t>k)-int(placed(k));
     if(nd>D||lo[x]>k||hi[x]<k||(expired>=0&&t!=expired))continue;
     bool ok=true;for(int z=0;z<words;z++)if(pred[t][z]&~s.set[z]){ok=false;break;}if(!ok)continue;
     double ng=s.gain,ne=s.risk,nn=s.noise;
     auto edge=[&](int u,int v,double sign){if(u>=0&&v>=0){ng+=sign*S[order[u]*n+order[v]];ne+=sign*R[order[u]*n+order[v]];nn+=sign*noise[u*n+v];}};
     if(t!=head){edge(s.last,head,-1);edge(a,t,-1);edge(t,b,-1);edge(s.last,t,1);edge(t,head,1);edge(a,b,1);}
     double newGap=s.gap-gap(a,t)-gap(t,b)+gap(a,b);
     const int newHead=t==head?b:head;
     double boundary=0;
     if(beta&&newHead>=0){double best=w[t*n+newHead];for(int v:top[t])if(v!=t&&!placed(v)){best=max(best,w[t*n+v]);break;}boundary=max(0.,best-w[t*n+newHead]);}
     const ll nc=s.cost+delta;
#ifdef CORRIDOR_AUDIT
     {
      vector<int>full(k);int at=si;
      for(int z=k-1;z>=0;z--){full[z]=choices[z][at];at=parents[z][at];}
      full.push_back(t);for(int v:remaining)if(v!=t)full.push_back(v);
      ll cc=0,ctx=L;double gg=0,rr=0,noiseCheck=0;int violationCheck=0;
      for(int z=0;z<n;z++){int v=order[full[z]];cc+=p[v]*ctx+po[v]*o[v];ctx+=o[v];violationCheck+=max({0,lo[v]-z,z-hi[v]});if(z){gg+=S[order[full[z-1]]*n+v];rr+=R[order[full[z-1]]*n+v];noiseCheck+=noise[full[z-1]*n+full[z]];}}
      double gapCheck=0;for(int z=k+2;z<n;z++)gapCheck+=gap(full[z-1],full[z]);
      if(cc!=nc||abs(gg-ng)>1e-6||abs(rr-ne)>1e-6||abs(gapCheck-newGap)>1e-8||abs(noiseCheck-nn)>1e-8||violationCheck!=violation){cerr<<"audit mismatch at "<<k<<"\n";return 9;}
     }
#endif
     const double rank=alpha*ng-.002*ne-double(nc)/B+beta*(newGap+boundary)+nn-alpha*windowPenalty*violation;
     Candidate c{rank,ng,ne,newGap,nn,nc,s.hash^zh[t],si,t,nd,violation};
     if(si==ghost&&t==k)ghostId=(int)cand.size();
     cand.push_back(c);
    }
   }
   generated+=cand.size();if(cand.empty()){cerr<<"no states at "<<k<<"\n";return 6;}
   vector<int>ids(cand.size());iota(ids.begin(),ids.end(),0);
   int keep=min((int)cand.size(),width*4);
   if(keep<(int)ids.size()){nth_element(ids.begin(),ids.begin()+keep,ids.end(),[&](int a,int b){return cand[a].rank>cand[b].rank;});ids.resize(keep);}
   if(ghostId>=0)ids.push_back(ghostId);
   unordered_map<u64,vector<int>>seen;vector<int>unique;
   auto same=[&](const Candidate&a,const Candidate&b){
    if(a.t!=b.t)return false;
    for(int z=0;z<words;z++){
     u64 aa=cur[a.parent].set[z],bb=cur[b.parent].set[z];if(z==(a.t>>6)){aa|=1ULL<<(a.t&63);bb|=1ULL<<(b.t&63);}if(aa!=bb)return false;
    }return true;
   };
   int ghostUnique=-1;
   for(int id:ids){const auto&c=cand[id];u64 key=c.hash^zl[c.t];auto&bucket=seen[key];int match=-1;
    for(int slot:bucket)if(same(c,cand[unique[slot]])){match=slot;break;}
    if(match<0){match=unique.size();bucket.push_back(match);unique.push_back(id);}else if(c.rank>cand[unique[match]].rank)unique[match]=id;
    if(id==ghostId)ghostUnique=match;
   }
   int ghostRep=ghostUnique>=0?unique[ghostUnique]:-1;
   if((int)unique.size()>width){nth_element(unique.begin(),unique.begin()+width,unique.end(),[&](int a,int b){return cand[a].rank>cand[b].rank;});unique.resize(width);}
   if(ghostRep>=0&&find(unique.begin(),unique.end(),ghostRep)==unique.end())unique.back()=ghostRep;
   next.clear();ghost=-1;
   for(int id:unique){const auto&c=cand[id];State s=cur[c.parent];s.set[c.t>>6]|=1ULL<<(c.t&63);s.hash=c.hash;s.cost=c.cost;s.gain=c.gain;s.risk=c.risk;s.gap=c.gap;s.noise=c.noise;s.last=c.t;s.d=c.d;s.violation=c.violation;
    if(id==ghostRep)ghost=(int)next.size();next.push_back(s);parents[k].push_back(c.parent);choices[k].push_back(c.t);
   }
   cur.swap(next);
  }
  int best=-1,walk=-1;double bestF=globalBest,walkValue=-1e100;
  for(int i=0;i<(int)cur.size();i++)if(cur[i].cost<=B){
   if(objective(cur[i])>bestF+1e-12){best=i;bestF=objective(cur[i]);}
   double v=alpha*cur[i].gain-.002*cur[i].risk-double(cur[i].cost)/B+cur[i].noise;
   if(v>walkValue){walkValue=v;walk=i;}
  }
  auto recover=[&](int id){vector<int>a(n);for(int k=n-1;k>=0;k--){a[k]=order[choices[k][id]];id=parents[k][id];}return a;};
  if(best>=0){
   auto candidate=recover(best);State checked;if(!evaluate(candidate,checked)){cerr<<"invalid candidate\n";return 7;}
   if(abs(checked.gain-cur[best].gain)>1e-6||abs(checked.risk-cur[best].risk)>1e-6||checked.cost!=cur[best].cost){cerr<<"incremental mismatch\n";return 8;}
   if(objective(checked)>globalBest+1e-12){bestOrder=candidate;globalBest=objective(checked);accepted++;}
  }
  if(noiseScale&&walk>=0){order=recover(walk);State checked;if(!evaluate(order,checked))return 10;}
  else if(best>=0)order=bestOrder;
  else break;
 }
 order=bestOrder;
 State final;evaluate(order,final);for(int i=0;i<n;i++)cout<<order[i]+1<<(i+1==n?'\n':' ');
 cerr<<"{\"cpu\":"<<double(clock()-started)/CLOCKS_PER_SEC<<",\"generated\":"<<generated<<",\"accepted\":"<<accepted<<",\"gain_pct\":"<<100*expm1(objective(final)-startF)<<"}\n";
}
