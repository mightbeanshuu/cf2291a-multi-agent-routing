#!/usr/bin/env python3
# p5.py IN OUT : maintained lookahead indices (exact).
# Each lookahead slot gets a byte row M[3n]: I[x] = first unplaced in-candidate index of x, J1[x]/J2[x] = first and
# second unplaced out-candidate index (current auction order). fbFull fills J1/J2 (and I on the first level) and reads
# I instead of scanning; fbUpd checks I[x]==idx / J1[x]==idx / J2[x]==idx instead of re-scanning candidate lists from 0
# and scans only forward from idx+1. Levels before an auction level only copy and advance I.
import sys
s = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a[:90], s.count(a)); s = s.replace(a, b)

# ---- fbFull
rep('static void fbFull(const FBX&X,const uint64_t*__restrict pl,const int minRank,short*__restrict G,double*__restrict d){',
    'static void fbFull(const FBX&X,const uint64_t*__restrict pl,const int minRank,short*__restrict G,double*__restrict d,uint8_t*__restrict M,const bool ini){')
rep('double A=0,HO=0;memcpy(G+minRank,X.g0+minRank,(n-minRank)*2);',
    'double A=0,HO=0;memcpy(G+minRank,X.g0+minRank,(n-minRank)*2);uint8_t*__restrict MI=M,*__restrict MJ1=M+n,*__restrict MJ2=M+2*n;')
rep('const FBR r=X.r[x];if(r.i<0||FBPL(r.i)){const int i=fbNx(pl,hIC+(size_t)x*HK,0,HK);A+=hV[x*H1+i];G[x]+=qV[x*H1+i]-qV[x*H1];}else A+=r.h;',
    'const FBR r=X.r[x];int i;if(ini){i=(r.i<0||FBPL(r.i))?fbNx(pl,hIC+(size_t)x*HK,0,HK):0;MI[x]=(uint8_t)i;}else i=MI[x];if(i){A+=hV[x*H1+i];G[x]+=qV[x*H1+i]-qV[x*H1];}else A+=r.h;')
rep('if(a0<0)HO+=r.s;\nelse if(!FBPL(a0)&&(a1<0||!FBPL(a1))){G[a0]+=r.d;HO+=r.s;}',
    'if(a0<0){HO+=r.s;MJ1[x]=MJ2[x]=(uint8_t)HK;}\nelse if(!FBPL(a0)&&(a1<0||!FBPL(a1))){G[a0]+=r.d;HO+=r.s;MJ1[x]=0;MJ2[x]=(uint8_t)(a1<0?HK:1);}')
rep('const int j=fbNx(pl,oc,0,HK);if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}}d[0]=A;d[1]=HO;}',
    'const int j=fbNx(pl,oc,0,HK);int j2=HK;if(j<HK){j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];MJ1[x]=(uint8_t)j;MJ2[x]=(uint8_t)j2;}}}d[0]=A;d[1]=HO;}')

# ---- fbUpd: replace whole function
i = s.index('static void fbUpd(const FBX&X'); j = s.index('template<class TU>static std::vector<int>fastBeam(')
newupd = r'''static void fbUpd(const FBX&X,const uint64_t*__restrict pl,const int t,short*__restrict G,double*__restrict d,uint8_t*__restrict M){const int*__restrict qV=X.qV,*__restrict qO=X.qO,*__restrict qF=X.qF;
const int n=X.n,HK=X.HK,H1=X.H1;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC,*__restrict rIx=X.rIx,*__restrict rOx=X.rOx;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc;const int*__restrict rIs=X.rIs,*__restrict rOs=X.rOs;const uint8_t*__restrict rIi=X.rIi,*__restrict rOi=X.rOi;uint8_t*__restrict MI=M,*__restrict MJ1=M+n,*__restrict MJ2=M+2*n;double d0=d[0],d1=d[1];
{d0-=hV[(size_t)t*H1+MI[t]];const short*oc=hOC+(size_t)t*HK;const float*ov=hOV+(size_t)t*HK;const int j=MJ1[t],j2=MJ2[t];
if(j<HK){G[oc[j]]-=qO[t*HK+j]-(j2<HK?qO[t*HK+j2]:qF[t]);d1-=ov[j]+auc[t];}else d1-=hOF[t]+auc[t];}
for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[3*e],idx=rIi[e];if(FBPL(x)|(MI[x]!=idx))continue;const int ni=fbNx(pl,hIC+(size_t)x*HK,idx+1,HK);
d0+=hV[(size_t)x*H1+ni]-hV[(size_t)x*H1+idx];G[x]+=qV[x*H1+ni]-qV[x*H1+idx];MI[x]=(uint8_t)ni;}
for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const int x=rOx[3*e],idx=rOi[e];if(FBPL(x))continue;const int j1=MJ1[x],j2=MJ2[x];
if(j1==idx){const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;if(j2<HK){const int j3=fbNx(pl,oc,j2+1,HK);G[oc[j2]]+=qO[x*HK+j2]-(j3<HK?qO[x*HK+j3]:qF[x]);d1+=ov[j2]-ov[idx];MJ1[x]=(uint8_t)j2;MJ2[x]=(uint8_t)j3;}else{d1+=hOF[x]-ov[idx];MJ1[x]=(uint8_t)HK;}}
else if(j2==idx){const short*oc=hOC+(size_t)x*HK;const int nj=fbNx(pl,oc,idx+1,HK);G[oc[j1]]+=qO[x*HK+idx]-(nj<HK?qO[x*HK+nj]:qF[x]);MJ2[x]=(uint8_t)nj;}}
d[0]=d0;d[1]=d1;}
static void fbUpdI(const FBX&X,const uint64_t*__restrict pl,const int t,uint8_t*__restrict MI){const int HK=X.HK;const short*__restrict hIC=X.hIC,*__restrict rIx=X.rIx;const int*__restrict rIs=X.rIs;const uint8_t*__restrict rIi=X.rIi;
for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[3*e],idx=rIi[e];if(FBPL(x)|(MI[x]!=idx))continue;MI[x]=(uint8_t)fbNx(pl,hIC+(size_t)x*HK,idx+1,HK);}}
'''
s = s[:i] + newupd + s[j:]

# ---- slot storage and calls
rep('vector<short>xF;vector<double>xD;', 'vector<short>xF;vector<double>xD;vector<uint8_t>xM;')
rep('if(inc){xF.resize((size_t) 2*W*n);xD.resize((size_t) 4*W);', 'if(inc){xF.resize((size_t) 2*W*n);xM.resize((size_t) 6*W*n);xD.resize((size_t) 4*W);')
rep('fbFull(X,cur[i].pl,cur[i].minRank,xF.data()+z*n,xD.data()+z*2);', 'fbFull(X,cur[i].pl,cur[i].minRank,xF.data()+z*n,xD.data()+z*2,xM.data()+z*3*n,k==0);')
rep('if(o){if(!own){const int m0=c.minRank;memcpy(lo+m0,xF.data()+z0*n+m0,(n-m0)*sizeof(short));d[0]=xD[z0*2];d[1]=xD[z0*2+1];}fbUpd(X,c.pl,t,lo,d);}}',
    'uint8_t*mo=xM.data()+z*3*n;const uint8_t*mp=xM.data()+z0*3*n;const int m0=c.minRank,m1=cur[q.parent].minRank;'
    'if(o){if(!own){memcpy(lo+m0,xF.data()+z0*n+m0,(n-m0)*sizeof(short));d[0]=xD[z0*2];d[1]=xD[z0*2+1];memcpy(mo+m1,mp+m1,n-m1);memcpy(mo+n+m1,mp+n+m1,n-m1);memcpy(mo+2*n+m1,mp+2*n+m1,n-m1);}fbUpd(X,c.pl,t,lo,d,mo);}'
    'else{if(!own)memcpy(mo+m1,mp+m1,n-m1);fbUpdI(X,c.pl,t,mo);}}')
open(sys.argv[2], 'w').write(s); print('ok', len(s))
