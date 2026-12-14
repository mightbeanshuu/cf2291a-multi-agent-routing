#include <algorithm>
#include <vector>
#include <cmath>
#include <ctime>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <numeric>
using namespace std;using ll=long long;using U=uint64_t;
static U rngs=47;U rng(){rngs^=rngs<<7;rngs^=rngs>>9;return rngs^=rngs<<8;}
double env(const char*s,double d){return getenv(s)?atof(getenv(s)):d;}
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);int n;ll L,B;cin>>n>>L>>B;vector<ll>o(n),pin(n),pout(n);double Q=0;for(int a=0;a<n;a++){double q;cin>>q>>o[a]>>pin[a]>>pout[a];Q+=q;}vector<double>S(n*n),R(n*n);for(auto&v:S)cin>>v;for(auto&v:R)cin>>v;int m;cin>>m;vector<vector<int>>pred(n),succ(n);while(m--){int u,v;cin>>u>>v;--u;--v;pred[v].push_back(u);succ[u].push_back(v);}vector<int>lo(n),hi(n);for(int a=0;a<n;a++){cin>>lo[a]>>hi[a];--lo[a];--hi[a];}
vector<int>p(n);ifstream ref(getenv("REF_ORDER"));for(auto&v:p){ref>>v;--v;}auto eval=[&](const vector<int>&v,ll&cost,double&gain,double&risk){cost=0;gain=0;risk=0;ll T=L;for(int k=0;k<n;k++){int a=v[k];cost+=pin[a]*T+pout[a]*o[a];T+=o[a];if(k){gain+=S[v[k-1]*n+a];risk+=R[v[k-1]*n+a];}}return log(max(1e-100,Q+gain))-double(cost)/B-.002*risk;};ll cost;double gain,risk;double objective=eval(p,cost,gain,risk);double initial=objective;int K=min(n,(int)env("RI_K",8)),M=1<<K,ALL=M-1,NL=K+1,NF=n-K;double TL=env("RI_SECONDS",2);rngs=env("RI_SEED",47);clock_t started=clock();int attempts=0,accepted=0;vector<float>dp((size_t)(NF+1)*M*NL);vector<unsigned char>parent(dp.size());
while(double(clock()-started)/CLOCKS_PER_SEC<TL){attempts++;vector<int>chosen,loc(n,-1),pos(n);for(int i=0;i<n;i++)pos[p[i]]=i;auto pick=[&](int a){if(a>=0&&a<n&&loc[a]<0&&(int)chosen.size()<K){loc[a]=chosen.size();chosen.push_back(a);}};
int mode=env("RI_MODE",-1);if(mode<0)mode=attempts%4;
if(mode==0){int at=rng()%n;for(int j=0;j<K;j++)pick(p[(at+j)%n]);}
else if(mode==1){vector<pair<double,int>>weak;for(int i=0;i+1<n;i++)weak.push_back({S[p[i]*n+p[i+1]]/(Q+gain)-.002*R[p[i]*n+p[i+1]],i});sort(weak.begin(),weak.end());int at=weak[rng()%min((int)weak.size(),12)].second;pick(p[at]);pick(p[at+1]);}
else if(mode==2){int a=p[rng()%n];pick(a);vector<pair<double,int>>top;for(int b=0;b<n;b++)if(a!=b)top.push_back({-S[a*n+b]/(Q+gain)+.002*R[a*n+b],b});sort(top.begin(),top.end());int b=top[rng()%min((int)top.size(),8)].second;pick(b);for(int x:{a,b}){int at=pos[x];if(at)pick(p[at-1]);if(at+1<n)pick(p[at+1]);}}
while((int)chosen.size()<K)pick(rng()%n);
vector<int>fixed,fp(n,-1);for(int a:p)if(loc[a]<0){fp[a]=fixed.size();fixed.push_back(a);}vector<ll>pre(NF+1),sum(M);for(int b=0;b<NF;b++)pre[b+1]=pre[b]+o[fixed[b]];for(int mask=1;mask<M;mask++){int k=__builtin_ctz((unsigned)mask);sum[mask]=sum[mask^(1<<k)]+o[chosen[k]];}
vector<int>need(n),after(n,-1),before(n,NF);for(int a=0;a<n;a++){for(int u:pred[a]){if(loc[u]>=0)need[a]|=1<<loc[u];else after[a]=max(after[a],fp[u]);}for(int v:succ[a])if(loc[v]<0)before[a]=min(before[a],fp[v]);}
vector<float>weight(n*n);double alpha=1./max(1e-100,Q+gain);for(int i=0;i<n*n;i++)weight[i]=alpha*S[i]-.002*R[i];
fill(dp.begin(),dp.end(),-1e30f);dp[K]=0;bool abort=false;
for(int b=0;b<=NF;b++){if((b&15)==0&&double(clock()-started)/CLOCKS_PER_SEC>TL){abort=true;break;}for(int mask=0;mask<M;mask++){int step=b+__builtin_popcount((unsigned)mask);if(step>=n)continue;ll T=L+pre[b]+sum[mask];int options[16],count=0;unsigned avail=ALL^mask;while(avail){int j=__builtin_ctz(avail);avail&=avail-1;int a=chosen[j];if(step<lo[a]||step>hi[a]||(need[a]&mask)!=need[a]||after[a]>=b||before[a]<b)continue;options[count++]=j;}
if(b<NF){int a=fixed[b];if(step>=lo[a]&&step<=hi[a]&&(need[a]&mask)==need[a])options[count++]=K;}
size_t idx=((size_t)b*M+mask)*NL;
for(int z=0;z<count;z++){int j=options[z],a=j==K?fixed[b]:chosen[j];float best=-1e30f;int bestlast=-1;float penalty=float(double(pin[a]*T+pout[a]*o[a])/B);for(int last=0;last<NL;last++){if(last<K&&!(mask&(1<<last)))continue;float val=dp[idx+last];if(val<-1e20f)continue;int prev=last==K?(b?fixed[b-1]:-1):chosen[last];val+=prev<0?0:weight[prev*n+a];if(val>best){best=val;bestlast=last;}}
if(bestlast<0)continue;best-=penalty;size_t dst=j==K?((size_t)(b+1)*M+mask)*NL+K:((size_t)b*M+(mask|(1<<j)))*NL+j;if(best>dp[dst]){dp[dst]=best;parent[dst]=(unsigned char)bestlast;}
}
}}
if(abort)break;
size_t end=((size_t)NF*M+ALL)*NL;int last=0;for(int j=1;j<NL;j++)if(dp[end+j]>dp[end+last])last=j;if(dp[end+last]<-1e20f){cerr<<"no feasible reinsertion\n";return 2;}
vector<int>candidate(n);int b=NF,mask=ALL;for(int k=n-1;k>=0;k--){size_t idx=((size_t)b*M+mask)*NL+last;int prev=parent[idx];if(last==K)candidate[k]=fixed[--b];else{candidate[k]=chosen[last];mask^=1<<last;}last=prev;}
ll nc;double ng,nr;double now=eval(candidate,nc,ng,nr);if(now>objective+1e-10&&nc<=B){vector<int>cp(n);for(int k=0;k<n;k++){int a=candidate[k];cp[a]=k;if(k<lo[a]||k>hi[a]){cerr<<"window failure\n";return 3;}}for(int a=0;a<n;a++)for(int u:pred[a])if(cp[u]>=cp[a]){cerr<<"precedence failure\n";return 4;}p.swap(candidate);cost=nc;gain=ng;risk=nr;objective=now;accepted++;}
}
for(int k=0;k<n;k++)cout<<p[k]+1<<(k+1==n?'\n':' ');cerr<<"{\"attempts\":"<<attempts<<",\"accepted\":"<<accepted<<",\"loggain\":"<<objective-initial<<",\"seconds\":"<<double(clock()-started)/CLOCKS_PER_SEC<<"}\n";
}
