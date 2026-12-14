#include <bits/stdc++.h>
using namespace std;
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); int n; long long L0,B; fscanf(f,"%d %lld %lld",&n,&L0,&B);
  vector<double>Q(n); vector<long long>O(n),pi(n),po(n);
  for(int i=0;i<n;i++) fscanf(f,"%lf %lld %lld %lld",&Q[i],&O[i],&pi[i],&po[i]);
  vector<vector<double>>S(n,vector<double>(n)),R=S;
  for(auto&r:S)for(auto&x:r)fscanf(f,"%lf",&x);
  for(auto&r:R)for(auto&x:r)fscanf(f,"%lf",&x);
  int m; fscanf(f,"%d",&m); for(int i=0;i<m;i++){int u,v;fscanf(f,"%d %d",&u,&v);}
  double sq=0; for(double q:Q)sq+=q;
  vector<int> id(n); iota(id.begin(),id.end(),0);
  sort(id.begin(),id.end(),[&](int a,int b){return (__int128)O[a]*pi[b]<(__int128)O[b]*pi[a];});
  long double c=0; long long T=L0; for(int k=0;k<n;k++){int a=id[k]; c+=(long double)pi[a]*T+(long double)po[a]*O[a]; T+=O[a];}
  long double fixedc=0; for(int i=0;i<n;i++) fixedc+=(long double)pi[i]*L0+(long double)po[i]*O[i];
  // worst (reverse)
  long double cw=0; T=L0; for(int k=n-1;k>=0;k--){int a=id[k]; cw+=(long double)pi[a]*T+(long double)po[a]*O[a]; T+=O[a];}
  // S histogram
  int h[11]={0}; double rs=0; for(int i=0;i<n;i++)for(int j=0;j<n;j++) if(i!=j){h[min(10,(int)(S[i][j]/10))]++; rs+=R[i][j];}
  // greedy best out per node
  double bo=0; for(int i=0;i<n;i++){double b=0;for(int j=0;j<n;j++)if(j!=i)b=max(b,S[i][j]);bo+=b;}
  printf("n=%d Q=%.0f minC/B=%.4f fixed/B=%.4f maxC/B=%.4f avgR=%.3f bestout=%.1f hist:",n,sq,(double)(c/B),(double)(fixedc/B),(double)(cw/B),rs/n/(n-1),bo/n);
  for(int i=0;i<11;i++)printf(" %d",h[i]*100/(n*(n-1))); puts("");
}
