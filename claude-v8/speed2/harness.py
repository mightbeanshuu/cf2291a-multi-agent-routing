#!/usr/bin/env python3
# harness.py IN.cpp OUT.cpp : test build of a v14-family release.
#  -DFIXW=w : every fastBeam round runs at fixed width w, no width controller, no time cut-offs; prints each beam output hash + time, exits after the beam phase.
#  without FIXW: normal solver, plus a stderr line "FBW rd Wm Wavg secs" per round (achieved average width).
import sys
s=open(sys.argv[1]).read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a,s.count(a));s=s.replace(a,b)
rep('static int fbW0=0,fbCtl=1;','static int fbW0=0,fbCtl=1;static double gT0=0;')
rep('auto take=[&](const vector<int>&cp)->double{','auto take=[&](const vector<int>&cp)->double{\n#ifdef FIXW\n{uint64_t h=1469598103934665603ULL;for(int x:cp)h=(h^(uint64_t)(x+1))*1099511628211ULL;fprintf(stderr,"FB %zu %016llx %.4f\\n",cp.size(),(unsigned long long)h,elapsed()-gT0);}\n#endif\n')
rep('double t1=elapsed();const double s1=take(','\n#ifdef FIXW\nfbCtl=0;gT0=elapsed();\n#endif\ndouble t1=elapsed();const double s1=take(')
rep('const double tp=elapsed();const double sc=take(','const double tp=elapsed();gT0=tp;const double sc=take(')
for a in ['[&](){return elapsed()>fbEnd;}','[&](){return elapsed()>fbHard;}']:
    s=s.replace(a,'[&](){\n#ifdef FIXW\nreturn false;\n#endif\nreturn %s;}'%a[13:-2])
rep('const double lamEnd=fb0+FBSEC*.45;','const double lamEnd=fb0+FBSEC*.45\n#ifdef FIXW\n+1e9\n#endif\n;')
rep('double remain=fbEnd-elapsed();if(remain<.05)break;','double remain=fbEnd-elapsed();\n#ifdef FIXW\nremain=1;\n#endif\nif(remain<.05)break;')
rep('if(Wm<=FBCAL&&rd==0&&!fbCtl)break;','\n#ifdef FIXW\nWm=FIXW;\n#endif\nif(Wm<=FBCAL&&rd==0&&!fbCtl)break;')
rep('const double tr0=elapsed();const double sr=take(','const double tr0=elapsed();gT0=tr0;const double sr=take(')
rep('fbHG=0;fbHM=0;\nfbSecUsed=elapsed()-fb0;','fbHG=0;fbHM=0;\nfbSecUsed=elapsed()-fb0;\n#ifdef FIXW\nfprintf(stderr,"FBT %.4f\\n",fbSecUsed);exit(0);\n#endif\n')
# normal mode diag: achieved width per round
rep('if(fbSoft>0){if(sr>=0&&fbWavg>=4*FBCAL)','fprintf(stderr,"FBW %d %d %.0f %.3f\\n",rd,fbWUsed,fbWavg,elapsed()-tr0);if(fbSoft>0){if(sr>=0&&fbWavg>=4*FBCAL)')
rep('lastC=z.c;fbScore=max(fbScore,score(z));','lastC=z.c;fbScore=max(fbScore,score(z));\n#ifdef FIXW\nfprintf(stderr,"FBS %.6f\\n",score(z));\n#endif\n')
open(sys.argv[2],'w').write(s)
