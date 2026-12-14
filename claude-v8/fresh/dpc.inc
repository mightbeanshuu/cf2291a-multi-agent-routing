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
    if(getenv("FDBG")) fprintf(stderr,"chainILS its %lld imp %lld score %.5f\n",it,imp,ce.score);
}
