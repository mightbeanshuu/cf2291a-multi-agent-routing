#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include "beam-dynamic.h"
using namespace std;
double setting(const char*k,double d){return getenv(k)?atof(getenv(k)):d;}
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);int n;long long L,B;cin>>n>>L>>B;vector<long long>o(n),pi(n),po(n);double Q=0;for(int x=0;x<n;x++){double q;cin>>q>>o[x]>>pi[x]>>po[x];Q+=q;}
vector<double>S(n*n),R(n*n);for(auto&v:S)cin>>v;for(auto&v:R)cin>>v;int m;cin>>m;vector<vector<int>>in(n),out(n);for(int i=0;i<m;i++){int u,v;cin>>u>>v;in[--v].push_back(--u);out[u].push_back(v);}
vector<int>l(n),r(n);for(int i=0;i<n;i++){cin>>l[i]>>r[i];--l[i];--r[i];}
vector<int>deg(n),top;for(int i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top.push_back(i);}for(size_t t=0;t<top.size();t++)for(int v:out[top[t]])if(!--deg[v])top.push_back(v);
for(int u:top)for(int v:out[u])l[v]=max(l[v],l[u]+1);for(int t=n-1;t>=0;t--)for(int v:out[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);
FBIn I{n,L,B,Q,o.data(),pi.data(),po.data(),S.data(),R.data(),&in,l.data(),r.data()};
fbHT=.5;fbHB=setting("DB_BAND",96);fbHG=.6;fbHM=4;fbAuction=1;fbDyn=setting("DB_WEIGHT",0);fbDynPeriod=setting("DB_PERIOD",8);fbHK=setting("DB_K",12);
vector<double> refIn(n,0),refReg(n,0);double rp=setting("REF_PI",0),rc=setting("REF_PC",0);
if(getenv("DB_REF")){FILE*f=fopen(getenv("DB_REF"),"r");if(!f)return 3;vector<int>ref(n);for(int&i:ref){if(fscanf(f,"%d",&i)!=1)return 4;--i;}fclose(f);vector<char>done(n,0);
 for(int k=0;k<n;k++){int v=ref[k];if(k)refIn[v]=rp*(S[(size_t)ref[k-1]*n+v]/max(1.,Q+.9*100*(n-1))-.002*R[(size_t)ref[k-1]*n+v]);
 long long so=0,sp=0;for(int u=0;u<n;u++)if(!done[u]&&u!=v&&((__int128)o[u]*pi[v]<(__int128)o[v]*pi[u])){so+=o[u];sp+=pi[u];}
 refReg[v]=rc*(double)(o[v]*sp-pi[v]*so);done[v]=1;}}
clock_t start=clock();auto p=fastBeam(I,setting("DB_WIDTH",1000),128,128,0,1,.9*100*(n-1),[](){return false;},nullptr,0,0,1,refIn.data(),refReg.data());
fprintf(stderr,"{\"seconds\":%.6f}\n",double(clock()-start)/CLOCKS_PER_SEC);if(p.empty())return 2;for(int i=0;i<n;i++)cout<<p[i]+1<<(i+1==n?'\n':' ');}
