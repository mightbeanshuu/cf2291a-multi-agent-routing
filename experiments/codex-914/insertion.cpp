#include <algorithm>
#include <vector>
#include <array>
#include <cmath>
#include <numeric>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <ctime>
using namespace std;using ll=long long;using U=uint64_t;
double env(const char*k,double d){return getenv(k)?atof(getenv(k)):d;}
struct State{array<short,500>p;ll cost;double value;U hash;};
struct Prop{double merit,value;ll cost;U hash;int parent;short slot;};
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);int n;ll L,B;cin>>n>>L>>B;vector<ll>O(n),P(n),PO(n);double Q=0;for(int a=0;a<n;a++){double q;cin>>q>>O[a]>>P[a]>>PO[a];Q+=q;}vector<double>S(n*n),R(n*n);for(auto&v:S)cin>>v;for(auto&v:R)cin>>v;int m;cin>>m;vector<vector<int>>pred(n),succ(n);while(m--){int a,b;cin>>a>>b;pred[--b].push_back(--a);succ[a].push_back(b);}vector<int>l(n),r(n);for(int a=0;a<n;a++){cin>>l[a]>>r[a];--l[a];--r[a];}
vector<int>deg(n),top;for(int a=0;a<n;a++){deg[a]=pred[a].size();if(!deg[a])top.push_back(a);}for(size_t i=0;i<top.size();i++)for(int b:succ[top[i]])if(!--deg[b])top.push_back(b);for(int a:top)for(int b:succ[a])l[b]=max(l[b],l[a]+1);for(int i=n-1;i>=0;i--)for(int b:succ[top[i]])r[top[i]]=min(r[top[i]],r[b]-1);
vector<int>sm(n),rk(n);iota(sm.begin(),sm.end(),0);stable_sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)O[a]*P[b]<(__int128)O[b]*P[a];});for(int i=0;i<n;i++)rk[sm[i]]=i;
ll Csm=0,T=L;for(int a:sm){Csm+=P[a]*T+PO[a]*O[a];T+=O[a];}
double alpha=1./max(1.,Q+env("IB_G",.9)*100*(n-1)),lambda=env("IB_LAMBDA",1);vector<double>w(n*n);for(int i=0;i<n*n;i++)w[i]=alpha*S[i]-.002*R[i];auto edge=[&](int a,int b){return a<0||b<0?0.:w[a*n+b];};
int W=env("IB_WIDTH",500);U seed=997;auto rand64=[&](){seed^=seed<<7;seed^=seed>>9;return seed^=seed<<8;};vector<U>zh((n+1)*(n+1));for(auto&v:zh)v=rand64();auto hashEdge=[&](int a,int b){return zh[(a+1)*(n+1)+(b+1)];};
vector<State>cur(1),next;cur[0].cost=Csm;cur[0].value=0;cur[0].hash=hashEdge(-1,-1);next.reserve(W);vector<Prop>pr;pr.reserve(W*n);vector<int>idx;int hs=1;while(hs<8*W)hs*=2;vector<U>keys(hs);vector<int>stamps(hs,-1);vector<int>pos(n),early(n+1),late(n+1);vector<ll>so(n+1),sp(n+1);clock_t t0=clock();long long attempts=0;
for(int k=0;k<n;k++){int a=sm[k];pr.clear();
for(int parent=0;parent<(int)cur.size();parent++){const auto&s=cur[parent];fill(pos.begin(),pos.end(),-1);early[0]=-1;so[k]=sp[k]=0;for(int i=0;i<k;i++){int b=s.p[i];pos[b]=i;early[i+1]=max(early[i]+1,l[b]);}late[k]=n;for(int i=k-1;i>=0;i--){int b=s.p[i];late[i]=min(late[i+1]-1,r[b]);so[i]=so[i+1]+O[b];sp[i]=sp[i+1]+P[b];}
int low=0,high=k;for(int u:pred[a])if(pos[u]>=0)low=max(low,pos[u]+1);for(int v:succ[a])if(pos[v]>=0)high=min(high,pos[v]);
for(int j=low;j<=high;j++){if(max(early[j]+1,l[a])>min(late[j]-1,r[a]))continue;ll cost=s.cost+O[a]*sp[j]-P[a]*so[j];if(cost>B)continue;int prev=j?s.p[j-1]:-1,post=j<k?s.p[j]:-1;double val=s.value+edge(prev,a)+edge(a,post)-edge(prev,post);U hash=s.hash^hashEdge(prev,post)^hashEdge(prev,a)^hashEdge(a,post);pr.push_back({val-lambda*double(cost)/B,val,cost,hash,parent,(short)j});}
}
attempts+=pr.size();if(pr.empty()){cerr<<"no feasible insertion at "<<k<<"\n";return 2;}idx.resize(pr.size());iota(idx.begin(),idx.end(),0);int cap=min((int)idx.size(),2*W);partial_sort(idx.begin(),idx.begin()+cap,idx.end(),[&](int x,int y){return pr[x].merit>pr[y].merit;});next.clear();
for(int i=0;i<cap&&(int)next.size()<W;i++){auto&q=pr[idx[i]];size_t h=q.hash&(hs-1);while(stamps[h]==k&&keys[h]!=q.hash)h=(h+1)&(hs-1);if(stamps[h]==k)continue;stamps[h]=k;keys[h]=q.hash;next.push_back(cur[q.parent]);auto&dst=next.back();for(int t=k;t>q.slot;t--)dst.p[t]=dst.p[t-1];dst.p[q.slot]=a;dst.value=q.value;dst.cost=q.cost;dst.hash=q.hash;}
cur.swap(next);
}
int best=0;double bestObj=-1e100;for(int i=0;i<(int)cur.size();i++){ll c=0,t=L;double g=0,e=0;const auto&s=cur[i];for(int k=0;k<n;k++){int a=s.p[k];c+=P[a]*t+PO[a]*O[a];t+=O[a];if(k){g+=S[s.p[k-1]*n+a];e+=R[s.p[k-1]*n+a];}}if(c!=s.cost){cerr<<"cost mismatch\n";return 3;}double obj=log(max(1e-100,Q+g))-double(c)/B-.002*e;if(obj>bestObj){bestObj=obj;best=i;}}
for(int k=0;k<n;k++)cout<<cur[best].p[k]+1<<(k+1==n?'\n':' ');cerr<<"{\"seconds\":"<<double(clock()-t0)/CLOCKS_PER_SEC<<",\"proposals\":"<<attempts<<"}\n";
}
