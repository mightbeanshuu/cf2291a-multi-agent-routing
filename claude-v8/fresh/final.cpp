// Fresh solver for CF 2291A: Balas-Simonetti style DP neighbourhood (iterated).
// Cost structure = 1||sum w_j C_j (weights pin, processing O); gain = adjacency (TSP-like).
// The DP over "smallest unplaced index + subset of next K-1 + last city" searches
// all permutations of the base order in which i precedes j whenever j >= i+K, exactly
// (cost/prefix sums are known from the state).
#include <bits/stdc++.h>
// configuration: environment overrides (local experiments) else built-in defaults (judge)
static const char* CFG(const char* k){
    const char* v=getenv(k); if(v) return v;
    if(getenv("FMANUAL")) return nullptr;
    static const char* defs[][2]={{"FBEAM","auto"},{"FGAM","6"},{"FC","20"},{"FD","8"},{"FREP","5"},{"FDAMP","0.5"},{"FLS","3"},{"FK","10"},{"FPOP","1"},{"FX","3"},{"FBF","0.85"}};
    for(auto& p:defs) if(!strcmp(p[0],k)) return p[1];
    return nullptr;
}
using namespace std;
typedef long long ll;

static char *buf; static size_t blen, bpos;
static inline void skipws(){ while(bpos<blen && (buf[bpos]==' '||buf[bpos]=='\n'||buf[bpos]=='\r'||buf[bpos]=='\t')) bpos++; }
static ll readInt(){ skipws(); ll v=0; while(bpos<blen && buf[bpos]>='0'&&buf[bpos]<='9'){ v=v*10+(buf[bpos]-'0'); bpos++;} return v; }
static double readD(){ skipws(); ll ip=0; while(bpos<blen && buf[bpos]>='0'&&buf[bpos]<='9'){ ip=ip*10+(buf[bpos]-'0'); bpos++;}
    double r=ip; if(bpos<blen && buf[bpos]=='.'){ bpos++; double f=0.1; while(bpos<blen && buf[bpos]>='0'&&buf[bpos]<='9'){ r+=(buf[bpos]-'0')*f; f*=0.1; bpos++;} } return r; }

int n; ll L0, Bud; vector<double> Qv; vector<ll> O, pin_, pout_;
vector<float> S, R; // n*n
vector<vector<int>> preds, succs; vector<int> lo, hi; // 0-indexed positions [lo,hi]
double Qsum;
chrono::steady_clock::time_point T0;
double elapsed(){ return chrono::duration<double>(chrono::steady_clock::now()-T0).count(); }

struct Eval { bool ok; ll cost; double G, E, score, obj; };
Eval evaluate(const vector<int>& ord){
    Eval e; e.ok=true; ll ctx=L0, c=0; double G=0,E=0;
    for(int k=0;k<n;k++){ int a=ord[k]; c+=pin_[a]*ctx+pout_[a]*O[a]; ctx+=O[a];
        if(k<lo[a]||k>hi[a]) e.ok=false;
        if(k+1<n){ G+=S[(size_t)a*n+ord[k+1]]; E+=R[(size_t)a*n+ord[k+1]]; } }
    vector<int> pos(n); for(int k=0;k<n;k++) pos[ord[k]]=k;
    for(int v=0;v<n;v++) for(int u:preds[v]) if(pos[u]>=pos[v]) e.ok=false;
    if(c>Bud) e.ok=false;
    e.cost=c; e.G=G; e.E=E;
    double U=Qsum+100.0*(n-1);
    double qual = U==0?1.0:(Qsum+G)/U;
    e.score=100.0*qual*exp(-(double)c/Bud)*exp(-0.002*E);
    e.obj = e.score;
    return e;
}

// ---------------- DP neighbourhood -----------------
struct DP {
    int K, H, NS, NL; // H=K-1 subset bits, NL=2K offsets (-K..K-1)
    vector<double> val; // (K+1) * NS * NL ring
    vector<int8_t> back; // (n+1) * NS * NL
    vector<double> W; // n*n combined weight lam*S - 0.002R
    void init(int k){ K=k; H=K-1; NS=1<<H; NL=2*K; val.assign((size_t)(K+1)*NS*NL, -1e300); back.assign((size_t)(n+1)*NS*NL, 0); }
    // returns new order (permutation of base) maximizing lam*G - 0.002E - mu*C/B
    // noise: optional per-pair noise not used here.
    double run(const vector<int>& b, double mu, vector<int>& out, int segL=0, int segR=-1){
        // segment restriction: only cities with base index in [segL,segR] may move (others fixed) -- not used yet
        const double NEG=-1e299;
        vector<ll> prefO(n+1,0); for(int i=0;i<n;i++) prefO[i+1]=prefO[i]+O[b[i]];
        vector<int> posb(n); for(int i=0;i<n;i++) posb[b[i]]=i;
        size_t LS=(size_t)NS*NL;
        auto V=[&](int a)->double*{ return &val[(size_t)(a%(K+1))*LS]; };
        for(int s=0;s<=K;s++) fill(V(s), V(s)+LS, NEG);
        // start state (a=0,X=0,off=-1) meaning no last
        V(0)[0*NL + (-1+K)] = 0;
        vector<ll> sumX(NS); vector<int> req(K), bad(K), lastc(NL);
        double invB = mu/(double)Bud;
        double bestFinal=NEG; int bestOff=0;
        for(int a=0;a<n;a++){
            double* cur=V(a);
            // subset output sums
            int lim = min(H, n-1-a); // number of usable bits
            sumX[0]=0; for(int X=1;X<(1<<lim);X++){ int lb=__builtin_ctz(X); sumX[X]=sumX[X&(X-1)]+O[b[a+1+lb]]; }
            // requirements for placing a+i
            for(int i=0;i<=lim;i++){ req[i]=0; bad[i]=0; int j=b[a+i];
                for(int u:preds[j]){ int pu=posb[u]; if(pu<a) continue; if(pu==a){ bad[i]=1; continue;} int d=pu-a; if(d>=i){ bad[i]=1; continue;} req[i]|=1<<(d-1);} }
            for(int li=0;li<NL;li++){ int c=a+li-K; lastc[li]= (c>=0&&c<n)? b[c] : -1; }
            int8_t* bk = &back[(size_t)a*LS];
            for(int X=0;X<(1<<lim);X++){
                int p = a + __builtin_popcount(X);
                ll pre = L0 + prefO[a] + sumX[X];
                double* row=cur+(size_t)X*NL;
                int t = __builtin_ctz(~X); // trailing ones
                for(int li=0;li<NL;li++){
                    double v=row[li]; if(v<=NEG) continue;
                    int lc=lastc[li];
                    const double* Wl = lc>=0 ? &W[(size_t)lc*n] : nullptr;
                    // place a (i=0)
                    for(int i=0;i<=lim;i++){
                        if(i>0 && (X>>(i-1)&1)) continue;
                        if(bad[i] || (req[i]&~X)) continue;
                        int j=b[a+i]; if(p<lo[j]||p>hi[j]) continue;
                        double nv = v - invB*(double)(pin_[j]*pre) + (Wl? Wl[j]:0.0);
                        if(i>0){
                            int nX=X|(1<<(i-1)); int nl=i+K;
                            double& d=cur[(size_t)nX*NL+nl];
                            if(nv>d){ d=nv; bk[(size_t)nX*NL+nl]=(int8_t)li; }
                        } else {
                            int na=a+1+t; int nX=X>>(t+1); int nl=-(t+1)+K;
                            if(na>=n){ if(nv>bestFinal){ bestFinal=nv; bestOff=nl; back[(size_t)n*LS + nl]=(int8_t)li; } }
                            else {
                                double& d=V(na)[(size_t)nX*NL+nl];
                                if(nv>d){ d=nv; back[(size_t)na*LS+(size_t)nX*NL+nl]=(int8_t)li; }
                            }
                        }
                    }
                }
            }
            fill(cur, cur+LS, NEG); // slot reused for a+K+1
        }
        if(bestFinal<=NEG) return NEG;
        // backtrack
        out.assign(n,-1); int a=n, X=0, li=bestOff; int k=n-1;
        while(k>=0){
            int off=li-K; int8_t pl=back[(size_t)a*LS+(size_t)X*NL+li];
            if(off>0){ out[k]=b[a+off]; X&=~(1<<(off-1)); }
            else { int ao=a+off; int t=-off-1; out[k]=b[ao]; X=((X<<(t+1))|((1<<t)-1)); a=ao; }
            li=pl; k--;
        }
        return bestFinal;
    }
    void setW(double lam){ W.resize((size_t)n*n); for(size_t i=0;i<(size_t)n*n;i++) W[i]=lam*S[i]-0.002*R[i]; }
};

void reverseInstance(){ // involution: reversed order problem
    swap(O,pin_);
    for(int i=0;i<n;i++) for(int j=i+1;j<n;j++){ swap(S[(size_t)i*n+j],S[(size_t)j*n+i]); swap(R[(size_t)i*n+j],R[(size_t)j*n+i]); }
    swap(preds,succs);
    for(int i=0;i<n;i++){ int l=n-1-hi[i], h=n-1-lo[i]; lo[i]=l; hi[i]=h; }
}
// ---------------- Beam search over prefixes -----------------
// State: f = smallest unplaced Smith rank, A = placed ranks >= f (sorted), last agent.
// Objective accumulated exactly: lam*S - 0.002R per edge, minus inversion penalty/B (cost = SmithCost + sum inversions).
struct BeamParams { int W=2000; int C=10; int D=3; int AMAX=48; double lam; double mu=1.0; };
vector<int> rankOf, byRank; vector<double> POr, PPr; // prefix sums by rank (O, pin)
double smithCostAll;
void prepRank(){
    byRank.resize(n); iota(byRank.begin(),byRank.end(),0);
    sort(byRank.begin(),byRank.end(),[&](int a,int b){ __int128 x=(__int128)O[a]*pin_[b], y=(__int128)O[b]*pin_[a]; if(x!=y) return x<y; return a<b; });
    rankOf.resize(n); for(int r=0;r<n;r++) rankOf[byRank[r]]=r;
    POr.assign(n+1,0); PPr.assign(n+1,0);
    for(int r=0;r<n;r++){ POr[r+1]=POr[r]+O[byRank[r]]; PPr[r+1]=PPr[r]+pin_[byRank[r]]; }
    long double c=0; ll ctx=L0; for(int r=0;r<n;r++){ int a=byRank[r]; c+=(long double)pin_[a]*ctx+(long double)pout_[a]*O[a]; ctx+=O[a]; }
    smithCostAll=(double)c;
}

#define KMAX 120
struct BState { double val; double gpen; int last; int ns, nh; int par; uint64_t h; double sO, sP; uint16_t St[KMAX+2]; uint16_t Ah[KMAX+2]; };
double gamOverride=-1; vector<int> forcedAt, winList; double beta=0; int maxAhead=100000, maxBehind=100000; vector<int> incPos; double rho=0; vector<double> piv;
vector<int> beamSearch(const BeamParams& bp, const vector<double>& Wm, const vector<vector<int>>& cand, const vector<int>& tl_, const vector<int>& th_){
    int W=bp.W; int KM=min(bp.AMAX,KMAX);
    vector<uint64_t> zob(n); mt19937_64 zr(777); for(auto& z:zob) z=zr();
    vector<vector<int>> dueAt(n); for(int i=0;i<n;i++) if(th_[i]>=0 && th_[i]<n) dueAt[th_[i]].push_back(i);
    vector<BState> cur, nxt; cur.reserve(W); nxt.reserve(W);
    BState s0; s0.val=0; s0.gpen=0; s0.last=-1; s0.ns=0; s0.nh=0; s0.par=-1; s0.h=0; s0.sO=0; s0.sP=0; cur.push_back(s0);
    vector<vector<pair<int,int>>> hist(n);
    struct Ch { double val; double key; double gpen; int par; int x; uint64_t h; };
    double gam= gamOverride>=0? gamOverride : (CFG("FGAM")?atof(CFG("FGAM")):0.0); double Obar=POr[n]/n;
    vector<Ch> ch; ch.reserve((size_t)W*(bp.C+bp.D+8));
    double invB=bp.mu/(double)Bud; double gk=gam*Obar*invB;
    vector<int> cx; cx.reserve(128);
    unordered_set<uint64_t> seen; seen.reserve(W*4);
    vector<int> ref; uint64_t refH=0; bool refAlive=true;
    if(CFG("FREF")){ FILE* f=fopen(CFG("FREF"),"r"); ref.resize(n); for(int i=0;i<n;i++){ if(fscanf(f,"%d",&ref[i])!=1) break; ref[i]--; } fclose(f); }
    for(int p=0;p<n;p++){
        ch.clear();
        for(int si=0;si<(int)cur.size();si++){
            const BState& s=cur[si];
            auto placed=[&](int a)->bool{ int r=rankOf[a]; if(r<p){ for(int k=0;k<s.ns;k++) if(s.St[k]==r) return false; return true; } for(int k=0;k<s.nh;k++) if(s.Ah[k]==r) return true; return false; };
            cx.clear();
            if(!forcedAt.empty()){
                if(forcedAt[p]>=0) cx.push_back(forcedAt[p]); else for(int x:winList) if(!placed(x)) cx.push_back(x);
            } else {
            if(s.last>=0){ int got=0; for(int x:cand[s.last]){ if(got>=bp.C) break; if(!placed(x)){ cx.push_back(x); got++; } } }
            else { for(int x:cand[n]) { cx.push_back(x); if((int)cx.size()>=bp.C) break; } }
            // lowest unplaced ranks: stragglers then ranks >= p not in Ah
            { int got=0; for(int k=0;k<s.ns && got<bp.D;k++){ cx.push_back(byRank[s.St[k]]); got++; }
              int k=0; for(int r=p;r<n && got<bp.D;r++){ while(k<s.nh && s.Ah[k]<r) k++; if(k<s.nh && s.Ah[k]==r) continue; cx.push_back(byRank[r]); got++; } }
            }
            int tightD=INT_MAX; bool dead=false;
            { int cnt=0; for(int d=p; d<min(n,p+24); d++){ for(int a:dueAt[d]) if(!placed(a)){ cnt++; if(forcedAt.empty()) cx.push_back(a);} if(cnt>d-p+1){ dead=true; break;} if(cnt==d-p+1 && tightD==INT_MAX) tightD=d; } }
            if(dead) continue;
            for(int x:cx){
                if(lo[x]>p||hi[x]<p) continue;
                if(th_[x]>tightD) continue;
                bool ok=true; for(int u:preds[x]) if(!placed(u)){ ok=false; break; } if(!ok) continue;
                int rx=rankOf[x];
                if(rx>p+maxAhead) continue;
                if(s.ns>0 && p-s.St[0]>maxBehind && rx!=s.St[0]) continue;
                double so, sp;
                if(rx>=p){ so=s.sO+POr[rx]-POr[p]; sp=s.sP+PPr[rx]-PPr[p]; for(int k=0;k<s.nh && s.Ah[k]<rx;k++){ int a=byRank[s.Ah[k]]; so-=O[a]; sp-=pin_[a]; } }
                else { so=0; sp=0; for(int k=0;k<s.ns && s.St[k]<rx;k++){ int a=byRank[s.St[k]]; so+=O[a]; sp+=pin_[a]; } }
                double pen = (double)O[x]*sp - (double)pin_[x]*so;
                double nv = s.val - invB*pen + (s.last>=0? Wm[(size_t)s.last*n+x] : 0.0) - (piv.empty()?0.0:piv[x]);
                double nsP = s.sP + (rx<p ? -(double)pin_[x] : 0.0) + ((rx!=p && !(s.nh>0&&s.Ah[0]==p)) ? (double)pin_[byRank[p]] : 0.0);
                double look=0; if(beta>0){ for(int y:cand[x]){ if(y==x||placed(y)) continue; look=Wm[(size_t)x*n+y]; break; } }
                double ng = -beta*look + s.gpen + (incPos.empty()?0.0: rho*fabs((double)(p-incPos[x])));
                ch.push_back({nv, nv - gk*nsP - ng, ng + beta*look, si, x, s.h ^ zob[x] ^ ((uint64_t)(x+1)*0x9E3779B97F4A7C15ULL)});
            }
        }
        if(ch.empty()){ if(CFG("FDBG")) fprintf(stderr,"beam dead at %d\n",p); return {}; }
        size_t keep=min(ch.size(), (size_t)W*(CFG("FPER")?20:3));
        if(ch.size()>keep) nth_element(ch.begin(),ch.begin()+keep,ch.end(),[](const Ch& a,const Ch& b){ return a.key>b.key; });
        ch.resize(keep);
        sort(ch.begin(),ch.end(),[](const Ch& a,const Ch& b){ return a.key>b.key; });
        seen.clear(); nxt.clear();
        static vector<int> perLast; perLast.assign(n,0); int kPer=CFG("FPER")?atoi(CFG("FPER")):1000000;
        if(!ref.empty() && CFG("FKEEP")){ uint64_t rh=refH^zob[ref[p]]; uint64_t key=rh ^ ((uint64_t)(ref[p]+1)*0x9E3779B97F4A7C15ULL); int ri=-1; double bk=ch.front().key; int rank=0;
            for(int i=0;i<(int)ch.size();i++) if(ch[i].h==key && cur[ch[i].par].last==(p?ref[p-1]:-1)){ ri=i; break; }
            if(ri<0){ for(int i=0;i<(int)ch.size();i++) if(ch[i].h==key){ ri=i; break; } }
            if(ri>=0){ rank=ri; if(p%10==0||p<12) fprintf(stderr,"d %d refrank %d diff %.6f\n",p,rank,ch[ri].key-bk); Ch c=ch[ri]; ch.erase(ch.begin()+ri); ch.insert(ch.begin(),c); }
            else fprintf(stderr,"d %d ref child missing\n",p); }
        for(auto& c:ch){
            if((int)nxt.size()>=W) break;
            if(perLast[c.x]>=kPer) continue;
            if(!seen.insert(c.h).second) continue;
            perLast[c.x]++;
            const BState& s=cur[c.par];
            BState t; t.val=c.val; t.gpen=c.gpen; t.last=c.x; t.par=c.par; t.h=c.h ^ ((uint64_t)(c.x+1)*0x9E3779B97F4A7C15ULL);
            int rx=rankOf[c.x]; t.sO=s.sO; t.sP=s.sP; t.ns=0; t.nh=0;
            if(rx<p){ for(int k=0;k<s.ns;k++) if(s.St[k]!=rx) t.St[t.ns++]=s.St[k]; t.sO-=O[c.x]; t.sP-=pin_[c.x]; for(int k=0;k<s.nh;k++) t.Ah[t.nh++]=s.Ah[k]; }
            else { for(int k=0;k<s.ns;k++) t.St[t.ns++]=s.St[k]; bool ins=false; for(int k=0;k<s.nh;k++){ if(!ins && s.Ah[k]>rx){ t.Ah[t.nh++]=rx; ins=true;} t.Ah[t.nh++]=s.Ah[k]; } if(!ins) t.Ah[t.nh++]=rx; }
            // advance boundary rank p
            if(t.nh>0 && t.Ah[0]==p){ for(int k=1;k<t.nh;k++) t.Ah[k-1]=t.Ah[k]; t.nh--; }
            else if(p<n){ if(t.ns>=KM) continue; t.St[t.ns++]=p; int a=byRank[p]; t.sO+=O[a]; t.sP+=pin_[a]; }
            if(t.nh>KM) continue;
            hist[p].push_back({c.par, c.x});
            nxt.push_back(t);
        }
        if(nxt.empty()){ if(CFG("FDBG")) fprintf(stderr,"beam dead2 at %d\n",p); return {}; }
        if(!ref.empty() && refAlive){ refH^=zob[ref[p]]; uint64_t key=refH ^ ((uint64_t)(ref[p]+1)*0x9E3779B97F4A7C15ULL);
            bool inCh=false; double rk=0; for(auto& c:ch) if(c.h==key){ inCh=true; rk=c.key; break; }
            if(!seen.count(key) || true){ bool kept=false; for(int i=0;i<(int)nxt.size();i++) if(nxt[i].last==ref[p] && nxt[i].h==refH){ kept=true; break; }
                if(!kept){ refAlive=false; fprintf(stderr,"ref dropped at depth %d (inCh %d refkey %.6f best %.6f cutoff %.6f)\n",p,(int)inCh,rk,ch.front().key,ch[min(ch.size()-1,(size_t)W-1)].key); } } }
        swap(cur,nxt);
    }
    int bi=0; for(int i=1;i<(int)cur.size();i++) if(cur[i].val>cur[bi].val) bi=i;
    vector<int> ord(n); int idx=bi;
    for(int p=n-1;p>=0;p--){ ord[p]=hist[p][idx].second; idx=hist[p][idx].first; }
    return ord;
}

// Hungarian (min-cost assignment, e-maxx) on (n+1)x(n+1): node n = dummy (start/end). Returns reduced max-weights.
// Input Wm (n*n, maximise). Output Wr[u*n+v] = Wm - pu[u] - pv[v] (<= 0, approx). Also returns potentials.
void apDuals(const vector<double>& Wm, vector<double>& pu, vector<double>& pv){
    int N=n+1; const double INF=1e18;
    auto cost=[&](int i,int j)->double{ if(i==j) return 1e9; if(i==n||j==n) return 0.0; return -Wm[(size_t)i*n+j]; };
    vector<double> u(N+1,0), v(N+1,0), minv(N+1); vector<int> p(N+1,0), way(N+1,0); vector<char> used(N+1);
    for(int i=1;i<=N;i++){
        p[0]=i; int j0=0; fill(minv.begin(),minv.end(),INF); fill(used.begin(),used.end(),0);
        do{ used[j0]=1; int i0=p[j0], j1=0; double delta=INF;
            for(int j=1;j<=N;j++) if(!used[j]){ double cur=cost(i0-1,j-1)-u[i0]-v[j]; if(cur<minv[j]){ minv[j]=cur; way[j]=j0; } if(minv[j]<delta){ delta=minv[j]; j1=j; } }
            for(int j=0;j<=N;j++) if(used[j]){ u[p[j]]+=delta; v[j]-=delta; } else minv[j]-=delta;
            j0=j1; } while(p[j0]!=0);
        do{ int j1=way[j0]; p[j0]=p[j1]; j0=j1; } while(j0);
    }
    // min form: cost(i,j) >= u_i + v_j. max form: Wm <= -u_i - v_j
    pu.assign(n,0); pv.assign(n,0); for(int i=0;i<n;i++){ pu[i]=-u[i+1]; pv[i]=-v[i+1]; }
}

// ---------------- Or-opt local search (block exchange), exact O(1) deltas -----------------
struct LS {
    vector<int> ord, pos; vector<double> PO, PP; // prefix sums along ord
    double G, E; ll cost; // current
    void build(){ pos.assign(n,0); for(int k=0;k<n;k++) pos[ord[k]]=k; PO.assign(n+1,0); PP.assign(n+1,0);
        for(int k=0;k<n;k++){ PO[k+1]=PO[k]+O[ord[k]]; PP[k+1]=PP[k]+pin_[ord[k]]; } }
    void init(const vector<int>& o){ ord=o; build(); Eval e=evaluate(ord); G=e.G; E=e.E; cost=e.cost; }
    inline double sS(int a,int b){ return (a<0||b<0)?0.0:(double)S[(size_t)a*n+b]; }
    inline double sR(int a,int b){ return (a<0||b<0)?0.0:(double)R[(size_t)a*n+b]; }
    inline int at(int k){ return (k<0||k>=n)?-1:ord[k]; }
    // swap adjacent blocks [i..j] and [j+1..k]; returns delta log-score; outputs dG dE dC
    inline double evalSwap(int i,int j,int k,double& dG,double& dE,double& dC){
        double OA=PO[j+1]-PO[i], PA=PP[j+1]-PP[i], OB=PO[k+1]-PO[j+1], PB=PP[k+1]-PP[j+1];
        dC = OB*PA - OA*PB;
        int p=at(i-1), a0=ord[i], a1=ord[j], b0=ord[j+1], b1=ord[k], q=at(k+1);
        dG = -sS(p,a0)-sS(a1,b0)-sS(b1,q) + sS(p,b0)+sS(b1,a0)+sS(a1,q);
        dE = -sR(p,a0)-sR(a1,b0)-sR(b1,q) + sR(p,b0)+sR(b1,a0)+sR(a1,q);
        return log((Qsum+G+dG)/(Qsum+G)) - dC/(double)Bud - 0.002*dE;
    }
    void applySwap(int i,int j,int k){ // [i..j][j+1..k] -> [j+1..k][i..j]
        rotate(ord.begin()+i, ord.begin()+j+1, ord.begin()+k+1);
        for(int t=i;t<=k;t++){ pos[ord[t]]=t; PO[t+1]=PO[t]+O[ord[t]]; PP[t+1]=PP[t]+pin_[ord[t]]; }
    }
    // one pass of first-improvement over all segments of length 1..Lmax; returns #improvements
    int pass(int Lmax, mt19937_64& rng, double eps=1e-12){
        int imp=0;
        vector<int> starts(n); iota(starts.begin(),starts.end(),0); shuffle(starts.begin(),starts.end(),rng);
        for(int i:starts){
            for(int len=1; len<=Lmax; len++){
                int j=i+len-1; if(j>=n) break;
                // A=[i..j] window slack
                int minHi=INT_MAX, minLo=INT_MAX; // A can move right by <= minHi, left by <= minLo
                for(int t=i;t<=j;t++){ minHi=min(minHi, hi[ord[t]]-t); minLo=min(minLo, t-lo[ord[t]]); }
                double best=eps; int bk=-1, bdir=0; double bdG=0,bdE=0,bdC=0;
                // move right: B=[j+1..k]
                { int mB=INT_MAX; for(int k=j+1;k<n;k++){ int b=ord[k]; if(k-j>minHi) break;
                    bool bad=false; for(int u:preds[b]) if(pos[u]>=i && pos[u]<=j){ bad=true; break; } if(bad) break;
                    mB=min(mB, k-lo[b]); if(mB<len) break;
                    double dG,dE,dC; double d=evalSwap(i,j,k,dG,dE,dC);
                    if(d>best && cost+dC<=Bud){ best=d; bk=k; bdir=1; bdG=dG; bdE=dE; bdC=dC; } } }
                // move left: B=[h..i-1]
                { int mB=INT_MAX; for(int h=i-1;h>=0;h--){ int b=ord[h]; if(i-h>minLo) break;
                    bool bad=false; for(int v:succs[b]) if(pos[v]>=i && pos[v]<=j){ bad=true; break; } if(bad) break;
                    mB=min(mB, hi[b]-h); if(mB<len) break;
                    double dG,dE,dC; double d=evalSwap(h,i-1,j,dG,dE,dC);
                    if(d>best && cost+dC<=Bud){ best=d; bk=h; bdir=-1; bdG=dG; bdE=dE; bdC=dC; } } }
                if(bk>=0){
                    if(bdir==1) applySwap(i,j,bk); else applySwap(bk,i-1,j);
                    G+=bdG; E+=bdE; cost+=(ll)llround(bdC); imp++;
                    break;
                }
            }
        }
        return imp;
    }
};
// Full or-3opt: swap adjacent blocks [i..j],[j+1..k] of any lengths. Best move per i, first-improvement over i.
int ls3pass(LS& st, mt19937_64& rng, int maxSpan){
    int imp=0;
    vector<int> starts(n); iota(starts.begin(),starts.end(),0); shuffle(starts.begin(),starts.end(),rng);
    const vector<int>& o=st.ord;
    for(int i:starts){
        double best=1e-12; int bj=-1,bk=-1; double bdG=0,bdE=0,bdC=0;
        int minHiA=INT_MAX; bool precA=false;
        for(int j=i;j<n-1 && j-i<maxSpan;j++){
            minHiA=min(minHiA, hi[o[j]]-j);
            int la=j-i+1;
            int minLoB=INT_MAX;
            for(int k=j+1;k<n && k-i<maxSpan;k++){
                int b=o[k]; int lb=k-j;
                if(lb>minHiA) break;
                bool bad=false; for(int u:preds[b]) if(st.pos[u]>=i && st.pos[u]<=j){ bad=true; break; } if(bad) break;
                minLoB=min(minLoB, k-lo[b]); if(minLoB<la) break;
                double dG,dE,dC; double d=st.evalSwap(i,j,k,dG,dE,dC);
                if(d>best && st.cost+dC<=Bud){ best=d; bj=j; bk=k; bdG=dG; bdE=dE; bdC=dC; }
            }
        }
        (void)precA;
        if(bj>=0){ st.applySwap(i,bj,bk); st.G+=bdG; st.E+=bdE; st.cost+=(ll)llround(bdC); imp++; }
    }
    return imp;
}
// Exchange two non-adjacent segments A=[i..i+la), C=[k..k+lc): A B C -> C B A
bool exFeasible(LS& st,int i,int la,int k,int lc){
    const vector<int>& o=st.ord; int lb=k-(i+la);
    // new order positions
    for(int t=0;t<lc;t++){ int a=o[k+t]; int np=i+t; if(np<lo[a]||np>hi[a]) return false; }
    for(int t=0;t<lb;t++){ int a=o[i+la+t]; int np=i+lc+t; if(np<lo[a]||np>hi[a]) return false; }
    for(int t=0;t<la;t++){ int a=o[i+t]; int np=i+lc+lb+t; if(np<lo[a]||np>hi[a]) return false; }
    // precedence: elements of A must not precede (by constraint) anything in B or C; B must not precede anything in C
    int e=k+lc-1;
    for(int t=i;t<i+la;t++) for(int v:succs[o[t]]) if(st.pos[v]>=i+la && st.pos[v]<=e) return false;
    for(int t=i+la;t<k;t++) for(int v:succs[o[t]]) if(st.pos[v]>=k && st.pos[v]<=e) return false;
    return true;
}
int exPass(LS& st, mt19937_64& rng, int Lmax){
    int imp=0; const vector<int>& o=st.ord;
    vector<int> starts(n); iota(starts.begin(),starts.end(),0); shuffle(starts.begin(),starts.end(),rng);
    for(int i:starts){
        double best=1e-12; int bla=0,bk=-1,blc=0; double bdG=0,bdE=0,bdC=0;
        for(int la=1;la<=Lmax && i+la<n;la++){
            double OA=st.PO[i+la]-st.PO[i], PA=st.PP[i+la]-st.PP[i];
            int p=st.at(i-1), a0=o[i], a1=o[i+la-1];
            for(int k=i+la+1;k<n;k++){
                int b0=o[i+la], b1=o[k-1];
                double OB=st.PO[k]-st.PO[i+la], PB=st.PP[k]-st.PP[i+la];
                for(int lc=1;lc<=Lmax && k+lc<=n;lc++){
                    double OC=st.PO[k+lc]-st.PO[k], PC=st.PP[k+lc]-st.PP[k];
                    int c0=o[k], c1=o[k+lc-1], q=st.at(k+lc);
                    double dC=(OB*PA-OA*PB)+(OC*PA-OA*PC)+(OC*PB-OB*PC);
                    double dG=-st.sS(p,a0)-st.sS(a1,b0)-st.sS(b1,c0)-st.sS(c1,q)+st.sS(p,c0)+st.sS(c1,b0)+st.sS(b1,a0)+st.sS(a1,q);
                    double dE=-st.sR(p,a0)-st.sR(a1,b0)-st.sR(b1,c0)-st.sR(c1,q)+st.sR(p,c0)+st.sR(c1,b0)+st.sR(b1,a0)+st.sR(a1,q);
                    double d=log((Qsum+st.G+dG)/(Qsum+st.G)) - dC/(double)Bud - 0.002*dE;
                    if(d>best && st.cost+dC<=Bud && exFeasible(st,i,la,k,lc)){ best=d; bla=la; bk=k; blc=lc; bdG=dG; bdE=dE; bdC=dC; }
                }
            }
        }
        if(bk>=0){
            int la=bla, lc=blc, k=bk; vector<int> A(o.begin()+i,o.begin()+i+la), B(o.begin()+i+la,o.begin()+k), C(o.begin()+k,o.begin()+k+lc);
            int q=i; for(int x:C) st.ord[q++]=x; for(int x:B) st.ord[q++]=x; for(int x:A) st.ord[q++]=x;
            for(int t=i;t<k+lc;t++){ st.pos[st.ord[t]]=t; st.PO[t+1]=st.PO[t]+O[st.ord[t]]; st.PP[t+1]=st.PP[t]+pin_[st.ord[t]]; }
            st.G+=bdG; st.E+=bdE; st.cost+=(ll)llround(bdC); imp++;
        }
    }
    return imp;
}

// ---------------- Simulated annealing on block-exchange moves (exact O(1) deltas) -----------------
struct SA {
    LS st; vector<vector<int>> cin_, cout_; // candidate predecessors / successors
    bool hasWin=false, hasPrec=false; int candPct=70, maxA=3, maxB=6;
    void prep(double lam, int K){
        cin_.assign(n,{}); cout_.assign(n,{});
        vector<double> Wm((size_t)n*n); for(size_t i=0;i<(size_t)n*n;i++) Wm[i]=lam*S[i]-0.002*R[i];
        for(int u=0;u<n;u++){ vector<int> v; for(int x=0;x<n;x++) if(x!=u) v.push_back(x); int k=min((int)v.size(),K);
            partial_sort(v.begin(),v.begin()+k,v.end(),[&](int a,int b){return Wm[(size_t)u*n+a]>Wm[(size_t)u*n+b];}); v.resize(k); cout_[u]=v;
            vector<int> w2; for(int x=0;x<n;x++) if(x!=u) w2.push_back(x);
            partial_sort(w2.begin(),w2.begin()+k,w2.end(),[&](int a,int b){return Wm[(size_t)a*n+u]>Wm[(size_t)b*n+u];}); w2.resize(k); cin_[u]=w2; }
        for(int i=0;i<n;i++) if(lo[i]>0||hi[i]<n-1) hasWin=true;
        for(int i=0;i<n;i++) if(!preds[i].empty()) hasPrec=true;
    }
    // feasibility of swapping [i..j] with [j+1..k]
    bool feasible(int i,int j,int k){
        const vector<int>& o=st.ord; int la=j-i+1, lb=k-j;
        if(hasWin){ for(int t=i;t<=j;t++) if(t+lb>hi[o[t]]) return false; for(int t=j+1;t<=k;t++) if(t-la<lo[o[t]]) return false; }
        if(hasPrec){ if(la<=lb){ for(int t=i;t<=j;t++) for(int v:succs[o[t]]) if(st.pos[v]>j && st.pos[v]<=k) return false; }
                     else { for(int t=j+1;t<=k;t++) for(int u:preds[o[t]]) if(st.pos[u]>=i && st.pos[u]<=j) return false; } }
        return true;
    }
    void run(double tlEnd, double T0_, double T1_, mt19937_64& rng, vector<int>& bestOrd, double& bestScore){
        auto rnd=[&](int m){ return (int)(rng()%m); };
        uniform_real_distribution<double> U01(0,1);
        double tStart=elapsed(); long long it=0, nev=0, nacc=0, nimp=0; double T=T0_;
        double curLog = log(Qsum+st.G) - (double)st.cost/Bud - 0.002*st.E;
        double bestLog=curLog;
        while(true){
            if((it&255)==0){ double t=elapsed(); if(t>tlEnd) break; double fr=(t-tStart)/(tlEnd-tStart); T=T0_*pow(T1_/T0_,fr); }
            it++;
            int mt=rnd(100); if(mt<candPct) mt=mt*70/max(1,candPct); else mt=70;
            int i,j,k; // swap blocks [i..j],[j+1..k]
            int len=1+rnd(3);
            if(mt<70){
                // move segment starting at s (len) to after predecessor candidate u of ord[s]
                int s=rnd(n); int e=s+len-1; if(e>=n) continue;
                int u; if(mt<35){ u=cin_[st.ord[s]][rnd((int)cin_[0].size())]; int pu=st.pos[u]; if(pu>=s-1 && pu<=e) continue;
                    if(pu>e){ i=s; j=e; k=pu; } else { i=pu+1; j=s-1; k=e; } }
                else { u=cout_[st.ord[e]][rnd((int)cout_[0].size())]; int pu=st.pos[u]; if(pu>=s && pu<=e+1) continue;
                    // insert segment before u
                    if(pu>e){ i=s; j=e; k=pu-1; } else { i=pu; j=s-1; k=e; } }
            } else {
                // local block swap
                i=rnd(n); int la=1+rnd(maxA), lb=1+rnd(maxB); j=i+la-1; k=j+lb; if(k>=n) continue;
            }
            if(i>j||j>=k) continue;
            double dG,dE,dC; double d=st.evalSwap(i,j,k,dG,dE,dC); nev++;
            if(st.cost+dC>Bud) continue;
            if(d<0 && U01(rng)>=exp(d/T)) continue;
            if(!feasible(i,j,k)) continue;
            nacc++; if(d>0) nimp++; st.applySwap(i,j,k); st.G+=dG; st.E+=dE; st.cost+=(ll)llround(dC); curLog+=d;
            if(curLog>bestLog+1e-12){ bestLog=curLog; bestOrd=st.ord; }
        }
        Eval e=evaluate(bestOrd); bestScore=e.ok?e.score:-1;
        if(CFG("FDBG")) fprintf(stderr,"SA its %lld ev %lld acc %lld imp %lld best %.5f cur %.5f curLog %.6f true %.6f G %.1f/%.1f\n",it,nev,nacc,nimp,bestScore,evaluate(st.ord).score,curLog,log(Qsum+evaluate(st.ord).G)-(double)evaluate(st.ord).cost/Bud-0.002*evaluate(st.ord).E, st.G, evaluate(st.ord).G);
    }
};

// ---------------- Ruin & recreate (string removal + greedy best insertion), SA acceptance -----------------
struct RR {
    vector<vector<int>> nb; // neighbour lists (by combined weight, both directions)
    bool hasWin=false;
    vector<double> Wm;
    double lam;
    void prep(double lam_, int K){
        lam=lam_; Wm.resize((size_t)n*n); for(size_t i=0;i<(size_t)n*n;i++) Wm[i]=lam*S[i]-0.002*R[i];
        nb.assign(n,{});
        for(int u=0;u<n;u++){ vector<pair<double,int>> v; for(int x=0;x<n;x++) if(x!=u) v.push_back({-max(Wm[(size_t)u*n+x],Wm[(size_t)x*n+u]),x}); sort(v.begin(),v.end()); for(int k=0;k<K&&k<(int)v.size();k++) nb[u].push_back(v[k].second); }
        for(int i=0;i<n;i++) if(lo[i]>0||hi[i]<n-1) hasWin=true;
    }
    // objective in log form for a full order
    static double logObj(const Eval& e){ return log(max(1e-9,Qsum+e.G)) - (double)e.cost/Bud - 0.002*e.E; }
    // insert removed agents into seq greedily. returns false if impossible.
    bool recreate(vector<int>& seq, vector<int>& rem, mt19937_64& rng, double lamCur, double blink){
        // order removed: random
        shuffle(rem.begin(),rem.end(),rng);
        int total=n;
        vector<double> PO, PP; vector<int> pos(n,-1);
        for(int idx=0; idx<(int)rem.size(); idx++){
            int x=rem[idx]; int m=seq.size();
            PO.assign(m+1,0); PP.assign(m+1,0); for(int k=0;k<m;k++){ PO[k+1]=PO[k]+O[seq[k]]; PP[k+1]=PP[k]+pin_[seq[k]]; pos[seq[k]]=k; }
            int left=(int)rem.size()-idx-1; // still to insert after x
            int kl=0, kh=m; // insertion index range (insert before seq[k])
            for(int u:preds[x]) if(pos[u]>=0) kl=max(kl,pos[u]+1);
            for(int v:succs[x]) if(pos[v]>=0) kh=min(kh,pos[v]);
            double best=-1e300; int bk=-1;
            double invB=1.0/Bud;
            for(int k=kl;k<=kh;k++){
                if(hasWin){ if(k+left<lo[x]) continue; if(k>hi[x]) break; }
                if(blink>0 && (rng()%1000)<blink*1000) continue;
                int p=k>0?seq[k-1]:-1, q=k<m?seq[k]:-1;
                double dc = (double)pin_[x]*PO[k] + (double)O[x]*(PP[m]-PP[k]);
                double dw = (p>=0?Wm[(size_t)p*n+x]:0) + (q>=0?Wm[(size_t)x*n+q]:0) - ((p>=0&&q>=0)?Wm[(size_t)p*n+q]:0);
                double v = dw - dc*invB;
                if(v>best){ best=v; bk=k; }
            }
            if(bk<0) return false;
            seq.insert(seq.begin()+bk, x);
            for(auto& z:pos) z=-1;
        }
        (void)total; (void)lamCur;
        return true;
    }
    void run(vector<int>& cur, double tlEnd, double T0_, double T1_, int maxRem, mt19937_64& rng, vector<int>& bestOrd, double& bestScore){
        Eval ce=evaluate(cur); double cl=logObj(ce); double bl=cl; bestOrd=cur; bestScore=ce.score;
        double tStart=elapsed(); double T=T0_; long long it=0, acc=0, impc=0;
        vector<int> seq, rem; vector<char> isRem(n);
        while(true){
            double t=elapsed(); if(t>tlEnd) break; double fr=(t-tStart)/(tlEnd-tStart); T=T0_*pow(T1_/T0_,fr);
            it++;
            // ruin: strings around seed and its neighbours
            fill(isRem.begin(),isRem.end(),0); rem.clear();
            int target=2+rng()%(maxRem-1);
            int seed=rng()%n;
            vector<int> pos(n); for(int k=0;k<n;k++) pos[cur[k]]=k;
            int nbi=0; int c=seed;
            while((int)rem.size()<target){
                int L=1+rng()%min(6,target-(int)rem.size());
                int st=pos[c]-(int)(rng()%L); if(st<0) st=0; if(st+L>n) st=n-L;
                for(int k=st;k<st+L;k++) if(!isRem[cur[k]]){ isRem[cur[k]]=1; rem.push_back(cur[k]); }
                if(nbi>=(int)nb[seed].size()) break;
                c=nb[seed][nbi++]; if(rng()%2) nbi++;
            }
            seq.clear(); for(int k=0;k<n;k++) if(!isRem[cur[k]]) seq.push_back(cur[k]);
            if(!recreate(seq,rem,rng,0,0.0)) continue;
            Eval e=evaluate(seq); if(!e.ok) continue;
            double nl=logObj(e);
            if(nl>=cl || exp((nl-cl)/T) > (double)(rng()%1000000)/1e6){ cur=seq; cl=nl; acc++; if(nl>bl+1e-12){ bl=nl; bestOrd=seq; bestScore=e.score; impc++; } }
        }
        if(CFG("FDBG")) fprintf(stderr,"RR its %lld acc %lld imp %lld best %.5f\n",it,acc,impc,bestScore);
    }
};

// ---------------- Segment DP (Balas-Simonetti neighbourhood on b[L..R)) -----------------
struct DPS {
    int K, H, NS, NL;
    vector<double> val; vector<int8_t> back; const double* W=nullptr; // W: n*n weights (lam*S-0.002R)
    vector<ll> sumX; vector<int> posInSeg;
    void init(int k){ K=k; H=K-1; NS=1<<H; NL=2*K; val.assign((size_t)(K+1)*NS*NL, -1e300); back.assign((size_t)(n+1)*NS*NL, 0); sumX.assign(NS,0); posInSeg.assign(n,-1); }
    // optimise order of b[L..R) in place-in-copy; returns improvement in linearised objective (>=0), writes out (full order)
    double runSeg(const vector<int>& b, int L, int R, double mu, vector<int>& out){
        const double NEG=-1e299;
        int m=R-L; if(m<=1){ out=b; return 0; }
        ll P0=L0; for(int k=0;k<L;k++) P0+=O[b[k]];
        int prevC = L>0? b[L-1] : -1, nextC = R<n? b[R] : -1;
        for(int i=0;i<m;i++) posInSeg[b[L+i]]=i;
        vector<ll> prefO(m+1,0); for(int i=0;i<m;i++) prefO[i+1]=prefO[i]+O[b[L+i]];
        size_t LS=(size_t)NS*NL;
        auto V=[&](int a)->double*{ return &val[(size_t)(a%(K+1))*LS]; };
        for(int s=0;s<=K;s++) fill(V(s), V(s)+LS, NEG);
        V(0)[(-1+K)] = 0;
        int req[32], bad[32], lastc[64];
        double invB = mu/(double)Bud;
        double bestFinal=NEG; int bestOff=0;
        // current objective of identity order (for improvement measure)
        double curVal=0; { ll pre=P0; int last=prevC; for(int i=0;i<m;i++){ int j=b[L+i]; curVal += -invB*(double)(pin_[j]*pre) + (last>=0? W[(size_t)last*n+j]:0.0); pre+=O[j]; last=j; } if(nextC>=0) curVal+=W[(size_t)last*n+nextC]; }
        for(int a=0;a<m;a++){
            double* cur=V(a);
            int lim=min(H, m-1-a);
            sumX[0]=0; for(int X=1;X<(1<<lim);X++){ int lb=__builtin_ctz(X); sumX[X]=sumX[X&(X-1)]+O[b[L+a+1+lb]]; }
            for(int i=0;i<=lim;i++){ req[i]=0; bad[i]=0; int j=b[L+a+i];
                for(int u:preds[j]){ int pu=posInSeg[u]; if(pu<0||pu<a) continue; if(pu==a){ bad[i]=1; continue;} int d=pu-a; if(d>=i){ bad[i]=1; continue;} req[i]|=1<<(d-1);} }
            for(int li=0;li<NL;li++){ int c=a+li-K; lastc[li]= (c>=0&&c<m)? b[L+c] : (c==-1? prevC : -2); }
            int8_t* bk=&back[(size_t)a*LS];
            for(int X=0;X<(1<<lim);X++){
                int p=L+a+__builtin_popcount(X);
                ll pre=P0+prefO[a]+sumX[X];
                double* row=cur+(size_t)X*NL;
                int t=__builtin_ctz(~X);
                for(int li=0;li<NL;li++){
                    double v=row[li]; if(v<=NEG) continue;
                    int lc=lastc[li];
                    const double* Wl = lc>=0 ? &W[(size_t)lc*n] : nullptr;
                    for(int i=0;i<=lim;i++){
                        if(i>0 && (X>>(i-1)&1)) continue;
                        if(bad[i] || (req[i]&~X)) continue;
                        int j=b[L+a+i]; if(p<lo[j]||p>hi[j]) continue;
                        double nv = v - invB*(double)(pin_[j]*pre) + (Wl? Wl[j]:0.0);
                        if(i>0){ int nX=X|(1<<(i-1)); int nl=i+K; double& d=cur[(size_t)nX*NL+nl]; if(nv>d){ d=nv; bk[(size_t)nX*NL+nl]=(int8_t)li; } }
                        else { int na=a+1+t; int nX=X>>(t+1); int nl=-(t+1)+K;
                            if(na>=m){ double fv=nv+(nextC>=0? W[(size_t)j*n+nextC]:0.0); if(fv>bestFinal){ bestFinal=fv; bestOff=nl; back[(size_t)m*LS+nl]=(int8_t)li; } }
                            else { double& d=V(na)[(size_t)nX*NL+nl]; if(nv>d){ d=nv; back[(size_t)na*LS+(size_t)nX*NL+nl]=(int8_t)li; } } }
                    }
                }
            }
            fill(cur,cur+LS,NEG);
        }
        for(int i=0;i<m;i++) posInSeg[b[L+i]]=-1;
        out=b;
        if(bestFinal<=NEG) return 0;
        if(bestFinal<=curVal+1e-12) return 0;
        int a=m, X=0, li=bestOff; int k=m-1;
        while(k>=0){ int off=li-K; int8_t pl=back[(size_t)a*LS+(size_t)X*NL+li];
            if(off>0){ out[L+k]=b[L+a+off]; X&=~(1<<(off-1)); }
            else { int ao=a+off; int tt=-off-1; out[L+k]=b[L+ao]; X=((X<<(tt+1))|((1<<tt)-1)); a=ao; }
            li=pl; k--; }
        return bestFinal-curVal;
    }
};

// ---------------- Iterated dynasearch: kick a window, re-optimise it by segment DP -----------------
struct ILSD {
    DPS dp; vector<double> Wm; double lam=0;
    void setLam(double l){ lam=l; Wm.resize((size_t)n*n); for(size_t i=0;i<(size_t)n*n;i++) Wm[i]=lam*S[i]-0.002*R[i]; dp.W=Wm.data(); }
    static double logObj(const Eval& e){ return log(max(1e-9,Qsum+e.G)) - (double)e.cost/Bud - 0.002*e.E; }
    // full DP descent
    void descend(vector<int>& cur, Eval& ce, double tlEnd){
        while(elapsed()<tlEnd){ vector<int> nw; double imp=dp.runSeg(cur,0,n,1.0,nw); if(imp<=1e-12) break; Eval ne=evaluate(nw); if(!ne.ok || logObj(ne)<=logObj(ce)+1e-13) break; cur=nw; ce=ne; setLam(1.0/max(1.0,Qsum+ce.G)); }
    }
    void run(vector<int>& cur, double tlEnd, int segLen, int kickMax, double T0_, double T1_, mt19937_64& rng){
        Eval ce=evaluate(cur); double cl=logObj(ce); vector<int> best=cur; double bl=cl; Eval be=ce;
        long long it=0, acc=0, imp=0; double tS=elapsed(); double T=T0_;
        vector<int> cand, out;
        while(true){
            if((it&15)==0){ double t=elapsed(); if(t>tlEnd) break; double fr=(t-tS)/(tlEnd-tS); T=T0_*pow(T1_/T0_,fr); }
            it++;
            int m=min(n,segLen); int L=(n>m)? rng()%(n-m+1) : 0; int R=L+m;
            cand=cur;
            int kt=rng()%3;
            if(kt==0){ // block swap
                int la=1+rng()%kickMax, lb=1+rng()%kickMax; if(la+lb>m) continue; int i=L+rng()%(m-la-lb+1); rotate(cand.begin()+i, cand.begin()+i+la, cand.begin()+i+la+lb);
            } else if(kt==1){ // move one element far
                int i=L+rng()%m, j=L+rng()%m; if(i==j) continue; int x=cand[i]; cand.erase(cand.begin()+i); cand.insert(cand.begin()+j,x);
            } else { // double bridge (3 blocks)
                int la=1+rng()%kickMax, lb=1+rng()%kickMax, lc=1+rng()%kickMax; if(la+lb+lc>m) continue; int i=L+rng()%(m-la-lb-lc+1);
                // A B C -> C B A
                vector<int> A(cand.begin()+i,cand.begin()+i+la), B(cand.begin()+i+la,cand.begin()+i+la+lb), C(cand.begin()+i+la+lb,cand.begin()+i+la+lb+lc);
                int q=i; for(int x:C) cand[q++]=x; for(int x:B) cand[q++]=x; for(int x:A) cand[q++]=x;
            }
            // precedence repair check: skip if kick broke precedence inside window (DP needs topological base)
            dp.runSeg(cand,L,R,1.0,out);
            Eval ne=evaluate(out); if(!ne.ok) continue;
            double nl=logObj(ne);
            if(nl>=cl-1e-13 || (T>0 && exp((nl-cl)/T) > (double)(rng()%1000000)/1e6)){
                if(nl>cl+1e-13) imp++;
                cur=out; ce=ne; cl=nl; acc++;
                if(nl>bl+1e-13){ bl=nl; best=out; be=ne; }
            }
            if((it&255)==0) setLam(1.0/max(1.0,Qsum+ce.G));
        }
        cur=best;
        if(CFG("FDBG")) fprintf(stderr,"ILSD its %lld acc %lld imp %lld best %.5f\n",it,acc,imp,be.score);
    }
};

// ---------------- Chain-level DP: BS neighbourhood over a sequence of chains (composite jobs) -----------------
struct DPC {
    int K, H, NS, NL;
    vector<double> val; vector<int8_t> back; const double* W=nullptr;
    vector<double> sumX; vector<int> lenX;
    void init(int k, int maxItems){ K=k; H=K-1; NS=1<<H; NL=2*K; val.assign((size_t)(K+1)*NS*NL,-1e300); back.assign((size_t)(maxItems+1)*NS*NL,0); sumX.assign(NS,0); lenX.assign(NS,0); }
    // ord: full order; cuts: chain boundaries (item t = ord[st[t]..st[t+1]) ). Returns improvement and new order.
    double run(const vector<int>& ord, const vector<int>& st, double mu, vector<int>& out){
        const double NEG=-1e299;
        int m=(int)st.size()-1;
        vector<double> iO(m), iP(m); vector<int> iF(m), iL(m), iLen(m), iLo(m), iHi(m);
        vector<int> itemOf(n);
        for(int t=0;t<m;t++){ double so=0, sp=0; int lo_=INT_MIN, hi_=INT_MAX; for(int k=st[t];k<st[t+1];k++){ int a=ord[k]; so+=O[a]; sp+=pin_[a]; itemOf[a]=t; lo_=max(lo_, lo[a]-(k-st[t])); hi_=min(hi_, hi[a]-(k-st[t])); }
            iO[t]=so; iP[t]=sp; iF[t]=ord[st[t]]; iL[t]=ord[st[t+1]-1]; iLen[t]=st[t+1]-st[t]; iLo[t]=lo_; iHi[t]=hi_; }
        vector<vector<int>> ipred(m);
        for(int t=0;t<m;t++){ for(int k=st[t];k<st[t+1];k++) for(int u:preds[ord[k]]){ int it=itemOf[u]; if(it!=t && find(ipred[t].begin(),ipred[t].end(),it)==ipred[t].end()) ipred[t].push_back(it); } }
        vector<double> prefO(m+1,0); vector<int> prefLen(m+1,0); for(int t=0;t<m;t++){ prefO[t+1]=prefO[t]+iO[t]; prefLen[t+1]=prefLen[t]+iLen[t]; }
        size_t LS=(size_t)NS*NL;
        auto V=[&](int a)->double*{ return &val[(size_t)(a%(K+1))*LS]; };
        for(int s=0;s<=K;s++) fill(V(s),V(s)+LS,NEG);
        V(0)[(-1+K)]=0;
        int req[32], bad[32], lastc[64];
        double invB=mu/(double)Bud;
        double bestFinal=NEG; int bestOff=0;
        double curVal=0; { double pre=L0; int last=-1; for(int t=0;t<m;t++){ curVal+= -invB*iP[t]*pre + (last>=0? W[(size_t)last*n+iF[t]]:0.0); pre+=iO[t]; last=iL[t]; } }
        for(int a=0;a<m;a++){
            double* cur=V(a);
            int lim=min(H,m-1-a);
            sumX[0]=0; lenX[0]=0; for(int X=1;X<(1<<lim);X++){ int lb=__builtin_ctz(X); sumX[X]=sumX[X&(X-1)]+iO[a+1+lb]; lenX[X]=lenX[X&(X-1)]+iLen[a+1+lb]; }
            for(int i=0;i<=lim;i++){ req[i]=0; bad[i]=0; int j=a+i; for(int pu:ipred[j]){ if(pu<a) continue; if(pu==a){ bad[i]=1; continue;} int d=pu-a; if(d>=i){ bad[i]=1; continue;} req[i]|=1<<(d-1);} }
            for(int li=0;li<NL;li++){ int c=a+li-K; lastc[li]=(c>=0&&c<m)? iL[c] : -1; }
            int8_t* bk=&back[(size_t)a*LS];
            for(int X=0;X<(1<<lim);X++){
                int p=prefLen[a]+lenX[X];
                double pre=L0+prefO[a]+sumX[X];
                double* row=cur+(size_t)X*NL;
                int t=__builtin_ctz(~X);
                for(int li=0;li<NL;li++){
                    double v=row[li]; if(v<=NEG) continue;
                    int lc=lastc[li]; const double* Wl= lc>=0? &W[(size_t)lc*n] : nullptr;
                    for(int i=0;i<=lim;i++){
                        if(i>0 && (X>>(i-1)&1)) continue;
                        if(bad[i] || (req[i]&~X)) continue;
                        int j=a+i; if(p<iLo[j]||p>iHi[j]) continue;
                        double nv=v - invB*iP[j]*pre + (Wl? Wl[iF[j]]:0.0);
                        if(i>0){ int nX=X|(1<<(i-1)); int nl=i+K; double& d=cur[(size_t)nX*NL+nl]; if(nv>d){ d=nv; bk[(size_t)nX*NL+nl]=(int8_t)li; } }
                        else { int na=a+1+t; int nX=X>>(t+1); int nl=-(t+1)+K;
                            if(na>=m){ if(nv>bestFinal){ bestFinal=nv; bestOff=nl; back[(size_t)m*LS+nl]=(int8_t)li; } }
                            else { double& d=V(na)[(size_t)nX*NL+nl]; if(nv>d){ d=nv; back[(size_t)na*LS+(size_t)nX*NL+nl]=(int8_t)li; } } }
                    }
                }
            }
            fill(cur,cur+LS,NEG);
        }
        out=ord;
        if(bestFinal<=NEG || bestFinal<=curVal+1e-12) return 0;
        vector<int> seq(m); int a=m, X=0, li=bestOff; int k=m-1;
        while(k>=0){ int off=li-K; int8_t pl=back[(size_t)a*LS+(size_t)X*NL+li];
            if(off>0){ seq[k]=a+off; X&=~(1<<(off-1)); } else { int ao=a+off; int tt=-off-1; seq[k]=ao; X=((X<<(tt+1))|((1<<tt)-1)); a=ao; }
            li=pl; k--; }
        int q=0; for(int t:seq) for(int kk=st[t];kk<st[t+1];kk++) out[q++]=ord[kk];
        return bestFinal-curVal;
    }
};
// ILS over random chain decompositions
void chainILS(vector<int>& cur, double tlEnd, int K, double cutP, mt19937_64& rng){
    DPC dc; dc.init(K,n);
    vector<double> Wm((size_t)n*n); Eval ce=evaluate(cur); double lam=1.0/max(1.0,Qsum+ce.G);
    auto setW=[&](){ for(size_t i=0;i<(size_t)n*n;i++) Wm[i]=lam*S[i]-0.002*R[i]; dc.W=Wm.data(); }; setW();
    auto lo_=[&](const Eval& e){ return log(max(1e-9,Qsum+e.G)) - (double)e.cost/Bud - 0.002*e.E; };
    double cl=lo_(ce); long long it=0, imp=0;
    vector<int> st, out;
    while(elapsed()<tlEnd){
        it++;
        // cut probability biased: weak edges cut more often
        double q=cutP*(0.5+ (rng()%1000)/1000.0);
        st.clear(); st.push_back(0);
        for(int k=1;k<n;k++){ int u=cur[k-1], v=cur[k]; double w=Wm[(size_t)u*n+v]/lam; // S units
            double pc = q; if(w<50) pc=min(1.0,q*2); if(w>90) pc=q*0.5;
            if((rng()%1000000)/1e6 < pc) st.push_back(k); }
        st.push_back(n);
        double impv=dc.run(cur,st,1.0,out);
        if(impv<=0) continue;
        Eval ne=evaluate(out); if(!ne.ok) continue; double nl=lo_(ne);
        if(nl>cl+1e-13){ cur=out; ce=ne; cl=nl; imp++; if(imp%20==0){ lam=1.0/max(1.0,Qsum+ce.G); setW(); } }
    }
    if(CFG("FDBG")) fprintf(stderr,"chainILS its %lld imp %lld score %.5f\n",it,imp,ce.score);
}

int main(){
    T0=chrono::steady_clock::now();
    double TL=4.5; if(getenv("ROUTE_SECONDS")) TL=atof(getenv("ROUTE_SECONDS"));
    int KK = CFG("FK")? atoi(CFG("FK")) : 10;
    // read
    { size_t cap=1<<20; buf=(char*)malloc(cap); blen=0; size_t r; while((r=fread(buf+blen,1,cap-blen,stdin))>0){ blen+=r; if(blen==cap){ cap*=2; buf=(char*)realloc(buf,cap);} } bpos=0; }
    n=readInt(); L0=readInt(); Bud=readInt();
    Qv.resize(n); O.resize(n); pin_.resize(n); pout_.resize(n); Qsum=0;
    for(int i=0;i<n;i++){ Qv[i]=readD(); O[i]=readInt(); pin_[i]=readInt(); pout_[i]=readInt(); Qsum+=Qv[i]; }
    S.resize((size_t)n*n); R.resize((size_t)n*n);
    for(size_t i=0;i<(size_t)n*n;i++) S[i]=readD();
    for(size_t i=0;i<(size_t)n*n;i++) R[i]=readD();
    int m=readInt(); preds.assign(n,{}); succs.assign(n,{});
    for(int e=0;e<m;e++){ int u=readInt()-1, v=readInt()-1; preds[v].push_back(u); succs[u].push_back(v); }
    lo.resize(n); hi.resize(n);
    for(int i=0;i<n;i++){ lo[i]=readInt()-1; hi[i]=readInt()-1; }
    // dedupe preds
    for(int i=0;i<n;i++){ sort(preds[i].begin(),preds[i].end()); preds[i].erase(unique(preds[i].begin(),preds[i].end()),preds[i].end()); }
    // tightened windows for construction
    vector<int> topo; { vector<int> indeg(n,0); for(int v=0;v<n;v++) indeg[v]=preds[v].size(); deque<int> q; for(int i=0;i<n;i++) if(!indeg[i]) q.push_back(i);
        while(!q.empty()){ int u=q.front(); q.pop_front(); topo.push_back(u); for(int v:succs[u]) if(--indeg[v]==0) q.push_back(v);} }
    vector<int> tl=lo, th=hi;
    for(int u:topo) for(int v:succs[u]) tl[v]=max(tl[v],tl[u]+1);
    for(int x=n-1;x>=0;x--){ int u=topo[x]; for(int v:succs[u]) th[u]=min(th[u],th[v]-1); }
    // EDF construction with Smith tie-break
    auto construct=[&](vector<double> key)->vector<int>{
        vector<int> cnt(n); for(int v=0;v<n;v++) cnt[v]=preds[v].size();
        vector<int> ord; vector<char> used(n,0);
        // simple O(n^2)
        for(int p=0;p<n;p++){
            int best=-1;
            for(int v=0;v<n;v++) if(!used[v]&&cnt[v]==0&&tl[v]<=p){
                if(best<0) { best=v; continue; }
                // urgent first
                bool ub = th[best]<=p, uv=th[v]<=p;
                if(uv!=ub){ if(uv) best=v; continue; }
                if(key[v]<key[best]) best=v;
            }
            if(best<0){ for(int v=0;v<n;v++) if(!used[v]&&cnt[v]==0){ best=v; break; } }
            used[best]=1; ord.push_back(best); for(int w:succs[best]) cnt[w]--;
        }
        return ord;
    };
    // EDF proper: among available pick smallest deadline; Smith ratio chooses among those with slack
    auto constructEDF=[&](const vector<double>& key)->vector<int>{
        vector<int> cnt(n); for(int v=0;v<n;v++) cnt[v]=preds[v].size();
        vector<int> ord; vector<char> used(n,0);
        for(int p=0;p<n;p++){
            // count jobs with deadline <= d for urgency: choose min deadline job if forced
            int best=-1; int bestDl=INT_MAX, dlJob=-1;
            for(int v=0;v<n;v++) if(!used[v]&&cnt[v]==0&&tl[v]<=p){ if(th[v]<bestDl){bestDl=th[v]; dlJob=v;} }
            // check if picking by key is safe: safe iff for all d, #unplaced with th<=d <= d-p (positions p+1..d after current)
            // simple: if some job deadline == p choose it
            if(dlJob>=0 && bestDl<=p) best=dlJob;
            else {
                // feasibility-aware: try best key, verify via EDF simulation quickly
                vector<pair<double,int>> cand;
                for(int v=0;v<n;v++) if(!used[v]&&cnt[v]==0&&tl[v]<=p) cand.push_back({key[v],v});
                sort(cand.begin(),cand.end());
                best = cand.empty()? -1 : cand[0].second;
                // slack check: number of remaining jobs with deadline <= d must be <= d - p (positions p+1..d) excluding best
                vector<int> c(n+1,0); for(int v=0;v<n;v++) if(!used[v]) c[th[v]]++;
                for(auto& pr:cand){ int v=pr.second; c[th[v]]--; int run=0; bool ok=true; for(int d=p+1; d<n; d++){ run+=c[d]; if(run>d-p){ ok=false; break;} } c[th[v]]++; if(ok){ best=v; break; } }
                if(dlJob>=0 && best<0) best=dlJob;
            }
            if(best<0){ for(int v=0;v<n;v++) if(!used[v]&&cnt[v]==0){ best=v; break; } }
            used[best]=1; ord.push_back(best); for(int w:succs[best]) cnt[w]--;
        }
        return ord;
    };
    vector<double> key(n); for(int i=0;i<n;i++) key[i]=(double)O[i]/pin_[i];
    vector<int> cur = constructEDF(key);
    if(CFG("FINIT")){ FILE* f=fopen(CFG("FINIT"),"r"); for(int i=0;i<n;i++){ int x; if(fscanf(f,"%d",&x)!=1) break; cur[i]=x-1;} fclose(f); }
    prepRank(); if(CFG("FBETA")) beta=atof(CFG("FBETA")); if(CFG("FAHEAD")) maxAhead=atoi(CFG("FAHEAD")); if(CFG("FBEHIND")) maxBehind=atoi(CFG("FBEHIND"));
    if(CFG("FBEAM")){
        // lam estimate: mean of top-10 S per row
        double est=0; for(int u=0;u<n;u++){ vector<float> row(S.begin()+(size_t)u*n, S.begin()+(size_t)(u+1)*n); row[u]=0; nth_element(row.begin(),row.begin()+10,row.end(),greater<float>()); double z=0; for(int k=0;k<10;k++) z+=row[k]; est+=z/10; }
        est*= (double)(n-1)/n * 0.93;
        bool autoW = string(CFG("FBEAM"))=="auto"; double beamFrac = CFG("FBF")?atof(CFG("FBF")):0.75;
        BeamParams bp; bp.W= autoW? 150 : atoi(CFG("FBEAM")); if(CFG("FMU")) bp.mu=atof(CFG("FMU")); if(CFG("FC")) bp.C=atoi(CFG("FC")); if(CFG("FD")) bp.D=atoi(CFG("FD"));
        int nrep=CFG("FREP")?atoi(CFG("FREP")):1; vector<vector<int>> pool; bool pop=CFG("FPOP")!=nullptr; int baseC=bp.C;
        for(int rep=0; rep<nrep; rep++){
        double tRep0=elapsed();
        bp.lam=1.0/(Qsum+est);
        vector<double> Wm((size_t)n*n); for(size_t i=0;i<(size_t)n*n;i++) Wm[i]=bp.lam*S[i]-0.002*R[i];
        vector<double> Wb=Wm;
        if(CFG("FAP")){ vector<double> pu,pv; apDuals(Wm,pu,pv); double f=atof(CFG("FAP")); for(int u=0;u<n;u++) for(int v=0;v<n;v++) Wb[(size_t)u*n+v]=Wm[(size_t)u*n+v]-f*(pu[u]+pv[v]);
            if(CFG("FDBG")) fprintf(stderr,"AP done t %.2f\n",elapsed()); }
        if(CFG("FPOT") && rep>0){ double al=atof(CFG("FPOT")); vector<double> pin2(n,0), pout2(n,0); for(int k=0;k+1<n;k++){ int u=cur[k], v=cur[k+1]; pout2[u]=Wm[(size_t)u*n+v]; pin2[v]=Wm[(size_t)u*n+v]; }
            for(int u=0;u<n;u++) for(int v=0;v<n;v++) Wb[(size_t)u*n+v]=Wm[(size_t)u*n+v]-al*0.5*(pout2[u]+pin2[v]); }
        vector<vector<int>> cand(n+1);
        for(int u=0;u<n;u++){ vector<int> v; for(int x=0;x<n;x++) if(x!=u) v.push_back(x); int K2=min((int)v.size(),60); partial_sort(v.begin(),v.begin()+K2,v.end(),[&](int a,int b){return Wm[(size_t)u*n+a]>Wm[(size_t)u*n+b];}); v.resize(K2); cand[u]=v; }
        for(int r=0;r<min(n,20);r++) cand[n].push_back(byRank[r]);
        bool recomb = pop && rep==nrep-1 && pool.size()>=2; bp.C=baseC;
        if(CFG("FGAMS")){ vector<double> gl; string gs=CFG("FGAMS"); size_t st2=0; while(st2<gs.size()){ size_t e=gs.find(',',st2); if(e==string::npos) e=gs.size(); gl.push_back(atof(gs.substr(st2,e-st2).c_str())); st2=e+1; } gamOverride=gl[min((size_t)rep,gl.size()-1)]; }
        if(CFG("FPARENTS") || recomb){ string ps=CFG("FPARENTS")?CFG("FPARENTS"):""; vector<vector<int>> par=pool; size_t st=0; while(st<ps.size()){ size_t e=ps.find(',',st); if(e==string::npos) e=ps.size(); string fn=ps.substr(st,e-st); st=e+1;
                FILE* f=fopen(fn.c_str(),"r"); vector<int> o(n); for(int i=0;i<n;i++){ if(fscanf(f,"%d",&o[i])!=1) break; o[i]--; } fclose(f); par.push_back(o); }
            int X=CFG("FX")?atoi(CFG("FX")):2;
            vector<vector<int>> nc(n+1);
            for(auto& o:par){ for(int k=0;k+1<n;k++){ auto& v=nc[o[k]]; if(find(v.begin(),v.end(),o[k+1])==v.end()) v.push_back(o[k+1]); } if(find(nc[n].begin(),nc[n].end(),o[0])==nc[n].end()) nc[n].push_back(o[0]); }
            for(int u=0;u<n;u++){ int c=0; for(int x:cand[u]){ if(c>=X) break; if(find(nc[u].begin(),nc[u].end(),x)==nc[u].end()){ nc[u].push_back(x); c++; } } for(int x:cand[u]) if(find(nc[u].begin(),nc[u].end(),x)==nc[u].end()) nc[u].push_back(x); }
            for(int x:cand[n]) nc[n].push_back(x);
            cand=nc; bp.C=par.size()+X; }
        if(CFG("FRHO") && (rep>0 || CFG("FINIT"))){ rho=atof(CFG("FRHO"))/(Qsum+est)/ (double)n * 0 + atof(CFG("FRHO"))/(Qsum+est); incPos.assign(n,0); for(int k=0;k<n;k++) incPos[cur[k]]=k; }
        vector<int> bo;
        if(CFG("FREV") || (pop && rep%2==1 && !recomb)){ // run beam on reversed instance
            reverseInstance(); prepRank();
            vector<double> Wr((size_t)n*n); for(size_t i=0;i<(size_t)n*n;i++) Wr[i]=bp.lam*S[i]-0.002*R[i];
            vector<vector<int>> cr(n+1); for(int u=0;u<n;u++){ vector<int> v; for(int x=0;x<n;x++) if(x!=u) v.push_back(x); int K2=min((int)v.size(),60); partial_sort(v.begin(),v.begin()+K2,v.end(),[&](int a,int b){return Wr[(size_t)u*n+a]>Wr[(size_t)u*n+b];}); v.resize(K2); cr[u]=v; }
            for(int r=0;r<min(n,20);r++) cr[n].push_back(byRank[r]);
            vector<int> tl2(n), th2(n); for(int i=0;i<n;i++){ tl2[i]=n-1-th[i]; th2[i]=n-1-tl[i]; }
            bo=beamSearch(bp,Wr,cr,tl2,th2); reverse(bo.begin(),bo.end());
            reverseInstance(); prepRank();
        } else bo=beamSearch(bp,Wb,cand,tl,th);
        if(autoW){ double dt=max(1e-4, elapsed()-tRep0); double left=TL*beamFrac-elapsed(); int repsLeft=nrep-rep-1; if(repsLeft>0){ double per=left/repsLeft; double boost = (pop && repsLeft==1)? (CFG("FRB")?atof(CFG("FRB")):1.6) : 1.0; double frac=(pop && repsLeft>1)? 0.8:1.0; bp.W=max(50,min(60000,(int)(bp.W*per*frac/dt*0.85*boost))); } if(left<=0.02) nrep=rep+1; }
        if(CFG("FPSA")){ // SA over node potentials with small-beam decoder
            BeamParams bq=bp; bq.W=atoi(CFG("FPSA")); piv.assign(n,0.0);
            vector<int> cb=beamSearch(bq,Wb,cand,tl,th); Eval ec=evaluate(cb); double cl=ec.ok? log(Qsum+ec.G)-(double)ec.cost/Bud-0.002*ec.E : -1e9;
            vector<int> bestO=cb; double bl=cl; mt19937_64 rq(21); double sig=(CFG("FSIG")?atof(CFG("FSIG")):5.0)*bp.lam; long long its=0, acc=0;
            double T0p=CFG("FPT")?atof(CFG("FPT")):1e-4; double tS=elapsed(), tE=TL*0.9;
            while(elapsed()<tE){ its++; int k=1+rq()%3; vector<pair<int,double>> chg; for(int q=0;q<k;q++){ int x=rq()%n; double d=sig*((rq()%2001)/1000.0-1.0); chg.push_back({x,piv[x]}); piv[x]+=d; }
                vector<int> nb=beamSearch(bq,Wb,cand,tl,th); Eval ne= nb.empty()? Eval{false,0,0,0,0,0} : evaluate(nb);
                double nl= ne.ok? log(Qsum+ne.G)-(double)ne.cost/Bud-0.002*ne.E : -1e9;
                double fr=(elapsed()-tS)/(tE-tS); double T=T0p*pow(0.01,fr);
                if(nl>=cl || exp((nl-cl)/T) > (rq()%1000000)/1e6){ cl=nl; acc++; if(nl>bl){ bl=nl; bestO=nb; } }
                else { for(int q=(int)chg.size()-1;q>=0;q--) piv[chg[q].first]=chg[q].second; } }
            Eval eb=evaluate(bestO); if(CFG("FDBG")) fprintf(stderr,"PSA its %lld acc %lld best %.5f\n",its,acc,eb.score);
            Eval e1= bo.empty()? Eval{false,0,0,0,0,0} : evaluate(bo); if(eb.ok && (!e1.ok || eb.score>e1.score)) bo=bestO; piv.clear(); }
        if(!bo.empty()){ Eval e=evaluate(bo); if(e.ok) pool.push_back(bo); if(CFG("FDBG")) fprintf(stderr,"beam W=%d score %.5f ok %d cost/B %.4f G %.1f E %.2f t %.2f\n",bp.W,e.score,e.ok,(double)e.cost/Bud,e.G,e.E,elapsed()); if(e.ok && (rep==0 || e.score>evaluate(cur).score)) { cur=bo; } if(e.ok) est = CFG("FDAMP")? (1-atof(CFG("FDAMP")))*est + atof(CFG("FDAMP"))*e.G : e.G; }
        }
    }
    if(CFG("FLS")){ LS ls; ls.init(cur); int L=atoi(CFG("FLS")); mt19937_64 r2(1); int tot=0; while(true){ int k=ls.pass(L,r2); tot+=k; if(!k||elapsed()>TL) break; }
        Eval e=evaluate(ls.ord); if(CFG("FDBG")) fprintf(stderr,"LS imps %d score %.5f ok %d cost/B %.4f G %.1f E %.2f t %.2f\n",tot,e.score,e.ok,(double)e.cost/Bud,e.G,e.E,elapsed()); if(e.ok) cur=ls.ord; }
    if(CFG("FSA")){ SA sa; Eval e0=evaluate(cur); sa.st.init(cur); sa.prep(1.0/(Qsum+e0.G), CFG("FCK")?atoi(CFG("FCK")):10); mt19937_64 r3(5); if(CFG("FCP")) sa.candPct=atoi(CFG("FCP")); if(CFG("FMA")) sa.maxA=atoi(CFG("FMA")); if(CFG("FMB")) sa.maxB=atoi(CFG("FMB"));
        vector<int> bo=cur; double bs=e0.score; double t0=atof(CFG("FSA")), t1=CFG("FT1")?atof(CFG("FT1")):t0*0.01;
        sa.run(TL*(CFG("FSAF")?atof(CFG("FSAF")):0.9), t0, t1, r3, bo, bs);
        if(bs>e0.score) cur=bo; }
    if(CFG("FRR")){ RR rr; Eval e0=evaluate(cur); rr.prep(1.0/(Qsum+e0.G), 8); mt19937_64 r4(9);
        vector<int> bo; double bs; double t0=atof(CFG("FRR")), t1=CFG("FT1")?atof(CFG("FT1")):t0*0.01;
        rr.run(cur, TL*0.9, t0, t1, CFG("FREM")?atoi(CFG("FREM")):12, r4, bo, bs); if(bs>e0.score) cur=bo; }
    if(CFG("FLS3")){ LS ls; ls.init(cur); mt19937_64 r7(3); int tot=0, ps=0; while(elapsed()<TL){ int k=ls3pass(ls,r7,atoi(CFG("FLS3"))); tot+=k; ps++; if(!k) break; }
        Eval e=evaluate(ls.ord); if(CFG("FDBG")) fprintf(stderr,"LS3 passes %d imps %d score %.5f ok %d cost/B %.4f G %.1f E %.2f t %.2f\n",ps,tot,e.score,e.ok,(double)e.cost/Bud,e.G,e.E,elapsed()); if(e.ok) cur=ls.ord; }
    if(CFG("FEX")){ LS ls; ls.init(cur); mt19937_64 r8(4); int tot=0, ps=0; while(elapsed()<TL){ int k=exPass(ls,r8,atoi(CFG("FEX"))); k+=ls.pass(3,r8); tot+=k; ps++; if(!k) break; }
        Eval e=evaluate(ls.ord); if(CFG("FDBG")) fprintf(stderr,"EX passes %d imps %d score %.5f ok %d cost/B %.4f G %.1f E %.2f t %.2f\n",ps,tot,e.score,e.ok,(double)e.cost/Bud,e.G,e.E,elapsed()); if(e.ok) cur=ls.ord; }
    if(CFG("FWIN")){ // window LNS: re-optimise a window of the incumbent with a forced-context beam
        int L=atoi(CFG("FWIN")); int Ww=CFG("FWW")?atoi(CFG("FWW")):500; mt19937_64 rw(17);
        Eval ce0=evaluate(cur); double lamw=1.0/(Qsum+ce0.G);
        vector<double> Wm((size_t)n*n); for(size_t i=0;i<(size_t)n*n;i++) Wm[i]=lamw*S[i]-0.002*R[i];
        vector<vector<int>> cdum(n+1);
        BeamParams bw; bw.W=Ww; bw.AMAX=120; bw.lam=lamw; if(CFG("FGAMW")) setenv("FGAM",CFG("FGAMW"),1);
        int its=0, imp=0; double tEnd=TL*(CFG("FWF")?atof(CFG("FWF")):0.95);
        while(elapsed()<tEnd){
            its++; int a = n>L? rw()%(n-L+1) : 0; int Lw=min(L,n);
            forcedAt.assign(n,-1); winList.clear(); for(int k=0;k<n;k++){ if(k>=a && k<a+Lw) winList.push_back(cur[k]); else forcedAt[k]=cur[k]; }
            vector<int> bo=beamSearch(bw,Wm,cdum,tl,th);
            forcedAt.clear();
            if(bo.empty()) continue; Eval e=evaluate(bo);
            if(e.ok && e.score>ce0.score+1e-12){ cur=bo; ce0=e; imp++; }
        }
        if(CFG("FDBG")) fprintf(stderr,"WIN its %d imp %d score %.5f t %.2f\n",its,imp,ce0.score,elapsed()); }
    if(CFG("FCH")){ mt19937_64 r6(13); chainILS(cur, TL*0.95, CFG("FK")?atoi(CFG("FK")):10, atof(CFG("FCH")), r6); }
    if(CFG("FILS")){ ILSD il; il.dp.init(CFG("FK")?atoi(CFG("FK")):10); Eval e0=evaluate(cur); il.setLam(1.0/max(1.0,Qsum+e0.G));
        il.descend(cur,e0,TL); if(CFG("FDBG")) fprintf(stderr,"descend %.5f t %.2f\n",evaluate(cur).score,elapsed());
        mt19937_64 r5(11); double t0=atof(CFG("FILS")); il.run(cur, TL*(CFG("FILF")?atof(CFG("FILF")):0.95), CFG("FSEG")?atoi(CFG("FSEG")):40, CFG("FKICK")?atoi(CFG("FKICK")):4, t0, t0*0.01+1e-12, r5); }
    Eval ce=evaluate(cur);
    vector<int> best=cur; Eval be=ce;
    DP dp; dp.init(KK);
    double mu=1.0;
    int it=0; int stall=0;
    mt19937_64 rng(12345);
    // if invalid (budget/windows), run DP with feasibility-preserving moves; windows are enforced inside DP
    while(elapsed()<TL){
        double lam = 1.0/max(1.0, Qsum+ce.G);
        dp.setW(lam);
        vector<int> nw; double v=dp.run(cur, mu, nw);
        it++;
        if(v<-1e298){ break; }
        Eval ne=evaluate(nw);
        if(CFG("FDBG")) fprintf(stderr,"it %d t %.2f score %.5f ok %d cost/B %.4f G %.1f E %.2f\n",it,elapsed(),ne.score,ne.ok,(double)ne.cost/Bud,ne.G,ne.E);
        if(!ne.ok && ne.cost>Bud){ mu*=1.5; continue; }
        bool same = (nw==cur);
        cur=nw; ce=ne;
        if(ne.ok && (!be.ok || ne.score>be.score+1e-12)){ best=nw; be=ne; stall=0; } else stall++;
        if(same||stall>2) break;
    }
    if(!be.ok){ // safety net: min-cost-leaning DP from the EDF order until a valid answer appears
        vector<int> o=constructEDF(key); Eval eo=evaluate(o); if(eo.ok){ best=o; be=eo; }
        for(double m2=1; !be.ok && m2<1e6; m2*=4){ dp.setW(1.0/max(1.0,Qsum+eo.G)); vector<int> nw; for(int r=0;r<4;r++){ if(dp.run(o,m2,nw)<-1e298) break; o=nw; } Eval e2=evaluate(o); if(e2.ok){ best=o; be=e2; } }
    }
    if(CFG("FDBG")) fprintf(stderr,"final %.6f ok %d its %d t %.2f\n",be.score,be.ok,it,elapsed());
    string s; for(int i=0;i<n;i++){ s+=to_string(best[i]+1); s+=(i+1<n?' ':'\n'); }
    fputs(s.c_str(),stdout);
}
