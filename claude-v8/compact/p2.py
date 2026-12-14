# p2: lookahead slot = one float per rank G[x] = hV[x][first unplaced in-cand] + lo[x] + auc[x] (+2 doubles);
#     qi/q1 byte arrays dropped (first-unplaced indices recomputed by scanning the 12-entry candidate rows against pl)
import sys
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a,s.count(a));s=s.replace(a,b)
a=s.index('static void fbFull(');b=s.index('template<class TU> static std::vector<int> fastBeam')
NEW=r'''#define FBPL(y) ((pl[(y)>>6]>>((y)&63))&1)
static void fbFull(const FBX&X,const uint64_t*__restrict pl,const int minRank,float*__restrict G,double*__restrict d){
const int n=X.n,HK=X.HK,H1=X.H1,WD=X.WD;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc,*__restrict d01=X.d01,*__restrict s0=X.s0;const short*__restrict c0=X.c0,*__restrict c1=X.c1;
double A=0,HO=0;for(int x=minRank;x<n;x++)G[x]=auc[x];
for(int ww=minRank>>6;ww<WD;ww++){uint64_t bb=~pl[ww];while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
const float hv=hV[(size_t)x*H1+fbNx(pl,hIC+(size_t)x*HK,0,HK)];A+=hv;G[x]+=hv;
const int a0=c0[x],a1=c1[x];
if(a0<0)HO+=s0[x];
else if(!FBPL(a0)&&(a1<0||!FBPL(a1))){G[a0]+=d01[x];HO+=s0[x];}
else{const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;const int j=fbNx(pl,oc,0,HK);
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=ov[j]-(j2<HK?ov[j2]:hOF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}}
d[0]=A;d[1]=HO;}
static void fbUpd(const FBX&X,const uint64_t*__restrict pl,const int t,float*__restrict G,double*__restrict d,const bool o){
const int HK=X.HK,H1=X.H1;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC,*__restrict rIx=X.rIx,*__restrict rOx=X.rOx;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc;
const int*__restrict rIs=X.rIs,*__restrict rOs=X.rOs;const uint8_t*__restrict rIi=X.rIi,*__restrict rOi=X.rOi;double d0=d[0],d1=d[1];
{d0-=hV[(size_t)t*H1+fbNx(pl,hIC+(size_t)t*HK,0,HK)];if(o){const short*oc=hOC+(size_t)t*HK;const float*ov=hOV+(size_t)t*HK;const int j=fbNx(pl,oc,0,HK);
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]-=ov[j]-(j2<HK?ov[j2]:hOF[t]);d1-=ov[j]+auc[t];}else d1-=hOF[t]+auc[t];}}
for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[e],idx=rIi[e];if(FBPL(x))continue;const int ni=fbNx(pl,hIC+(size_t)x*HK,0,HK);if(ni<idx)continue;
const float dv=hV[(size_t)x*H1+ni]-hV[(size_t)x*H1+idx];d0+=dv;G[x]+=dv;}
if(o)for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const int x=rOx[e],idx=rOi[e];if(FBPL(x))continue;const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;const int jn=fbNx(pl,oc,0,HK);
if(jn>idx){if(jn<HK){const int j3=fbNx(pl,oc,jn+1,HK);G[oc[jn]]+=ov[jn]-(j3<HK?ov[j3]:hOF[x]);d1+=ov[jn]-ov[idx];}else d1+=hOF[x]-ov[idx];}
else{const int j2=fbNx(pl,oc,jn+1,HK);if(j2>idx)G[oc[jn]]+=ov[idx]-(j2<HK?ov[j2]:hOF[x]);}}
d[0]=d0;d[1]=d1;}
'''
s=s[:a]+NEW+s[b:]
rep('const float*__restrict hV,const int H1,const uint8_t*__restrict aPI,const float*__restrict aLO,const float*__restrict auc,','const float*__restrict aG,')
rep('Hb-ht*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auc[t]))','Hb-ht*(double)aG[t]')
rep('const float*,const float*,int,const uint8_t*,const float*,const float*,double','const float*,const float*,double')
rep('wrow,hV.data(),H1,aPI,aLO,auction.data(),base,','wrow,aLO,base,')
rep('const uint8_t*aPI=nullptr;const float*aLO=nullptr;','const float*aLO=nullptr;')
rep('aPI=xB.data()+z*AB;aLO=','aLO=')
rep('__builtin_prefetch(xB.data()+z*AB+f.minRank);__builtin_prefetch(xB.data()+z*AB+f.minRank+64);','')
rep('__builtin_prefetch(xB.data()+z*AB+f.minRank);','')
rep('fbFull(X,cur[i].pl,cur[i].minRank,xB.data()+z*AB,xF.data()+z*n,xD.data()+z*2,k>0);','fbFull(X,cur[i].pl,cur[i].minRank,xF.data()+z*n,xD.data()+z*2);')
rep('uint8_t*b=xB.data()+z*AB;float*lo=','float*lo=')
rep('if(!own){const int m0=cur[q.parent].minRank,ml=n-m0;const uint8_t*sb=xB.data()+z0*AB;memcpy(b+m0,sb+m0,ml);if(o){memcpy(b+n+m0,sb+n+m0,ml);memcpy(lo+m0,xF.data()+z0*n+m0,ml*sizeof(float));}',
    'if(!own){const int m0=c.minRank;if(o)memcpy(lo+m0,xF.data()+z0*n+m0,(n-m0)*sizeof(float));')
rep('fbUpd(X,c.pl,t,b,lo,d,o);','fbUpd(X,c.pl,t,lo,d,o);')
rep('vector<uint8_t> xB;vector<float> xF;','vector<float> xF;')
rep('xB.resize((size_t)2*W*AB);','')
rep('const int AB=2*n;','')
open(sys.argv[2],'w').write(s)
