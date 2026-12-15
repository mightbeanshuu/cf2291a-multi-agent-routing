// Exact prefix-cut recombination of K parent orders.
// cut k (0<k<n) is usable if all parents have the same SET in positions [0,k). Blocks between consecutive cuts can take the
// order of any parent; costs inside a block depend only on the block's own order (the prefix set is common), links at block
// junctions depend on the neighbours' choices -> exact DP over blocks x parent. Objective linearised at the best parent's G
// (exact re-evaluation at the end). usage: rc IN ORDER1 ORDER2 [...]
#include "common.h"
int main(int argc,char**argv){FILE*f=fopen(argv[1],"r");Inst I=readInst(f);fclose(f);int n=I.n;int K=argc-2;vector<vector<int>>P;
  for(int i=0;i<K;i++)P.push_back(readOrder(argv[2+i],n));
  double bestPar=-1e300;int bp=0;for(int i=0;i<K;i++){Ev z=evalP(I,P[i]);double o=objOf(I,z);fprintf(stderr,"parent %d points %.4f\n",i,pointsOf(I,z));if(o>bestPar){bestPar=o;bp=i;}}
  Ev zb=evalP(I,P[bp]);double kg=1.0/(I.Q+zb.g);
  // cuts
  vector<int>cnt(n,0);int diff=0;vector<int>cuts;cuts.push_back(0);
  // multiset difference counting across parents: use count of how many parents have agent in prefix
  vector<int>c(n,0);int full=0; // number of agents contained in all K prefixes ... we need equality of all sets: track agents with 0<c<K
  int partial=0;
  for(int k=0;k<n;k++){for(int i=0;i<K;i++){int u=P[i][k];int before=c[u];c[u]++;if(before==0)partial++;if(c[u]==K)partial--;}
    if(partial==0&&k+1<n)cuts.push_back(k+1);}
  cuts.push_back(n);int nb=cuts.size()-1;fprintf(stderr,"blocks %d\n",nb);
  // block internal value for parent i: kg*sum S - .002 sum R - cost_in_block/B where cost uses tokens from common prefix
  vector<ll>preO(n+1,0); // prefix O sums are common at cuts
  auto blockVal=[&](int b,int i){int a=cuts[b],e=cuts[b+1];double v=0;ll tok=I.L0;for(int k=0;k<a;k++)tok+=I.o[P[i][k]];ll cst=0;
    for(int k=a;k<e;k++){int u=P[i][k];cst+=I.pin[u]*tok;tok+=I.o[u];if(k>a)v+=kg*I.s(P[i][k-1],u)-.002*I.rr(P[i][k-1],u);}return v-(double)cst/I.B;};
  vector<vector<double>>dp(nb,vector<double>(K,-1e300));vector<vector<int>>par(nb,vector<int>(K,-1));
  for(int i=0;i<K;i++)dp[0][i]=blockVal(0,i);
  for(int b=1;b<nb;b++)for(int i=0;i<K;i++){double bv=blockVal(b,i);int first=P[i][cuts[b]];
    for(int j=0;j<K;j++){int last=P[j][cuts[b]-1];double v=dp[b-1][j]+bv+kg*I.s(last,first)-.002*I.rr(last,first);if(v>dp[b][i]){dp[b][i]=v;par[b][i]=j;}}}
  int bi=0;for(int i=0;i<K;i++)if(dp[nb-1][i]>dp[nb-1][bi])bi=i;vector<int>ch(nb);for(int b=nb-1;b>=0;b--){ch[b]=bi;bi=par[b][bi];}
  vector<int>o;for(int b=0;b<nb;b++)for(int k=cuts[b];k<cuts[b+1];k++)o.push_back(P[ch[b]][k]);
  Ev z=evalP(I,o);int sw=0;for(int b=1;b<nb;b++)sw+=ch[b]!=ch[b-1];fprintf(stderr,"child points %.4f valid %d switches %d\n",pointsOf(I,z),(int)z.ok,sw);
  for(int k=0;k<n;k++)printf("%d%c",o[k]+1,k+1==n?'\n':' ');}
