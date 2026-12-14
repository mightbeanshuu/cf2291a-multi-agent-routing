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
        if(getenv("FDBG")) fprintf(stderr,"ILSD its %lld acc %lld imp %lld best %.5f\n",it,acc,imp,be.score);
    }
};
