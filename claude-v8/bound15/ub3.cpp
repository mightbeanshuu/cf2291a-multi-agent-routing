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
 vector<int> rk(n);for(int i=0;i<n;i++)rk[sm[i]]=i;
 vector<vector<double>> chg(n,vector<double>(n,0));
 auto cst=[&](int x,int y)->double{return max(0.0,(double)O[x]*pi[y]-(double)O[y]*pi[x]);}; // x placed before y
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j){double c=0;int a=rk[i],b=rk[j];
   if(b<a){ c+=0.5*cst(i,j); for(int t=b+1;t<a;t++){int k=sm[t]; c+=0.25*min(cst(k,j),cst(i,k));} }
   else { for(int t=a+1;t<b;t++){int k=sm[t]; c+=0.25*min(cst(k,i),cst(j,k));} }
   chg[i][j]=c;}
 double U=Q+100.0*(n-1);double best=1e18;
 for(double A0=Q;A0<=Q+100.0*(n-1);A0*=1.06){
  int N=n+1;vector<vector<double>>a(N+1,vector<double>(N+1,0));
  for(int i=0;i<n;i++)for(int j=0;j<n;j++)a[i+1][j+1]=(i==j||bad(i,j))?1e9:-(S[i][j]/A0-0.002*R[i][j]-chg[i][j]/B);
  vector<int>p;double mc=hung(N,a,p);double val=-mc; // max sum of edge rewards over cycle cover incl dummy
  // recover G,E
  double G=0,E=0;for(int j=1;j<=N;j++){int i=p[j];if(i<=n&&j<=n){G+=S[i-1][j-1];E+=R[i-1][j-1];}}
  double ub=log(A0)+(Q-A0)/A0+val-(double)c/B;
  double pts=100.0/U*exp(ub);
  double CH=0;vector<int> dd;int cyc=0;{vector<char>vs(N+1,0);for(int j=1;j<=N;j++){int i=p[j];if(i<=n&&j<=n){CH+=chg[i-1][j-1];dd.push_back(rk[j-1]-rk[i-1]);}}
 for(int s0=1;s0<=N;s0++)if(!vs[s0]){cyc++;int x=s0;while(!vs[x]){vs[x]=1;/*succ of x*/int y=0;for(int j=1;j<=N;j++)if(p[j]==x){y=j;break;}x=y;}}}
 sort(dd.begin(),dd.end());int back=0;for(int v:dd)if(v<0)back++;
 if(argc>2)printf("A0 %.0f ub %.4f G/e %.2f R/e %.3f charge/B %.4f cycles %d back %d rdq10/50/90 %d %d %d\n",A0,pts,G/n,E/n,CH/B,cyc,back,dd[dd.size()/10],dd[dd.size()/2],dd[dd.size()*9/10]);
  best=min(best,pts);}
 printf("BOUND %.4f  Csmith/B %.4f\n",best,(double)c/B);}
