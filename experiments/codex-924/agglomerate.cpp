// Global fragment contraction with an exact composite-Smith cost bound.
// Research prototype: accepts only instances without windows or precedence.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <numeric>
#include <random>
#include <vector>
using namespace std;using ll=long long;
double env(const char*k,double d){return getenv(k)?atof(getenv(k)):d;}
struct Block{vector<int> route;ll o=0,p=0,internal=0;};
int main(){
 int n;ll L,B;if(scanf("%d%lld%lld",&n,&L,&B)!=3)return 1;
 vector<ll>o(n),pi(n),po(n);double Q=0;ll fixed=0;
 for(int i=0;i<n;i++){double q;scanf("%lf%lld%lld%lld",&q,&o[i],&pi[i],&po[i]);Q+=q;fixed+=L*pi[i]+po[i]*o[i];}
 vector<double>S(n*n),R(n*n);for(double&v:S)scanf("%lf",&v);for(double&v:R)scanf("%lf",&v);
 int edges;scanf("%d",&edges);if(edges){fprintf(stderr,"prototype requires no precedence\n");return 3;}
 for(int i=0;i<n;i++){int l,r;scanf("%d%d",&l,&r);if(l!=1||r!=n){fprintf(stderr,"prototype requires unrestricted windows\n");return 3;}}
 double start=double(clock())/CLOCKS_PER_SEC,seconds=env("AC_SECONDS",5),lam=env("AC_LAM",1),eta=env("AC_ETA",0),noise=env("AC_NOISE",0);
 int passes=env("AC_PASSES",1),exact=min(16,(int)env("AC_EXACT",10));mt19937 rng((unsigned)env("AC_SEED",924));
 double best=-1e100,bestG=85.*(n-1),currentObj=-1e100;vector<int>answer,reference,current;
 if(const char*ref=getenv("AC_REF")){ifstream f(ref);int x;while(f>>x)reference.push_back(x-1);if((int)reference.size()!=n)return 4;}
 auto evaluate=[&](const vector<int>&a){double g=0,e=0;ll cost=fixed,t=0;for(int k=0;k<n;k++){int x=a[k];cost+=t*pi[x];t+=o[x];if(k){g+=S[a[k-1]*n+x];e+=R[a[k-1]*n+x];}}
   if(cost<=B){double v=log(Q+g)-double(cost)/B-.002*e;if(v>best){best=v;bestG=g;answer=a;}}return cost;};
 if(!reference.empty()){evaluate(reference);current=reference;currentObj=best;}
 int completed=0;long long merges=0,checks=0;
 for(int pass=0;pass<passes;pass++){
   if(pass&&double(clock())/CLOCKS_PER_SEC-start>=seconds)break;
   vector<Block>a;
   if(current.empty()){for(int x=0;x<n;x++)a.push_back(Block{{x},o[x],pi[x],0});}
   else{const auto&p=current;double cut=env("AC_CUT",.2);for(int k=0;k<n;k++){
      int x=p[k];if(k==0||double(rng())/rng.max()<cut)a.push_back(Block{});Block&b=a.back();b.internal+=b.o*pi[x];b.o+=o[x];b.p+=pi[x];b.route.push_back(x);}}
   const double alpha=1./max(1.,Q+bestG);vector<double>W(n*n);for(int i=0;i<n*n;i++)W[i]=alpha*S[i]-.002*R[i];
   while((int)a.size()>exact){
     int m=a.size();sort(a.begin(),a.end(),[](const Block&x,const Block&y){return (__int128)x.o*y.p<(__int128)y.o*x.p;});
     vector<ll>preO(m+1),preP(m+1),inc(m);for(int i=0;i<m;i++){preO[i+1]=preO[i]+a[i].o;preP[i+1]=preP[i]+a[i].p;}
     for(int i=0;i<m;i++)inc[i]=a[i].p*preO[i]+a[i].o*(preP[m]-preP[i+1]);
     vector<double>merit(m*m,-1e100),out(m,-1e100),in(m,-1e100);
     for(int i=0;i<m;i++)for(int j=i+1;j<m;j++){
       ll O=a[i].o+a[j].o,P=a[i].p+a[j].p;int lo=i,hi=j+1;
       while(lo<hi){int mid=(lo+hi)/2;if((__int128)a[mid].o*P<(__int128)O*a[mid].p)lo=mid+1;else hi=mid;}
       ll common=P*preO[lo]+O*(preP[m]-preP[lo])-a[i].o*P-O*a[j].p-inc[i]-inc[j]+a[i].o*a[j].p;
       ll dij=common+a[i].o*a[j].p,dji=common+a[j].o*a[i].p;
#ifdef AC_AUDIT
       auto F=[](ll o,ll p,ll v,ll q){return min(o*q,v*p);};
       ll check=-F(a[i].o,a[i].p,a[j].o,a[j].p);
       for(int k=0;k<m;k++)if(k!=i&&k!=j)check+=F(O,P,a[k].o,a[k].p)-F(a[i].o,a[i].p,a[k].o,a[k].p)-F(a[j].o,a[j].p,a[k].o,a[k].p);
       if(common!=check||dij<0||dji<0)abort();checks++;
#endif
       double x=W[a[i].route.back()*n+a[j].route.front()]-lam*double(dij)/B;
       double y=W[a[j].route.back()*n+a[i].route.front()]-lam*double(dji)/B;
       merit[i*m+j]=x;merit[j*m+i]=y;out[i]=max(out[i],x);in[j]=max(in[j],x);out[j]=max(out[j],y);in[i]=max(in[i],y);
     }
     int bi=-1,bj=-1;double bv=-1e100;
     for(int i=0;i<m;i++)for(int j=0;j<m;j++)if(i!=j){double v=merit[i*m+j]-eta*(out[i]+in[j]);if(noise)v+=noise*100*alpha*(double(rng())/rng.max()-.5);if(v>bv){bv=v;bi=i;bj=j;}}
     Block b;b.route=a[bi].route;b.route.insert(b.route.end(),a[bj].route.begin(),a[bj].route.end());b.o=a[bi].o+a[bj].o;b.p=a[bi].p+a[bj].p;b.internal=a[bi].internal+a[bj].internal+a[bi].o*a[bj].p;
     if(bi>bj)swap(bi,bj);a.erase(a.begin()+bj);a[bi]=std::move(b);merges++;
   }
   int m=a.size(),size=1<<m;vector<ll>mass(size);for(int mask=1;mask<size;mask++){int b=__builtin_ctz((unsigned)mask);mass[mask]=mass[mask&(mask-1)]+a[b].o;}
   vector<double>dp((size_t)size*m,-1e100);vector<signed char>prev((size_t)size*m,-1);
   for(int i=0;i<m;i++)dp[(1<<i)*m+i]=0;
   for(int mask=1;mask<size;mask++)for(int last=0;last<m;last++)if(dp[(size_t)mask*m+last]>-1e90){
     for(unsigned rem=(size-1)^mask;rem;rem&=rem-1){int x=__builtin_ctz(rem),to=(mask|(1<<x))*m+x;double v=dp[(size_t)mask*m+last]+W[a[last].route.back()*n+a[x].route.front()]-lam*double(mass[mask]*a[x].p)/B;
       if(v>dp[to]){dp[to]=v;prev[to]=last;}}
   }
   int last=0;for(int i=1;i<m;i++)if(dp[(size-1)*m+i]>dp[(size-1)*m+last])last=i;
   vector<int>blocks;int mask=size-1;while(mask){blocks.push_back(last);int next=prev[mask*m+last];mask^=1<<last;last=next;}reverse(blocks.begin(),blocks.end());
   vector<int>p;for(int b:blocks)p.insert(p.end(),a[b].route.begin(),a[b].route.end());ll cost=evaluate(p);completed++;
   if(cost<=B){double g=0,e=0;for(int k=1;k<n;k++){g+=S[p[k-1]*n+p[k]];e+=R[p[k-1]*n+p[k]];}double obj=log(Q+g)-double(cost)/B-.002*e;
      double temp=env("AC_TEMP",0)*100*alpha;
      if(obj>=currentObj|| (temp>0&&double(rng())/rng.max()<exp((obj-currentObj)/temp))){current=p;currentObj=obj;}
   }
 }
 fprintf(stderr,"{\"seconds\":%.6f,\"passes\":%d,\"merges\":%lld,\"audit_checks\":%lld}\n",double(clock())/CLOCKS_PER_SEC-start,completed,merges,checks);
 if(answer.empty())return 2;for(int i=0;i<n;i++)printf("%d%c",answer[i]+1,i+1==n?'\n':' ');
}
