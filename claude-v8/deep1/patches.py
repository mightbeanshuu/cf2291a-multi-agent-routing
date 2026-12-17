# named patches: list of (old,new) on b3/v8k.cpp
INST=[
('static int fbInc=1,fbAG=KAG;','static int fbInc=1,fbAG=KAG;static long long gIH[6][8];'),
('for(int k=0;k<n;k++){if(timeUp())',
 'static const bool gInst=getenv("INST")!=nullptr;vector<short> wrk;if(gInst&&W>=1000){wrk.assign((size_t)n*n,0);vector<int> id(n);for(int a=0;a<n;a++){iota(id.begin(),id.end(),0);const float*w=Wt.data()+(size_t)a*n;sort(id.begin(),id.end(),[&](int x,int y){return w[x]>w[y];});for(int r=0;r<n;r++)wrk[(size_t)a*n+id[r]]=r;}}\nfor(int k=0;k<n;k++){if(timeUp())'),
('uniq.resize(We);}if(inc){pc.assign',
 'uniq.resize(We);}if(!wrk.empty()&&k>0){for(int id:uniq){const St&s0=cur[props[id]>>9];int t=props[id]&511,c0=0;for(int y=s0.minRank;y<t;y++)c0+=!placed(s0,y);int ob=c0<8?0:c0<16?1:c0<32?2:c0<64?3:c0<128?4:5;int r=s0.last>=0?wrk[(size_t)s0.last*n+t]:0;int rb=r<8?0:r<16?1:r<32?2:r<48?3:r<64?4:r<96?5:r<128?6:7;gIH[ob][rb]++;}}if(inc){pc.assign'),
('cerr<<"{\\"valid','if(getenv("INST")){for(int a=0;a<6;a++){cerr<<"IH ";for(int b=0;b<8;b++)cerr<<gIH[a][b]<<" ";cerr<<"\\n";}}cerr<<"{\\"valid'),
]

# HY: hybrid candidate generation. First HK0 unplaced (Smith order) fully; beyond that, up to the D2 window,
# only agents in the top-HM of the parent's W row (steered link value). Env HK0, HM (0 = off).
GENH=r'''
template<int F> static size_t fbGenH(const uint64_t*__restrict pl,int minRank,const int WD,const long long*__restrict oR,const long long*__restrict pR,const uint64_t*__restrict em,const uint64_t*__restrict fm,const long long*__restrict cO2,const long long*__restrict cP2,const long long*__restrict OP,const int*__restrict pS,const uint8_t*__restrict pW,const uint64_t*__restrict pM,const float*__restrict wrow,const short*__restrict aG,const double base,const double Hb,const double invB,const double ht,const long long room,const int D2,const int pi,float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf){
long long aO=0,aP=0;int cnt=0,found=0,w=minRank>>6,p=minRank,ck=0;const uint32_t ph=(uint32_t)pi<<9;
#define HEMIT(t,reg) {ck++;bool ok=true;if(F&2)ok=(fm[(t)>>6]>>((t)&63))&1;if((F&4)&&ok){for(int j=pS[t],e=pS[(t)+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}if(ok){found++;if((reg)<=room){PM[np]=base+(double)wrow[t]-invB*(double)(reg)+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=(reg);PP[np++]=ph|(uint32_t)(t);}}}
const int K0=gK0<D2?gK0:D2;
{uint64_t bits=~pl[w]&(~0ULL<<(minRank&63));
while(cnt<K0){while(!bits){if(++w>=WD)goto done;bits=~pl[w];}
const int t=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;const long long o=oR[t],q=pR[t],reg=o*aP-q*aO;HEMIT(t,reg);aO+=o;aP+=q;cnt++;p=t+1;}}
{const uint64_t*tm=gTMrow;long long dO=0,dP=0;int ww=p>>6;if(ww>=WD)goto done;uint64_t mlo=~0ULL<<(p&63);const long long cOp=cO2[p],cPp=cP2[p];
for(;ww<WD;ww++){uint64_t un=~pl[ww]&mlo,plc=pl[ww]&mlo;mlo=~0ULL;const int pc=__builtin_popcountll(un);uint64_t cand=un&tm[ww];bool stop=false;
if(cnt+pc>=D2){uint64_t u2=un;for(int i=D2-cnt;i>0;i--)u2&=u2-1;if(u2){const uint64_t lim=(u2&(0-u2))-1;cand&=lim;plc&=lim;}stop=true;cnt=D2;}else cnt+=pc;
while(cand){const int b=__builtin_ctzll(cand);cand&=cand-1;const uint64_t bl=plc&((1ULL<<b)-1);plc^=bl;for(uint64_t x=bl;x;x&=x-1){const int y=(ww<<6)+__builtin_ctzll(x);dO+=oR[y];dP+=pR[y];}
const int t=(ww<<6)+b;const long long AO=aO+(cO2[t]-cOp)-dO,AP=aP+(cP2[t]-cPp)-dP;const long long reg=oR[t]*AP-pR[t]*AO;HEMIT(t,reg);}
if(stop)break;if(ww+1<WD)for(uint64_t x=plc;x;x&=x-1){const int y=(ww<<6)+__builtin_ctzll(x);dO+=oR[y];dP+=pR[y];}}}
#undef HEMIT
done:cf[0]+=ck;cf[1]+=found;gHyC[0]+=ck;return np;}
struct FBR{'''
ARGS='s.pl,s.minRank,WD,oR.data(),pR.data(),R?EM.data()+(size_t)(restricted?dc:n-1)*WD:nullptr,FM.data()+(size_t)k*WD,cO2.data(),cP2.data(),OPv.data(),pS.data(),pW.data(),pM.data(),wrow,aLO,base,Hb,invB,fbHT*X.q,room,D2,pi,pm.data(),props.data(),pr.data(),np,cf);'
HY=[
('static int fbInc=1,fbAG=KAG;','static int fbInc=1,fbAG=KAG;static int gK0=getenv("HK0")?atoi(getenv("HK0")):0,gHM=getenv("HM")?atoi(getenv("HM")):0;static const uint64_t*gTMrow=nullptr;static long long gHyC[2];'),
('struct FBR{',GENH),
('while(eb){const int t=(ww<<6)+__builtin_ctzll(eb);eb&=eb-1;aO+=cO2[t]',
 'while(eb){if((F&16)&&cnt>=gK0){eb&=gTMrow[ww];if(!eb)break;}const int t=(ww<<6)+__builtin_ctzll(eb);eb&=eb-1;aO+=cO2[t]'),
('if(D1<D2||K>0)return{};',
 'if(D1<D2||K>0)return{};vector<uint64_t>TM;const bool useHy=gHM>0&&gK0>0;if(useHy){TM.assign((size_t)n*WD,0);vector<int>id(n);for(int a=0;a<n;a++){iota(id.begin(),id.end(),0);const float*w=Wt.data()+(size_t)a*n;const int m=min(gHM,n);partial_sort(id.begin(),id.begin()+m,id.end(),[&](int x,int y){return w[x]>w[y]||(w[x]==w[y]&&x<y);});for(int r=0;r<m;r++)TM[(size_t)a*WD+(id[r]>>6)]|=1ULL<<(id[r]&63);}}'),
('static decltype(&fbGen<0>) gTab[16]={',
 'static decltype(&fbGen<0>) gTabH[16]={fbGenH<0>,fbGenH<1>,fbGenH<2>,fbGenH<3>,fbGenH<4>,fbGenH<5>,fbGenH<6>,fbGenH<7>,fbGen<24>,fbGen<25>,fbGen<26>,fbGen<27>,fbGen<28>,fbGen<29>,fbGen<30>,fbGen<31>};static decltype(&fbGen<0>) gTab[16]={'),
('np=gTab[F]('+ARGS,
 'const size_t np0=np;const bool hy=useHy&&last>=0;if(hy)gTMrow=TM.data()+(size_t)last*WD;np=(hy?gTabH[F]:gTab[F])('+ARGS+'\nif(hy&&cf[1]<FBKMIN){np=np0;cf[0]=cf[1]=0;np=gTab[F]('+ARGS+'}'),
]

# HW: word-wise generator for BOTH paths (restricted F&8 and normal): per 64-bit word, unplaced count by popcount,
# candidates = unplaced & eligibility mask (em&fm or fm) & (offset<HK0 ? all : top-HM link mask); aO/aP from prefix sums
# minus placed agents (walked once). Same candidate set as fbGen when HK0>=D2 (window = first D2 unplaced).
GENW=r'''
template<int F> static size_t fbGenW(const uint64_t*__restrict pl,int minRank,const int WD,const long long*__restrict oR,const long long*__restrict pR,const uint64_t*__restrict em,const uint64_t*__restrict fm,const long long*__restrict cO2,const long long*__restrict cP2,const long long*__restrict OP,const int*__restrict pS,const uint8_t*__restrict pW,const uint64_t*__restrict pM,const float*__restrict wrow,const short*__restrict aG,const double base,const double Hb,const double invB,const double ht,const long long room,const int D2,const int pi,float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf){
long long dO=0,dP=0;int cnt=0,found=0,ck=0;const uint32_t ph=(uint32_t)pi<<9;const long long cOm=cO2[minRank],cPm=cP2[minRank];const uint64_t*__restrict tm=gTMrow;const int K0=gK0;
uint64_t mlo=~0ULL<<(minRank&63);
for(int ww=minRank>>6;ww<WD;ww++){uint64_t un=~pl[ww]&mlo,plc=pl[ww]&mlo;mlo=~0ULL;const int pc=__builtin_popcountll(un);
uint64_t el=un;if(F&8)el&=em[ww]&fm[ww];else if(F&2)el&=fm[ww];
if(cnt>=K0)el&=tm[ww];else if(cnt+pc>K0){uint64_t u2=un;for(int i=K0-cnt;i>0;i--)u2&=u2-1;const uint64_t lim=(u2&(0-u2))-1;el=(el&lim)|(el&~lim&tm[ww]);}
bool stop=false;if(cnt+pc>=D2){uint64_t u2=un;for(int i=D2-cnt;i>0;i--)u2&=u2-1;if(u2){const uint64_t lim=(u2&(0-u2))-1;el&=lim;plc&=lim;}stop=true;}
while(el){const int b=__builtin_ctzll(el);el&=el-1;const uint64_t bl=plc&((1ULL<<b)-1);plc^=bl;for(uint64_t x=bl;x;x&=x-1){const int y=(ww<<6)+__builtin_ctzll(x);dO+=oR[y];dP+=pR[y];}
const int t=(ww<<6)+b;const long long reg=oR[t]*(cP2[t]-cPm-dP)-pR[t]*(cO2[t]-cOm-dO);ck++;bool ok=true;
if(F&4){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}
if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=ph|(uint32_t)t;}}}
if(stop)break;cnt+=pc;if(ww+1<WD)for(uint64_t x=plc;x;x&=x-1){const int y=(ww<<6)+__builtin_ctzll(x);dO+=oR[y];dP+=pR[y];}}
cf[0]+=ck;cf[1]+=found;return np;}
struct FBR{'''
HW=[
('static int fbInc=1,fbAG=KAG;','static int fbInc=1,fbAG=KAG;static int gK0=getenv("HK0")?atoi(getenv("HK0")):0,gHM=getenv("HM")?atoi(getenv("HM")):0;static const uint64_t*gTMrow=nullptr;'),
('struct FBR{',GENW),
('if(D1<D2||K>0)return{};',
 'if(D1<D2||K>0)return{};vector<uint64_t>TM;const bool useHy=gK0>0;if(useHy){TM.assign((size_t)n*WD,0);vector<int>id(n);for(int a=0;a<n;a++){iota(id.begin(),id.end(),0);const float*w=Wt.data()+(size_t)a*n;const int m=min(gHM,n);partial_sort(id.begin(),id.begin()+m,id.end(),[&](int x,int y){return w[x]>w[y]||(w[x]==w[y]&&x<y);});for(int r=0;r<m;r++)TM[(size_t)a*WD+(id[r]>>6)]|=1ULL<<(id[r]&63);}}'),
('static decltype(&fbGen<0>) gTab[16]={',
 'static decltype(&fbGen<0>) gTabH[16]={fbGenW<0>,fbGenW<1>,fbGenW<2>,fbGenW<3>,fbGenW<4>,fbGenW<5>,fbGenW<6>,fbGenW<7>,fbGenW<8>,fbGenW<9>,fbGenW<10>,fbGenW<11>,fbGenW<12>,fbGenW<13>,fbGenW<14>,fbGenW<15>};static decltype(&fbGen<0>) gTab[16]={'),
('np=gTab[F]('+ARGS,
 'const size_t np0=np;const bool hy=useHy&&last>=0;if(hy)gTMrow=TM.data()+(size_t)last*WD;np=(hy?gTabH[F]:gTab[F])('+ARGS+'\nif(hy&&cf[1]<FBKMIN){np=np0;cf[0]=cf[1]=0;np=gTab[F]('+ARGS+'}'),
]

# DIV: instrumentation — distinct placed sets among survivors (main round, W>=1000)
DIV=[
('static int fbInc=1,fbAG=KAG;','static int fbInc=1,fbAG=KAG;static long long gDv[3];'),
('if(nxt.empty())return{};cur.swap(nxt);',
 'if(nxt.empty())return{};if(W>=1000&&nxt.size()>100){vector<uint64_t>hs;for(auto&c:nxt)hs.push_back(c.h);sort(hs.begin(),hs.end());gDv[0]+=unique(hs.begin(),hs.end())-hs.begin();gDv[1]+=nxt.size();}cur.swap(nxt);'),
('cerr<<"{\\"valid','cerr<<"DIV "<<gDv[0]/(double)max(1LL,gDv[1])<<"\\n";cerr<<"{\\"valid'),
]

# HKE: lookahead list length from env KHK (default 12)
HKE=[('fbHK=12;','fbHK=getenv("KHK")?atoi(getenv("KHK")):12;')]

# HKM: hybrid fallback threshold from env HKM (default FBKMIN=8): full regeneration only if fewer eligible found
HKMP=[('if(hy&&cf[1]<FBKMIN){','if(hy&&cf[1]<gHKM){'),('static const uint64_t*gTMrow=nullptr;','static const uint64_t*gTMrow=nullptr;static int gHKM=getenv("HKM")?atoi(getenv("HKM")):8;')]

# HW2: like HW but when the D2 window holds fewer than HKM (default 8) eligible candidates, continue past D2 over ALL
# eligible agents (no link mask) until HKM are found, like the original fbGen; no full-regeneration fallback.
GENW2=GENW.replace('fbGenW','fbGenW2').replace(
"bool stop=false;if(cnt+pc>=D2){uint64_t u2=un;for(int i=D2-cnt;i>0;i--)u2&=u2-1;if(u2){const uint64_t lim=(u2&(0-u2))-1;el&=lim;plc&=lim;}stop=true;}",
"uint64_t bm=0;if(cnt>=D2)bm=~0ULL,el=el0;else if(cnt+pc>=D2){uint64_t u2=un;for(int i=D2-cnt;i>0;i--)u2&=u2-1;if(u2){const uint64_t lim=(u2&(0-u2))-1;el=(el&lim)|(el0&~lim);bm=~lim;}}"
).replace("uint64_t el=un;if(F&8)el&=em[ww]&fm[ww];else if(F&2)el&=fm[ww];",
"uint64_t el=un;if(F&8)el&=em[ww]&fm[ww];else if(F&2)el&=fm[ww];const uint64_t el0=el;"
).replace("while(el){const int b=__builtin_ctzll(el);el&=el-1;",
"while(el){const int b=__builtin_ctzll(el);if(((bm>>b)&1)&&found>=gHKM)goto done;el&=el-1;"
).replace("if(stop)break;cnt+=pc;","cnt+=pc;").replace("cf[0]+=ck;cf[1]+=found;return np;}","done:cf[0]+=ck;cf[1]+=found;return np;}")
assert GENW2.count('done:')==1 and 'stop' not in GENW2
HW2=[(a,b) for a,b in HW if a!='struct FBR{']
HW2=[('struct FBR{',GENW2)]+[(a,b.replace('fbGenW','fbGenW2').replace('if(hy&&cf[1]<FBKMIN){','if(hy&&!cf[1]){')) for a,b in HW2]
HW2=[(a,b.replace('static const uint64_t*gTMrow=nullptr;','static const uint64_t*gTMrow=nullptr;static int gHKM=getenv("HKM")?atoi(getenv("HKM")):8;')) for a,b in HW2]

# NOSP: hybrid off on the sparse-iid family (#10/#23 route)
NOSP=[('const bool spIid=sparseGain&&!pathFam;','const bool spIid=sparseGain&&!pathFam;if(spIid)gK0=0;')]

# HKE2: KHK (lookahead list length) for non-sparse only
HKE2=[('fbHK=12;','fbHK=spIid?12:getenv("KHK")?atoi(getenv("KHK")):12;')]

# NOSP2: hybrid and fbAG override both off on sparse-iid
NOSP2=[('const bool spIid=sparseGain&&!pathFam;','const bool spIid=sparseGain&&!pathFam;if(spIid)gK0=0,fbAG=8;')]

# WMUL: soft-controller width cap multiplier from env KWM (default 3); allocations scale with this cap
WMUL=[('Wm=(int)min<double>(FBWMAX,max(200.0,Wp*3));','Wm=(int)min<double>(FBWMAX,max(200.0,Wp*(getenv("KWM")?atof(getenv("KWM")):3)));')]

# FIN: bake the chosen defaults (HK0 16, HM 16, KAG 32, KHK 8, KWM 2) — env still overrides
FIN=[('gK0=getenv("HK0")?atoi(getenv("HK0")):0','gK0=getenv("HK0")?atoi(getenv("HK0")):16'),('gHM=getenv("HM")?atoi(getenv("HM")):0','gHM=getenv("HM")?atoi(getenv("HM")):16'),
('KAG=getenv("KAG")?atoi(getenv("KAG")):8','KAG=getenv("KAG")?atoi(getenv("KAG")):32'),('getenv("KHK")?atoi(getenv("KHK")):12;','getenv("KHK")?atoi(getenv("KHK")):8;'),('atof(getenv("KWM")):3','atof(getenv("KWM")):2')]

# GATE: all deep1 changes only when n >= KN (env, default 340); smaller tests run the base beam exactly
GATE=[('const bool spIid=sparseGain&&!pathFam;','const bool spIid=sparseGain&&!pathFam;const bool dOff=spIid||n<(getenv("KN")?atoi(getenv("KN")):340);if(dOff)gK0=0,fbAG=8;'),
('fbHK=12;','fbHK=dOff?12:getenv("KHK")?atoi(getenv("KHK")):8;'),
('Wm=(int)min<double>(FBWMAX,max(200.0,Wp*3));','Wm=(int)min<double>(FBWMAX,max(200.0,Wp*(dOff?3:getenv("KWM")?atof(getenv("KWM")):2)));')]
GFIN=[('gK0=getenv("HK0")?atoi(getenv("HK0")):0','gK0=getenv("HK0")?atoi(getenv("HK0")):16'),('gHM=getenv("HM")?atoi(getenv("HM")):0','gHM=getenv("HM")?atoi(getenv("HM")):16'),
('KAG=getenv("KAG")?atoi(getenv("KAG")):8','KAG=getenv("KAG")?atoi(getenv("KAG")):32')]
