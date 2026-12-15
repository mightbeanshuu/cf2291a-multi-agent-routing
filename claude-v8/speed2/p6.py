#!/usr/bin/env python3
# p6.py IN OUT (apply after p5) : fbFull out-part without the placed/unplaced branches: unplaced/invalid masks of the
# first 4 out-candidates built branch-free, first/second unplaced index by ctz; scans only past index 3.
import sys
s = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a[:90], s.count(a)); s = s.replace(a, b)
old = ('const int a0=r.a,a1=r.b;\nif(a0<0){HO+=r.s;MJ1[x]=MJ2[x]=(uint8_t)HK;}\nelse if(!FBPL(a0)&&(a1<0||!FBPL(a1))){G[a0]+=r.d;HO+=r.s;MJ1[x]=0;MJ2[x]=(uint8_t)(a1<0?HK:1);}\n'
       'else{const short*oc=hOC+(size_t) x*HK;const float*ov=hOV+(size_t) x*HK;const int j=fbNx(pl,oc,0,HK);int j2=HK;if(j<HK){j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];MJ1[x]=(uint8_t)j;MJ2[x]=(uint8_t)j2;}}}d[0]=A;d[1]=HO;}')
new = ('{const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;unsigned um=0,iv=0;'
       'for(int j=0;j<4;j++){const int c=j<HK?oc[j]:-1;const unsigned cc=(unsigned)c&511u;um|=(unsigned)((c>=0)&!((pl[cc>>6]>>(cc&63))&1))<<j;iv|=(unsigned)(c<0)<<j;}'
       'const unsigned m=um|iv|16u;int j=__builtin_ctz(m),j2;'
       'if(j==4){j=fbNx(pl,oc,4,HK);j2=j<HK?fbNx(pl,oc,j+1,HK):HK;}else if((iv>>j)&1)j=j2=HK;'
       'else{j2=__builtin_ctz(m&~((2u<<j)-1u));if(j2==4)j2=fbNx(pl,oc,4,HK);else if((iv>>j2)&1)j2=HK;}'
       'if(j<HK){G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];MJ1[x]=(uint8_t)j;MJ2[x]=(uint8_t)j2;}}}d[0]=A;d[1]=HO;}')
rep(old, new)
open(sys.argv[2], 'w').write(s); print('ok', len(s))
