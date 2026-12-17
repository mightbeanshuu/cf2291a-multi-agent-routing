#!/usr/bin/env python3
# harness.py IN.cpp OUT.cpp : test build of an m7g-family source (adapted from lean/harness.py).
#  -DFIXW=w : every fastBeam round runs at fixed width w, no width controller, no time cut-offs; prints each beam output hash
#             (stderr "FB n hash t") + beam-phase time "FBT secs", exits after the beam phase.
#  without FIXW: normal solver plus stderr "FBW rd Wm Wavg secs" per round.
import sys
s=open(sys.argv[1]).read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a,s.count(a));s=s.replace(a,b)
rep('static int fbW0=0,fbCtl=1;','static int fbW0=0,fbCtl=1;static double gT0=0;static unsigned long long gCy0,gIn0;static void gRU(unsigned long long&c,unsigned long long&i){rusage_info_v4 r;proc_pid_rusage(getpid(),RUSAGE_INFO_V4,(rusage_info_t*)&r);c=r.ri_cycles;i=r.ri_instructions;}')
s='#include <libproc.h>\n#include <unistd.h>\n'+s
rep('auto take=[&](const vector<int>&cp)->double{','auto take=[&](const vector<int>&cp)->double{\n#ifdef FIXW\n{uint64_t h=1469598103934665603ULL;for(int x:cp)h=(h^(uint64_t)(x+1))*1099511628211ULL;fprintf(stderr,"FB %zu %016llx %.4f\\n",cp.size(),(unsigned long long)h,elapsed()-gT0);}\n#endif\n')
rep('double t1=elapsed();const double s1=take(','\n#ifdef FIXW\nfbCtl=0;gT0=elapsed();gRU(gCy0,gIn0);\n#endif\ndouble t1=elapsed();const double s1=take(')
rep('const double tp=elapsed();const double sc=take(','const double tp=elapsed();gT0=tp;const double sc=take(')
rep('auto tuF=[&](){return elapsed()>tuEnd;};','auto tuF=[&](){\n#ifdef FIXW\nreturn false;\n#endif\nreturn elapsed()>tuEnd;};')
rep('const double lamEnd=fb0+FBSEC*.45;','const double lamEnd=fb0+FBSEC*.45\n#ifdef FIXW\n+1e9\n#endif\n;')
rep('double remain=fbEnd-elapsed();if(remain<.05)break;','double remain=fbEnd-elapsed();\n#ifdef FIXW\nremain=1;\n#endif\nif(remain<.05)break;')
rep('if(Wm<=FBCAL&&rd==0&&!fbCtl)break;','\n#ifdef FIXW\nWm=FIXW;\n#endif\nif(Wm<=FBCAL&&rd==0&&!fbCtl)break;')
rep('const double tr0=elapsed();const double sr=take(','const double tr0=elapsed();gT0=tr0;const double sr=take(')
rep('fbHG=0;fbHM=0;fbSecUsed=elapsed()-fb0;','fbHG=0;fbHM=0;fbSecUsed=elapsed()-fb0;\n#ifdef FIXW\nfprintf(stderr,"FBT %.4f\\n",fbSecUsed);{unsigned long long c,i;gRU(c,i);fprintf(stderr,"FBC %llu %llu\\n",c-gCy0,i-gIn0);}exit(0);\n#endif\n')
rep('if(fbSoft>0){if(sr>=0&&fbWavg>=4*FBCAL)','fprintf(stderr,"FBW %d %d %.0f %.3f\\n",rd,fbWUsed,fbWavg,elapsed()-tr0);if(fbSoft>0){if(sr>=0&&fbWavg>=4*FBCAL)')
open(sys.argv[2],'w').write(s)
