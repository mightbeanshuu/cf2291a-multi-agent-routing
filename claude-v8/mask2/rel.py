#!/usr/bin/env python3
# rel.py IN OUT : release patch on r1m_unshort.cpp = r1m + (a) dense ordFam mask K0 16 / HM 16, masked only in non-restricted states;
#  (b) if the W300 calibration beam dies with the mask on, mask off for the rest of the run (any family). Sparse spIid otherwise = r1m.
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a)); s=s.replace(a,b)
rep('static int gK0=0,gF,gHM=16;','static int gK0=0,gF,gHM=16,gFX=0;')
rep('const bool ordFam=!sparseGain&&!pathFam;','const bool ordFam=!sparseGain&&!pathFam;if(ordFam)gK0=16,gFX=1;')
rep('const bool hy=gK0&&last>=0;','const bool hy=gK0&&last>=0&&!(gFX&&restricted);')
X='take((tuEnd=fbEnd,fastBeam(FI,FBCAL,FBD1,FBD2,FBK,1.0,Gest,tuF)))'
rep('const double s1='+X+';','double s1='+X+';if(s1<0&&gK0){gK0=0;t1=elapsed();s1='+X+';}')
open(sys.argv[2],'w').write(s)
