// competition statistics of S / w: AP deficit vs row max, top-k in-degree dispersion, max row correlation
#include <bits/stdc++.h>
using namespace std;
static vector<int> hungMin(const vector<vector<double>>& a,int n){ // a 1-indexed
  vector<double> u(n+1),v(n+1);vector<int> p(n+1),way(n+1);
  for(int i=1;i<=n;i++){p[0]=i;int j0=0;vector<double> minv(n+1,1e18);vector<char> used(n+1,0);
    do{used[j0]=1;int i0=p[j0],j1=0;double delta=1e18;
      for(int j=1;j<=n;j++)if(!used[j]){double cur=a[i0][j]-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}if(minv[j]<delta){delta=minv[j];j1=j;}}
      for(int j=0;j<=n;j++)if(used[j]){u[p[j]]+=delta;v[j]-=delta;}else minv[j]-=delta;j0=j1;}while(p[j0]!=0);
    do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
  vector<int> ans(n+1);for(int j=1;j<=n;j++)ans[p[j]]=j;return ans;}
int main(int argc,char**argv){
  ifstream in(argv[1]);int n;double L,B;in>>n>>L>>B;double Q=0;vector<double>q(n),o(n),pi(n),po(n);
  for(int i=0;i<n;i++){in>>q[i]>>o[i]>>pi[i]>>po[i];Q+=q[i];}
  vector<vector<double>>S(n,vector<double>(n)),R(n,vector<double>(n));
  for(auto&r:S)for(auto&x:r)in>>x;for(auto&r:R)for(auto&x:r)in>>x;
  double c=.002*(Q+.92*100*(n-1));
  auto apdef=[&](function<double(int,int)> W){
    vector<vector<double>> a(n+1,vector<double>(n+1,0));double rm=0;
    for(int i=0;i<n;i++){double mx=-1e18;for(int j=0;j<n;j++){a[i+1][j+1]=(i==j?1e9:-W(i,j));if(i!=j)mx=max(mx,W(i,j));}rm+=mx;}
    auto as=hungMin(a,n);double ap=0;for(int i=1;i<=n;i++)ap+=W(i-1,as[i]-1);return (rm-ap)/n;};
  double dS=apdef([&](int i,int j){return S[i][j];});
  double dW=apdef([&](int i,int j){return S[i][j]-c*R[i][j];});
  auto disp=[&](function<double(int,int)> W,int K){vector<int> cnt(n,0);
    for(int i=0;i<n;i++){vector<pair<double,int>> v;for(int j=0;j<n;j++)if(j!=i)v.push_back({-W(i,j),j});partial_sort(v.begin(),v.begin()+K,v.end());for(int t=0;t<K;t++)cnt[v[t].second]++;}
    double m=K,var=0;for(int x:cnt)var+=(x-m)*(x-m);var/=n;return var/m;};
  double DS=disp([&](int i,int j){return S[i][j];},5), DW=disp([&](int i,int j){return S[i][j]-c*R[i][j];},5);
  printf("%s n=%d c=%.0f apdefS=%.3f apdefW=%.3f dispS=%.3f dispW=%.3f\n",argv[1],n,c,dS,dW,DS,DW);
}
