// decomp INSTANCE OUTPUT -> one line: decomposition of the score of OUTPUT plus simple bounds
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// Hungarian (min cost assignment) on dense matrix a[1..n][1..n]
static vector<int> hung(const vector<vector<double>>& a, int n){
  vector<double> u(n+1),v(n+1);vector<int> p(n+1),way(n+1);
  for(int i=1;i<=n;i++){p[0]=i;int j0=0;vector<double> minv(n+1,1e18);vector<char> used(n+1,0);
    do{used[j0]=1;int i0=p[j0],j1=0;double delta=1e18;
      for(int j=1;j<=n;j++)if(!used[j]){double cur=a[i0][j]-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}if(minv[j]<delta){delta=minv[j];j1=j;}}
      for(int j=0;j<=n;j++)if(used[j]){u[p[j]]+=delta;v[j]-=delta;}else minv[j]-=delta;j0=j1;}while(p[j0]!=0);
    do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
  vector<int> ans(n+1);for(int j=1;j<=n;j++)ans[p[j]]=j;return ans;}
int main(int argc,char**argv){
  ifstream in(argv[1]),out(argv[2]);int n;ll L,B;in>>n>>L>>B;vector<double>q(n);vector<ll>o(n),pi(n),po(n);double Q=0;
  for(int i=0;i<n;i++){in>>q[i]>>o[i]>>pi[i]>>po[i];Q+=q[i];}
  vector<vector<double>>S(n,vector<double>(n)),R(n,vector<double>(n));
  for(auto&r:S)for(auto&x:r)in>>x;for(auto&r:R)for(auto&x:r)in>>x;int m;in>>m;vector<pair<int,int>>E(m);for(auto&e:E){in>>e.first>>e.second;e.first--;e.second--;}
  vector<int>l(n),r(n);int win=0;for(int i=0;i<n;i++){in>>l[i]>>r[i];if(r[i]-l[i]+1<n)win++;}
  vector<int>p(n);for(auto&x:p){out>>x;x--;}
  auto cost=[&](const vector<int>&p){ll t=L;__int128 c=0;for(int k=0;k<n;k++){c+=(__int128)pi[p[k]]*t+(__int128)po[p[k]]*o[p[k]];t+=o[p[k]];}return (double)c;};
  double G=0,Er=0;for(int k=0;k+1<n;k++){G+=S[p[k]][p[k+1]];Er+=R[p[k]][p[k+1]];}
  double C=cost(p);vector<int>sm(n);iota(sm.begin(),sm.end(),0);sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)o[a]*pi[b]<(__int128)o[b]*pi[a];});
  double Cs=cost(sm);vector<int>rs(sm.rbegin(),sm.rend());double Cr=cost(rs);
  double U=Q+100.0*(n-1);
  double sc=100*(Q+G)/U*exp(-C/B)*exp(-.002*Er);
  // assignment bounds (cycle cover of n nodes: path value <= cover value since all weights >=0 for S; for R min cover <= path? no: path has n-1 arcs, cover n arcs; use cover minus max single arc as a weak bound)
  int N=n;vector<vector<double>> a(N+1,vector<double>(N+1,0));
  for(int i=0;i<n;i++)for(int j=0;j<n;j++)a[i+1][j+1]=(i==j?1e9:-S[i][j]);
  auto as=hung(a,N);double Gmax=0;for(int i=1;i<=N;i++)Gmax+=S[i-1][as[i]-1];
  // linearised link value at our (Q+G): w = S/(Q+G) - .002 R ; max cover
  for(int i=0;i<n;i++)for(int j=0;j<n;j++)a[i+1][j+1]=(i==j?1e9:-(S[i][j]/(Q+G)-.002*R[i][j]));
  as=hung(a,N);double Wl=0,Gl=0,El=0,minw=1e9;for(int i=1;i<=N;i++){double w=S[i-1][as[i]-1]/(Q+G)-.002*R[i-1][as[i]-1];Wl+=w;Gl+=S[i-1][as[i]-1];El+=R[i-1][as[i]-1];minw=min(minw,w);}
  // path upper bound on sum w: cover - min arc (cover contains >=1 arc not in path ... valid: best path + one arc closing <= cover? path+closing arc is a cycle cover, so path <= cover - w(closing) and w(closing) >= min over all arcs)
  double wmin=1e9;for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j)wmin=min(wmin,S[i][j]/(Q+G)-.002*R[i][j]);
  double ourW=G/(Q+G)-.002*Er;
  // log-score decomposition relative to perfect: ln(sc/100) = ln((Q+G)/U) - C/B - .002E
  double linkLoss=-log((Q+G)/U), costLoss=C/B, riskLoss=.002*Er;
  // relaxed bound: ln(Q+G') concave -> ln(Q+G') <= ln(Q+G) + (G'-G)/(Q+G); so ln score <= ln((Q+G)/U) + [W' - ourW] - Cs/B ; W' <= Wl - wmin
  double ubLog=log((Q+G)/U)+(Wl-wmin-ourW)-Cs/B;double ub=100*exp(ubLog);
  printf("n=%d m=%d win=%.2f sc=%.4f q=%.4f cf=%.4f rf=%.4f | G/n=%.2f Gmax/n=%.2f Gl/n=%.2f | E=%.1f El=%.1f | C/B=%.4f Cs/B=%.4f regret=%.4f spread=%.3f | linkLoss=%.4f riskLoss=%.4f | UB=%.3f gap=%.2f%% (link %.2f%% cost %.2f%%)\n",
    n,m,win/(double)n,sc,(Q+G)/U,exp(-C/B),exp(-.002*Er),G/(n-1),Gmax/n,Gl/n,Er,El,C/B,Cs/B,(C-Cs)/B,(Cr-Cs)/B,linkLoss,riskLoss,ub,100*(ub/sc-1),100*(Wl-wmin-ourW),100*(C-Cs)/B);
}
