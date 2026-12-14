#include <bits/stdc++.h>
using namespace std;
#include "lsfn_nostart.h"
int main(){int n;long long L,B;scanf("%d %lld %lld",&n,&L,&B);vector<long long> o(n),pn(n),po(n);double Q=0;for(int i=0;i<n;i++){double q;scanf("%lf %lld %lld %lld",&q,&o[i],&pn[i],&po[i]);Q+=q;}
vector<vector<double>> S(n,vector<double>(n)),R=S;for(auto&r:S)for(auto&x:r)scanf("%lf",&x);for(auto&r:R)for(auto&x:r)scanf("%lf",&x);
int m;scanf("%d",&m);vector<vector<int>> out(n),in(n);for(int k=0;k<m;k++){int u,v;scanf("%d %d",&u,&v);u--;v--;out[u].push_back(v);in[v].push_back(u);}
vector<int> l(n),r(n);for(int i=0;i<n;i++){scanf("%d %d",&l[i],&r[i]);l[i]--;r[i]--;}
vector<int> deg(n),top;for(int i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top.push_back(i);}for(int t=0;t<(int)top.size();t++)for(int v:out[top[t]])if(!--deg[v])top.push_back(v);
for(int u:top)for(int v:out[u])l[v]=max(l[v],l[u]+1);for(int t=n-1;t>=0;t--)for(int v:out[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);
vector<int> p;vector<bool> used(n);for(int t=0;t<n;t++){int a=-1;for(int u=0;u<n;u++)if(!used[u]&&l[u]<=t&&(a<0||r[u]<r[a]||(r[u]==r[a]&&o[u]*pn[a]<o[a]*pn[u])))a=u;used[a]=true;p.push_back(a);}
double lim=getenv("LS_SEC")?atof(getenv("LS_SEC")):4.7;unsigned long long sd=getenv("LS_SEED")?atoll(getenv("LS_SEED")):1;
auto el=[&](){return double(clock())/CLOCKS_PER_SEC;};
vector<int> res=hbLS(n,L,B,Q,o,pn,po,S,R,out,in,l,r,el,lim,sd,p);
if(res.empty()){fprintf(stderr,"EMPTY\n");res=p;}
for(int k=0;k<n;k++)printf("%d%c",res[k]+1,k+1==n?'\n':' ');}
