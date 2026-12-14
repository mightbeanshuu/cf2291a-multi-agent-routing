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
        if(getenv("FDBG")) fprintf(stderr,"RR its %lld acc %lld imp %lld best %.5f\n",it,acc,impc,bestScore);
    }
};
