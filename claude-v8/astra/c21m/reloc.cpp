// Exact best single-agent relocation on a route (true objective, all constraints).
// usage: reloc INSTANCE ROUTE  -> prints improving moves summary
#include <bits/stdc++.h>
#include <fstream>
using namespace std;
int n; double L0,B,Q; vector<double> o,pin,pout; vector<vector<double>> S,R;
vector<vector<int>> pr,su; vector<int> lo,hi;
double score(const vector<int>&p,double*Cc=nullptr){
  double c=0,tok=L0,g=0,e=0;
  for(int k=0;k<n;k++){int u=p[k];c+=pin[u]*tok+pout[u]*o[u];tok+=o[u];if(k){g+=S[p[k-1]][u];e+=R[p[k-1]][u];}}
  if(Cc)*Cc=c;
  return log(Q+g)-c/B-.002*e;
}
bool valid(const vector<int>&p){
  vector<int> pos(n);for(int k=0;k<n;k++)pos[p[k]]=k;
  for(int a=0;a<n;a++){if(pos[a]<lo[a]||pos[a]>hi[a])return false;for(int b:su[a])if(pos[b]<pos[a])return false;}
  double c;score(p,&c);return c<=B;
}
int main(int argc,char**argv){
  ifstream in(argv[1]);in>>n>>L0>>B;o.resize(n);pin.resize(n);pout.resize(n);Q=0;
  for(int i=0;i<n;i++){double q;in>>q>>o[i]>>pin[i]>>pout[i];Q+=q;}
  S.assign(n,vector<double>(n));R=S;for(auto&r:S)for(auto&x:r)in>>x;for(auto&r:R)for(auto&x:r)in>>x;
  int m;in>>m;pr.assign(n,{});su.assign(n,{});for(int i=0;i<m;i++){int u,v;in>>u>>v;u--;v--;su[u].push_back(v);pr[v].push_back(u);}
  lo.resize(n);hi.resize(n);for(int i=0;i<n;i++){in>>lo[i]>>hi[i];lo[i]--;hi[i]--;}
  ifstream ro(argv[2]);vector<int>p(n);for(auto&x:p){ro>>x;x--;}
  double base=score(p);printf("base log %.6f valid %d\n",base,(int)valid(p));
  // greedy first-improvement passes using exact re-evaluation of the best candidate per agent
  int improved=0;double tot=0;
  for(int pass=0;pass<3;pass++){
    int cnt=0;
    for(int a=0;a<n;a++){
      int i=find(p.begin(),p.end(),a)-p.begin();
      vector<int> q=p;q.erase(q.begin()+i);
      double bestd=1e-9;int bj=-1;
      for(int j=0;j<n;j++){ if(j==i)continue;
        vector<int> r=q;r.insert(r.begin()+j,a);
        double d=score(r)-base; if(d>bestd&&valid(r)){bestd=d;bj=j;}
      }
      if(bj>=0){q.insert(q.begin()+bj,a);p=q;base+=bestd;tot+=bestd;cnt++;
        printf("move agent %d %d->%d gain %.5f%%\n",a+1,i,bj,100*bestd);}
    }
    improved+=cnt;printf("pass %d: %d improving relocations, cumulative %+.4f%%\n",pass,cnt,100*tot);
    if(!cnt)break;
  }
}
