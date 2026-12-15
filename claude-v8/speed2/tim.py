#!/usr/bin/env python3
# tim.py IN_h.cpp OUT.cpp : phase timers inside fastBeam (only rounds with W>=1000): auction, fbFull, gen, select, build.
import sys
s = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a[:80], s.count(a)); s = s.replace(a, b)
hdr = r'''#include <mach/mach_time.h>
static double gTm[8];static struct GTP{~GTP(){fprintf(stderr,"PH auc %.3f full %.3f gen %.3f sel %.3f build %.3f\n",gTm[0]*1e-9*125/3,gTm[1]*1e-9*125/3,gTm[2]*1e-9*125/3,gTm[3]*1e-9*125/3,gTm[4]*1e-9*125/3);}}gTP;
#define TMK(i) {uint64_t _t=mach_absolute_time();if(W>=1000)gTm[i]+=_t-_tl;_tl=_t;}
'''
rep('struct FBR{', hdr + 'struct FBR{')
rep('for(int k=0;k<n;k++){if(timeUp())', 'uint64_t _tl=mach_absolute_time();for(int k=0;k<n;k++){_tl=mach_absolute_time();if(timeUp())')
rep('if(inc&&(k==0||(fbAuction>0&&k%fbAG==0))){', 'TMK(0)if(inc&&(k==0||(fbAuction>0&&k%fbAG==0))){')
rep('const double pOff=', 'TMK(1)const double pOff=')
s=s.replace('}const size_t P=np;','}TMK(2)const size_t P=np;',1).replace('}};gen(gss);','}};gen(gss);TMK(2)',1)
rep('for(size_t ui=0;ui<uniq.size();ui++){', 'TMK(3)for(size_t ui=0;ui<uniq.size();ui++){')
rep('if(nxt.empty())return{};cur.swap(nxt);}', 'TMK(4)if(nxt.empty())return{};cur.swap(nxt);}')
open(sys.argv[2], 'w').write(s)
