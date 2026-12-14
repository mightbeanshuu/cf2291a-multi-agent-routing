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
