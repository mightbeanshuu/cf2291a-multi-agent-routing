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
        if(getenv("FDBG")) fprintf(stderr,"SA its %lld ev %lld acc %lld imp %lld best %.5f cur %.5f curLog %.6f true %.6f G %.1f/%.1f\n",it,nev,nacc,nimp,bestScore,evaluate(st.ord).score,curLog,log(Qsum+evaluate(st.ord).G)-(double)evaluate(st.ord).cost/Bud-0.002*evaluate(st.ord).E, st.G, evaluate(st.ord).G);
    }
};
