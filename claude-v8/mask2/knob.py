#!/usr/bin/env python3
# knob.py IN OUT : env-knob build (MK_FIX=1: no mask when a deadline is binding (restricted); =2: no mask when R (restricted||useF); =3: mask off for the rest of the run if the W300 calibration beam or a main beam dies with it on) of r1m_unshort (MK_K0/MK_HM sparse; MK_DENSE=1 + MK_DK0/MK_DHM on ordFam). No env = r1m.
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a)); s=s.replace(a,b)
rep('static int gK0=0,gF,gHM=16;','static int mkI(const char*k,int d){const char*v=getenv(k);return v?atoi(v):d;}static int gK0=0,gF,gHM=16;')
rep('int id[32],m=0;','int id[64],m=0;')
rep('gK0=spIid?16:0;gHM=spIid?32:16;','gK0=spIid?mkI("MK_K0",16):0;gHM=spIid?mkI("MK_HM",32):16;')
rep('const bool ordFam=!sparseGain&&!pathFam;','const bool ordFam=!sparseGain&&!pathFam;if(ordFam&&mkI("MK_DENSE",0)){gK0=mkI("MK_DK0",16);gHM=mkI("MK_DHM",16);}')
rep('static int gK0=0,gF,gHM=16;','static int gFIX=mkI("MK_FIX",0);static int gK0=0,gF,gHM=16;')
rep('const bool hy=gK0&&last>=0;','const bool hy=gK0&&last>=0&&!(gFIX==1&&restricted)&&!(gFIX==2&&R);')
X='take((tuEnd=fbEnd,fastBeam(FI,FBCAL,FBD1,FBD2,FBK,1.0,Gest,tuF)))'
rep('const double s1='+X+';','double s1='+X+';if(gFIX==3&&s1<0&&gK0){gK0=0;t1=elapsed();s1='+X+';}')
rep('if(wall&&sr<0)fbLam*=1.3;','if(gFIX==3&&sr<0&&gK0)gK0=0;if(wall&&sr<0)fbLam*=1.3;')
open(sys.argv[2],'w').write(s)
