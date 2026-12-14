#include <bits/stdc++.h>
#include <fstream>
using namespace std;
// Hungarian min-cost assignment, 1-indexed
double hung(int n,const vector<vector<double>>&a,vector<int>&p_out){
 vector<double> u(n+1),v(n+1);vector<int> p(n+1),way(n+1);
 for(int i=1;i<=n;i++){p[0]=i;int j0=0;vector<double> minv(n+1,1e18);vector<char> used(n+1,0);
  do{used[j0]=1;int i0=p[j0],j1=0;double d=1e18;for(int j=1;j<=n;j++)if(!used[j]){double c=a[i0][j]-u[i0]-v[j];if(c<minv[j]){minv[j]=c;way[j]=j0;}if(minv[j]<d){d=minv[j];j1=j;}}
   for(int j=0;j<=n;j++)if(used[j]){u[p[j]]+=d;v[j]-=d;}else minv[j]-=d;j0=j1;}while(p[j0]!=0);
  do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
 p_out=p;return -v[0];}
int main(int argc,char**argv){ifstream f(argv[1]);int n;long long L,B;f>>n>>L>>B;vector<double>q(n);vector<long long>O(n),pi(n),po(n);double Q=0;
 for(int i=0;i<n;i++){f>>q[i]>>O[i]>>pi[i]>>po[i];Q+=q[i];}
 vector<vector<double>>S(n,vector<double>(n)),R(n,vector<double>(n));for(auto&r:S)for(auto&x:r)f>>x;for(auto&r:R)for(auto&x:r)f>>x;
 int m;f>>m;vector<pair<int,int>>ed(m);for(auto&e:ed){f>>e.first>>e.second;e.first--;e.second--;}
 vector<int> lw(n),rw(n);for(int i=0;i<n;i++)f>>lw[i]>>rw[i];
 // transitive reachability via bitsets
 vector<bitset<512>> reach(n);vector<vector<int>> out(n);vector<int> indeg(n);for(auto e:ed){out[e.first].push_back(e.second);indeg[e.second]++;}
 vector<int> topo;for(int i=0;i<n;i++)if(!indeg[i])topo.push_back(i);for(size_t t=0;t<topo.size();t++)for(int v:out[topo[t]])if(!--indeg[v])topo.push_back(v);
 for(int t=(int)topo.size()-1;t>=0;t--){int u=topo[t];for(int v:out[u]){reach[u][v]=1;reach[u]|=reach[v];}}
 // tighten windows by precedence counts
 for(int i=0;i<n;i++){int anc=0;for(int j=0;j<n;j++)if(reach[j][i])anc++;lw[i]=max(lw[i],anc+1);rw[i]=min(rw[i],n-(int)reach[i].count());}
 auto bad=[&](int i,int j){ if(reach[j][i])return true; /* j must precede i */
   if(max(lw[i]+1,lw[j])>min(rw[i]+1,rw[j]))return true; /* cannot be consecutive */
   for(int v:out[i]) if(v!=j && reach[v][j]) return true; /* forced intermediate */
   return false;};
 vector<int> sm(n);iota(sm.begin(),sm.end(),0);sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)O[a]*pi[b]<(__int128)O[b]*pi[a];});
 long long c=0,ctx=L;for(int a:sm){c+=pi[a]*ctx+po[a]*O[a];ctx+=O[a];}
 double U=Q+100.0*(n-1);double best=1e18;
 for(double A0=Q;A0<=Q+100.0*(n-1);A0*=1.06){
  int N=n+1;vector<vector<double>>a(N+1,vector<double>(N+1,0));
  for(int i=0;i<n;i++)for(int j=0;j<n;j++)a[i+1][j+1]=(i==j||bad(i,j))?1e9:-(S[i][j]/A0-0.002*R[i][j]);
  vector<int>p;double mc=hung(N,a,p);double val=-mc; // max sum of edge rewards over cycle cover incl dummy
  // recover G,E
  double G=0,E=0;for(int j=1;j<=N;j++){int i=p[j];if(i<=n&&j<=n){G+=S[i-1][j-1];E+=R[i-1][j-1];}}
  double ub=log(A0)+(Q-A0)/A0+val-(double)c/B;
  double pts=100.0/U*exp(ub);
  printf("A0 %.0f ub_pts %.4f  (assign G/edge %.2f R/edge %.3f)\n",A0,pts,G/n,E/n);
  best=min(best,pts);}
 printf("BOUND %.4f  Csmith/B %.4f\n",best,(double)c/B);}
