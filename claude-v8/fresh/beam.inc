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
    double gam= gamOverride>=0? gamOverride : (getenv("FGAM")?atof(getenv("FGAM")):0.0); double Obar=POr[n]/n;
    vector<Ch> ch; ch.reserve((size_t)W*(bp.C+bp.D+8));
    double invB=bp.mu/(double)Bud; double gk=gam*Obar*invB;
    vector<int> cx; cx.reserve(128);
    unordered_set<uint64_t> seen; seen.reserve(W*4);
    vector<int> ref; uint64_t refH=0; bool refAlive=true;
    if(getenv("FREF")){ FILE* f=fopen(getenv("FREF"),"r"); ref.resize(n); for(int i=0;i<n;i++){ if(fscanf(f,"%d",&ref[i])!=1) break; ref[i]--; } fclose(f); }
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
        if(ch.empty()){ if(getenv("FDBG")) fprintf(stderr,"beam dead at %d\n",p); return {}; }
        size_t keep=min(ch.size(), (size_t)W*(getenv("FPER")?20:3));
        if(ch.size()>keep) nth_element(ch.begin(),ch.begin()+keep,ch.end(),[](const Ch& a,const Ch& b){ return a.key>b.key; });
        ch.resize(keep);
        sort(ch.begin(),ch.end(),[](const Ch& a,const Ch& b){ return a.key>b.key; });
        seen.clear(); nxt.clear();
        static vector<int> perLast; perLast.assign(n,0); int kPer=getenv("FPER")?atoi(getenv("FPER")):1000000;
        if(!ref.empty() && getenv("FKEEP")){ uint64_t rh=refH^zob[ref[p]]; uint64_t key=rh ^ ((uint64_t)(ref[p]+1)*0x9E3779B97F4A7C15ULL); int ri=-1; double bk=ch.front().key; int rank=0;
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
        if(nxt.empty()){ if(getenv("FDBG")) fprintf(stderr,"beam dead2 at %d\n",p); return {}; }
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
