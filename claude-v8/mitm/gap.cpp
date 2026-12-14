// gap.cpp FWD.dump BWD.dump : for prefix sizes a and gaps g, count pairs (forward state with a agents, backward state with n-a-g agents) with disjoint sets
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <cstring>
using namespace std;
typedef unsigned long long ull;
struct Dump{int n,W,bi;vector<int>sm,cnt,hp;vector<short>ha;};
Dump load(const char*p){Dump d;FILE*f=fopen(p,"rb");int hd[3];fread(hd,4,3,f);d.n=hd[0];d.W=hd[1];d.bi=hd[2];d.sm.resize(d.n);d.cnt.resize(d.n);fread(d.sm.data(),4,d.n,f);fread(d.cnt.data(),4,d.n,f);d.hp.resize((size_t)d.n*d.W);d.ha.resize((size_t)d.n*d.W);fread(d.hp.data(),4,d.hp.size(),f);fread(d.ha.data(),2,d.ha.size(),f);fclose(f);return d;}
struct M8{ull w[8];};
vector<vector<M8>> masks(const Dump&D){int n=D.n;vector<vector<M8>>m(n);for(int k=0;k<n;k++){m[k].resize(D.cnt[k]);for(int i=0;i<D.cnt[k];i++){int t=D.sm[D.ha[(size_t)k*D.W+i]];M8 x;if(k==0)memset(&x,0,sizeof x);else x=m[k-1][D.hp[(size_t)k*D.W+i]];x.w[t>>6]|=1ULL<<(t&63);m[k][i]=x;}}return m;}
int main(int c,char**v){Dump F=load(v[1]),K=load(v[2]);int n=F.n;auto mf=masks(F),mb=masks(K);
  for(int a=n/4;a<=3*n/4;a+=n/8){printf("a=%d:",a);for(int g=0;g<=60;g+=(g<12?2:6)){int kf=a-1,kb=n-a-g-1;if(kb<0)break;long long cn=0;for(auto&x:mf[kf])for(auto&y:mb[kb]){ull o=0;for(int q=0;q<8;q++)o|=x.w[q]&y.w[q];cn+=!o;}printf(" g%d:%lld",g,cn);}printf("\n");}
}
