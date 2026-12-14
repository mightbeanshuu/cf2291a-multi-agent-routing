# p5.py IN OUT : fullAux / updAux as standalone functions on raw restrict pointers (byte stores no longer force reloads of captured state)
import sys
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a[:70],s.count(a));s=s.replace(a,b)
FN=r'''struct FBX{const short*hIC,*hOC;const float*hIV,*hOV,*hV,*hIF,*hOF,*auc;const int*rIs,*rOs;const short*rIx,*rOx;const uint8_t*rIi,*rOi;int n,HK,H1,WD;};
static inline int fbNx(const uint64_t*__restrict pl,const short*__restrict c,int i,const int HK){for(;i<HK;i++){const int y=c[i];if(y<0)return HK;if(!((pl[y>>6]>>(y&63))&1))return i;}return HK;}
static void fbFull(const FBX&X,const uint64_t*__restrict pl,const int minRank,uint8_t*__restrict b,float*__restrict lo,double*__restrict d,const bool kp){
const int n=X.n,HK=X.HK,H1=X.H1,WD=X.WD;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc;
double A=0,HO=0;memset(lo,0,n*sizeof(float));uint8_t*__restrict qi=b,*__restrict q1=b+n;
for(int ww=minRank>>6;ww<WD;ww++){uint64_t bb=~pl[ww];while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
const int i=kp?qi[x]:fbNx(pl,hIC+(size_t)x*HK,0,HK);qi[x]=(uint8_t)i;A+=hV[(size_t)x*H1+i];
const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;const int j=fbNx(pl,oc,0,HK);q1[x]=(uint8_t)j;
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);lo[oc[j]]+=ov[j]-(j2<HK?ov[j2]:hOF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}
d[0]=A;d[1]=HO;}
static void fbUpd(const FBX&X,const uint64_t*__restrict pl,const int t,uint8_t*__restrict b,float*__restrict lo,double*__restrict d,const bool o){
const int n=X.n,HK=X.HK;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC,*__restrict rIx=X.rIx,*__restrict rOx=X.rOx;const float*__restrict hIV=X.hIV,*__restrict hOV=X.hOV,*__restrict hIF=X.hIF,*__restrict hOF=X.hOF,*__restrict auc=X.auc;
const int*__restrict rIs=X.rIs,*__restrict rOs=X.rOs;const uint8_t*__restrict rIi=X.rIi,*__restrict rOi=X.rOi;uint8_t*__restrict qi=b,*__restrict q1=b+n;double d0=d[0],d1=d[1];
{const int i=qi[t];d0-=i<HK?hIV[(size_t)t*HK+i]:hIF[t];if(o){const short*oc=hOC+(size_t)t*HK;const float*ov=hOV+(size_t)t*HK;const int j=q1[t];
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);lo[oc[j]]-=ov[j]-(j2<HK?ov[j2]:hOF[t]);d1-=ov[j]+auc[t];}else d1-=hOF[t]+auc[t];}}
for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[e],idx=rIi[e];if((pl[x>>6]>>(x&63))&1)continue;if(qi[x]!=idx)continue;
const int ni=fbNx(pl,hIC+(size_t)x*HK,idx+1,HK);d0+=(ni<HK?hIV[(size_t)x*HK+ni]:hIF[x])-hIV[(size_t)x*HK+idx];qi[x]=(uint8_t)ni;}
if(o)for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const int x=rOx[e],idx=rOi[e];if((pl[x>>6]>>(x&63))&1)continue;const int j=q1[x];const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;
if(idx==j){const int j2=fbNx(pl,oc,j+1,HK);if(j2<HK){const int j3=fbNx(pl,oc,j2+1,HK);lo[oc[j2]]+=ov[j2]-(j3<HK?ov[j3]:hOF[x]);d1+=ov[j2]-ov[j];}else d1+=hOF[x]-ov[j];q1[x]=(uint8_t)j2;}
else if(idx>j){const int j2=fbNx(pl,oc,j+1,HK);if(j2>idx)lo[oc[j]]+=ov[idx]-(j2<HK?ov[j2]:hOF[x]);}}
d[0]=d0;d[1]=d1;}
'''
rep('template<class TU> static std::vector<int> fastBeam(',FN+'template<class TU> static std::vector<int> fastBeam(')
a=s.index('auto fullAux=[&]');b=s.index('bool sprint=false;')
s=s[:a]+'auto mkX=[&](){return FBX{hIC.data(),hOC.data(),hIV.data(),hOV.data(),hV.data(),hIF.data(),hOF.data(),auction.data(),rIs.data(),rOs.data(),rIx.data(),rOx.data(),rIi.data(),rOi.data(),n,HK,H1,WD};};FBX X;\n'+s[b:]
rep('{const size_t z=cur[i].hist;fullAux(cur[i],xB.data()+z*AB,xF.data()+z*n,xD.data()+z*2,k>0);}','{const size_t z=cur[i].hist;fbFull(X,cur[i].pl,cur[i].minRank,xB.data()+z*AB,xF.data()+z*n,xD.data()+z*2,k>0);}')
rep('if(inc&&(k==0||(fbAuction>0&&k%fbAG==0))){buildRev(hOC,rOs,rOx,rOi);if(k==0)buildRev(hIC,rIs,rIx,rIi);','if(inc&&(k==0||(fbAuction>0&&k%fbAG==0))){buildRev(hOC,rOs,rOx,rOi);if(k==0)buildRev(hIC,rIs,rIx,rIi);X=mkX();')
rep('updAux(c,t,b,lo,d,o);}','fbUpd(X,c.pl,t,b,lo,d,o);}')
open(sys.argv[2],'w').write(s)
