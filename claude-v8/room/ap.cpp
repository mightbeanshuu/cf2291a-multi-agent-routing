// room/ap.cpp: compare champion links with assignment (cycle-cover) upper bound on link value
#include <bits/stdc++.h>
#include <fstream>
using namespace std;
int main(int argc,char**argv){
  ifstream fi(argv[1]); ifstream fo(argv[2]);
  int n; double L0,B; fi>>n>>L0>>B; vector<double>Q(n),O(n),pi(n),po(n);
  for(int i=0;i<n;i++) fi>>Q[i]>>O[i]>>pi[i]>>po[i];
  vector<vector<double>>S(n,vector<double>(n)),R=S;
  for(auto&r:S)for(auto&x:r)fi>>x; for(auto&r:R)for(auto&x:r)fi>>x;
  int m; fi>>m; for(int i=0;i<m;i++){int a,b;fi>>a>>b;} 
  vector<int>p(n); for(auto&x:p){fo>>x;x--;}
  double q=0; for(double x:Q)q+=x; double G=0,E=0,T=L0,C=0;
  for(int k=0;k<n;k++){int a=p[k]; C+=pi[a]*T+po[a]*O[a]; T+=O[a]; if(k){G+=S[p[k-1]][a];E+=R[p[k-1]][a];}}
  double rho=0.002*(q+G); // risk in S units
  // Smith cost
  vector<int>sm(n); iota(sm.begin(),sm.end(),0); sort(sm.begin(),sm.end(),[&](int a,int b){return O[a]*pi[b]<O[b]*pi[a];});
  double Cs=0; T=L0; for(int a:sm){Cs+=pi[a]*T+po[a]*O[a];T+=O[a];}
  // AP on n+1 nodes (dummy n) maximize w
  int N=n+1; vector<vector<double>>c(N+1,vector<double>(N+1,0));
  const double BIG=1e9;
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){double w; if(i==j)w=-BIG; else if(i==n||j==n)w=0; else w=S[i][j]-rho*R[i][j]; c[i+1][j+1]=-w;}
  vector<double>u(N+1),v(N+1); vector<int>pp(N+1),way(N+1);
  for(int i=1;i<=N;i++){pp[0]=i;int j0=0;vector<double>minv(N+1,1e18);vector<char>used(N+1,0);
    do{used[j0]=1;int i0=pp[j0],j1=0;double d=1e18;for(int j=1;j<=N;j++)if(!used[j]){double cur=c[i0][j]-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}if(minv[j]<d){d=minv[j];j1=j;}}
      for(int j=0;j<=N;j++)if(used[j]){u[pp[j]]+=d;v[j]-=d;}else minv[j]-=d;j0=j1;}while(pp[j0]!=0);
    do{int j1=way[j0];pp[j0]=pp[j1];j0=j1;}while(j0);}
  double ap=0; for(int j=1;j<=N;j++) ap+=-c[pp[j]][j];
  double champW=G-rho*E;
  printf("n %d  champ S/link %.2f R/link %.3f  W/link %.2f | AP W/link %.2f (+%.2f%%) | cost/B %.4f smith/B %.4f regret/B %.4f | logobj %.5f\n",
    n,G/(n-1),E/(n-1),champW/(n-1),ap/(n-1),100*(ap-champW)/(q+G),C/B,Cs/B,(C-Cs)/B,log(q+G)-C/B-0.002*E);
}
