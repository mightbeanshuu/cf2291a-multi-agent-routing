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
