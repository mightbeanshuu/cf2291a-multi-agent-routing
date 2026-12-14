// Fresh solver for CF 2291A: Balas-Simonetti style DP neighbourhood (iterated).
// Cost structure = 1||sum w_j C_j (weights pin, processing O); gain = adjacency (TSP-like).
// The DP over "smallest unplaced index + subset of next K-1 + last city" searches
// all permutations of the base order in which i precedes j whenever j >= i+K, exactly
// (cost/prefix sums are known from the state).
#include <bits/stdc++.h>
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
#include "beam.inc"
#include "hung.inc"
#include "ls.inc"
#include "sa.inc"
#include "rr.inc"
#include "dps.inc"
#include "ils.inc"
#include "dpc.inc"
int main(){
    T0=chrono::steady_clock::now();
    double TL=1.85; if(getenv("ROUTE_SECONDS")) TL=atof(getenv("ROUTE_SECONDS"));
    if(!getenv("FMANUAL")){ setenv("FBEAM","auto",0); setenv("FGAM","6",0); setenv("FC","20",0); setenv("FD","8",0); setenv("FREP","3",0); setenv("FDAMP","0.5",0); setenv("FLS","3",0); setenv("FK","10",0); }
    int KK = getenv("FK")? atoi(getenv("FK")) : 10;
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
    if(getenv("FINIT")){ FILE* f=fopen(getenv("FINIT"),"r"); for(int i=0;i<n;i++){ int x; if(fscanf(f,"%d",&x)!=1) break; cur[i]=x-1;} fclose(f); }
    prepRank(); if(getenv("FBETA")) beta=atof(getenv("FBETA")); if(getenv("FAHEAD")) maxAhead=atoi(getenv("FAHEAD")); if(getenv("FBEHIND")) maxBehind=atoi(getenv("FBEHIND"));
    if(getenv("FBEAM")){
        // lam estimate: mean of top-10 S per row
        double est=0; for(int u=0;u<n;u++){ vector<float> row(S.begin()+(size_t)u*n, S.begin()+(size_t)(u+1)*n); row[u]=0; nth_element(row.begin(),row.begin()+10,row.end(),greater<float>()); double z=0; for(int k=0;k<10;k++) z+=row[k]; est+=z/10; }
        est*= (double)(n-1)/n * 0.93;
        bool autoW = string(getenv("FBEAM"))=="auto"; double beamFrac = getenv("FBF")?atof(getenv("FBF")):0.75;
        BeamParams bp; bp.W= autoW? 150 : atoi(getenv("FBEAM")); if(getenv("FMU")) bp.mu=atof(getenv("FMU")); if(getenv("FC")) bp.C=atoi(getenv("FC")); if(getenv("FD")) bp.D=atoi(getenv("FD"));
        int nrep=getenv("FREP")?atoi(getenv("FREP")):1; vector<vector<int>> pool; bool pop=getenv("FPOP")!=nullptr; int baseC=bp.C;
        for(int rep=0; rep<nrep; rep++){
        double tRep0=elapsed();
        bp.lam=1.0/(Qsum+est);
        vector<double> Wm((size_t)n*n); for(size_t i=0;i<(size_t)n*n;i++) Wm[i]=bp.lam*S[i]-0.002*R[i];
        vector<double> Wb=Wm;
        if(getenv("FAP")){ vector<double> pu,pv; apDuals(Wm,pu,pv); double f=atof(getenv("FAP")); for(int u=0;u<n;u++) for(int v=0;v<n;v++) Wb[(size_t)u*n+v]=Wm[(size_t)u*n+v]-f*(pu[u]+pv[v]);
            if(getenv("FDBG")) fprintf(stderr,"AP done t %.2f\n",elapsed()); }
        if(getenv("FPOT") && rep>0){ double al=atof(getenv("FPOT")); vector<double> pin2(n,0), pout2(n,0); for(int k=0;k+1<n;k++){ int u=cur[k], v=cur[k+1]; pout2[u]=Wm[(size_t)u*n+v]; pin2[v]=Wm[(size_t)u*n+v]; }
            for(int u=0;u<n;u++) for(int v=0;v<n;v++) Wb[(size_t)u*n+v]=Wm[(size_t)u*n+v]-al*0.5*(pout2[u]+pin2[v]); }
        vector<vector<int>> cand(n+1);
        for(int u=0;u<n;u++){ vector<int> v; for(int x=0;x<n;x++) if(x!=u) v.push_back(x); int K2=min((int)v.size(),60); partial_sort(v.begin(),v.begin()+K2,v.end(),[&](int a,int b){return Wm[(size_t)u*n+a]>Wm[(size_t)u*n+b];}); v.resize(K2); cand[u]=v; }
        for(int r=0;r<min(n,20);r++) cand[n].push_back(byRank[r]);
        bool recomb = pop && rep==nrep-1 && pool.size()>=2; bp.C=baseC;
        if(getenv("FGAMS")){ vector<double> gl; string gs=getenv("FGAMS"); size_t st2=0; while(st2<gs.size()){ size_t e=gs.find(',',st2); if(e==string::npos) e=gs.size(); gl.push_back(atof(gs.substr(st2,e-st2).c_str())); st2=e+1; } gamOverride=gl[min((size_t)rep,gl.size()-1)]; }
        if(getenv("FPARENTS") || recomb){ string ps=getenv("FPARENTS")?getenv("FPARENTS"):""; vector<vector<int>> par=pool; size_t st=0; while(st<ps.size()){ size_t e=ps.find(',',st); if(e==string::npos) e=ps.size(); string fn=ps.substr(st,e-st); st=e+1;
                FILE* f=fopen(fn.c_str(),"r"); vector<int> o(n); for(int i=0;i<n;i++){ if(fscanf(f,"%d",&o[i])!=1) break; o[i]--; } fclose(f); par.push_back(o); }
            int X=getenv("FX")?atoi(getenv("FX")):2;
            vector<vector<int>> nc(n+1);
            for(auto& o:par){ for(int k=0;k+1<n;k++){ auto& v=nc[o[k]]; if(find(v.begin(),v.end(),o[k+1])==v.end()) v.push_back(o[k+1]); } if(find(nc[n].begin(),nc[n].end(),o[0])==nc[n].end()) nc[n].push_back(o[0]); }
            for(int u=0;u<n;u++){ int c=0; for(int x:cand[u]){ if(c>=X) break; if(find(nc[u].begin(),nc[u].end(),x)==nc[u].end()){ nc[u].push_back(x); c++; } } for(int x:cand[u]) if(find(nc[u].begin(),nc[u].end(),x)==nc[u].end()) nc[u].push_back(x); }
            for(int x:cand[n]) nc[n].push_back(x);
            cand=nc; bp.C=par.size()+X; }
        if(getenv("FRHO") && (rep>0 || getenv("FINIT"))){ rho=atof(getenv("FRHO"))/(Qsum+est)/ (double)n * 0 + atof(getenv("FRHO"))/(Qsum+est); incPos.assign(n,0); for(int k=0;k<n;k++) incPos[cur[k]]=k; }
        vector<int> bo;
        if(getenv("FREV") || (pop && rep%2==1 && !recomb)){ // run beam on reversed instance
            reverseInstance(); prepRank();
            vector<double> Wr((size_t)n*n); for(size_t i=0;i<(size_t)n*n;i++) Wr[i]=bp.lam*S[i]-0.002*R[i];
            vector<vector<int>> cr(n+1); for(int u=0;u<n;u++){ vector<int> v; for(int x=0;x<n;x++) if(x!=u) v.push_back(x); int K2=min((int)v.size(),60); partial_sort(v.begin(),v.begin()+K2,v.end(),[&](int a,int b){return Wr[(size_t)u*n+a]>Wr[(size_t)u*n+b];}); v.resize(K2); cr[u]=v; }
            for(int r=0;r<min(n,20);r++) cr[n].push_back(byRank[r]);
            vector<int> tl2(n), th2(n); for(int i=0;i<n;i++){ tl2[i]=n-1-th[i]; th2[i]=n-1-tl[i]; }
            bo=beamSearch(bp,Wr,cr,tl2,th2); reverse(bo.begin(),bo.end());
            reverseInstance(); prepRank();
        } else bo=beamSearch(bp,Wb,cand,tl,th);
        if(autoW){ double dt=max(1e-4, elapsed()-tRep0); double left=TL*beamFrac-elapsed(); int repsLeft=nrep-rep-1; if(repsLeft>0){ double per=left/repsLeft; double boost = (pop && repsLeft==1)? (getenv("FRB")?atof(getenv("FRB")):1.6) : 1.0; double frac=(pop && repsLeft>1)? 0.8:1.0; bp.W=max(50,min(60000,(int)(bp.W*per*frac/dt*0.85*boost))); } if(left<=0.02) nrep=rep+1; }
        if(getenv("FPSA")){ // SA over node potentials with small-beam decoder
            BeamParams bq=bp; bq.W=atoi(getenv("FPSA")); piv.assign(n,0.0);
            vector<int> cb=beamSearch(bq,Wb,cand,tl,th); Eval ec=evaluate(cb); double cl=ec.ok? log(Qsum+ec.G)-(double)ec.cost/Bud-0.002*ec.E : -1e9;
            vector<int> bestO=cb; double bl=cl; mt19937_64 rq(21); double sig=(getenv("FSIG")?atof(getenv("FSIG")):5.0)*bp.lam; long long its=0, acc=0;
            double T0p=getenv("FPT")?atof(getenv("FPT")):1e-4; double tS=elapsed(), tE=TL*0.9;
            while(elapsed()<tE){ its++; int k=1+rq()%3; vector<pair<int,double>> chg; for(int q=0;q<k;q++){ int x=rq()%n; double d=sig*((rq()%2001)/1000.0-1.0); chg.push_back({x,piv[x]}); piv[x]+=d; }
                vector<int> nb=beamSearch(bq,Wb,cand,tl,th); Eval ne= nb.empty()? Eval{false,0,0,0,0,0} : evaluate(nb);
                double nl= ne.ok? log(Qsum+ne.G)-(double)ne.cost/Bud-0.002*ne.E : -1e9;
                double fr=(elapsed()-tS)/(tE-tS); double T=T0p*pow(0.01,fr);
                if(nl>=cl || exp((nl-cl)/T) > (rq()%1000000)/1e6){ cl=nl; acc++; if(nl>bl){ bl=nl; bestO=nb; } }
                else { for(int q=(int)chg.size()-1;q>=0;q--) piv[chg[q].first]=chg[q].second; } }
            Eval eb=evaluate(bestO); if(getenv("FDBG")) fprintf(stderr,"PSA its %lld acc %lld best %.5f\n",its,acc,eb.score);
            Eval e1= bo.empty()? Eval{false,0,0,0,0,0} : evaluate(bo); if(eb.ok && (!e1.ok || eb.score>e1.score)) bo=bestO; piv.clear(); }
        if(!bo.empty()){ Eval e=evaluate(bo); if(e.ok) pool.push_back(bo); if(getenv("FDBG")) fprintf(stderr,"beam W=%d score %.5f ok %d cost/B %.4f G %.1f E %.2f t %.2f\n",bp.W,e.score,e.ok,(double)e.cost/Bud,e.G,e.E,elapsed()); if(e.ok && (rep==0 || e.score>evaluate(cur).score)) { cur=bo; } if(e.ok) est = getenv("FDAMP")? (1-atof(getenv("FDAMP")))*est + atof(getenv("FDAMP"))*e.G : e.G; }
        }
    }
    if(getenv("FLS")){ LS ls; ls.init(cur); int L=atoi(getenv("FLS")); mt19937_64 r2(1); int tot=0; while(true){ int k=ls.pass(L,r2); tot+=k; if(!k||elapsed()>TL) break; }
        Eval e=evaluate(ls.ord); if(getenv("FDBG")) fprintf(stderr,"LS imps %d score %.5f ok %d cost/B %.4f G %.1f E %.2f t %.2f\n",tot,e.score,e.ok,(double)e.cost/Bud,e.G,e.E,elapsed()); if(e.ok) cur=ls.ord; }
    if(getenv("FSA")){ SA sa; Eval e0=evaluate(cur); sa.st.init(cur); sa.prep(1.0/(Qsum+e0.G), getenv("FCK")?atoi(getenv("FCK")):10); mt19937_64 r3(5); if(getenv("FCP")) sa.candPct=atoi(getenv("FCP")); if(getenv("FMA")) sa.maxA=atoi(getenv("FMA")); if(getenv("FMB")) sa.maxB=atoi(getenv("FMB"));
        vector<int> bo=cur; double bs=e0.score; double t0=atof(getenv("FSA")), t1=getenv("FT1")?atof(getenv("FT1")):t0*0.01;
        sa.run(TL*(getenv("FSAF")?atof(getenv("FSAF")):0.9), t0, t1, r3, bo, bs);
        if(bs>e0.score) cur=bo; }
    if(getenv("FRR")){ RR rr; Eval e0=evaluate(cur); rr.prep(1.0/(Qsum+e0.G), 8); mt19937_64 r4(9);
        vector<int> bo; double bs; double t0=atof(getenv("FRR")), t1=getenv("FT1")?atof(getenv("FT1")):t0*0.01;
        rr.run(cur, TL*0.9, t0, t1, getenv("FREM")?atoi(getenv("FREM")):12, r4, bo, bs); if(bs>e0.score) cur=bo; }
    if(getenv("FLS3")){ LS ls; ls.init(cur); mt19937_64 r7(3); int tot=0, ps=0; while(elapsed()<TL){ int k=ls3pass(ls,r7,atoi(getenv("FLS3"))); tot+=k; ps++; if(!k) break; }
        Eval e=evaluate(ls.ord); if(getenv("FDBG")) fprintf(stderr,"LS3 passes %d imps %d score %.5f ok %d cost/B %.4f G %.1f E %.2f t %.2f\n",ps,tot,e.score,e.ok,(double)e.cost/Bud,e.G,e.E,elapsed()); if(e.ok) cur=ls.ord; }
    if(getenv("FEX")){ LS ls; ls.init(cur); mt19937_64 r8(4); int tot=0, ps=0; while(elapsed()<TL){ int k=exPass(ls,r8,atoi(getenv("FEX"))); k+=ls.pass(3,r8); tot+=k; ps++; if(!k) break; }
        Eval e=evaluate(ls.ord); if(getenv("FDBG")) fprintf(stderr,"EX passes %d imps %d score %.5f ok %d cost/B %.4f G %.1f E %.2f t %.2f\n",ps,tot,e.score,e.ok,(double)e.cost/Bud,e.G,e.E,elapsed()); if(e.ok) cur=ls.ord; }
    if(getenv("FWIN")){ // window LNS: re-optimise a window of the incumbent with a forced-context beam
        int L=atoi(getenv("FWIN")); int Ww=getenv("FWW")?atoi(getenv("FWW")):500; mt19937_64 rw(17);
        Eval ce0=evaluate(cur); double lamw=1.0/(Qsum+ce0.G);
        vector<double> Wm((size_t)n*n); for(size_t i=0;i<(size_t)n*n;i++) Wm[i]=lamw*S[i]-0.002*R[i];
        vector<vector<int>> cdum(n+1);
        BeamParams bw; bw.W=Ww; bw.AMAX=120; bw.lam=lamw; if(getenv("FGAMW")) setenv("FGAM",getenv("FGAMW"),1);
        int its=0, imp=0; double tEnd=TL*(getenv("FWF")?atof(getenv("FWF")):0.95);
        while(elapsed()<tEnd){
            its++; int a = n>L? rw()%(n-L+1) : 0; int Lw=min(L,n);
            forcedAt.assign(n,-1); winList.clear(); for(int k=0;k<n;k++){ if(k>=a && k<a+Lw) winList.push_back(cur[k]); else forcedAt[k]=cur[k]; }
            vector<int> bo=beamSearch(bw,Wm,cdum,tl,th);
            forcedAt.clear();
            if(bo.empty()) continue; Eval e=evaluate(bo);
            if(e.ok && e.score>ce0.score+1e-12){ cur=bo; ce0=e; imp++; }
        }
        if(getenv("FDBG")) fprintf(stderr,"WIN its %d imp %d score %.5f t %.2f\n",its,imp,ce0.score,elapsed()); }
    if(getenv("FCH")){ mt19937_64 r6(13); chainILS(cur, TL*0.95, getenv("FK")?atoi(getenv("FK")):10, atof(getenv("FCH")), r6); }
    if(getenv("FILS")){ ILSD il; il.dp.init(getenv("FK")?atoi(getenv("FK")):10); Eval e0=evaluate(cur); il.setLam(1.0/max(1.0,Qsum+e0.G));
        il.descend(cur,e0,TL); if(getenv("FDBG")) fprintf(stderr,"descend %.5f t %.2f\n",evaluate(cur).score,elapsed());
        mt19937_64 r5(11); double t0=atof(getenv("FILS")); il.run(cur, TL*(getenv("FILF")?atof(getenv("FILF")):0.95), getenv("FSEG")?atoi(getenv("FSEG")):40, getenv("FKICK")?atoi(getenv("FKICK")):4, t0, t0*0.01+1e-12, r5); }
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
        if(getenv("FDBG")) fprintf(stderr,"it %d t %.2f score %.5f ok %d cost/B %.4f G %.1f E %.2f\n",it,elapsed(),ne.score,ne.ok,(double)ne.cost/Bud,ne.G,ne.E);
        if(!ne.ok && ne.cost>Bud){ mu*=1.5; continue; }
        bool same = (nw==cur);
        cur=nw; ce=ne;
        if(ne.ok && (!be.ok || ne.score>be.score+1e-12)){ best=nw; be=ne; stall=0; } else stall++;
        if(same||stall>2) break;
    }
    if(getenv("FDBG")) fprintf(stderr,"final %.6f ok %d its %d t %.2f\n",be.score,be.ok,it,elapsed());
    string s; for(int i=0;i<n;i++){ s+=to_string(best[i]+1); s+=(i+1<n?' ':'\n'); }
    fputs(s.c_str(),stdout);
}
