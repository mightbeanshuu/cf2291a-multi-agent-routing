# mk.py OUT.cpp [KEY=VAL ...] : c5 (compact beam = v14K1 beam) + ROUTE_CLOCK knob + family-specialisation patches.
# dev knobs (env, read at run time when DEV=1, else baked defaults from KEY=VAL):
#   GS  : sparse strong-link threshold (raw S); 0 = off (c5 behaviour)
#   GF  : near window (raw ranks from minRank) always allowed when GS on
#   D2S : sparse child range (FBD2SP0)
import sys
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
outp=sys.argv[1];P=dict(a.split('=',1) for a in sys.argv[2:] if '=' in a)
src=open(R+'/claude-v8/compact/c5.cpp').read()
def rep(a,b,c=1):
    global src
    assert src.count(a)==c,(a[:80],src.count(a));src=src.replace(a,b)
dev=P.get('DEV','0')=='1'
def K(name,d):
    return '(getenv("ROUTE_%s")?atof(getenv("ROUTE_%s")):(%s))'%(name,name,d) if dev else str(P.get(name,d))
L0=src.split('\n')[0];src=src.replace(L0,'// fspec %s'%(' '.join(sys.argv[2:])),1)
# judge-equivalent clock
rep('auto elapsed=[&](){double wall=chrono::duration<double>(Clock::now()-start).count();return max(processCpuSeconds()-cpu0,wall*limit/wallCap);};',
    'const double CLK=getenv("ROUTE_CLOCK")?atof(getenv("ROUTE_CLOCK")):1.0;auto elapsed=[&](){double wall=chrono::duration<double>(Clock::now()-start).count();return CLK*max(processCpuSeconds()-cpu0,wall*limit/wallCap);};')
# ---- sparse: strong-link candidate mask (gm) ----
rep('static std::vector<float> gARC;','static double fbGS=0;static int fbGF=8;static std::vector<float> gARC;')
rep('vector<uint64_t> EM((size_t)n*WD,0)',
    'vector<uint64_t> GMk;if(fbGS>0){GMk.assign((size_t)n*WD,0);for(int a=0;a<n;a++){const double*sr=I.S+(size_t)sm[a]*n;for(int b=0;b<n;b++)if(b!=a&&sr[sm[b]]>=fbGS)GMk[(size_t)a*WD+(b>>6)]|=1ULL<<(b&63);}}uint64_t eL[8];\nvector<uint64_t> EM((size_t)n*WD,0)')
rep('{const bool R=restricted||useF;',
    '{bool R=restricted||useF;const uint64_t*emp=R?EM.data()+(size_t)(restricted?dc:n-1)*WD:nullptr;if(fbGS>0&&last>=0&&!restricted){const uint64_t*e0=EM.data()+(size_t)(n-1)*WD,*g=GMk.data()+(size_t)last*WD;for(int w=0;w<WD;w++){const int a=s.minRank+fbGF-(w<<6);eL[w]=e0[w]&(g[w]|(a<=0?0:a>=64?~0ULL:((1ULL<<a)-1)));}emp=eL;R=true;}')
rep('np=gTab[F](s.pl,s.minRank,WD,oR.data(),pR.data(),R?EM.data()+(size_t)(restricted?dc:n-1)*WD:nullptr,',
    'np=gTab[F](s.pl,s.minRank,WD,oR.data(),pR.data(),emp,')
rep('if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}','if(!restricted&&emp!=eL){fbSC+=cf[0];fbSF+=cf[1];}')
rep('#define FBD2SP0 200','#define FBD2SP0 %s'%K('D2S',200))
rep('#define FBD1SP0 200','#define FBD1SP0 FBD2SP0')
rep('#define FBDSP0 200','#define FBDSP0 FBD2SP0')
rep('fbHT=FBHT0;fbHB=(spIid?FBHBSP0:FBHB0);fbHK=12;','fbHT=FBHT0;fbHB=(spIid?FBHBSP0:FBHB0);fbHK=12;fbGS=spIid?%s:0;fbGF=(int)%s;'%(K('GS',0),K('GF',8)))
rep('fbRd=7;fbHG=0;fbHM=0;','fbGS=0;fbRd=7;fbHG=0;fbHM=0;')
# ---- sparse: decreasing width profile We = We0*exp(-PB*k/n) under the time controller ----
rep('static double fbGS=0;','static double fbGS=0,fbPB=0;')
rep('if(ctl)ctT=fbClock();','if(ctl)ctT=fbClock();double pW0=We;auto pw=[&](int j){return exp(-fbPB*j/(double)n);};const bool prf=fbPB>0&&ctl;if(prf){double z=0;for(int j=0;j<n;j++)z+=pw(j);pW0=We*n/z;We=(int)min((double)W,pW0);}')
rep('if(c>1e-9){const double f=min(1.25,max(0.6,want/c));We=(int)max(64.0,min((double)W,We*f));}ctT=now;ctK=k;}',
    'if(c>1e-9){if(prf){double wa=0,sr=0;for(int j=ctK;j<k;j++)wa+=pw(j);for(int j=k;j<n;j++)sr+=pw(j);const double f=min(1.25,max(0.6,((fbSoft-now)/sr)/(c*(k-ctK)/wa)));pW0*=f;}else{const double f=min(1.25,max(0.6,want/c));We=(int)max(64.0,min((double)W,We*f));}}ctT=now;ctK=k;}\nif(prf&&!sprint)We=(int)max(64.0,min((double)W,pW0*pw(k)));')
rep('fbGS=spIid?','fbPB=spIid?%s:0;fbGS=spIid?'%K('PB',0))
rep('fbGS=0;fbRd=7;','fbGS=0;fbPB=0;fbRd=7;')
# ---- precedence: per-state ready mask ok[] (unplaced agents whose preds are all placed) -> gen walks ok & window, no pred checks ----
rep('static double fbGS=0,','static int fbPE=0;static double fbGS=0,')
rep('struct St{uint64_t pl[8],pq[8];','struct St{uint64_t pl[8],pq[8],ok[8];')
rep('vector<int> rord(n);iota(rord.begin(),rord.end(),0);','const bool PE=fbPE&&anyPred;vector<int> sS(n+1,0),sV;if(PE){vector<vector<int>> sc(n);for(int v=0;v<n;v++)for(int u:(*I.preds)[v])sc[rk[u]].push_back(rk[v]);for(int t=0;t<n;t++){for(int v:sc[t])sV.push_back(v);sS[t+1]=(int)sV.size();}}\nvector<int> rord(n);iota(rord.begin(),rord.end(),0);')
rep('s.cost=Csm;s.last=-1;','if(PE)for(int t=0;t<n;t++)if(pS[t]==pS[t+1])s.ok[t>>6]|=1ULL<<(t&63);s.cost=Csm;s.last=-1;')
rep('if(fbGS>0&&last>=0&&!restricted){','if(PE){const uint64_t*e0=emp?emp:EM.data()+(size_t)(n-1)*WD;for(int w=0;w<WD;w++)eL[w]=e0[w]&s.ok[w];emp=eL;R=true;}\nif(fbGS>0&&last>=0&&!restricted){')
rep('|(anyPred?4:0);','|(anyPred&&!PE?4:0);')
rep('c.pl[t>>6]|=1ULL<<(t&63);c.pq[','c.pl[t>>6]|=1ULL<<(t&63);if(PE){c.ok[t>>6]&=~(1ULL<<(t&63));for(int e=sS[t];e<sS[t+1];e++){const int v=sV[e];bool r=true;for(int j=pS[v],je=pS[v+1];j<je;j++)if(pM[j]&~c.pl[pW[j]]){r=false;break;}if(r)c.ok[v>>6]|=1ULL<<(v&63);}}c.pq[')
rep('fbPB=spIid?','fbPE=(int)%s;fbPB=spIid?'%K('PE',0))
rep('fbGS=0;fbPB=0;','fbGS=0;fbPB=0;fbPE=0;')
# ---- sparse gen path: GP=1 -> masked states use the sequential path with fm = FM[k] & (strong|near) (same candidates, no placed-bit walk) ----
rep('static int fbPE=0;','static int fbPE=0,fbGP=0;')
rep('emp=eL;R=true;}\nif(fbGS>0&&last>=0&&!restricted){const uint64_t*e0=EM.data()+(size_t)(n-1)*WD,','emp=eL;R=true;}\nconst uint64_t*fmp=FM.data()+(size_t)k*WD;bool gp=false;\nif(fbGS>0&&last>=0&&!restricted){const uint64_t*e0=fbGP?fmp:EM.data()+(size_t)(n-1)*WD,')
rep('emp=eL;R=true;}const int F=','if(fbGP){fmp=eL;gp=true;emp=nullptr;R=false;}else{emp=eL;R=true;}}const int F=')
rep('const int F=(inc?1:0)|(R?8:(maxL>k?2:0))','const int F=(inc?1:0)|(R?8:(maxL>k||gp?2:0))')
rep('FM.data()+(size_t)k*WD,cO2.data()','fmp,cO2.data()')
rep('fbPE=(int)','fbGP=(int)%s;fbPE=(int)'%K('GP',0))
open(outp,'w').write(src);print(len(src.encode()),'bytes')
