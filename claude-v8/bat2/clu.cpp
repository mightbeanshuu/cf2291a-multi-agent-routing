// clu.cpp: clustered-family construction (Gemini sec. 3): clusters = weak components of the top-CL_TOP out-link graph;
// each cluster (Smith-sorted) is split into contiguous ratio runs by DP (boundary penalty beta vs. displacement regret),
// each run ordered internally by exact subset DP (links + internal cost) when small, else greedy; runs placed by composite ratio; repair.
// usage: clu INSTANCE OUT   env: CL_TOP (6), CL_BETA (1.0 multiplier), CL_MAXRUN (12), CL_LAM (1)
#include "common.h"
int main(int argc,char**argv){
 readInst(argv[1]);const int TOP=(int)envd("CL_TOP",6),MAXRUN=(int)envd("CL_MAXRUN",12);const double BM=envd("CL_BETA",1),LAM=envd("CL_LAM",1);
 const double alpha=1.0/(Q+.9*100*(n-1));auto w=[&](int a,int b){return alpha*S[(size_t)a*n+b]-.002*R[(size_t)a*n+b];};
 // components
 vector<int> par(n);iota(par.begin(),par.end(),0);function<int(int)> fd=[&](int x){return par[x]==x?x:par[x]=fd(par[x]);};
 for(int a=0;a<n;a++){vector<int> c;for(int b=0;b<n;b++)if(b!=a)c.push_back(b);partial_sort(c.begin(),c.begin()+min(TOP,(int)c.size()),c.end(),[&](int x,int y){return S[(size_t)a*n+x]>S[(size_t)a*n+y];});
  for(int i=0;i<TOP&&i<(int)c.size();i++)par[fd(a)]=fd(c[i]);}
 map<int,vector<int>> cl;for(int a=0;a<n;a++)cl[fd(a)].push_back(a);
 vector<int> cof(n);double sIn=0,sOut=0;ll nIn=0,nOut=0;for(int a=0;a<n;a++)cof[a]=fd(a);
 for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b){if(cof[a]==cof[b]){sIn+=w(a,b);nIn++;}else{sOut+=w(a,b);nOut++;}}
 const double beta=BM*((nIn?sIn/nIn:0)-(nOut?sOut/nOut:0));
 {vector<int> sz;for(auto&kv:cl)sz.push_back(kv.second.size());sort(sz.rbegin(),sz.rend());fprintf(stderr,"clusters=%d sizes:",(int)sz.size());for(int i=0;i<min(15,(int)sz.size());i++)fprintf(stderr," %d",sz[i]);
  fprintf(stderr," | meanS in %.1f out %.1f beta=%.5f\n",nIn?(sIn/nIn)/alpha:0,nOut?(sOut/nOut)/alpha:0,beta);}
 // global smith order prefix sums
 vector<int> sm(n);iota(sm.begin(),sm.end(),0);sort(sm.begin(),sm.end(),smithLess);vector<int> sr(n);for(int i=0;i<n;i++)sr[sm[i]]=i;
 vector<long double> gO(n+1,0),gP(n+1,0);for(int i=0;i<n;i++){gO[i+1]=gO[i]+o[sm[i]];gP[i+1]=gP[i]+pin[sm[i]];}
 // regret of putting run g contiguously at its composite ratio: for x in g, agents z outside g whose ratio lies between x and composite
 auto runRegret=[&](const vector<int>&g)->long double{long double CO=0,CP=0;for(int x:g){CO+=o[x];CP+=pin[x];}
  // composite position in global smith order
  int L=0,H=n;while(L<H){int md=(L+H)/2;int z=sm[md];if((long double)o[z]*CP<CO*pin[z])L=md+1;else H=md;}
  long double reg=0;vector<char> ing(n,0);for(int x:g)ing[x]=1;
  for(int x:g){int i=sr[x];int lo=min(i+1,L),hi=max(i,L);if(i<L){lo=i+1;hi=L;}else{lo=L;hi=i;}
   long double so=gO[hi]-gO[lo],sp=gP[hi]-gP[lo];for(int y:g){int j=sr[y];if(j>=lo&&j<hi){so-=o[y];sp-=pin[y];}}
   if(i<L) reg+=so*pin[x]-o[x]*sp; else reg+=o[x]*sp-so*pin[x];}
  return reg;};
 struct Run{vector<int> m;long double CO,CP;};vector<Run> runs;
 for(auto&kv:cl){vector<int> c=kv.second;sort(c.begin(),c.end(),smithLess);int m=c.size();
  vector<double> f(m+1,1e300);vector<int> fr(m+1,-1);f[0]=0;
  for(int j=1;j<=m;j++)for(int i=j-1;i>=0;i--){vector<int> g(c.begin()+i,c.begin()+j);double v=f[i]+beta+LAM*(double)(runRegret(g)/(long double)B);if(v<f[j]){f[j]=v;fr[j]=i;}}
  vector<pair<int,int>> seg;for(int j=m;j>0;j=fr[j])seg.push_back({fr[j],j});
  for(auto&sg:seg){vector<int> g(c.begin()+sg.first,c.begin()+sg.second);int k=g.size();
   vector<int> best=g;
   if(k>=2&&k<=MAXRUN){ // subset DP: maximize links - internal cost/B
    vector<double> D((size_t)(1<<k)*k,-1e300);vector<int> P((size_t)(1<<k)*k,-1);vector<long double> mo(1<<k,0);for(int s=1;s<(1<<k);s++){int b=__builtin_ctz(s);mo[s]=mo[s&(s-1)]+o[g[b]];}
    for(int i=0;i<k;i++)D[(size_t)(1<<i)*k+i]=0;
    for(int s=1;s<(1<<k);s++)for(int i=0;i<k;i++){double v=D[(size_t)s*k+i];if(v<-1e299)continue;for(int j=0;j<k;j++)if(!(s>>j&1)){int t=s|1<<j;double nv=v+w(g[i],g[j])-LAM*(double)(pin[g[j]]*mo[s]/(long double)B);if(nv>D[(size_t)t*k+j]){D[(size_t)t*k+j]=nv;P[(size_t)t*k+j]=i;}}}
    int full=(1<<k)-1,bi=0;for(int i=1;i<k;i++)if(D[(size_t)full*k+i]>D[(size_t)full*k+bi])bi=i;
    vector<int> rv;int s=full,i=bi;while(i>=0){rv.push_back(g[i]);int pi=P[(size_t)s*k+i];s^=1<<i;i=pi;}reverse(rv.begin(),rv.end());best=rv;}
   else if(k>MAXRUN){ // greedy nearest-neighbour from smith-first
    vector<char> u(k,0);vector<int> rv;int cur=0;u[0]=1;rv.push_back(g[0]);for(int t=1;t<k;t++){int bj=-1;double bv=-1e300;for(int j=0;j<k;j++)if(!u[j]){double v=w(g[cur],g[j])-LAM*(double)abs(j-t)*1e-4;if(v>bv){bv=v;bj=j;}}u[bj]=1;rv.push_back(g[bj]);cur=bj;}best=rv;}
   Run R0;R0.m=best;R0.CO=0;R0.CP=0;for(int x:best){R0.CO+=o[x];R0.CP+=pin[x];}runs.push_back(R0);}
 }
 sort(runs.begin(),runs.end(),[&](const Run&a,const Run&b){return a.CO*b.CP<b.CO*a.CP;});
 vector<int> prio;for(auto&rn:runs)for(int x:rn.m)prio.push_back(x);
 Ev z0=evalo(prio);vector<int> res=repairOrder(prio);Ev z=evalo(res);
 fprintf(stderr,"runs=%d mean run %.1f | raw why=%d score=%.4f | repaired why=%d score=%.4f cost/B=%.4f S/link=%.2f\n",(int)runs.size(),(double)n/runs.size(),z0.why,scv(z0),z.why,scv(z),(double)z.c/B,z.g/max(1,n-1));
 writeOrder(argv[2],res);
}
