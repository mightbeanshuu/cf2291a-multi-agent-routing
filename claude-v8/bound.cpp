// bound INSTANCE OUTPUT : upper bound on score vs our solution.
// edge part: max_pi log(Q+G)-0.002E <= log(Q+Gr)-Gr/(Q+Gr) + maxAssign(S/(Q+Gr)-.002R) (dummy node -> path)
// cost part: C >= Smith-order minimum (ignores windows/precedence).
#include <bits/stdc++.h>
#include <fstream>
#include <cmath>
using namespace std;typedef long long ll;
double hung(const vector<vector<double>>&w){ // maximize; square
 int n=w.size();vector<double>u(n+1),v(n+1);vector<int>p(n+1),way(n+1);
 for(int i=1;i<=n;i++){p[0]=i;int j0=0;vector<double>minv(n+1,1e18);vector<char>used(n+1,0);
  do{used[j0]=1;int i0=p[j0],j1=0;double d=1e18;
   for(int j=1;j<=n;j++)if(!used[j]){double c=-w[i0-1][j-1]-u[i0]-v[j];if(c<minv[j]){minv[j]=c;way[j]=j0;}if(minv[j]<d){d=minv[j];j1=j;}}
   for(int j=0;j<=n;j++)if(used[j]){u[p[j]]+=d;v[j]-=d;}else minv[j]-=d;j0=j1;}while(p[j0]!=0);
  do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
 double s=0;for(int j=1;j<=n;j++)s+=w[p[j]-1][j-1];return s;}
int main(int argc,char**argv){ifstream in(argv[1]),out(argv[2]);int n;ll L0,B;in>>n>>L0>>B;
 vector<double>q(n);vector<ll>o(n),pi(n),po(n);double Q=0;
 for(int i=0;i<n;i++){in>>q[i]>>o[i]>>pi[i]>>po[i];Q+=q[i];}
 vector<vector<double>>S(n,vector<double>(n)),R=S;for(auto&r:S)for(auto&x:r)in>>x;for(auto&r:R)for(auto&x:r)in>>x;
 vector<int>pm(n);for(auto&x:pm){out>>x;x--;}
 auto cost=[&](const vector<int>&p){ll T=L0;__int128 c=0;for(int u:p){c+=(__int128)pi[u]*T+(__int128)po[u]*o[u];T+=o[u];}return (double)c;};
 double G=0,E=0;for(int k=0;k+1<n;k++){G+=S[pm[k]][pm[k+1]];E+=R[pm[k]][pm[k+1]];}
 double C=cost(pm);vector<int>sm(n);iota(sm.begin(),sm.end(),0);
 sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)o[a]*pi[b]<(__int128)o[b]*pi[a];});double Cmin=cost(sm);
 double U=Q+100.0*(n-1);
 double ours=log(Q+G)-0.002*E;double Gr=G,best=1e18;
 for(int it=0;it<4;it++){vector<vector<double>>w(n+1,vector<double>(n+1,0));
  for(int i=0;i<n;i++)for(int j=0;j<n;j++)w[i][j]=i==j?-1e6:S[i][j]/(Q+Gr)-.002*R[i][j];w[n][n]=-1e6;
  double A=hung(w);double b=log(Q+Gr)-Gr/(Q+Gr)+A;best=min(best,b);
  Gr=max(0.,(A+0.002*0)*(Q+Gr));} // crude re-linearisation
 double sc=100*(Q+G)/U*exp(-C/B-0.002*E),ub=100/U*exp(best-Cmin/B);
 printf("n=%d score=%.4f UB=%.4f gap=%.2f%%  edgeGap=%.4f costGap(C-Cmin)/B=%.4f  C/B=%.4f Cmin/B=%.4f\n",n,sc,ub,100*(ub/sc-1),best-ours,(C-Cmin)/B,C/B,Cmin/B);}
