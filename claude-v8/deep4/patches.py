# deep4 named patches on deep4/src/dfin.cpp: list of (old,new)
CNT=[
('static double fbSC=0,fbSF=0;','static double fbSC=0,fbSF=0;static long long gC[12];'),
('const size_t P=np;totalProps+=P;','const size_t P=np;totalProps+=P;if(W>=1000){gC[0]++;gC[1]+=cur.size();gC[2]+=P;}'),
('nxt.clear();if(fbSelA){','if(W>=1000){gC[3]+=sel.size();gC[4]+=uniq.size();}nxt.clear();if(fbSelA){'),
('const bool own=inc&&--pc[q.parent]==0;','const bool own=inc&&--pc[q.parent]==0;if(W>=1000){gC[5]++;gC[6]+=own;}'),
('static void fbUpd(const FBX&X,const uint64_t*__restrict pl,const int t,short*__restrict G,double*__restrict d,uint8_t*__restrict M){','static void fbUpd(const FBX&X,const uint64_t*__restrict pl,const int t,short*__restrict G,double*__restrict d,uint8_t*__restrict M){gC[7]+=X.rIs[t+1]-X.rIs[t]+X.rOs[t+1]-X.rOs[t];gC[8]++;'),
('fbWavg=weSum/n;','if(W>=1000)cerr<<"CNT lv "<<gC[0]<<" par "<<gC[1]/(double)gC[0]<<" P/par "<<gC[2]/(double)gC[1]<<" sel/lv "<<gC[3]/(double)gC[0]<<" uniq/lv "<<gC[4]/(double)gC[0]<<" kids/lv "<<gC[5]/(double)gC[0]<<" own "<<gC[6]/(double)gC[5]<<" upd edges "<<gC[7]/(double)max(1LL,gC[8])<<"\\n";fbWavg=weSum/n;'),
]
# PF1: deeper prefetch of the next-next parent's lookahead row (aG) and link row (wrow) in generation
PF1=[('if(inc&&pi+2<(int)cur.size()){const St&f=cur[pi+2];const size_t z=f.hist;__builtin_prefetch(xF.data()+z*n+f.minRank);__builtin_prefetch(xF.data()+z*n+f.minRank+32);__builtin_prefetch(xF.data()+z*n+f.minRank+64);}',
 'if(inc&&pi+2<(int)cur.size()){const St&f=cur[pi+2];const short*a=xF.data()+(size_t)f.hist*n;for(int o=f.minRank;o<n&&o<f.minRank+192;o+=32)__builtin_prefetch(a+o);if(f.last>=0){const float*w=Wt.data()+(size_t)f.last*n;for(int o=f.minRank;o<n&&o<f.minRank+128;o+=16)__builtin_prefetch(w+o);}}')]
# PF2: prefetch the whole lookahead state (xF row + 3 xM rows from minRank) of the parent of the child 6 ahead
PF2=[('if(inc){const size_t z=f.hist;__builtin_prefetch(xF.data()+z*n+f.minRank);__builtin_prefetch(xF.data()+z*n+f.minRank+32);}}',
 'if(inc){const size_t z=f.hist;const short*a=xF.data()+z*n;for(int o=f.minRank;o<n;o+=32)__builtin_prefetch(a+o);const uint8_t*m=xM.data()+z*3*n;for(int s=0;s<3*n;s+=n)for(int o=f.minRank;o<n;o+=64)__builtin_prefetch(m+s+o);}}')]
# DD1: dedupe with keys precomputed in a first pass and hash-slot prefetch 8 ahead (exact)
DD1=[('vector<int>sel,uniq,sB;','vector<int>sel,uniq,sB;vector<uint64_t>kk;'),
('for(int id:sel){const FBQ q=fbQ(props[id]);const uint64_t key=((cur[q.parent].h^zh[q.t])+zl[q.t])*0x9E3779B97F4A7C15ULL;size_t slot=key>>(64-hl);',
 'const size_t SS=sel.size();kk.resize(SS+8);for(size_t i=0;i<SS;i++){const FBQ q=fbQ(props[sel[i]]);kk[i]=((cur[q.parent].h^zh[q.t])+zl[q.t])*0x9E3779B97F4A7C15ULL;}for(int i=0;i<8;i++)kk[SS+i]=kk[0];for(size_t i=0;i<SS;i++){__builtin_prefetch(&ht[kk[i+8]>>(64-hl)]);const int id=sel[i];const uint64_t key=kk[i];size_t slot=key>>(64-hl);')]
# TGT: scoped target pragma over the beam functions (as T6p..T12 on the judge)
TGT=[('template<int F> static size_t fbGen(','\n#pragma GCC push_options\n#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")\ntemplate<int F> static size_t fbGen('),
('typedef unsigned long long ull;static std::vector<int>hbLS','\n#pragma GCC pop_options\ntypedef unsigned long long ull;static std::vector<int>hbLS')]
# GB: every agent gets >=1 pred entry (mask 0 if none); branch-light pred check + branchless emission in fbGenW2 (exact)
GB=[('pS[t+1]=(int)pW.size();}','if((int)pW.size()==pS[t]){pW.push_back(0);pM.push_back(0);}pS[t+1]=(int)pW.size();}'),
('ck++;bool ok=true;\nif(F&4){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}\nif(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=ph|(uint32_t)t;}}}',
 'ck++;bool ok=true;\nif(F&4){int j=pS[t];const int e=pS[t+1];ok=!(pM[j]&~pl[pW[j]]);while(ok&&++j<e)ok=!(pM[j]&~pl[pW[j]]);}\nfound+=ok;PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np]=ph|(uint32_t)t;np+=ok&(reg<=room);}')]
# SM: minimum selection multiplier (2 = dfin) from env SMIN
SM=[('double selMul=2','double selMul=gSM'),('selMul=max(2.0,selMul*.97);','selMul=max(gSM,selMul*.97);'),('static double fbSC=0,fbSF=0;','static double fbSC=0,fbSF=0;static double gSM=getenv("SMIN")?atof(getenv("SMIN")):2;')]
# MIL: interleave the 3 per-state lookahead index rows (MI,MJ1,MJ2) as 3 bytes per agent (exact)
MIL=[('uint8_t*__restrict MI=M,*__restrict MJ1=M+n,*__restrict MJ2=M+2*n','uint8_t*__restrict MI=M,*__restrict MJ1=M+1,*__restrict MJ2=M+2','all'),
('MI[x]','MI[3*x]','all'),('MJ1[x]','MJ1[3*x]','all'),('MJ2[x]','MJ2[3*x]','all'),('MI[t]','MI[3*t]'),('MJ1[t]','MJ1[3*t]'),('MJ2[t]','MJ2[3*t]'),
('memcpy(mo+m1,mp+m1,n-m1);memcpy(mo+n+m1,mp+n+m1,n-m1);memcpy(mo+2*n+m1,mp+2*n+m1,n-m1);','memcpy(mo+3*m1,mp+3*m1,3*(n-m1));'),
('if(!own)memcpy(mo+m1,mp+m1,n-m1);','if(!own)memcpy(mo+3*m1,mp+3*m1,3*(n-m1));')]
# PF2I: PF2 for the interleaved layout
PF2I=[('if(inc){const size_t z=f.hist;__builtin_prefetch(xF.data()+z*n+f.minRank);__builtin_prefetch(xF.data()+z*n+f.minRank+32);}}',
 'if(inc){const size_t z=f.hist;const short*a=xF.data()+z*n;for(int o=f.minRank;o<n;o+=32)__builtin_prefetch(a+o);const uint8_t*m=xM.data()+z*3*n;for(int o=3*f.minRank;o<3*n;o+=64)__builtin_prefetch(m+o);}}')]
# HT2: dedupe hash table sized 2x (not 4x) the selection (exact)
HT2=[('while((1<<hl)<4*W2e&&hl<hb)hl++;','while((1<<hl)<2*W2e&&hl<hb)hl++;')]
# TH: emission threshold. Parents are generated in a strided order: every 8th parent first (unfiltered); from their proposals a
# threshold is set so that ~gTH*W2e proposals are expected over the level; the other parents only store proposals above it.
# Same top-W2e set unless fewer than W2e pass (then all passing are taken, as when P<=W2e). env TH (0 = off).
TH=[('static double fbSC=0,fbSF=0;','static double fbSC=0,fbSF=0;static float gThr=-1e30f;static double gTH=getenv("TH")?atof(getenv("TH")):0;'),
('PP[np++]=(uint32_t)pi<<9|t;}','PP[np]=(uint32_t)pi<<9|t;np+=PM[np]>=gThr;}'),
('PP[np++]=ph|(uint32_t)t;}','PP[np]=ph|(uint32_t)t;np+=PM[np]>=gThr;}','all'),
('size_t np=0;const bool useF=fbSF<.45*fbSC;fbSC=fbSF=0;for(int pi=0;pi<(int)cur.size();pi++){',
 'size_t np=0;const bool useF=fbSF<.45*fbSC;fbSC=fbSF=0;const int CS=cur.size(),S8=(CS+7)/8;const bool thOn=gTH>0&&CS>=512&&CS*4>W2e;gThr=-1e30f;for(int it=0;it<(thOn?8*S8:CS);it++){int pi=it;if(thOn){if(it<S8)pi=it*8;else{const int r=it-S8;pi=r/7*8+r%7+1;}if(pi>=CS)continue;if(it==S8&&np>256){const double q=gTH*W2e*S8/((double)np*CS);if(q<.9){samp.assign(pm.begin(),pm.begin()+np);const size_t kq=(size_t)(q*np);nth_element(samp.begin(),samp.begin()+kq,samp.end(),[](double a,double b){return a>b;});gThr=(float)samp[kq];}}}')]
# SPM: dfin candidate mask on the sparse-iid route too, with its own first-K (SPK0) and link-row size (SPHM); 0 = off
SPM=[('if(dOff)gK0=0,fbAG=8;','if(dOff)gK0=0,fbAG=8;{static int a=getenv("SPK0")?atoi(getenv("SPK0")):0,b=getenv("SPHM")?atoi(getenv("SPHM")):0;if(spIid&&a)gK0=a,gHM=b;}')]
# SPAG: sparse auction/fbFull period from env SPAG (default 8)
SPAG=[('if(spIid){fbHT=FBHT0;fbHB=FBHBSP0;fbAuction=1.0;fbAG=8;}','if(spIid){fbHT=FBHT0;fbHB=FBHBSP0;fbAuction=1.0;fbAG=getenv("SPAG")?atoi(getenv("SPAG")):8;}')]
# HPM: static per-word "has predecessors" mask; fbGenW2 runs the pred loop only for agents that have preds (exact)
HPM=[('static const uint64_t*gTMrow=nullptr;','static const uint64_t*gTMrow=nullptr;static std::vector<uint64_t>gHP;'),
('pS[t+1]=(int)pW.size();}','pS[t+1]=(int)pW.size();}gHP.assign(WD,0);for(int t=0;t<n;t++)if(pS[t+1]>pS[t])gHP[t>>6]|=1ULL<<(t&63);'),
('ck++;bool ok=true;\nif(F&4){for(int j=pS[t]','ck++;bool ok=true;\nif((F&4)&&((gHP[ww]>>b)&1)){for(int j=pS[t]')]
# SPHK: sparse lookahead list length from env SPHK (default 12)
SPHK=[('fbHK=dOff?12:getenv("KHK")?atoi(getenv("KHK")):8;','fbHK=dOff?(spIid&&getenv("SPHK")?atoi(getenv("SPHK")):12):getenv("KHK")?atoi(getenv("KHK")):8;')]
# SPD2: sparse candidate window from env SPD2 (default FBDSP0=200)
SPD2=[('const int FBD=(spIid?FBDSP0:KD2)','const int FBD=(spIid?(getenv("SPD2")?atoi(getenv("SPD2")):FBDSP0):KD2)')]
# SPFIN: bake sparse defaults (SPK0 16, SPHM 32, SPAG 32); env still overrides
SPFIN=[('atoi(getenv("SPK0")):0','atoi(getenv("SPK0")):16'),('atoi(getenv("SPHM")):0','atoi(getenv("SPHM")):32'),('fbAG=getenv("SPAG")?atoi(getenv("SPAG")):8;','fbAG=getenv("SPAG")?atoi(getenv("SPAG")):32;')]
