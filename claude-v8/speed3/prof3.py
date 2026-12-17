#!/usr/bin/env python3
# prof3.py IN_q.cpp OUT.cpp : child-phase segment counters (cntvct ticks, 24 MHz) "CHP copy+upd computeD slot+memcpy fbUpd"
import sys
s=open(sys.argv[1]).read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a,s.count(a));s=s.replace(a,b)
rep('static double gPf[4],gQ[6];','static double gPf[4],gQ[6];static unsigned long long gC[4];')
rep('const FBQ q=fbQ(props[id]);nxt. push_back(cur[q.parent]);','unsigned long long c0=__builtin_readcyclecounter();const FBQ q=fbQ(props[id]);nxt. push_back(cur[q.parent]);')
rep('c.Kq4=(short)mr;if(k+1<n){int d=computeD(c,k+1);','c.Kq4=(short)mr;unsigned long long c1=__builtin_readcyclecounter();gC[0]+=c1-c0;if(k+1<n){int d=computeD(c,k+1);')
rep('c.dcrit=(short)d;}const int idx','c.dcrit=(short)d;}unsigned long long c2=__builtin_readcyclecounter();gC[1]+=c2-c1;const int idx')
rep('memcpy(mo+n+m1,mp+n+m1,n-m1);}fbUpd(X,c.pl,t,lo,d,mo);}','memcpy(mo+n+m1,mp+n+m1,n-m1);}unsigned long long c3=__builtin_readcyclecounter();gC[2]+=c3-c2;fbUpd(X,c.pl,t,lo,d,mo);gC[3]+=__builtin_readcyclecounter()-c3;}')
rep('fprintf(stderr,"FBT %.4f\\n",fbSecUsed);','fprintf(stderr,"FBT %.4f\\n",fbSecUsed);fprintf(stderr,"CHP %.3f %.3f %.3f %.3f\\n",gC[0]/24e6,gC[1]/24e6,gC[2]/24e6,gC[3]/24e6);')
open(sys.argv[2],'w').write(s)
