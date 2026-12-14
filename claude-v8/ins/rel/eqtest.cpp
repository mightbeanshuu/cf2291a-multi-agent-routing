#include <bits/stdc++.h>
using namespace std;using ll=long long;
namespace A{
#include "insmin.h"
}
namespace Bn{
#include "insmin4.h"
}
int main(int argc,char**argv){ifstream f(argv[1]);int n;ll L,B;f>>n>>L>>B;vector<ll> o(n),pin(n),pout(n);double Q=0,qq;for(int i=0;i<n;i++){f>>qq;Q+=qq;f>>o[i]>>pin[i]>>pout[i];}
vector<vector<double>> S(n,vector<double>(n)),R=S;for(auto&r:S)for(auto&x:r)f>>x;for(auto&r:R)for(auto&x:r)f>>x;int m;f>>m;vector<vector<int>> in(n),out(n);for(int k=0,u,v;k<m;k++){f>>u>>v;u--;v--;out[u].push_back(v);in[v].push_back(u);}
vector<int> l(n),r(n);for(int i=0;i<n;i++){f>>l[i]>>r[i];l[i]--;r[i]--;}
vector<int> deg(n),top;for(int i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top.push_back(i);}for(int t=0;t<(int)top.size();t++)for(int v:out[top[t]])if(!--deg[v])top.push_back(v);
for(int u:top)for(int v:out[u])l[v]=max(l[v],l[u]+1);for(int t=n-1;t>=0;t--)for(int v:out[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);
vector<double> Sf(n*n),Rf(n*n);for(int a=0;a<n;a++)for(int b=0;b<n;b++){Sf[a*n+b]=S[a][b];Rf[a*n+b]=R[a][b];}
int same=0,tot=0;for(int md=0;md<2;md++)for(double lam:{1.,1.6,2.5,.7})for(double Ge:{.92*100*(n-1),.6*100*(n-1)}){
auto x=A::insB(n,B,Q,o.data(),pin.data(),Sf.data(),Rf.data(),in,out,l.data(),r.data(),md,lam,Ge);
auto y=Bn::insB(n,B,Q,o.data(),pin.data(),S,R,in,out,l.data(),r.data(),md,lam,Ge);tot++;same+=(x==y&&(int)x.size()==n);}
printf("%s same %d/%d\n",argv[1],same,tot);}
