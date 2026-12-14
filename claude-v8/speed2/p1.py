# p1: per-state lo[] replaced by G[x]=hV[x][qi[x]]+lo[x]+auc[x]; kernel reads one float; fbFull skips A when kp
import sys
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a[:80],s.count(a));s=s.replace(a,b)
# kernel signature: drop hV,H1,aPI,auc; aLO -> aG
rep('const float*__restrict wrow,const float*__restrict hV,const int H1,const uint8_t*__restrict aPI,const float*__restrict aLO,const float*__restrict auc,const double base','const float*__restrict wrow,const float*__restrict aG,const double base')
rep('((F&1)?Hb-ht*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auc[t])):0.0)','((F&1)?Hb-ht*(double)aG[t]:0.0)')
rep('const long long*,const int*,const uint8_t*,const uint64_t*,const float*,const float*,int,const uint8_t*,const float*,const float*,double,','const long long*,const int*,const uint8_t*,const uint64_t*,const float*,const float*,double,')
rep('pM.data(),wrow,hV.data(),H1,aPI,aLO,auction.data(),base,','pM.data(),wrow,aLO,base,')
rep('double Hb=0;const uint8_t*aPI=nullptr;const float*aLO=nullptr;','double Hb=0;const float*aLO=nullptr;')
rep('aPI=xB.data()+z*AB;aLO=xF.data()+z*n;','aLO=xF.data()+z*n;')
# generation prefetch: only G
rep('__builtin_prefetch(xB.data()+z*AB+f.minRank);__builtin_prefetch(xB.data()+z*AB+f.minRank+64);__builtin_prefetch(xF.data()+z*n+f.minRank);','__builtin_prefetch(xF.data()+z*n+f.minRank);')
# fbFull
old_full=s[s.index('static void fbFull('):s.index('static void fbUpd(')]
new_full='''static void fbFull(const FBX&X,const uint64_t*__restrict pl,const int minRank,uint8_t*__restrict b,float*__restrict G,double*__restrict d,const bool kp){
const int HK=X.HK,H1=X.H1,WD=X.WD;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc,*__restrict d01=X.d01,*__restrict s0=X.s0;const short*__restrict c0=X.c0,*__restrict c1=X.c1;
double A=0,HO=0,H2=0;uint8_t*__restrict qi=b,*__restrict q1=b+X.n;
for(int ww=minRank>>6;ww<WD;ww++){uint64_t bb=~pl[ww];while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
int i;if(kp)i=qi[x];else{i=fbNx(pl,hIC+(size_t)x*HK,0,HK);qi[x]=(uint8_t)i;A+=hV[(size_t)x*H1+i];}G[x]=hV[(size_t)x*H1+i]+auc[x];}}
for(int ww=minRank>>6;ww<WD;ww++){uint64_t bb=~pl[ww];while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
const int a0=c0[x],a1=c1[x];
if(a0<0){q1[x]=(uint8_t)HK;HO+=s0[x];}
else if(!((pl[a0>>6]>>(a0&63))&1)&&(a1<0||!((pl[a1>>6]>>(a1&63))&1))){q1[x]=0;G[a0]+=d01[x];H2+=s0[x];}
else{const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;const int j=fbNx(pl,oc,0,HK);q1[x]=(uint8_t)j;
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=ov[j]-(j2<HK?ov[j2]:hOF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}}
if(!kp)d[0]=A;d[1]=HO+H2;}
'''
s=s.replace(old_full,new_full)
old_upd=s[s.index('static void fbUpd('):s.index('template<class TU> static std::vector<int> fastBeam')]
new_upd='''static void fbUpd(const FBX&X,const uint64_t*__restrict pl,const int t,uint8_t*__restrict b,float*__restrict G,double*__restrict d,const bool o){
const int n=X.n,HK=X.HK,H1=X.H1;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC,*__restrict rIx=X.rIx,*__restrict rOx=X.rOx;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc;
const int*__restrict rIs=X.rIs,*__restrict rOs=X.rOs;const uint8_t*__restrict rIi=X.rIi,*__restrict rOi=X.rOi;uint8_t*__restrict qi=b,*__restrict q1=b+n;double d0=d[0],d1=d[1];
{d0-=hV[(size_t)t*H1+qi[t]];if(o){const short*oc=hOC+(size_t)t*HK;const float*ov=hOV+(size_t)t*HK;const int j=q1[t];
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]-=ov[j]-(j2<HK?ov[j2]:hOF[t]);d1-=ov[j]+auc[t];}else d1-=hOF[t]+auc[t];}}
for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[e],idx=rIi[e];if((pl[x>>6]>>(x&63))&1)continue;if(qi[x]!=idx)continue;
const int ni=fbNx(pl,hIC+(size_t)x*HK,idx+1,HK);const float dv=hV[(size_t)x*H1+ni]-hV[(size_t)x*H1+idx];d0+=dv;if(o)G[x]+=dv;qi[x]=(uint8_t)ni;}
if(o)for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const int x=rOx[e],idx=rOi[e];if((pl[x>>6]>>(x&63))&1)continue;const int j=q1[x];const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;
if(idx==j){const int j2=fbNx(pl,oc,j+1,HK);if(j2<HK){const int j3=fbNx(pl,oc,j2+1,HK);G[oc[j2]]+=ov[j2]-(j3<HK?ov[j3]:hOF[x]);d1+=ov[j2]-ov[j];}else d1+=hOF[x]-ov[j];q1[x]=(uint8_t)j2;}
else if(idx>j){const int j2=fbNx(pl,oc,j+1,HK);if(j2>idx)G[oc[j]]+=ov[idx]-(j2<HK?ov[j2]:hOF[x]);}}
d[0]=d0;d[1]=d1;}
'''
s=s.replace(old_upd,new_upd)
open(sys.argv[2],'w').write(s)
