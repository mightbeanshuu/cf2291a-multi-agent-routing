#include <iostream>
#include <vector>
#include <cstdint>
#include <numeric>
using namespace std;
int main(){int n,m;while(cin>>n>>m){int WD=(n+63)/64;vector<vector<int>>preds(n);for(int e=0;e<m;e++){int u,v;cin>>u>>v;preds[v].push_back(u);}struct Input{vector<vector<int>>*preds;}I{&preds};vector<int>rk(n);iota(rk.begin(),rk.end(),0);vector<long long>oR(n,1),pR(n,1);vector<double>pRg(n);bool fbDag=true,fbMandatory=false;
 vector<unsigned char> adjacency((size_t)n*n,1);
 if(fbDag&&I.preds){vector<vector<uint64_t>> reach(n,vector<uint64_t>(WD,0));
  for(int v=0;v<n;v++)for(int u:(*I.preds)[v])reach[rk[u]][rk[v]>>6]|=1ULL<<(rk[v]&63);
  for(int z=0;z<n;z++)for(int x=0;x<n;x++)if((reach[x][z>>6]>>(z&63))&1)for(int w=0;w<WD;w++)reach[x][w]|=reach[z][w];
  if(fbMandatory)for(int t=0;t<n;t++)for(int u=0;u<t;u++)if((reach[t][u>>6]>>(u&63))&1)pRg[t]+=(double)(oR[t]*pR[u]-pR[t]*oR[u]);
  vector<vector<uint64_t>> back(n,vector<uint64_t>(WD,0));for(int x=0;x<n;x++)for(int y=0;y<n;y++)if((reach[x][y>>6]>>(y&63))&1)back[y][x>>6]|=1ULL<<(x&63);
  for(int x=0;x<n;x++)for(int y=0;y<n;y++){bool ok=!((reach[y][x>>6]>>(x&63))&1);for(int w=0;ok&&w<WD;w++)if(reach[x][w]&back[y][w])ok=false;adjacency[(size_t)x*n+y]=ok;}
 }
for(int x=0;x<n;x++)for(int y=0;y<n;y++)cout<<int(adjacency[x*n+y]);cout<<"\n";}}