// mitm.cpp INST FWD.dump BWD.dump OUT [lo hi] : exact meet of forward beam states and backward beam states with complementary sets
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <random>
#include <unordered_map>
#include <algorithm>
using namespace std;
typedef unsigned long long ull;
int n;long long L0,B;vector<double>Qv;vector<long long>O,pin,pout;vector<double>S,R;
struct Dump{int n,W,bi;vector<int>sm,cnt,hp;vector<short>ha;};
Dump load(const char*p){Dump d;FILE*f=fopen(p,"rb");int hd[3];fread(hd,4,3,f);d.n=hd[0];d.W=hd[1];d.bi=hd[2];d.sm.resize(d.n);d.cnt.resize(d.n);fread(d.sm.data(),4,d.n,f);fread(d.cnt.data(),4,d.n,f);d.hp.resize((size_t)d.n*d.W);d.ha.resize((size_t)d.n*d.W);fread(d.hp.data(),4,d.hp.size(),f);fread(d.ha.data(),2,d.ha.size(),f);fclose(f);return d;}
struct FI{ull h;double G,E;long long cost,Os;int last;};
struct BI{ull h;double G,E;long long ps,Os,in,po;int first;};
int main(int c,char**v){
  {FILE*f=fopen(v[1],"r");double q;fscanf(f,"%d %lld %lld",&n,&L0,&B);Qv.resize(n);O.resize(n);pin.resize(n);pout.resize(n);for(int i=0;i<n;i++)fscanf(f,"%lf %lld %lld %lld",&Qv[i],&O[i],&pin[i],&pout[i]);S.resize((size_t)n*n);R.resize((size_t)n*n);for(auto&x:S)fscanf(f,"%lf",&x);for(auto&x:R)fscanf(f,"%lf",&x);fclose(f);}
  Dump F=load(v[2]),K=load(v[3]);int lo=c>5?atoi(v[5]):n/5,hi=c>6?atoi(v[6]):n-n/5;
  mt19937_64 rg(12345);vector<ull>z(n);ull zall=0;for(auto&x:z){x=rg();zall^=x;}
  double Q=0;for(double q:Qv)Q+=q;const double U=Q+100.0*(n-1);
  auto pts=[&](double G,double E,long long C){return C>B?-1.0:100*(Q+G)/U*exp(-(double)C/(double)B)*exp(-.002*E);};
  // forward infos for all levels (level k = k+1 agents)
  vector<vector<FI>>fi(n);
  for(int k=0;k<n;k++){fi[k].resize(F.cnt[k]);for(int i=0;i<F.cnt[k];i++){int t=F.sm[F.ha[(size_t)k*F.W+i]];FI x;if(k==0){x.h=z[t];x.G=0;x.E=0;x.cost=pin[t]*L0+pout[t]*O[t];x.Os=O[t];}else{const FI&p=fi[k-1][F.hp[(size_t)k*F.W+i]];x.h=p.h^z[t];x.G=p.G+S[(size_t)p.last*n+t];x.E=p.E+R[(size_t)p.last*n+t];x.cost=p.cost+pin[t]*(L0+p.Os)+pout[t]*O[t];x.Os=p.Os+O[t];}x.last=t;fi[k][i]=x;}}
  vector<vector<BI>>bi(n);
  for(int k=0;k<n;k++){bi[k].resize(K.cnt[k]);for(int i=0;i<K.cnt[k];i++){int t=K.sm[K.ha[(size_t)k*K.W+i]];BI x;if(k==0){x.h=z[t];x.G=0;x.E=0;x.ps=pin[t];x.Os=O[t];x.in=0;x.po=pout[t]*O[t];}else{const BI&p=bi[k-1][K.hp[(size_t)k*K.W+i]];x.h=p.h^z[t];x.G=p.G+S[(size_t)t*n+p.first];x.E=p.E+R[(size_t)t*n+p.first];x.ps=p.ps+pin[t];x.Os=p.Os+O[t];x.in=p.in+O[t]*p.ps;x.po=p.po+pout[t]*O[t];}x.first=t;bi[k][i]=x;}}
  double bf=-1,bb=-1;for(auto&x:fi[n-1])bf=max(bf,pts(x.G,x.E,x.cost));for(auto&x:bi[n-1])bb=max(bb,pts(x.G,x.E,x.in+x.po+x.ps*L0));
  printf("forward best %.4f (states %d)  backward best %.4f (states %d)\n",bf,(int)fi[n-1].size(),bb,(int)bi[n-1].size());
  double best=-1;int ba=-1,bfi=-1,bbi=-1;long long tot=0;int lev=0;
  for(int a=lo;a<=hi;a++){// a agents in prefix, n-a in suffix
    int kf=a-1,kb=n-a-1;if(kf<0||kb<0)continue;unordered_multimap<ull,int>mp;mp.reserve(fi[kf].size()*2);for(int i=0;i<(int)fi[kf].size();i++)mp.emplace(fi[kf][i].h,i);
    long long cntm=0;double lb=-1;
    for(int j=0;j<(int)bi[kb].size();j++){const BI&y=bi[kb][j];auto rgq=mp.equal_range(zall^y.h);for(auto it=rgq.first;it!=rgq.second;++it){const FI&x=fi[kf][it->second];cntm++;double G=x.G+S[(size_t)x.last*n+y.first]+y.G,E=x.E+R[(size_t)x.last*n+y.first]+y.E;long long C=x.cost+y.ps*(L0+x.Os)+y.in+y.po;double p=pts(G,E,C);if(p>lb)lb=p;if(p>best){best=p;ba=a;bfi=it->second;bbi=j;}}}
    tot+=cntm;if(cntm){lev++;if(c>7)printf("  a=%d matches %lld best %.4f\n",a,cntm,lb);}
  }
  printf("levels with matches %d / %d, total matching pairs %lld, best meet %.4f at a=%d  (vs forward %+.3f %%, vs max(F,B) %+.3f %%)\n",lev,hi-lo+1,tot,best,ba,100*(best/bf-1),100*(best/max(bf,bb)-1));
  if(best>0){vector<int>ord(n);int idx=bfi;for(int k=ba-1;k>=0;k--){ord[k]=F.sm[F.ha[(size_t)k*F.W+idx]];idx=F.hp[(size_t)k*F.W+idx];}idx=bbi;for(int k=n-ba-1;k>=0;k--){ord[n-1-k]=K.sm[K.ha[(size_t)k*K.W+idx]];idx=K.hp[(size_t)k*K.W+idx];}FILE*f=fopen(v[4],"w");for(int k=0;k<n;k++)fprintf(f,"%d%c",ord[k]+1,k+1==n?'\n':' ');fclose(f);}
}
