#!/usr/bin/env python3
# builds r2.cpp = ../../v14k.cpp + env knobs (defaults reproduce v14k exactly)
import re
src=open('../../v14k.cpp').read()
def rep(a,b,cnt=1):
    global src
    assert src.count(a)==cnt,(a,src.count(a))
    src=src.replace(a,b)
# --- globals
rep("static int fbSelA=1;","static int r2ConsFix=0,r2Any=0,r2Delig=0;static long long r2Found=0,r2Scan=0,r2Par=0;static double r2AnyHard=1e9;static long long r2NoChild=0;static int r2Sprint=0;\nstatic int fbSelA=1;")
# --- cons fix: when none of the first D unplaced ranks is placeable, keep scanning until one is found
rep("const bool cons=cnt<D1||(grow&&((grow[t>>6]>>(t&63))&1))||restricted||(fbLT>0&&(double)regT<=fbLT*(double)regCap);",
    "bool consD=cnt<D1||(grow&&((grow[t>>6]>>(t&63))&1))||restricted||(fbLT>0&&(double)regT<=fbLT*(double)regCap)||(found<r2ConsFix);if(r2Delig)consD=found<D1||restricted;")
rep("aO+=oR[t];aP+=pR[t];cnt++;if(cnt>=D2&&found>0)break;}",
    "aO+=oR[t];aP+=pR[t];cnt++;if(r2Delig?found>=D2:(cnt>=D2&&found>0&&found>=r2ConsFix))break;}\nif(!found)r2NoChild++;r2Found+=found;r2Scan+=cnt;r2Par++;")
rep("if(cons&&lR[t]<=k&&rR[t]<=dc","const bool cons=consD;\nif(cons&&lR[t]<=k&&rR[t]<=dc")
# --- anytime completion: on timeUp shrink to a narrow beam instead of dropping the round
rep("if(timeUp())return {};\nif(ctl&&k>=8",
    "if(timeUp()){if(!r2Any||(fbClock&&fbClock()>r2AnyHard))return {};sprint=true;r2Sprint++;}\nif(sprint)We=std::min(We,r2Any);\nif(!sprint&&ctl&&k>=8")
rep("double selMul=2;int We=","bool sprint=false;double selMul=2;int We=")
# --- main(): knobs
rep('if(getenv("FB_SELA"))fbSelA=atoi(getenv("FB_SELA"));',
    'if(getenv("R2_CONSFIX"))r2ConsFix=atoi(getenv("R2_CONSFIX"));if(getenv("R2_DELIG"))r2Delig=atoi(getenv("R2_DELIG"));if(getenv("R2_ANY"))r2Any=atoi(getenv("R2_ANY"));if(getenv("FB_SELA"))fbSelA=atoi(getenv("FB_SELA"));')
rep("const double nnEnd=limit*NNW_FRAC;",'const double nnEnd=limit*(getenv("R2_NNW")?atof(getenv("R2_NNW")):NNW_FRAC);')
rep("const double FBSEC=(ordFam&&FBR>1?min<double>(FBSECORD0,limit-elapsed()-.35):(spIid?min<double>(FBSECSP0,limit-elapsed()-.4):FBSEC0));",
    'const double r2Fin=getenv("R2_FIN")?atof(getenv("R2_FIN")):.35;const double FBSEC=getenv("R2_FBSEC")?atof(getenv("R2_FBSEC")):(ordFam&&FBR>1?min<double>(getenv("R2_FBSECORD")?atof(getenv("R2_FBSECORD")):FBSECORD0,limit-elapsed()-r2Fin):(spIid?min<double>(FBSECSP0,limit-elapsed()-.4):(getenv("R2_PATHSEC")?min<double>(atof(getenv("R2_PATHSEC")),limit-elapsed()-.4):FBSEC0)));')
rep("const bool ordFam=!sparseGain&&!pathFam;const int FBR=(ordFam?FBROUNDS0:1);",
    'const bool ordFam=!sparseGain&&!pathFam;const int FBR=(ordFam?(getenv("R2_ROUNDS")?atoi(getenv("R2_ROUNDS")):FBROUNDS0):1);')
rep("fbHT=FBHT0;fbHB=(spIid?FBHBSP0:FBHB0);fbHK=12;",
    'fbHT=getenv("R2_HT")?atof(getenv("R2_HT")):FBHT0;fbHB=(spIid?FBHBSP0:FBHB0);fbHK=getenv("R2_HK")?atoi(getenv("R2_HK")):12;if(getenv("ROUTE_DEBUG"))fprintf(stderr,"fb0=%.3f FBSEC=%.3f ord=%d\\n",elapsed(),FBSEC,int(ordFam));')
# per-round config: R2_AU / R2_HG / R2_HM / R2_HB / R2_HTR / R2_W are comma lists indexed by round
rep("if(rd>0&&!spIid){fbAuction=1.0;fbHG=FBHG10;fbHM=4;fbHB=FBHB10;}",
    'if(!spIid){const int c1=rd>0;fbAuction=spv("R2_AU",rd,c1?1.0:(pathFam||sparseGain?fbAuction:0.0));fbHG=spv("R2_HG",rd,c1?FBHG10:0.0);fbHM=(int)spv("R2_HM",rd,c1?4:0);fbHB=(int)spv("R2_HB",rd,c1?FBHB10:FBHB0);fbHT=spv("R2_HTR",rd,fbHT);fbAG=(int)spv("R2_AG",rd,fbAG);}\nif(getenv("R2_W")){Wm=(int)spv("R2_W",rd,Wm);fbSoft=0;fbW0=0;fbWUsed=Wm;}')
rep("const double fbHard=min(fbEnd+.3,limit-.12);",'const double fbHard=getenv("R2_FBSEC")?fbEnd:min(fbEnd+.3,limit-.12);r2AnyHard=limit-.06;')
rep('if(getenv("ROUTE_DEBUG"))fprintf(stderr,"round %d cap=%d W0=%d avgW=%.0f sec=%.3f score=%.4f\\n",rd,Wm,fbW0,fbWavg,elapsed()-tr0,sr);',
    'if(getenv("ROUTE_DEBUG"))fprintf(stderr,"round %d cap=%d W0=%d avgW=%.0f sec=%.3f score=%.4f nochild=%lld sprint=%d kids=%.1f scanned=%.1f\\n",rd,Wm,fbW0,fbWavg,elapsed()-tr0,sr,r2NoChild,r2Sprint,r2Found/(double)std::max(1LL,r2Par),r2Scan/(double)std::max(1LL,r2Par));r2Found=r2Scan=r2Par=0;')
rep('if(getenv("ROUTE_DEBUG"))fprintf(stderr,"fb used=%d score=%.4f W=%d sec=%.3f\\n",fbUsed,fbScore,fbWUsed,fbSecUsed);',
    'if(getenv("ROUTE_DEBUG"))fprintf(stderr,"fb used=%d score=%.4f W=%d sec=%.3f\\n",fbUsed,fbScore,fbWUsed,fbSecUsed);if(getenv("R2_EXIT")){fflush(stderr);_Exit(0);}')
rep("const double Wp=FBCAL*(remain/(rounds-rd))/tc;",'const double r2Share=(rd==0&&rounds>1&&getenv("R2_FRAC0"))?atof(getenv("R2_FRAC0")):1.0/(rounds-rd);if(rd>0&&getenv("R2_MINREM")&&remain<atof(getenv("R2_MINREM")))break;const double Wp=FBCAL*(remain*r2Share)/tc;')
rep("fbSoft=elapsed()+remain/(rounds-rd)*.96;}","fbSoft=elapsed()+remain*r2Share*.96;}")
open('r2.cpp','w').write(src)
