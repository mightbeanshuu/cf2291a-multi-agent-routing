# p4: candidate value stored as float relative to a per-layer offset (record 12 B -> 8 B)
import sys
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a,s.count(a));s=s.replace(a,b)
rep('vector<double> pm;','vector<float> pm;')
rep('double*__restrict PM','float*__restrict PM')
rep('double*,uint32_t*','float*,uint32_t*')
rep('size_t np=0;const bool useF=','const double pOff=cur[0].val-invB*(double)cur[0].cost;size_t np=0;const bool useF=')
rep('const double base=s.val-invB*(double)s.cost;','const double base=s.val-invB*(double)s.cost-pOff;')
rep('const double*pp=pm.data();','const float*pp=pm.data();')
open(sys.argv[2],'w').write(s)
