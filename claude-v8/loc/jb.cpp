// jb: joint bound: max successor assignment of alpha*S-.002R (argv[2]=alpha). Prints value and the S,R sums of the assignment.
// max-weight successor assignment on S with a dummy node (path relaxation upper bound on G). Prints Gmax.
#include <bits/stdc++.h>
using namespace std;
int main(int argc,char**argv){ifstream f(argv[1]);int n;long long L0,B;f>>n>>L0>>B;vector<double>q(n),o(n),pi(n),po(n);
for(int i=0;i<n;i++)f>>q[i]>>o[i]>>pi[i]>>po[i];int N=n+1;vector<vector<double>>a(N+1,vector<double>(N+1,0)),SS(n,vector<double>(n)),RR(n,vector<double>(n));double al=atof(argv[2]);
for(int i=0;i<n;i++)for(int j=0;j<n;j++){double s;f>>s;SS[i][j]=s;}
for(int i=0;i<n;i++)for(int j=0;j<n;j++){double r;f>>r;RR[i][j]=r;a[i+1][j+1]=(i==j)?1e9:-(al*SS[i][j]-.002*r);}
for(int i=1;i<=N;i++){a[i][N]=0;a[N][i]=0;}a[N][N]=1e9;
vector<double>u(N+1),v(N+1);vector<int>p(N+1),way(N+1);
for(int i=1;i<=N;i++){p[0]=i;int j0=0;vector<double>minv(N+1,1e18);vector<char>used(N+1,0);
do{used[j0]=1;int i0=p[j0],j1=0;double d=1e18;for(int j=1;j<=N;j++)if(!used[j]){double cur=a[i0][j]-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}if(minv[j]<d){d=minv[j];j1=j;}}
for(int j=0;j<=N;j++)if(used[j]){u[p[j]]+=d;v[j]-=d;}else minv[j]-=d;j0=j1;}while(p[j0]!=0);
do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
double V=0,Gs=0,Es=0;for(int j=1;j<=N;j++)if(p[j]!=N&&j!=N){V-=a[p[j]][j];Gs+=SS[p[j]-1][j-1];Es+=RR[p[j]-1][j-1];}printf("%.6f %.3f %.3f\n",V,Gs,Es);}
