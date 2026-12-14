// assign.cpp: assignment-neighbourhood polisher (experiment).
// Take s non-adjacent positions ("slots") of the current order, remove their agents and put them back by a maximum-weight
// assignment: value(agent x, slot g) = W(left_g,x) + W(x,right_g) - (pin_x*PO[g] + o_x*SufP[g])/B  (cost linearised around the
// current order). The result is evaluated exactly and kept only if the true objective improves.
// usage: assign INSTANCE ORDER seconds [slots=64] [seed=1] [lam=1]   -> prints improved order; stats on stderr
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <random>
#include <chrono>
#include <algorithm>
#include <fstream>
using namespace std;
typedef long long ll;
int main(int argc,char**argv){
 if(argc<4)return 2;ifstream in(argv[1]),of(argv[2]);double secs=atof(argv[3]);int SL=argc>4?atoi(argv[4]):64;unsigned seed=argc>5?atoi(argv[5]):1;double lam=argc>6?atof(argv[6]):1;
 int n;ll L0,B;in>>n>>L0>>B;vector<double> q(n);vector<ll> o(n),pin(n),pout(n);double Q=0;for(int i=0;i<n;i++){in>>q[i]>>o[i]>>pin[i]>>pout[i];Q+=q[i];}
 vector<double> S((size_t)n*n),R((size_t)n*n);for(auto&x:S)in>>x;for(auto&x:R)in>>x;
 int m;in>>m;vector<vector<int>> pre(n),suc(n);for(int k=0;k<m;k++){int u,v;in>>u>>v;u--;v--;suc[u].push_back(v);pre[v].push_back(u);}
 vector<int> l(n),r(n);for(int i=0;i<n;i++){in>>l[i]>>r[i];l[i]--;r[i]--;}
 vector<int> p(n),pos(n);for(int k=0;k<n;k++){of>>p[k];p[k]--;pos[p[k]]=k;}
 auto evalO=[&](const vector<int>&x,ll&C,double&G,double&E){C=0;G=E=0;ll ctx=L0;for(int k=0;k<n;k++){int a=x[k];C+=pin[a]*ctx+pout[a]*o[a];ctx+=o[a];if(k+1<n){G+=S[(size_t)a*n+x[k+1]];E+=R[(size_t)a*n+x[k+1]];}}};
 auto obj=[&](ll C,double G,double E){return log(Q+G)-(double)C/(double)B-.002*E;};
 ll C;double G,E;evalO(p,C,G,E);double cur=obj(C,G,E);const double start=cur;
 mt19937 rng(seed);auto t0=chrono::steady_clock::now();auto el=[&](){return chrono::duration<double>(chrono::steady_clock::now()-t0).count();};
 vector<double> PO(n+1),SufP(n+1);
 auto rebuild=[&](){PO[0]=0;for(int k=0;k<n;k++)PO[k+1]=PO[k]+o[p[k]];SufP[n]=0;SufP[n-1]=0;for(int k=n-2;k>=0;k--)SufP[k]=SufP[k+1]+pin[p[k+1]];};
 rebuild();
 long long iters=0,acc=0,nonid=0;const double NEG=-1e9;
 vector<int> slot,ag,asg;vector<double> val,u,v,minv;vector<int> pj,way;vector<char> used,inX(n,0);
 while(el()<secs){
  iters++;int st=(rng()%4==0)?3:2;int s=min(SL,(n-1)/st);if(s<2)break;
  slot.clear();
  if(rng()%3==0){ // random gaps of 2..3
   int a=rng()%max(1,n-2*s);int g=a;while((int)slot.size()<s&&g<n){slot.push_back(g);g+=2+(rng()%2);}s=slot.size();
  }else{int span=st*(s-1)+1;int a=rng()%(n-span+1);for(int i=0;i<s;i++)slot.push_back(a+st*i);}
  if(s<2)continue;
  ag.resize(s);for(int i=0;i<s;i++){ag[i]=p[slot[i]];inX[ag[i]]=1;}
  const double alpha=1.0/(Q+G);val.assign((size_t)s*s,NEG);
  for(int j=0;j<s;j++){int g=slot[j];int lf=g>0?p[g-1]:-1,rt=g<n-1?p[g+1]:-1;const double po=PO[g],sp=SufP[g];
   for(int i=0;i<s;i++){int x=ag[i];if(g<l[x]||g>r[x])continue;
    if(m){bool bad=false;for(int w:pre[x])if(!inX[w]&&pos[w]>g){bad=true;break;}if(!bad)for(int w:suc[x])if(!inX[w]&&pos[w]<g){bad=true;break;}if(bad)continue;}
    double w=0;if(lf>=0)w+=alpha*S[(size_t)lf*n+x]-.002*R[(size_t)lf*n+x];if(rt>=0)w+=alpha*S[(size_t)x*n+rt]-.002*R[(size_t)x*n+rt];
    w-=lam*((double)pin[x]*po+(double)o[x]*sp)/(double)B;val[(size_t)i*s+j]=w;}}
  // Hungarian (min cost = -val), rows = agents, cols = slots
  u.assign(s+1,0);v.assign(s+1,0);pj.assign(s+1,0);way.assign(s+1,0);
  for(int i=1;i<=s;i++){pj[0]=i;int j0=0;minv.assign(s+1,1e18);used.assign(s+1,0);
   do{used[j0]=1;int i0=pj[j0],j1=0;double delta=1e18;for(int j=1;j<=s;j++)if(!used[j]){double c=-val[(size_t)(i0-1)*s+j-1]-u[i0]-v[j];if(c<minv[j]){minv[j]=c;way[j]=j0;}if(minv[j]<delta){delta=minv[j];j1=j;}}
    for(int j=0;j<=s;j++)if(used[j]){u[pj[j]]+=delta;v[j]-=delta;}else minv[j]-=delta;j0=j1;}while(pj[j0]!=0);
   do{int j1=way[j0];pj[j0]=pj[j1];j0=j1;}while(j0);}
  bool ident=true,feas=true;for(int j=1;j<=s;j++){int i=pj[j]-1;if(i!=j-1)ident=false;if(val[(size_t)i*s+j-1]<=NEG/2)feas=false;}
  for(int i=0;i<s;i++)inX[ag[i]]=0;
  if(ident||!feas)continue;nonid++;
  for(int j=1;j<=s;j++)p[slot[j-1]]=ag[pj[j]-1];
  bool ok=true;if(m){for(int j=0;j<s;j++)pos[p[slot[j]]]=slot[j];for(int j=0;j<s&&ok;j++){int x=p[slot[j]];for(int w:pre[x])if(pos[w]>pos[x]){ok=false;break;}if(ok)for(int w:suc[x])if(pos[w]<pos[x]){ok=false;break;}}}
  ll C2;double G2,E2;evalO(p,C2,G2,E2);double nv=obj(C2,G2,E2);
  if(ok&&C2<=B&&nv>cur+1e-12){cur=nv;C=C2;G=G2;E=E2;acc++;for(int j=0;j<s;j++)pos[p[slot[j]]]=slot[j];rebuild();}
  else{for(int j=0;j<s;j++){p[slot[j]]=ag[j];pos[ag[j]]=slot[j];}}
 }
 fprintf(stderr,"{\"iters\":%lld,\"nonident\":%lld,\"accepted\":%lld,\"start\":%.6f,\"final\":%.6f,\"gain_pct\":%.4f}\n",iters,nonid,acc,start,cur,100*(exp(cur-start)-1));
 for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');
}
