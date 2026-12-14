// Independent diagnostic: rigorous relaxed upper bound; never a submission.
// Usage: score_bound INSTANCE OUTPUT
#include <algorithm>
#include <bitset>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>
using namespace std;
int main(int argc,char**argv){
 if(argc!=3)return 2;
 ifstream f(argv[1]),answer(argv[2]);int n;long long L,B;if(!(f>>n>>L>>B)||n<1||n>500)return 2;
 vector<long long> o(n),pi(n),po(n);double Q=0;
 for(int i=0;i<n;i++){double q;f>>q>>o[i]>>pi[i]>>po[i];Q+=q;}
 vector<vector<double>> S(n,vector<double>(n)),R=S;
 for(auto&row:S)for(auto&x:row)f>>x;
 for(auto&row:R)for(auto&x:row)f>>x;
 int m;f>>m;vector<bitset<500>> reach(n);
 for(int i=0,a,b;i<m;i++){f>>a>>b;reach[a-1][b-1]=true;}
 vector<int> lo(n),hi(n);for(int i=0;i<n;i++)f>>lo[i]>>hi[i];
 for(int k=0;k<n;k++)for(int i=0;i<n;i++)if(reach[i][k])reach[i]|=reach[k];
 vector<int> p(n),pos(n),seen(n);
 for(int k=0;k<n;k++){if(!(answer>>p[k])||p[k]<1||p[k]>n||seen[--p[k]]++)return 2;pos[p[k]]=k+1;}
 long long C=0,T=L,lower=0;double G=0,E=0;
 for(int k=0;k<n;k++){int u=p[k];if(pos[u]<lo[u]||pos[u]>hi[u])return 2;C+=pi[u]*T+po[u]*o[u];T+=o[u];if(k){G+=S[p[k-1]][u];E+=R[p[k-1]][u];}}
 for(int i=0;i<n;i++){
  lower+=L*pi[i]+po[i]*o[i];
  for(int j=i+1;j<n;j++){
   long long ij=o[i]*pi[j],ji=o[j]*pi[i];
   lower+=reach[i][j]?ij:reach[j][i]?ji:min(ij,ji);
   if((reach[i][j]&&pos[i]>=pos[j])||(reach[j][i]&&pos[j]>=pos[i]))return 2;
  }
 }
 if(C>B)return 2;
 // Each path induces a cycle through a dummy node. Assignment permits extra
 // cycles, so its maximum edge reward is an upper bound on every valid path.
 double base=max(1.,Q+G),U=Q+100*(n-1);int N=n+1;
 vector<vector<double>> c(N,vector<double>(N));
 for(int a=0;a<N;a++)for(int b=0;b<N;b++){
  if(a==b){c[a][b]=1e6;continue;}
  if(a==n||b==n){c[a][b]=0;continue;}
  bool allowed=!reach[b][a]&&max(lo[a]+1,lo[b])<=min(hi[a]+1,hi[b]);
  if(allowed)for(int v=0;v<n;v++)if(reach[a][v]&&reach[v][b]){allowed=false;break;}
  c[a][b]=allowed?-(S[a][b]/base-.002*R[a][b]):1e6;
 }
 vector<double> u(N+1),v(N+1);vector<int> match(N+1),way(N+1);
 for(int row=1;row<=N;row++){
  match[0]=row;int col=0;vector<double> slack(N+1,1e100);vector<bool> used(N+1);
  do{used[col]=true;int a=match[col],next=0;double delta=1e100;
   for(int b=1;b<=N;b++)if(!used[b]){double x=c[a-1][b-1]-u[a]-v[b];if(x<slack[b]){slack[b]=x;way[b]=col;}if(slack[b]<delta){delta=slack[b];next=b;}}
   for(int b=0;b<=N;b++)if(used[b]){u[match[b]]+=delta;v[b]-=delta;}else slack[b]-=delta;
   col=next;
  }while(match[col]);
  do{int prev=way[col];match[col]=match[prev];col=prev;}while(col);
 }
 double reward=0;for(int b=1;b<=N;b++)reward-=c[match[b]-1][b-1];
 double actual=100*(U>0?(Q+G)/U:1.)*exp(-double(C)/B-.002*E);
 // Tangent of log(x): log(x) <= log(base)+(x-base)/base.
 double upper=U>0?100/U*exp(log(base)+(Q-base)/base+reward-double(lower)/B):100*exp(-double(lower)/B);
 upper=min(100*exp(-double(lower)/B),upper);
 cout<<setprecision(15)<<"{\"n\":"<<n<<",\"score\":"<<actual<<",\"upper_bound\":"<<upper<<",\"remaining_bound_gap\":"<<upper-actual<<",\"cost\":"<<C<<",\"cost_lower_bound\":"<<lower<<",\"cost_fraction\":"<<double(C)/B<<",\"gain\":"<<G<<",\"risk\":"<<E<<"}\n";
 return upper+1e-8<actual?3:0;
}
