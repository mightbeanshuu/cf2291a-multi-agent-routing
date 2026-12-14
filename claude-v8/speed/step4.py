# computeD via per-step candidate deadline groups + popcount on a deadline-order placed bitset (St.pq)
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('struct St{uint64_t pl[8];','struct St{uint64_t pl[8],pq[8];')
rep('vector<int> rrv(n+1,-1);for(int j=0;j<n;j++)rrv[j]=rR[rord[j]];','vector<int> rrv(n+1,-1),posR(n);for(int j=0;j<n;j++){rrv[j]=rR[rord[j]];posR[rord[j]]=j;}')
rep('''auto computeD=[&](const St&s,int kN)->int{
int j=startJ[kN],c=0;const int nearEnd=min(n-1,kN+maxW);
for(;j<n;j++){const int rv=rrv[j];if(rv>=nearEnd)break;c+=!placed(s,rord[j]);if(rrv[j+1]!=rv){const int cap=rv-kN+1;if(c>=cap)return c>cap?-1:rv;}}
''','''// Hall check through the near deadlines: at the end g of each deadline group, cap-count = sg(g)+placed(g) with sg = rv-e-(kN-startJ[kN]) static per step;
// only groups with sg<=0 can be tight, placed(g) = placed agents among deadline-order positions [startJ[kN],e] (popcount of St.pq)
struct CG{int e,rv,sg;};vector<CG> cg;int cgK=-1;
auto computeD=[&](const St&s,int kN)->int{const int nearEnd=min(n-1,kN+maxW);
if(cgK!=kN){cgK=kN;cg.clear();const int tau=kN-startJ[kN];for(int j=startJ[kN];j<n;j++){const int rv=rrv[j];if(rv>=nearEnd)break;if(rrv[j+1]!=rv&&rv-j<=tau)cg.push_back(CG{j,rv,rv-j-tau});}}
int p=startJ[kN],pc=0;
for(const CG&g:cg){for(const int e=g.e+1;p<e;){const int b=p&63,m=min(64-b,e-p);uint64_t x=s.pq[p>>6]>>b;if(m<64)x&=(1ULL<<m)-1;pc+=__builtin_popcountll(x);p+=m;}
const int f=g.sg+pc;if(f<=0)return f<0?-1:g.rv;}
''')
rep('c.pl[t>>6]|=1ULL<<(t&63);c.h^=zh[t];','c.pl[t>>6]|=1ULL<<(t&63);c.pq[posR[t]>>6]|=1ULL<<(posR[t]&63);c.h^=zh[t];')
open(sys.argv[2],'w').write(s)
