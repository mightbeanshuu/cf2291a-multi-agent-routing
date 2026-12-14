// ap.cpp: experiment - assignment relaxation in a forward Smith-rank band, cycle statistics.  usage: ap < instance ; env AP_BACK AP_FWD AP_CR (risk weight auto)
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <numeric>
#include <cmath>
using namespace std;
static int gc(){static char b[1<<16];static size_t p=0,z=0;if(p==z){z=fread(b,1,sizeof b,stdin);p=0;if(!z)return -1;}return b[p++];}
static double num(){int c;do c=gc();while(c>=0&&c<=32);long long v=0;while(c>='0'&&c<='9'){v=v*10+c-'0';c=gc();}double x=(double)v;if(c=='.'){double d=.1;while((c=gc())>='0'&&c<='9'){x+=(c-'0')*d;d*=.1;}}return x;}
static double envd(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}
// max-weight assignment on N x N matrix w (row-major); returns col of each row
static vector<int> hungarian(int N,const vector<double>&w){const double INF=1e18;vector<double> u(N+1,0),v(N+1,0),minv(N+1);vector<int> p(N+1,0),way(N+1,0);vector<char> used(N+1);
 for(int i=1;i<=N;i++){p[0]=i;int j0=0;fill(minv.begin(),minv.end(),INF);fill(used.begin(),used.end(),0);
  do{used[j0]=1;int i0=p[j0],j1=0;double delta=INF;const double*row=&w[(size_t)(i0-1)*N];for(int j=1;j<=N;j++)if(!used[j]){double cur=-row[j-1]-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}if(minv[j]<delta){delta=minv[j];j1=j;}}
   for(int j=0;j<=N;j++)if(used[j]){u[p[j]]+=delta;v[j]-=delta;}else minv[j]-=delta;j0=j1;}while(p[j0]!=0);
  do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
 vector<int> col(N);for(int j=1;j<=N;j++)col[p[j]-1]=j-1;return col;}
int main(){
 int n=(int)num();long long L0=(long long)num(),B=(long long)num();
 vector<long long> o(n),pin(n),pout(n);double Q=0;for(int i=0;i<n;i++){Q+=num();o[i]=(long long)num();pin[i]=(long long)num();pout[i]=(long long)num();}
 vector<double> S((size_t)n*n),R((size_t)n*n);for(auto&x:S)x=num();for(auto&x:R)x=num();
 int m=(int)num();for(int k=0;k<m;k++){num();num();}
 vector<int> l(n),r(n);for(int i=0;i<n;i++){l[i]=(int)num()-1;r[i]=(int)num()-1;}
 vector<int> sm(n);iota(sm.begin(),sm.end(),0);stable_sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)o[a]*pin[b]<(__int128)o[b]*pin[a];});vector<int> rk(n);for(int t=0;t<n;t++)rk[sm[t]]=t;
 int back=(int)envd("AP_BACK",10),fwd=(int)envd("AP_FWD",40);double cr=.002*(Q+88.*(n-1));
 int N=n+1;vector<double> M((size_t)N*N,-1e6);
 for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b){int d=rk[b]-rk[a];if(d>=-back&&d<=fwd)M[(size_t)a*N+b]=S[(size_t)a*n+b]-cr*R[(size_t)a*n+b];}
 for(int a=0;a<n;a++){M[(size_t)n*N+a]=0;M[(size_t)a*N+n]=0;}
 vector<int> succ=hungarian(N,M);double val=0;for(int a=0;a<n;a++)if(succ[a]<n)val+=M[(size_t)a*N+succ[a]];
 vector<char> seen(N,0);int path=0;{int x=n;seen[n]=1;while((x=succ[x])!=n){seen[x]=1;path++;}}
 vector<int> cyc;for(int a=0;a<n;a++)if(!seen[a]){int c=0,x=a;while(!seen[x]){seen[x]=1;x=succ[x];c++;}cyc.push_back(c);}
 sort(cyc.begin(),cyc.end());printf("back %d fwd %d: value/link %.2f main path %d agents, %d cycles, largest:",back,fwd,val/(n-1),path,(int)cyc.size());for(int i=max(0,(int)cyc.size()-8);i<(int)cyc.size();i++)printf(" %d",cyc[i]);printf("\n");
}
