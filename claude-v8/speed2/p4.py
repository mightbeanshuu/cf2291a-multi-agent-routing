#!/usr/bin/env python3
# p4.py IN OUT : fbUpd reverse-list walks with branch-free filtering (passing entries compacted first, then processed in order).
import sys
s = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a[:80], s.count(a)); s = s.replace(a, b)
rep('for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const short*r=rIx+3*e;const int x=r[0],idx=rIi[e];if(FBPL(x)|!(FBPL(r[1])|FBPL(r[2])))continue;const int ni=',
    'int L[256];int m=0;for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const short*r=rIx+3*e;L[m]=e;m+=!FBPL(r[0])&(FBPL(r[1])|FBPL(r[2]));}for(int q=0;q<m;q++){const int e=L[q];const int x=rIx[3*e],idx=rIi[e];const int ni=')
rep('for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const short*r=rOx+3*e;const int x=r[0],idx=rOi[e];if(FBPL(x)|!(FBPL(r[1])|FBPL(r[2])))continue;',
    'm=0;for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const short*r=rOx+3*e;L[m]=e;m+=!FBPL(r[0])&(FBPL(r[1])|FBPL(r[2]));}for(int q=0;q<m;q++){const int e=L[q];const int x=rOx[3*e],idx=rOi[e];')
open(sys.argv[2], 'w').write(s); print('ok', len(s))
