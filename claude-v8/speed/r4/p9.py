# p9.py IN OUT : fbFull fast path: per auction layer precompute each agent's top-2 out candidates and the float terms
import sys
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a[:70],s.count(a));s=s.replace(a,b)
rep('const uint8_t*rIi,*rOi;int n,HK,H1,WD;};','const uint8_t*rIi,*rOi;const short*c0,*c1;const float*d01,*s0;int n,HK,H1,WD;};')
rep('''const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;const int j=fbNx(pl,oc,0,HK);q1[x]=(uint8_t)j;
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);lo[oc[j]]+=ov[j]-(j2<HK?ov[j2]:hOF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}''',
'''const int a0=c0[x],a1=c1[x];
if(a0<0){q1[x]=(uint8_t)HK;HO+=s0[x];}
else if(!((pl[a0>>6]>>(a0&63))&1)&&(a1<0||!((pl[a1>>6]>>(a1&63))&1))){q1[x]=0;lo[a0]+=d01[x];HO+=s0[x];}
else{const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;const int j=fbNx(pl,oc,0,HK);q1[x]=(uint8_t)j;
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);lo[oc[j]]+=ov[j]-(j2<HK?ov[j2]:hOF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}}''')
rep('const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc;\ndouble A=0',
    'const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc,*__restrict d01=X.d01,*__restrict s0=X.s0;const short*__restrict c0=X.c0,*__restrict c1=X.c1;\ndouble A=0')
rep('auto mkX=[&](){return FBX{hIC.data(),hOC.data(),hIV.data(),hOV.data(),hV.data(),hIF.data(),hOF.data(),auction.data(),rIs.data(),rOs.data(),rIx.data(),rOx.data(),rIi.data(),rOi.data(),n,HK,H1,WD};};',
    'vector<short> xc0(n),xc1(n);vector<float> xd01(n),xs0(n);auto mkX=[&](){for(int x=0;x<n;x++){const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;xc0[x]=oc[0];xc1[x]=HK>1?oc[1]:-1;'
    'if(oc[0]<0)xs0[x]=hOF[x]+auction[x];else{xs0[x]=ov[0]+auction[x];xd01[x]=ov[0]-(xc1[x]>=0?ov[1]:hOF[x]);}}'
    'return FBX{hIC.data(),hOC.data(),hIV.data(),hOV.data(),hV.data(),hIF.data(),hOF.data(),auction.data(),rIs.data(),rOs.data(),rIx.data(),rOx.data(),rIi.data(),rOi.data(),xc0.data(),xc1.data(),xd01.data(),xs0.data(),n,HK,H1,WD};};')
open(sys.argv[2],'w').write(s)
