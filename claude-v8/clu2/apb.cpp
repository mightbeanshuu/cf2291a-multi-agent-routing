// apb.cpp INST ORDER : AP (max-weight successor assignment) on W=S-lm R within Smith-rank bands; compare with order's links
#include <bits/stdc++.h>
using namespace std;
vector<int> hung(const vector<vector<double>>&a){int n=a.size();const double INF=1e18;vector<double> u(n+1),v(n+1);vector<int> p(n+1),way(n+1);
 for(int i=1;i<=n;i++){p[0]=i;int j0=0;vector<double> minv(n+1,INF);vector<char> used(n+1,0);do{used[j0]=1;int i0=p[j0],j1=0;double d=INF;for(int j=1;j<=n;j++)if(!used[j]){double cur=a[i0-1][j-1]-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}if(minv[j]<d){d=minv[j];j1=j;}}
  for(int j=0;j<=n;j++)if(used[j]){u[p[j]]+=d;v[j]-=d;}else minv[j]-=d;j0=j1;}while(p[j0]!=0);do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
 vector<int> ans(n);for(int j=1;j<=n;j++)ans[p[j]-1]=j-1;return ans;}
int main(int argc,char**argv){FILE*f=fopen(argv[1],"r");int n;long long L,B;fscanf(f,"%d %lld %lld",&n,&L,&B);vector<double> o(n),pin(n),pout(n);double Q=0;
 for(int i=0;i<n;i++){double q;fscanf(f,"%lf %lf %lf %lf",&q,&o[i],&pin[i],&pout[i]);Q+=q;}
 vector<vector<double>> S(n,vector<double>(n)),R=S;for(auto&a:S)for(auto&x:a)fscanf(f,"%lf",&x);for(auto&a:R)for(auto&x:a)fscanf(f,"%lf",&x);fclose(f);
 vector<int> p(n);f=fopen(argv[2],"r");for(auto&x:p){fscanf(f,"%d",&x);x--;}fclose(f);
 double G=0;for(int k=0;k+1<n;k++)G+=S[p[k]][p[k+1]];double lm=.002*(Q+G);
 vector<int> so(n),rk(n);iota(so.begin(),so.end(),0);sort(so.begin(),so.end(),[&](int a,int b){return o[a]*pin[b]<o[b]*pin[a];});for(int i=0;i<n;i++)rk[so[i]]=i;
 double sw=0;for(int k=0;k+1<n;k++)sw+=S[p[k]][p[k+1]]-lm*R[p[k]][p[k+1]];printf("order link W mean %.2f\n",sw/(n-1));
 for(int b:{5,10,20,40,80,500}){vector<vector<double>> c(n,vector<double>(n));for(int i=0;i<n;i++)for(int j=0;j<n;j++)c[i][j]=(i==j||abs(rk[i]-rk[j])>b)?1e9:-(S[i][j]-lm*R[i][j]);
  auto s=hung(c);double t=0;int cyc=0;vector<char> vis(n,0);for(int i=0;i<n;i++){t+=-c[i][s[i]];if(!vis[i]){cyc++;int x=i;while(!vis[x]){vis[x]=1;x=s[x];}}}printf("band %d AP mean W %.2f cycles %d\n",b,t/n,cyc);}
}
