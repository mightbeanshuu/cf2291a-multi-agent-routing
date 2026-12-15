#!/usr/bin/env python3
# bench3.py IN_h.cpp UPDV.h OUT.cpp : for each child update, snapshot the row before the real fbUpd, rerun the update
# with fbUpdV (from UPDV.h) on the snapshot, time it (W>=1000) and count mismatches. -DCTRL: snapshot rerun uses fbUpd.
import sys
s = open(sys.argv[1]).read(); gv = open(sys.argv[2]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a[:80], s.count(a)); s = s.replace(a, b)
hdr = '#include <mach/mach_time.h>\nstatic double gBT=0;static long long gBM=0,gBN=0;static struct GBP{~GBP(){fprintf(stderr,"UPDV %.4f mism %lld calls %lld\\n",gBT*125e-9/3,gBM,gBN);}}gBP;\n'
i = s.index('template<class TU>static std::vector<int>fastBeam(')
s = s[:i] + '\n' + gv + '\n' + hdr + s[i:]
a = 'fbUpd(X,c.pl,t,lo,d);}}'
b = ('{static std::vector<short> g2;static double d2[2];g2.resize(n);memcpy(g2.data(),lo,n*2);d2[0]=d[0];d2[1]=d[1];fbUpd(X,c.pl,t,lo,d);'
     'const uint64_t _b0=mach_absolute_time();\n#ifdef CTRL\nfbUpd\n#else\nfbUpdV\n#endif\n(X,c.pl,t,g2.data(),d2);if(W>=1000)gBT+=mach_absolute_time()-_b0;gBN++;'
     'const int m0=c.minRank;if(memcmp(g2.data()+m0,lo+m0,(n-m0)*2)||memcmp(d2,d,16))gBM++;}}}')
rep(a, b)
open(sys.argv[3], 'w').write(s)
