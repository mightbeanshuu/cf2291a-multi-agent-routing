// Beam over complete fragment sets, joining any two fragments at each layer.
// Exact composite-Smith token-cost lower bound; research on unconstrained cases only.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <numeric>
#include <unordered_set>
#include <vector>
using namespace std;using ll=long long;using ull=unsigned long long;
double env(const char*k,double d){return getenv(k)?atof(getenv(k)):d;}
ull mix(ull x){x^=x>>30;x*=0xbf58476d1ce4e5b9ULL;x^=x>>27;x*=0x94d049bb133111ebULL;return x^(x>>31);}
struct Frag{int h,t;ll o,p;};
struct State{vector<Frag>f;unsigned short next[512];ll cost;double val;ull hash;};
struct Candidate{double rank;ll dc;ull hash;int parent,a,b;};
int main(){
 int n;ll L,B;if(scanf("%d%lld%lld",&n,&L,&B)!=3)return 1;
 vector<ll>o(n),pi(n),po(n);double Q=0;ll fixed=0;
 for(int i=0;i<n;i++){double q;scanf("%lf%lld%lld%lld",&q,&o[i],&pi[i],&po[i]);Q+=q;fixed+=L*pi[i]+po[i]*o[i];}
 vector<double>S(n*n),R(n*n);for(double&v:S)scanf("%lf",&v);for(double&v:R)scanf("%lf",&v);
 int edges;scanf("%d",&edges);if(edges)return 3;for(int i=0;i<n;i++){int l,r;scanf("%d%d",&l,&r);if(l!=1||r!=n)return 3;}
 double start=double(clock())/CLOCKS_PER_SEC,lam=env("CB_LAM",1),ht=env("CB_HT",.5),hg=env("CB_HG",0);
 int width=env("CB_WIDTH",8),cap=16*width;double alpha=1./(Q+env("CB_G",85)*(n-1));
 vector<double>W(n*n);for(int i=0;i<n*n;i++)W[i]=alpha*S[i]-.002*R[i];
 auto ordered=[](const Frag&a,const Frag&b){return (__int128)a.o*b.p<(__int128)b.o*a.p;};
 State init;init.cost=fixed;init.val=0;init.hash=0;for(int x=0;x<n;x++){init.f.push_back(Frag{x,x,o[x],pi[x]});init.next[x]=65535;}
 sort(init.f.begin(),init.f.end(),ordered);ll tok=0;for(auto&a:init.f){init.cost+=tok*a.p;tok+=a.o;}
 vector<State>cur;cur.push_back(std::move(init));long long proposals=0;
 auto lessRank=[](const Candidate&a,const Candidate&b){return a.rank>b.rank;};
 for(int m=n;m>1;m--){
   vector<Candidate>pool;pool.reserve(cap);double threshold=-1e100;
   for(int parent=0;parent<(int)cur.size();parent++){
     State&st=cur[parent];sort(st.f.begin(),st.f.end(),ordered);const auto&a=st.f;
     vector<ll>preO(m+1),preP(m+1),inc(m),dc(m*m);for(int i=0;i<m;i++){preO[i+1]=preO[i]+a[i].o;preP[i+1]=preP[i]+a[i].p;}
     for(int i=0;i<m;i++)inc[i]=a[i].p*preO[i]+a[i].o*(preP[m]-preP[i+1]);
     vector<double>out(m,0),in(m,0),out2(m,0),in2(m,0),outLoss(m,0),inLoss(m,0);vector<int>ot(m,-1),it(m,-1);
     auto record=[&](int i,int j,ll delta){dc[i*m+j]=delta;double v=W[a[i].t*n+a[j].h]-hg*double(delta)/B;
       if(v>out[i]){out2[i]=out[i];out[i]=v;ot[i]=j;}else out2[i]=max(out2[i],v);
       if(v>in[j]){in2[j]=in[j];in[j]=v;it[j]=i;}else in2[j]=max(in2[j],v);};
     for(int i=0;i<m;i++)for(int j=i+1;j<m;j++){
       ll O=a[i].o+a[j].o,P=a[i].p+a[j].p;int lo=i,hi=j+1;
       while(lo<hi){int mid=(lo+hi)/2;if((__int128)a[mid].o*P<(__int128)O*a[mid].p)lo=mid+1;else hi=mid;}
       ll common=P*preO[lo]+O*(preP[m]-preP[lo])-a[i].o*P-O*a[j].p-inc[i]-inc[j]+a[i].o*a[j].p;
       record(i,j,common+a[i].o*a[j].p);record(j,i,common+a[j].o*a[i].p);
     }
     double H=0;for(int i=0;i<m;i++){H+=out[i]+in[i];if(ot[i]>=0)outLoss[ot[i]]+=out[i]-out2[i];if(it[i]>=0)inLoss[it[i]]+=in[i]-in2[i];}
     double base=st.val-lam*double(st.cost)/B;
     for(int i=0;i<m;i++)for(int j=0;j<m;j++)if(i!=j&&st.cost+dc[i*m+j]<=B){
       double h=H-out[i]-in[j]-outLoss[j]-inLoss[i];
       if(ot[i]==j)h+=out[i]-out2[i];if(it[j]==i)h+=in[j]-in2[j];
       if(ot[j]==i)h-=out[j]-out2[j];if(it[i]==j)h-=in[i]-in2[i];
       double rank=base+W[a[i].t*n+a[j].h]-lam*double(dc[i*m+j])/B+ht*h;proposals++;
       if(rank<=threshold)continue;Candidate c{rank,dc[i*m+j],st.hash^mix(1+(ull)a[i].t*n+a[j].h),parent,i,j};
       if((int)pool.size()==cap){pop_heap(pool.begin(),pool.end(),lessRank);pool.back()=c;push_heap(pool.begin(),pool.end(),lessRank);}else{pool.push_back(c);push_heap(pool.begin(),pool.end(),lessRank);}
       if((int)pool.size()==cap)threshold=pool.front().rank;
     }
   }
   sort(pool.begin(),pool.end(),lessRank);unordered_set<ull>seen;vector<State>next;next.reserve(width);
   for(const auto&c:pool){if(!seen.insert(c.hash).second)continue;State s=cur[c.parent];const Frag a=s.f[c.a],b=s.f[c.b];s.next[a.t]=b.h;s.val+=W[a.t*n+b.h];s.cost+=c.dc;s.hash=c.hash;
     int i=min(c.a,c.b),j=max(c.a,c.b);s.f[i]=Frag{a.h,b.t,a.o+b.o,a.p+b.p};s.f.erase(s.f.begin()+j);next.push_back(std::move(s));if((int)next.size()==width)break;}
   if(next.empty())return 2;cur.swap(next);
 }
 vector<int>answer;double best=-1e100;
 for(const State&s:cur){vector<int>p;int x=s.f[0].h;while(x!=65535&&p.size()<(size_t)n){p.push_back(x);x=s.next[x];}if((int)p.size()!=n||x!=65535)abort();
   double g=0,e=0;ll cost=fixed,tok=0;for(int k=0;k<n;k++){int u=p[k];cost+=tok*pi[u];tok+=o[u];if(k){g+=S[p[k-1]*n+u];e+=R[p[k-1]*n+u];}}if(cost!=s.cost)abort();
   double v=log(Q+g)-double(cost)/B-.002*e;if(v>best){best=v;answer=p;}}
 fprintf(stderr,"{\"seconds\":%.6f,\"proposals\":%lld,\"width\":%d}\n",double(clock())/CLOCKS_PER_SEC-start,proposals,width);
 for(int i=0;i<n;i++)printf("%d%c",answer[i]+1,i+1==n?'\n':' ');
}
