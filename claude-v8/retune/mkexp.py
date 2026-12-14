# mkexp.py OUT.cpp : v14SC readable source (speed/r4/w16.cpp + clu2/rel_d.h gate, as build_sc.py) with env knobs
# and ROUTE_TS clock scale (elapsed() multiplied by TS => emulates a judge TS x slower with limit 4.75 unchanged).
# Defaults reproduce v14SC exactly.
import sys
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
src=open(R+'/claude-v8/speed/r4/w16.cpp').read()
fn=open(R+'/claude-v8/clu2/rel_d.h').read()
def rep(s,a,b,cnt=1):
    assert s.count(a)==cnt,(a,s.count(a));return s.replace(a,b)
EV='#define EV(nm,d) (getenv("ROUTE_" #nm)?atof(getenv("ROUTE_" #nm)):(d))\n'
src=EV+src
for a,b in [('#define FBWMAX0 12000','#define FBWMAX0 EV(FBWMAX,12000)'),('#define FBHT0 0.5','#define FBHT0 EV(FBHT,0.5)'),
 ('#define FBHB0 64','#define FBHB0 EV(FBHB,64)'),('#define FINSEC 3.2','#define FINSEC EV(FINSEC,3.2)'),('#define FINCAP (.8)','#define FINCAP EV(FINCAP,.8)'),('#define BEAMW 256','#define BEAMW EV(BEAMW,256)'),
 ('#define FBSECSP0 4.2','#define FBSECSP0 EV(FBSECSP,4.2)'),('#define FBROUNDS0 2','#define FBROUNDS0 EV(FBROUNDS,2)'),('#define FBSECORD0 4.3','#define FBSECORD0 EV(FBSECORD,4.3)'),
 ('#define FBHG10 0.6','#define FBHG10 EV(FBHG1,0.6)'),('#define FBHB10 96','#define FBHB10 EV(FBHB1,96)'),('#define FBHBSP0 128','#define FBHBSP0 EV(FBHBSP,128)')]:
    src=rep(src,a,b)
src=rep(src,'min<double>(FBSECORD0,limit-elapsed()-.35):min<double>(FBSECSP0,limit-elapsed()-.4)','min<double>(FBSECORD0,limit-elapsed()-EV(FBTO,.35)):min<double>(FBSECSP0,limit-elapsed()-EV(FBTS,.4))')
src=rep(src,'fbHM=4;','fbHM=EV(FBHM1,4);',2)
src=rep(src,'auto elapsed=[&](){double wall=chrono::duration<double>(Clock::now()-start).count();return max(processCpuSeconds()-cpu0,wall*limit/wallCap);};',
 'const double TS=EV(TS,1.0);fbAG=EV(FBAG,8);auto elapsed=[&](){double wall=chrono::duration<double>(Clock::now()-start).count();return TS*max(processCpuSeconds()-cpu0,wall*limit/wallCap);};')
src=rep(src,'double deadline=limit-min(.12,limit*.08);','double deadline=limit-min(EV(FINB,.12),limit*.08);')
src=rep(src,'elapsed()<limit-min(.035,limit*.04)','elapsed()<limit-min(EV(FIND,.035),limit*.04)')
src=rep(src,'const double R0F=getenv("ROUTE_R0F")?atof(getenv("ROUTE_R0F")):R0F0;','const double R0F=getenv("ROUTE_R0F")?atof(getenv("ROUTE_R0F")):R0F0;const double WF0=EV(WF0,.85),WF1=EV(WF1,.74);')
src=rep(src,'Wp*(rd>0&&!spIid?.74:.85)','Wp*(rd>0&&!spIid?WF1:WF0)')
# diagnostics to stderr
src=rep(src,'fbSecUsed=elapsed()-fb0;','fbSecUsed=elapsed()-fb0;if(getenv("ROUTE_DBG"))fprintf(stderr,"FB fam=%s rounds=%d fb0=%.3f sec=%.3f W=%d lam=%.2f sc=%.4f\\n",ordFam?"ord":spIid?"spiid":"other",rounds,fb0,fbSecUsed,fbWUsed,fbLam,fbScore);')
src=rep(src,'if(getenv("ROUTE_NOCORR"))corrFam=false;','if(getenv("ROUTE_NOCORR"))corrFam=false;if(getenv("ROUTE_DBG"))fprintf(stderr,"CORR %d PATH %d SP %d t=%.3f\\n",(int)corrFam,(int)pathFam,(int)sparseGain,elapsed());')
# clustered annealer knobs
fn=rep(fn,'const double T0=15,T1=6,PG=.3;','const double T0=EV(CT0,15),T1=EV(CT1,6),PG=EV(CPG,.3);')
fn=rep(fn,'thM=(uint32_t)(.3*4294967295.0)','thM=(uint32_t)(EV(CPM,.3)*4294967295.0)')
fn=rep(fn,'const int DM=(int)120,LM=(int)4,K=8,BD=(int)120;','const int DM=(int)EV(CDM,120),LM=(int)EV(CLM,4),K=8,BD=(int)120;')
src=rep(src,'int main(){',fn+'int main(){')
gate='''if(n>40&&!getenv("ROUTE_NOLS")){double a1=0,a2=0,a3=0,a4=0,a5=0,np=double(n)*(n-1);for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b){double x=S[a][b],y=S[b][a];a1+=x;a2+=y;a3+=x*x;a4+=y*y;a5+=x*y;}
double vx=a3/np-(a1/np)*(a1/np),vy=a4/np-(a2/np)*(a2/np);if(vx>1e-9&&vy>1e-9&&(a5/np-(a1/np)*(a2/np))/sqrt(vx*vy)>.3){
vector<int> hb=hbLS(n,L,B,Q,o,pin,pout,S,R,out,in,l,r,elapsed,limit-EV(CEND,.02),getenv("ROUTE_SEED")?strtoull(getenv("ROUTE_SEED"),nullptr,10):2291ULL,p);
if(getenv("ROUTE_DBG"))fprintf(stderr,"FB fam=clu\\n");
if(!hb.empty()){string s;for(int k=0;k<n;k++){s+=to_string(hb[k]+1);s+=(k+1==n?'\\n':' ');}fputs(s.c_str(),stdout);return 0;}}}
'''
src=rep(src,'struct Eval{ll c=0;double g=0,e=0;};',gate+'struct Eval{ll c=0;double g=0,e=0;};')
src=rep(src,'cerr<<"{\\"valid\\":"','if(getenv("ROUTE_DBG"))fprintf(stderr,"FIN sparse=%d t=%.3f\\n",(int)sparseGain,elapsed());cerr<<"{\\"valid\\":"')
open(sys.argv[1],'w').write(src)
