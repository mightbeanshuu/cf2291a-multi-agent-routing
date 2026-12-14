# build.py MODE OUT [params]: v14s4 + assignment method, stripped of dead code to fit 65535 bytes
# MODE a1: dual(reduced-cost)-guided beam, ASR=penalty mix ; MODE a2: thread slicing start, beam skipped, annealer
import sys
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
mode,outp=sys.argv[1],sys.argv[2];P=dict(a.split('=') for a in sys.argv[3:])
src=open(R+'/releases/v14s4/submission.cpp').read()
L=src.split('\n')
def rep(a,b,cnt=1):
    global src
    assert src.count(a)>=1,a[:60];src=src.replace(a,b,cnt)
# --- strip dead code
rep(L[259]+'\n'+L[260]+'\n'+L[261]+'\n','')
rep(L[390]+'\n'+L[391]+'\n'+L[392]+'\n','')
i=[k for k,x in enumerate(L) if x.startswith('cerr<<"{\\"valid\\":')][0]
rep(L[i],'cerr<<"{\\"valid\\":"<<(valid?"true":"false")<<",\\"score\\":"<<score(bestE)<<"}\\n";')
first={'a1':'// '+P.get('NAME','v14a1')+': v14s4 + cost-aware assignment relaxation (surrogate regret c, kappa %s) solved by Hungarian; beam rounds rank links by W - %s*min(reduced cost,%s S-pts) (dual-guided beam, mask %s, potential shaping beta %s)'%(P.get('K','1'),P.get('ASR','.5'),P.get('CAP','100'),P.get('ASM','3'),P.get('PSH','0')),
       'a2':'// v14a2: v14s4 + assignment threads start (k %s b %s), no beam'%(P.get('K','1'),P.get('BAND','32'))}[mode]
L0=src.split('\n')[0];src=src.replace(L0,first,1)
# --- assignment function (agent space)
fn=r'''static std::vector<float> gARC,gU,gV;static double gASR=0,gPSH=0;static int gASM=0,fbRd=7;
static std::vector<int> asgnBuild(int n,const std::vector<long long>&o,const std::vector<long long>&pin,const std::vector<std::vector<double>>&S,const std::vector<std::vector<double>>&R,const std::vector<std::vector<int>>&out,const std::vector<std::vector<int>>&in,const std::vector<int>&l,const std::vector<int>&r,double alpha,double kap,long long B,int band,std::vector<int>&srk){
using namespace std;vector<int> so(n);iota(so.begin(),so.end(),0);sort(so.begin(),so.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});srk.assign(n,0);for(int k=0;k<n;k++)srk[so[k]]=k;
auto reg=[&](int x,int y)->double{return max(0.0,(double)pin[so[x]]*o[so[y]]-(double)o[so[x]]*pin[so[y]]);};
const int N1=n+1,WD=(n+63)>>6;vector<double> C((size_t)N1*N1,0);const double BIG=10;vector<uint64_t> rc((size_t)n*WD,0);
{vector<int> dg(n),tp;for(int i=0;i<n;i++){dg[i]=in[i].size();if(!dg[i])tp.push_back(i);}for(size_t t=0;t<tp.size();t++)for(int v:out[tp[t]])if(!--dg[v])tp.push_back(v);
for(int t=(int)tp.size()-1;t>=0;t--){int u=tp[t];for(int v:out[u]){rc[(size_t)u*WD+(v>>6)]|=1ULL<<(v&63);for(int w=0;w<WD;w++)rc[(size_t)u*WD+w]|=rc[(size_t)v*WD+w];}}}
auto rch=[&](int a,int b){return (rc[(size_t)a*WD+(b>>6)]>>(b&63))&1;};
for(int i=0;i<n;i++)for(int j=0;j<n;j++){const int a=so[i],b=so[j];double c=BIG;
if(i!=j&&abs(i-j)<=band){bool ok=!rch(b,a)&&l[b]-1<=r[a]&&l[a]+1<=r[b];if(ok&&rch(a,b)){for(int v:out[a])if(v!=b&&rch(v,b)){ok=false;break;}}
if(ok){double sc=0;if(i<j){for(int k=i+1;k<j;k++)sc+=min(reg(i,k),reg(k,j));}else{sc=reg(j,i);for(int k=j+1;k<i;k++)sc+=min(reg(j,k),reg(k,i));}c=-(alpha*S[a][b]-.002*R[a][b]-kap*sc/(double)B);}}
C[(size_t)a*N1+b]=c;}
C[(size_t)n*N1+n]=BIG;vector<double> u(N1+1,0),v(N1+1,0);vector<int> pp(N1+1,0),way(N1+1,0);
for(int i=1;i<=N1;i++){pp[0]=i;int j0=0;vector<double> mv(N1+1,1e18);vector<char> us(N1+1,0);
do{us[j0]=1;int i0=pp[j0],j1=0;double d=1e18;const double*cr=C.data()+(size_t)(i0-1)*N1;
for(int j=1;j<=N1;j++)if(!us[j]){double cu=cr[j-1]-u[i0]-v[j];if(cu<mv[j]){mv[j]=cu;way[j]=j0;}if(mv[j]<d){d=mv[j];j1=j;}}
for(int j=0;j<=N1;j++)if(us[j]){u[pp[j]]+=d;v[j]-=d;}else mv[j]-=d;j0=j1;}while(pp[j0]!=0);
do{int j1=way[j0];pp[j0]=pp[j1];j0=j1;}while(j0);}
vector<int> succ(N1);for(int j=1;j<=N1;j++)succ[pp[j]-1]=j-1;
gARC.assign((size_t)n*n,0);for(int a=0;a<n;a++)for(int b=0;b<n;b++)gARC[(size_t)a*n+b]=(float)max(0.0,C[(size_t)a*N1+b]-u[a+1]-v[b+1]);gU.assign(n,0);gV.assign(n,0);for(int a=0;a<n;a++){gU[a]=(float)u[a+1];gV[a]=(float)v[a+1];}
return succ;}
'''
rep('template<class TU> static std::vector<int> fastBeam(',fn+'template<class TU> static std::vector<int> fastBeam(')
if mode=='a1':
    rep('const bool useGood=K>0&&D2>D1;vector<uint64_t> good;',r'''const bool steer=!gARC.empty()&&((gASM>>fbRd)&1)&&(gASR>0||gPSH>0);vector<float> W0;
if(steer){W0=Wt;const float cap=(float)(%s*alpha);for(int a=0;a<n;a++){float*w=Wt.data()+(size_t)a*n;const float*rc=gARC.data()+(size_t)sm[a]*n;const float pu=(float)gPSH*gU[sm[a]];for(int b=0;b<n;b++)if(b!=a){if(gASR>0)w[b]-=(float)gASR*std::min(rc[sm[b]],cap);if(gPSH>0)w[b]+=pu+(float)gPSH*gV[sm[b]];}}}
const bool useGood=K>0&&D2>D1;vector<uint64_t> good;'''%P.get('CAP','100'))
    rep('int bi=-1;double bo=-1e300;for(int i=0;i<(int)cur.size();i++){if(cur[i].cost>I.B)continue;',
        'if(steer){for(int i=0;i<(int)cur.size();i++){int idx=i,nx=-1;double v=0;for(int k=n-1;k>=0;k--){const int t=ha[(size_t)k*W+idx];if(nx>=0)v+=W0[(size_t)t*n+nx];nx=t;idx=hp[(size_t)k*W+idx];}cur[i].val=v;}}\nint bi=-1;double bo=-1e300;for(int i=0;i<(int)cur.size();i++){if(cur[i].cost>I.B)continue;')
    rep('const double tr0=elapsed();const double sr=take(fastBeam(','fbRd=rd;const double tr0=elapsed();const double sr=take(fastBeam(')
    rep('fbHG=0;fbHM=0;\nfbSecUsed=elapsed()-fb0;','fbRd=7;fbHG=0;fbHM=0;\nfbSecUsed=elapsed()-fb0;')
    # build the assignment right before the calibration beam
    rep('double Gest=.92*100*(n-1);\n',('double Gest=.92*100*(n-1);\n{gASM=%s;gASR=getenv("ROUTE_ASR")?atof(getenv("ROUTE_ASR")):%s;gPSH=getenv("ROUTE_PSH")?atof(getenv("ROUTE_PSH")):%s;if(gASR>0||gPSH>0){vector<int> sk;asgnBuild(n,o,pin,S,R,out,in,l,r,1.0/max(1.0,Q+Gest),%s,B,n,sk);}}\n')%(P.get('ASM','3'),P.get('ASR','.5'),P.get('PSH','0'),P.get('K','1')))
else:
    blk=r'''bool asSkip=false;
if(n>22){vector<int> srk;const int d=%s;vector<int> succ=asgnBuild(n,o,pin,S,R,out,in,l,r,1.0/max(1.0,Q+.92*100*(n-1)),%s,B,%s,srk);gARC.clear();
vector<vector<int>> pcs;vector<char> seen(n+1,0);seen[n]=1;
auto cutPush=[&](const vector<int>&pa){vector<int> c2;for(size_t i=0;i<pa.size();i++){if(i&&abs(srk[pa[i]]-srk[pa[i-1]])>d){pcs.push_back(c2);c2.clear();}c2.push_back(pa[i]);}if(!c2.empty())pcs.push_back(c2);};
{vector<int> pa;for(int x=succ[n];x!=n;x=succ[x]){pa.push_back(x);seen[x]=1;}cutPush(pa);}
for(int s0=0;s0<n;s0++)if(!seen[s0]){vector<int> cy;int x=s0;while(!seen[x]){seen[x]=1;cy.push_back(x);x=succ[x];}
int bi=0,bj=-1;for(size_t i=0;i<cy.size();i++){int j=srk[cy[i]]-srk[cy[(i+1)%%cy.size()]];if(j>bj){bj=j;bi=i;}}
vector<int> pa;for(size_t i=0;i<cy.size();i++)pa.push_back(cy[(bi+1+i)%%cy.size()]);cutPush(pa);}
vector<pair<double,int>> key;vector<vector<int>> P2;
for(auto&pc:pcs){vector<int> rest=pc;while(!rest.empty()){double a=0,b=0,bs=1e300;size_t bk=1;for(size_t i=0;i<rest.size();i++){a+=o[rest[i]];b+=pin[rest[i]];if(a/b<bs-1e-12){bs=a/b;bk=i+1;}}
P2.push_back(vector<int>(rest.begin(),rest.begin()+bk));key.push_back({bs,(int)P2.size()-1});rest.erase(rest.begin(),rest.begin()+bk);}}
sort(key.begin(),key.end());vector<int> want;for(auto&kv:key)for(int x:P2[kv.second])want.push_back(x);
vector<int> res;vector<char> dn(n,0);vector<int> np(n);for(int x=0;x<n;x++)np[x]=in[x].size();
for(int t=0;t<n;t++){vector<int> cD(n+1,0);for(int x=0;x<n;x++)if(!dn[x])cD[r[x]]++;int fo=-1;{int c=0;for(int e=t;e<n-1;e++){c+=cD[e];if(c>=e-t+1){fo=e;break;}}}
int pk=-1;if(fo>=0){for(int x=0;x<n;x++)if(!dn[x]&&!np[x]&&l[x]<=t&&r[x]<=fo&&(pk<0||r[x]<r[pk]||(r[x]==r[pk]&&srk[x]<srk[pk])))pk=x;}
if(pk<0)for(int x:want)if(!dn[x]&&!np[x]&&l[x]<=t){pk=x;break;}
if(pk<0)for(int x=0;x<n;x++)if(!dn[x]&&!np[x]){pk=x;break;}
dn[pk]=1;res.push_back(pk);for(int w:out[pk])np[w]--;}
bool ok=true;for(int k=0;k<n;k++)if(k<l[res[k]]||k>r[res[k]])ok=false;
if(ok){Eval z=eval(res);p=res;cur=z;if(z.c<=B){best=p;bestE=z;found=true;asSkip=true;}}}
'''%(P.get('CUT','100000'),P.get('K','1'),P.get('BAND','32'))
    a='if(n>22&&!corrFam&&!(getenv("ROUTE_FB")'
    rep(a,blk+'if(!asSkip&&'+a[3:])
sys.path.insert(0,'/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/asgn2');from compact import compact
src=compact(src);ls=src.split('\n');src='\n'.join([ls[0]]+[x for x in ls[1:] if not x.startswith('//')])
open(outp,'w').write(src)
print(len(src.encode()),'bytes')
