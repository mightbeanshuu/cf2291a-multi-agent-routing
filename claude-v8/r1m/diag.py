#!/usr/bin/env python3
# diag.py IN OUT : minimal pinned-width diag (subset of construct/patch.py p_diag): CW pinned main-beam width, CLAM/CG pinned
#  lam/Gest, no time cut inside the pinned beam, raw beam output printed then exit. For identity checks only.
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a)); s=s.replace(a,b)
FB='template<class TU>static std::vector<int>fastBeam'
rep(FB,'static int gCW=getenv("CW")?atoi(getenv("CW")):0,prM=0;static double gCLAM=getenv("CLAM")?atof(getenv("CLAM")):0,gCG=getenv("CG")?atof(getenv("CG")):0;'+FB)
rep('const bool ctl=fbSoft>0&&fbCtl&&(bool)fbClock;','if(prM)We=W-2;const bool ctl=fbSoft>0&&fbCtl&&(bool)fbClock&&!prM;')
rep('if(timeUp()){','if(!prM&&timeUp()){')
rep('const double sr=take((tuEnd=fbHard,fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,tuF)));',
    'const double sr=take((tuEnd=fbHard,(prM=gCW>0,fastBeam(FI,gCW?gCW+2:Wm,FBD1,FBD2,FBK,gCLAM>0?gCLAM:fbLam,gCG>0?gCG:Gest,tuF))));')
rep('lastC=z.c;','if(prM){for(int k=0;k<n;k++)printf("%d%c",cp[k]+1,k+1==n?\'\\n\':\' \');fflush(stdout);exit(0);}lastC=z.c;')
open(sys.argv[2],'w').write(s)
