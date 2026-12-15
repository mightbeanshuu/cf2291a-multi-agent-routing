#!/usr/bin/env python3
# bench2.py IN_h.cpp FULLV.h OUT.cpp : at each full-recompute level rerun the per-state recompute with fbFullV
# (from FULLV.h) into scratch rows, time it (W>=1000) and count mismatches (G[minRank..n) and both doubles).
# -DCTRL: second pass uses the original fbFull (warm-cache control).
import sys
s = open(sys.argv[1]).read(); gv = open(sys.argv[2]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a[:80], s.count(a)); s = s.replace(a, b)
hdr = '#include <mach/mach_time.h>\nstatic double gBT=0;static long long gBM=0,gBN=0;static struct GBP{~GBP(){fprintf(stderr,"FULLV %.4f mism %lld calls %lld\\n",gBT*125e-9/3,gBM,gBN);}}gBP;\n'
rep('static void fbUpd(', gv + '\n' + hdr + 'static void fbUpd(')
a = 'for(size_t i=0;i<cur.size();i++){const size_t z=cur[i].hist;fbFull(X,cur[i].pl,cur[i].minRank,xF.data()+z*n,xD.data()+z*2);}'
blk = ('{static std::vector<short> g2;static std::vector<double> d2;g2.resize((size_t)n*cur.size());d2.resize(2*cur.size());const uint64_t _b0=mach_absolute_time();'
       'for(size_t i=0;i<cur.size();i++){\n#ifdef CTRL\nfbFull\n#else\nfbFullV\n#endif\n(X,cur[i].pl,cur[i].minRank,g2.data()+i*n,d2.data()+i*2);}'
       'if(W>=1000){gBT+=mach_absolute_time()-_b0;}'
       'for(size_t i=0;i<cur.size();i++){const size_t z=cur[i].hist;const int m=cur[i].minRank;gBN++;if(memcmp(g2.data()+i*n+m,xF.data()+z*n+m,(n-m)*2)||memcmp(d2.data()+i*2,xD.data()+z*2,16))gBM++;}}')
rep(a, a + blk)
open(sys.argv[3], 'w').write(s)
