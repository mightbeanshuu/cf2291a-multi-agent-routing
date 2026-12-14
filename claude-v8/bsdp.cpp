// bsdp INSTANCE SOLUTION K [LAM] [ROUNDS] : Balas-Simonetti DP polish.
// Exact optimum (of the linearised objective) over all orders where each agent moves < K positions
// relative to the reference order (displacement-bounded neighbourhood), respecting windows/precedence.
// Objective per step: alpha*S - .002*R - LAM*(pin*(L0+Oprefix)+pout*o)/B, alpha = 1/(Q+G_ref).
#include <bits/stdc++.h>
#include <fstream>
#include <chrono>
#include <cmath>
using namespace std;typedef long long ll;
int n;ll L0,B;vector<ll>o,pi,po;double Q;vector<double>S,R;vector<vector<int>>outE,inE;vector<int>l,r;
struct Ev{ll c;double g,e;bool ok;};
Ev eval(const vector<int>&p){Ev z{0,0,0,true};ll T=L0;vector<int>pos(n);for(int k=0;k<n;k++)pos[p[k]]=k;
 for(int k=0;k<n;k++){int u=p[k];z.c+=pi[u]*T+po[u]*o[u];T+=o[u];if(k){z.g+=S[(size_t)p[k-1]*n+u];z.e+=R[(size_t)p[k-1]*n+u];}if(k<l[u]||k>r[u])z.ok=false;for(int v:outE[u])if(pos[v]<=k)z.ok=false;}
 if(z.c>B)z.ok=false;return z;}
double score(const Ev&z){return z.ok?100*(Q+z.g)/(Q+100.0*(n-1))*exp(-(double)z.c/B-.002*z.e):0;}
// one DP pass; returns improved order (or ref)
vector<int> bs(const vector<int>&ref,int K,double LAM,double alpha){
 const int H=K-1,NM=1<<H,NL=2*K+1;const size_t per=(size_t)NM*NL;
 vector<double> val((size_t)(n+1)*per,-1e300);vector<int> par((size_t)(n+1)*per,-1);
 vector<int> idx(n);for(int j=0;j<n;j++)idx[ref[j]]=j;
 vector<ll> prefO(n+1,0);for(int j=0;j<n;j++)prefO[j+1]=prefO[j]+o[ref[j]];
 auto id=[&](int base,int M,int lo){return (size_t)base*per+(size_t)M*NL+lo;};
 val[id(0,0,2*K)]=0; // none
 for(int i=0;i<n;i++){
  for(int base=max(0,i-H);base<=i&&base<n;base++){int need=i-base;
   for(int M=0;M<NM;M++){if(__builtin_popcount(M)!=need)continue;
    // M bits must reference indices < n
    if(M&&base+(32-__builtin_clz(M))>=n+0)if(base+(31-__builtin_clz(M))+1>=n)continue;
    ll Op=prefO[base];for(int t=1;t<K;t++)if(M>>(t-1)&1)Op+=o[ref[base+t]];
    for(int lo=0;lo<NL;lo++){double cv=val[id(base,M,lo)];if(cv<-1e299)continue;
     int last=lo==2*K?-1:ref[base+lo-K];
     for(int t=0;t<K;t++){int j=base+t;if(j>=n)break;if(t>0&&(M>>(t-1)&1))continue;int u=ref[j];
      if(i<l[u]||i>r[u])continue;bool ok=true;
      for(int v:inE[u]){int jv=idx[v];if(jv<base)continue;if(jv==base||jv>=base+K||!(M>>(jv-base-1)&1)){ok=false;break;}}
      if(!ok)continue;
      for(int v:outE[u]){int jv=idx[v];if(jv>base&&jv<base+K&&(M>>(jv-base-1)&1)){ok=false;break;}if(jv<base){ok=false;break;}}
      if(!ok)continue;
      double g=-LAM*(double(pi[u])*double(L0+Op)+double(po[u])*double(o[u]))/double(B);
      if(last>=0)g+=alpha*S[(size_t)last*n+u]-.002*R[(size_t)last*n+u];
      int nb,nM,nlo;if(t==0){int c=0;while(c<H&&(M>>c&1))c++;nb=base+1+c;nM=M>>(c+1);nlo=K-(1+c);}else{nb=base;nM=M|1<<(t-1);nlo=K+t;}
      size_t ni=id(nb,nM,nlo);if(cv+g>val[ni]){val[ni]=cv+g;par[ni]=(int)id(base,M,lo);}
     }}}}}
 // final: base==n, M==0
 double bv=-1e300;size_t bi=0;for(int lo=0;lo<NL;lo++){size_t s=id(n,0,lo);if(val[s]>bv){bv=val[s];bi=s;}}
 if(bv<-1e299)return ref;
 vector<int> out;size_t s=bi;while(par[s]>=0){int base=s/per,lo=s%NL;out.push_back(ref[base+lo-K]);s=par[s];}
 reverse(out.begin(),out.end());if((int)out.size()!=n)return ref;return out;}
int main(int argc,char**argv){
 ifstream in(argv[1]),so(argv[2]);int K=atoi(argv[3]);double LAM=argc>4?atof(argv[4]):1.0;int rounds=argc>5?atoi(argv[5]):6;
 in>>n>>L0>>B;o.resize(n);pi.resize(n);po.resize(n);Q=0;for(int i=0;i<n;i++){double q;in>>q>>o[i]>>pi[i]>>po[i];Q+=q;}
 S.resize((size_t)n*n);R.resize((size_t)n*n);for(auto&x:S)in>>x;for(auto&x:R)in>>x;int m;in>>m;outE.assign(n,{});inE.assign(n,{});
 for(int k=0;k<m;k++){int u,v;in>>u>>v;u--;v--;outE[u].push_back(v);inE[v].push_back(u);}l.resize(n);r.resize(n);for(int i=0;i<n;i++){in>>l[i]>>r[i];l[i]--;r[i]--;}
 vector<int>p(n);for(auto&x:p){so>>x;x--;}
 Ev z=eval(p);double base=score(z),cur=base;auto t0=chrono::steady_clock::now();
 for(int it=0;it<rounds;it++){double alpha=1.0/(Q+z.g);bool imp=false;
  for(double lam:{LAM,LAM*1.5,LAM*0.7}){vector<int> q=bs(p,K,lam,alpha);Ev zq=eval(q);double sq=score(zq);if(sq>cur+1e-12){p=q;z=zq;cur=sq;imp=true;break;}}
  if(!imp){/* shift reference: try reversed? no; stop */break;}}
 double sec=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
 fprintf(stderr,"K=%d base %.4f -> %.4f (%+.3f%%) %.2fs\n",K,base,cur,100*(cur/base-1),sec);
 for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');}
