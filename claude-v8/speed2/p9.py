#!/usr/bin/env python3
# p9.py IN OUT (after p5/p7/p8) : reuse the out-candidate indices across auction levels (exact).
# Levels before an auction now also copy and advance J1/J2 (out-walk without G/d). At the auction level, for each x
# cpl[x] = length of the common prefix of its old and new out-candidate order; if J2[x] < cpl[x] (or the whole row is
# unchanged) the first/second unplaced positions are unchanged, so fbFull uses J1/J2 directly instead of testing a0/a1
# and scanning.
import sys
s = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a[:90], s.count(a)); s = s.replace(a, b)
rep('const FBR*r;const short*g0;const int*qV,*qO,*qF;double q;int n,HK,H1,WD;};', 'const FBR*r;const short*g0;const int*qV,*qO,*qF;const uint8_t*cp;double q;int n,HK,H1,WD;};')
rep('xr.data(),xg.data(),qV.data(),qO.data(),qF.data(),q,n,HK,H1,WD};', 'xr.data(),xg.data(),qV.data(),qO.data(),qF.data(),cpl.data(),q,n,HK,H1,WD};')
rep('vector<FBR> xr(n);', 'vector<FBR> xr(n);vector<uint8_t> cpl(n,0);vector<short> pOC;')
rep('if(inc&&(k==0||(fbAuction>0&&k%fbAG==0))){buildRev(hOC,rOs,rOx,rOi,2);',
    'if(inc&&(k==0||(fbAuction>0&&k%fbAG==0))){if(k>0)for(int x=0;x<n;x++){int j=0;while(j<HK&&pOC[(size_t)x*HK+j]==hOC[(size_t)x*HK+j])j++;cpl[x]=(uint8_t)j;}pOC=hOC;buildRev(hOC,rOs,rOx,rOi,2);')
# fbFull out-part: reuse branch
old = 'const int a0=r.a,a1=r.b;\nif(a0<0){'
new = ('const int a0=r.a,a1=r.b;const int jr=MJ2[x],cq=X.cp[x];\n'
       'if(!ini&&(jr<cq||cq==HK)){const int j=MJ1[x];if(j<HK){G[hOC[(size_t)x*HK+j]]+=qO[x*HK+j]-(jr<HK?qO[x*HK+jr]:qF[x]);HO+=hOV[(size_t)x*HK+j]+auc[x];}else HO+=hOF[x]+auc[x];}\n'
       'else if(a0<0){')
rep(old, new)
# J maintenance at pre-auction levels
rep('static void fbUpdI(const FBX&X,const uint64_t*__restrict pl,const int t,uint8_t*__restrict MI){const int HK=X.HK;const short*__restrict hIC=X.hIC,*__restrict rIx=X.rIx;const int*__restrict rIs=X.rIs;const uint8_t*__restrict rIi=X.rIi;',
    'static void fbUpdI(const FBX&X,const uint64_t*__restrict pl,const int t,uint8_t*__restrict MI){const int HK=X.HK,n=X.n;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC,*__restrict rIx=X.rIx,*__restrict rOx=X.rOx;const int*__restrict rIs=X.rIs,*__restrict rOs=X.rOs;const uint8_t*__restrict rIi=X.rIi,*__restrict rOi=X.rOi;uint8_t*__restrict MJ1=MI+n,*__restrict MJ2=MI+2*n;'
    'for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const int x=rOx[3*e],idx=rOi[e];if(FBPL(x))continue;const int j1=MJ1[x],j2=MJ2[x];'
    'if(j1==idx){MJ1[x]=(uint8_t)j2;MJ2[x]=(uint8_t)(j2<HK?fbNx(pl,hOC+(size_t)x*HK,j2+1,HK):HK);}else if(j2==idx)MJ2[x]=(uint8_t)fbNx(pl,hOC+(size_t)x*HK,idx+1,HK);}')
rep('else{if(!own)memcpy(mo+m1,mp+m1,n-m1);fbUpdI(X,c.pl,t,mo);}}',
    'else{if(!own){memcpy(mo+m1,mp+m1,n-m1);memcpy(mo+n+m1,mp+n+m1,n-m1);memcpy(mo+2*n+m1,mp+2*n+m1,n-m1);}fbUpdI(X,c.pl,t,mo);}}')
open(sys.argv[2], 'w').write(s); print('ok', len(s))
