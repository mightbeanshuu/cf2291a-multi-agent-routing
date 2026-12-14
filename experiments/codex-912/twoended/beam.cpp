#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
using ll=long long;using U=uint64_t;
double env(const char*k,double d){return getenv(k)?atof(getenv(k)):d;}
struct State{array<U,8> bits{};U hash=0;ll cost=0;double value=0;short left=-1,right=-1;};
struct Proposal{double merit;ll cost;double value;int parent;short node;U hash;};
int main(){
 ios::sync_with_stdio(false);cin.tie(nullptr);int n;ll L,B;if(!(cin>>n>>L>>B))return 1;
 vector<ll>o(n),pi(n),po(n);double Q=0;for(int i=0;i<n;i++){double q;cin>>q>>o[i]>>pi[i]>>po[i];Q+=q;}
 vector<double>S(n*n),R(n*n);for(auto&v:S)cin>>v;for(auto&v:R)cin>>v;int m;cin>>m;
 vector<vector<int>>in(n),out(n);for(int i=0;i<m;i++){int a,b;cin>>a>>b;in[--b].push_back(--a);out[a].push_back(b);}
 vector<int>l(n),r(n);for(int i=0;i<n;i++){cin>>l[i]>>r[i];--l[i];--r[i];}
 vector<int>top,deg(n);for(int i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top.push_back(i);}for(size_t i=0;i<top.size();i++)for(int v:out[top[i]])if(!--deg[v])top.push_back(v);
 for(int u:top)for(int v:out[u])l[v]=max(l[v],l[u]+1);for(int k=n-1;k>=0;k--)for(int v:out[top[k]])r[top[k]]=min(r[top[k]],r[v]-1);
 vector<int>sm(n),rk(n);iota(sm.begin(),sm.end(),0);stable_sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)o[a]*pi[b]<(__int128)o[b]*pi[a];});for(int i=0;i<n;i++)rk[sm[i]]=i;
 vector<ll>O(n),P(n);vector<int>lo(n),hi(n);vector<array<U,8>>pred(n),succ(n);
 for(int i=0;i<n;i++){int a=sm[i];O[i]=o[a];P[i]=pi[a];lo[i]=l[a];hi[i]=r[a];for(int u:in[a])pred[i][rk[u]/64]|=1ULL<<(rk[u]%64);for(int v:out[a])succ[i][rk[v]/64]|=1ULL<<(rk[v]%64);}
 const int WD=(n+63)/64,W=env("TE_W",600),D=env("TE_D",128),K=env("TE_K",16),band=env("TE_BAND",96),chunk=env("TE_CHUNK",1);
 const double theta=env("TE_THETA",.5),alpha=1./max(1.,Q+env("TE_G",.9)*100*(n-1)),hg=env("TE_HG",.6)/B;
 vector<double>w(n*n),hint(n*n),preO(n+1),preP(n+1);for(int i=0;i<n;i++){preO[i+1]=preO[i]+O[i];preP[i+1]=preP[i]+P[i];}
 for(int a=0;a<n;a++)for(int b=0;b<n;b++){w[a*n+b]=alpha*S[sm[a]*n+sm[b]]-.002*R[sm[a]*n+sm[b]];double cost=0;
  if(b>a+1)cost=O[b]*(preP[b]-preP[a+1])-P[b]*(preO[b]-preO[a+1]);else if(a>b+1)cost=P[b]*(preO[a]-preO[b+1])-O[b]*(preP[a]-preP[b+1]);hint[a*n+b]=w[a*n+b]-hg*cost;}
 vector<vector<int>>ins(n),outs(n);vector<double>fallbackI(n),fallbackO(n);
 for(int a=0;a<n;a++){for(int b=0;b<n;b++)if(a!=b&&abs(a-b)<=band){if(lo[b]+1<=hi[a]&&hi[b]+1>=lo[a])ins[a].push_back(b);if(lo[a]+1<=hi[b]&&hi[a]+1>=lo[b])outs[a].push_back(b);}
  sort(ins[a].begin(),ins[a].end(),[&](int x,int y){return hint[x*n+a]>hint[y*n+a];});sort(outs[a].begin(),outs[a].end(),[&](int x,int y){return hint[a*n+x]>hint[a*n+y];});if((int)ins[a].size()>K)ins[a].resize(K);if((int)outs[a].size()>K)outs[a].resize(K);
  if(!ins[a].empty())fallbackI[a]=hint[ins[a].back()*n+a]-(hint[ins[a][0]*n+a]-hint[ins[a].back()*n+a])/ins[a].size();if(!outs[a].empty())fallbackO[a]=hint[a*n+outs[a].back()]-(hint[a*n+outs[a][0]]-hint[a*n+outs[a].back()])/outs[a].size();}
 vector<int>byR(n),byL(n);iota(byR.begin(),byR.end(),0);iota(byL.begin(),byL.end(),0);stable_sort(byR.begin(),byR.end(),[&](int a,int b){return hi[a]<hi[b];});stable_sort(byL.begin(),byL.end(),[&](int a,int b){return lo[a]>lo[b];});
 ll Csm=0,tokens=L;for(int a:sm){Csm+=pi[a]*tokens+po[a]*o[a];tokens+=o[a];}
 U seed=471;auto rand64=[&](){seed^=seed<<7;seed^=seed>>9;return seed^=seed<<8;};vector<U>zh(n),zl(n+1),zr(n+1);for(auto&x:zh)x=rand64();for(auto&x:zl)x=rand64();for(auto&x:zr)x=rand64();
 vector<State>cur(1),next;cur[0].cost=Csm;next.reserve(W);vector<int>hp((size_t)n*W);vector<short>ha((size_t)n*W);vector<int>positions(n);
 vector<double>bestI(n),bestO(n),gapI(n),gapO(n),lossI(n),lossO(n);vector<int>argI(n),argO(n),remaining;
 vector<Proposal>proposals;proposals.reserve((size_t)W*(D+8));vector<int>selected;
 struct Hash{U key=0;int stamp=-1;};int hsize=1;while(hsize<8*W)hsize*=2;vector<Hash>table(hsize);
 auto placed=[](const State&s,int x){return (s.bits[x/64]>>(x%64))&1ULL;};
 auto edge=[&](int a,int b){return a<0||b<0?0.:w[a*n+b];};
 int leftPos=0,rightPos=n-1;clock_t begin=clock();
 for(int k=0;k<n;k++){
  const bool front=(k/chunk)%2==0;const int position=front?leftPos:rightPos;positions[k]=position;proposals.clear();
  for(int parent=0;parent<(int)cur.size();parent++){const auto&s=cur[parent];remaining.clear();ll sumO=0,sumP=0;for(int x=0;x<n;x++)if(!placed(s,x)){remaining.push_back(x);sumO+=O[x];sumP+=P[x];}
   int dc=n-1,ec=0,count=0;bool bad=false;
   for(int j=0;j<n;j++){int x=byR[j];if(!placed(s,x))count++;if(j+1<n&&hi[byR[j+1]]==hi[x])continue;int cap=min(rightPos,hi[x])-leftPos+1;if(count>max(0,cap)){bad=true;break;}if(count==cap&&count>0){dc=hi[x];break;}}
   if(bad)continue;count=0;
   for(int j=0;j<n;j++){int x=byL[j];if(!placed(s,x))count++;if(j+1<n&&lo[byL[j+1]]==lo[x])continue;int cap=rightPos-max(leftPos,lo[x])+1;if(count>max(0,cap)){bad=true;break;}if(count==cap&&count>0){ec=lo[x];break;}}
   if(bad)continue;
   fill(lossI.begin(),lossI.end(),0.);fill(lossO.begin(),lossO.end(),0.);double H=0;
   auto computeI=[&](int x){double b1=fallbackI[x],b2=fallbackI[x];int first=-1;for(int y:ins[x])if(!placed(s,y)||y==s.left){if(first<0){first=y;b1=hint[y*n+x];}else{b2=hint[y*n+x];break;}}bestI[x]=b1;gapI[x]=b1-b2;argI[x]=first;if(first>=0)lossI[first]+=b1-b2;H+=b1;};
   auto computeO=[&](int x){double b1=fallbackO[x],b2=fallbackO[x];int first=-1;for(int y:outs[x])if(!placed(s,y)||y==s.right){if(first<0){first=y;b1=hint[x*n+y];}else{b2=hint[x*n+y];break;}}bestO[x]=b1;gapO[x]=b1-b2;argO[x]=first;if(first>=0)lossO[first]+=b1-b2;H+=b1;};
   for(int x:remaining){computeI(x);computeO(x);}if(s.left>=0)computeO(s.left);if(s.right>=0)computeI(s.right);
   if(!front)reverse(remaining.begin(),remaining.end());ll beforeO=0,beforeP=0;int scanned=0,found=0;
   for(int x:remaining){ll reg=front?O[x]*beforeP-P[x]*beforeO:P[x]*beforeO-O[x]*beforeP;beforeO+=O[x];beforeP+=P[x];scanned++;
    if(lo[x]>position||hi[x]<position||(front?hi[x]>dc:lo[x]<ec))continue;
    bool ok=true;const auto&need=front?pred[x]:succ[x];for(int j=0;j<WD;j++)if(need[j]&~s.bits[j]){ok=false;break;}if(!ok)continue;found++;
    ll cost=s.cost+reg;if(cost>B)continue;double value=s.value+(front?edge(s.left,x):edge(x,s.right));double future=H;
    if(front){future-=bestI[x]+lossO[x];if(s.left>=0){future-=lossI[s.left]+bestO[s.left];if(argI[x]==s.left)future+=gapI[x];if(argO[s.left]==x)future+=gapO[s.left];}}
    else{future-=bestO[x]+lossI[x];if(s.right>=0){future-=lossO[s.right]+bestI[s.right];if(argO[x]==s.right)future+=gapO[x];if(argI[s.right]==x)future+=gapI[s.right];}}
    U h=s.hash^zh[x];int newL=front?x:s.left,newR=front?s.right:x;U key=(h+zl[newL+1]+zr[newR+1])*0x9e3779b97f4a7c15ULL;
    proposals.push_back({value-double(cost)/B+theta*future,cost,value,parent,(short)x,key});if(scanned>=D&&found>=8)break;
   }
  }
  if(proposals.empty()){cerr<<"no beam at "<<k<<"\n";return 2;}
  int cap=min((int)proposals.size(),4*W);selected.resize(proposals.size());iota(selected.begin(),selected.end(),0);partial_sort(selected.begin(),selected.begin()+cap,selected.end(),[&](int a,int b){return proposals[a].merit>proposals[b].merit;});next.clear();
  for(int t=0;t<cap&&(int)next.size()<W;t++){const auto&q=proposals[selected[t]];size_t slot=q.hash&(hsize-1);while(table[slot].stamp==k&&table[slot].key!=q.hash)slot=(slot+1)&(hsize-1);if(table[slot].stamp==k)continue;table[slot]={q.hash,k};State c=cur[q.parent];int x=q.node;c.bits[x/64]|=1ULL<<(x%64);c.hash^=zh[x];c.cost=q.cost;c.value=q.value;if(front)c.left=x;else c.right=x;int idx=next.size();hp[(size_t)k*W+idx]=q.parent;ha[(size_t)k*W+idx]=x;next.push_back(c);}
  cur.swap(next);if(front)leftPos++;else rightPos--;
 }
 int best=0;double bv=-1e100;for(int i=0;i<(int)cur.size();i++){double v=cur[i].value+edge(cur[i].left,cur[i].right)-double(cur[i].cost)/B;if(v>bv){best=i;bv=v;}}
 vector<int>order(n);for(int k=n-1;k>=0;k--){order[positions[k]]=sm[ha[(size_t)k*W+best]];best=hp[(size_t)k*W+best];}
 cerr<<"{\"seconds\":"<<double(clock()-begin)/CLOCKS_PER_SEC<<"}\n";for(int i=0;i<n;i++)cout<<order[i]+1<<(i+1==n?'\n':' ');
}
