#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include "beam-mandatory.h"
using namespace std;
double setting(const char*k,double d){return getenv(k)?atof(getenv(k)):d;}
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);int n;long long L,B;cin>>n>>L>>B;vector<long long>o(n),pi(n),po(n);double Q=0;for(int x=0;x<n;x++){double q;cin>>q>>o[x]>>pi[x]>>po[x];Q+=q;}
vector<double>S(n*n),R(n*n);for(auto&v:S)cin>>v;for(auto&v:R)cin>>v;int m;cin>>m;vector<vector<int>>in(n),out(n);for(int i=0;i<m;i++){int u,v;cin>>u>>v;in[--v].push_back(--u);out[u].push_back(v);}
vector<int>l(n),r(n);for(int i=0;i<n;i++){cin>>l[i]>>r[i];--l[i];--r[i];}
vector<int>deg(n),top;for(int i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top.push_back(i);}for(size_t t=0;t<top.size();t++)for(int v:out[top[t]])if(!--deg[v])top.push_back(v);
for(int u:top)for(int v:out[u])l[v]=max(l[v],l[u]+1);for(int t=n-1;t>=0;t--)for(int v:out[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);
FBIn I{n,L,B,Q,o.data(),pi.data(),po.data(),S.data(),R.data(),&in,l.data(),r.data()};
fbHT=.5;fbHB=setting("DB_BAND",96);fbHG=.6;fbHM=4;fbAuction=1;fbMandatory=setting("DB_MAND",0)>0;fbMandatoryW=setting("DB_MAND",0);fbWinReach=setting("DB_WIN",0)>0;fbHK=setting("DB_K",12);
vector<double>noise(n);uint64_t z=setting("DB_SEED",17);double amp=setting("DB_NOISE",0);for(auto&v:noise){z^=z<<7;z^=z>>9;z^=z<<8;v=amp*((z>>11)*(1.0/9007199254740992.)-.5);}
clock_t start=clock();auto p=fastBeam(I,setting("DB_WIDTH",1000),128,128,0,1,.9*100*(n-1),[](){return false;},nullptr,0,0,1,noise.data(),nullptr);
fprintf(stderr,"{\"seconds\":%.6f}\n",double(clock()-start)/CLOCKS_PER_SEC);if(p.empty())return 2;for(int i=0;i<n;i++)cout<<p[i]+1<<(i+1==n?'\n':' ');}
