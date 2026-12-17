#!/usr/bin/env python3
# ap.py IN OUT [diag]  -- approximate-speedup patches on hr1 (conv_cd/m7g_hr.cpp), all env-gated (defaults = hr1 behaviour).
#  AXPF f  : parents ranked by key offset (base+Hb); only the top fraction f get the full scan window D2
#  AXPD d  : D2 for the other parents (0 = skip them entirely)
#  AXLZ f  : skip fbUpd (lookahead refresh) for the lowest-key fraction f of children (stale until next fbFull)
#  AXSL m  : one-pass selection: threshold targets m*We proposals, no nth to W2e; uniq capped at min(W,AXSC*We) without nth
#  AXSC c  : cap multiplier for AXSL (default 1.0 -> nth only if uniq > We)
#  AXSN s  : sample size for the threshold (default 4096)
#  AXAG g  : auction / fbFull period override (fbAG)
#  AXD2 x  : scale the generation window D2 (dense 128, sparse 200) by x for all parents
#  AXS 1   : stats (parent-rank deciles: proposals, survivors, survivor emission index) + beam CPU to stderr
#  "diag" as 3rd arg also applies construct/patch.py diag+knobs (CW pinned width, raw beam output).
import sys, importlib.util
src = open(sys.argv[1]).read()
def rep(s, a, b, count=1):
    c = s.count(a)
    if c != count: raise SystemExit('anchor %r found %d times' % (a, c))
    return s.replace(a, b)
if len(sys.argv) > 3 and sys.argv[3] == 'diag':
    spec = '/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/construct/patch.py'
    src0 = open(spec).read().split("for nm in names:")[0]
    ns = {'sys': sys, '__name__': 'cp'}; saved = sys.argv; sys.argv = [saved[0], saved[1], '/dev/null']
    exec(compile(src0, 'cpatch', 'exec'), ns); sys.argv = saved
    FB = 'template<class TU>static std::vector<int>fastBeam'
    src = rep(src, FB, 'static int gTN=1;' + FB)
    src = ns['P']['diag'](src); src = ns['P']['knobs'](src)
    src = src.replace('.minRank', '.Kq4')
FB = 'template<class TU>static std::vector<int>fastBeam'
src = rep(src, FB, '''static double axE(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}
static double AXPF=axE("AXPF",1),AXPD=axE("AXPD",0),AXLZ=axE("AXLZ",0),AXSL=axE("AXSL",0),AXSC=axE("AXSC",1),AXD2=axE("AXD2",1);
static int AXS=(int)axE("AXS",0),AXAG=(int)axE("AXAG",0),AXSN=(int)axE("AXSN",4096);
static long long axSt[10][7],axPr[10],axPa[10],axSu[10],axHas[10],axLv=0,axEt[4][3];
''' + FB)
src = '#include <cstdlib>\n#include <cstdio>\n#include <ctime>\n' + src
# beam CPU timer
src = rep(src, 'const int n=I.n,WD=(n+63)>>6;', 'const int n=I.n,WD=(n+63)>>6;const clock_t axC0=clock();if(AXAG>0)fbAG=AXAG;D2=(int)(D2*AXD2+.5);')
src = rep(src, 'vector<int>sel,uniq,sB;', 'vector<int>sel,uniq,sB;vector<float>axB,axB2,axL,axWm(n,-1e30f);for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(b!=a)axWm[a]=max(axWm[a],Wt[(size_t)a*n+b]);vector<size_t>axS;')
# parent ranking pre-pass
src = rep(src, 'const double pOff=cur[0].val-invB*(double)cur[0].cost;size_t np=0;',
 'const double pOff=cur[0].val-invB*(double)cur[0].cost;size_t np=0;'
 'axB.resize(cur.size());axS.assign(cur.size()+1,0);float axT=-3e38f;'
 'if(AXPF<1||AXS){for(size_t i=0;i<cur.size();i++){const St&s=cur[i];double b=s.val-invB*(double)s.cost-pOff;if(inc)b+=fbHT*(xD[(size_t)s.hist*2]+xD[(size_t)s.hist*2+1]);axB[i]=(float)b;}'
 'if(AXPF<1&&cur.size()>=64){axB2=axB;size_t r=(size_t)(AXPF*axB2.size());if(r<axB2.size()){nth_element(axB2.begin(),axB2.begin()+r,axB2.end(),[](float a,float b){return a>b;});axT=axB2[r];}}}')
src = rep(src, 'Hb=fbHT*(xD[z*2]+xD[z*2+1]);}if((s.Kq4>>6)>=WD)continue;',
 'Hb=fbHT*(xD[z*2]+xD[z*2+1]);}axS[pi]=np;int axD2=D2;if(axB[pi]<axT){if(AXPD<=0)continue;axD2=(int)AXPD;}if((s.Kq4>>6)>=WD)continue;')
src = rep(src, ',room,D2,pi,', ',room,axD2,pi,')
src = rep(src, '}const size_t P=np;', '}const size_t P=np;axS[cur.size()]=np;')
# one-pass selection
src = rep(src, 'const size_t SN=4096;', 'const size_t SN=AXSN;')
src = rep(src, 'size_t want=(size_t) min<double>(samp.size()-1,(double)samp.size()*(1.2*W2e/(double)P)+8);',
 'size_t want=(size_t) min<double>(samp.size()-1,AXSL>0?(double)samp.size()*(AXSL*We/(double)P):(double)samp.size()*(1.2*W2e/(double)P)+8);')
src = rep(src, 'if((int)sel.size()>W2e){nth_element(sel. begin(),sel. begin()+W2e,', 'const int axW2=AXSL>0&&(int)sel.size()<(int)P?(int)(AXSL*We*1.5):W2e;if((int)sel.size()>axW2){nth_element(sel. begin(),sel. begin()+axW2,')
src = rep(src, 'sel.resize(W2e);', 'sel.resize(axW2);')
src = rep(src, 'if((int)sel.size()<W2e){sel.resize(P);', 'if((int)sel.size()<(AXSL>0?(int)(.9*We):W2e)){sel.resize(P);')
src = rep(src, 'if((int)uniq.size()>We){nth_element(uniq. begin(),uniq. begin()+We,', 'const int axWe=AXSL>0?min(W,(int)(AXSC*We)):We;if((int)uniq.size()>axWe){nth_element(uniq. begin(),uniq. begin()+axWe,')
src = rep(src, 'uniq.resize(We);}', 'uniq.resize(axWe);}')
# stats
src = rep(src, 'uniq.resize(axWe);}', '''uniq.resize(axWe);}if(AXS&&W>500){const size_t C=cur.size();vector<int>ord(C);iota(ord.begin(),ord.end(),0);sort(ord.begin(),ord.end(),[&](int a,int b){return axB[a]>axB[b];});vector<int>dec(C);for(size_t r=0;r<C;r++)dec[ord[r]]=(int)(r*10/C);vector<char>has(C,0);
for(int id:uniq){int p=props[id]>>9;has[p]=1;int d=dec[p];axSu[d]++;size_t pos=id-axS[p];int b=pos<2?0:pos<4?1:pos<8?2:pos<16?3:pos<32?4:pos<64?5:6;axSt[d][b]++;}
for(size_t p=0;p<C;p++){axPa[dec[p]]++;axPr[dec[p]]+=axS[p+1]-axS[p];axHas[dec[p]]+=has[p];}axLv++;
{float cut=3e38f;for(int id:uniq)cut=min(cut,pm[id]);vector<char>isS(P,0);for(int id:uniq)isS[id]=1;double GM=-1e30;
for(size_t p=0;p<C;p++){const int L=cur[p].last;for(size_t i=axS[p];i<axS[p+1];i++){const int t=props[i]&511;double ex=pm[i]-axB[p]-(L>=0?Wt[(size_t)L*n+t]:0)+invB*(double)pr[i];GM=max(GM,ex);}}
const double Ms[4]={0,.0005,.001,.002};
for(int mi=0;mi<4;mi++)for(size_t p=0;p<C;p++){const int L=cur[p].last;const double bb=axB[p]+(L>=0?axWm[L]:0)+GM;bool stop=false;for(size_t i=axS[p];i<axS[p+1];i++){if(!stop&&bb-invB*(double)pr[i]<cut-Ms[mi])stop=true;axEt[mi][0]++;if(stop){axEt[mi][1]++;axEt[mi][2]+=isS[i];}}}}}''')
# lazy lookahead refresh: low-key children skip fbUpd
src = rep(src, 'if(inc){pc.assign(cur.size(),0);', 'float axLT=-3e38f;if(AXLZ>0&&uniq.size()>=64){axL.resize(uniq.size());for(size_t i=0;i<uniq.size();i++)axL[i]=pm[uniq[i]];size_t r=(size_t)((1-AXLZ)*axL.size());if(r<axL.size()){nth_element(axL.begin(),axL.begin()+r,axL.end(),[](float a,float b){return a>b;});axLT=axL[r];}}if(inc){pc.assign(cur.size(),0);')
src = rep(src, '}fbUpd(X,c.pl,t,lo,d);', '}if(!(pm[id]<axLT))fbUpd(X,c.pl,t,lo,d);')
src = rep(src, 'if(nxt.empty())return{};cur.swap(nxt);}', '''if(nxt.empty())return{};cur.swap(nxt);}
if((AXS||getenv("AXT"))&&W>500){fprintf(stderr,"AXT W %d n %d cpu %.4f\\n",W,n,(double)(clock()-axC0)/CLOCKS_PER_SEC);}
if(AXS&&W>500&&axLv){for(int mi=0;mi<4;mi++)fprintf(stderr,"ET margin %d: props %lld after-stop %.1f%% survivors-after-stop %lld\\n",mi,axEt[mi][0],100.*axEt[mi][1]/max(1LL,axEt[mi][0]),axEt[mi][2]);memset(axEt,0,sizeof axEt);fprintf(stderr,"AXS levels %lld\\n dec parents props/par surv has%% | surv by emit idx 0-1 2-3 4-7 8-15 16-31 32-63 64+\\n",axLv);for(int d=0;d<10;d++){fprintf(stderr," %d %lld %.1f %lld %.1f |",d,axPa[d],axPr[d]/(double)max(1LL,axPa[d]),axSu[d],100.*axHas[d]/max(1LL,axPa[d]));for(int b=0;b<7;b++)fprintf(stderr," %lld",axSt[d][b]);fprintf(stderr,"\\n");}memset(axSt,0,sizeof axSt);memset(axPr,0,sizeof axPr);memset(axPa,0,sizeof axPa);memset(axSu,0,sizeof axSu);memset(axHas,0,sizeof axHas);axLv=0;}''')
# phase timers (AXS only)
src = rep(src, 'static double axE(', 'static unsigned long long axPh[5];static int AXP=getenv("AXP")!=0;static inline unsigned long long axNow(){return clock_gettime_nsec_np(CLOCK_UPTIME_RAW);}static double axE(')
src = rep(src, 'weSum+=We;', 'weSum+=We;unsigned long long axq=AXP?axNow():0;')
src = rep(src, 'const double pOff=cur[0].val-invB*(double)cur[0].cost;size_t np=0;', 'if(AXP){unsigned long long z=axNow();axPh[0]+=z-axq;axq=z;}const double pOff=cur[0].val-invB*(double)cur[0].cost;size_t np=0;')
src = rep(src, '}const size_t P=np;', '}if(AXP){unsigned long long z=axNow();axPh[1]+=z-axq;axq=z;}const size_t P=np;')
src = rep(src, 'for(size_t ui=0;ui<uniq.size();ui++){', 'if(AXP){unsigned long long z=axNow();axPh[2]+=z-axq;axq=z;}for(size_t ui=0;ui<uniq.size();ui++){')
src = rep(src, 'if(nxt.empty())return{};cur.swap(nxt);}', 'if(AXP){unsigned long long z=axNow();axPh[3]+=z-axq;axq=z;}if(nxt.empty())return{};cur.swap(nxt);}')
src = rep(src, 'if((AXS||getenv("AXT"))&&W>500){', 'if(AXP&&W>500){fprintf(stderr,"PHASE auc/full %.3f gen %.3f sel %.3f child %.3f s\\n",axPh[0]*1e-9,axPh[1]*1e-9,axPh[2]*1e-9,axPh[3]*1e-9);memset(axPh,0,sizeof axPh);}if((AXS||getenv("AXT"))&&W>500){')
src = rep(src, 'if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}', 'if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}if(AXP){axGc[0]++;axGc[1]+=cf[0];axGc[2]+=cf[1];axGc[3]+=restricted;axGc[4]+=R;}')
src = rep(src, 'static unsigned long long axPh[5];', 'static unsigned long long axPh[5];static long long axGc[5];')
src = rep(src, 'memset(axPh,0,sizeof axPh);', 'fprintf(stderr,"GEN parents %lld scanned/par %.1f ok/par %.1f restricted %.1f%% Rpath %.1f%%\\n",axGc[0],axGc[1]/(double)axGc[0],axGc[2]/(double)axGc[0],100.*axGc[3]/axGc[0],100.*axGc[4]/axGc[0]);memset(axGc,0,sizeof axGc);memset(axPh,0,sizeof axPh);')
open(sys.argv[2], 'w').write(src)
print('ok', sys.argv[2])
