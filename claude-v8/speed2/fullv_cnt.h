static long long gPc[6];static struct GPC{~GPC(){fprintf(stderr,"PATH x %lld inslow %lld a0neg %lld fast %lld outslow %lld\n",gPc[0],gPc[1],gPc[2],gPc[3],gPc[4]);}}gPC;static void fbFullV(const FBX&X,const uint64_t*__restrict pl,const int minRank,short*__restrict G,double*__restrict d){
const int n=X.n,HK=X.HK,H1=X.H1,WD=X.WD;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc;
const int*__restrict qV=X.qV,*__restrict qO=X.qO,*__restrict qF=X.qF;double A=0,HO=0;memcpy(G+minRank,X.g0+minRank,(n-minRank)*2);
for(int ww=minRank>>6;ww<WD;ww++){uint64_t bb=~pl[ww];while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
const FBR r=X.r[x];gPc[0]++;if(r.i<0||FBPL(r.i)){gPc[1]++;const int i=fbNx(pl,hIC+(size_t)x*HK,0,HK);A+=hV[x*H1+i];G[x]+=qV[x*H1+i]-qV[x*H1];}else A+=r.h;
const int a0=r.a,a1=r.b;
if(a0<0){HO+=r.s;gPc[2]++;}
else if(!FBPL(a0)&&(a1<0||!FBPL(a1))){G[a0]+=r.d;HO+=r.s;gPc[3]++;}
else{gPc[4]++;const short*oc=hOC+(size_t) x*HK;const float*ov=hOV+(size_t) x*HK;const int j=fbNx(pl,oc,0,HK);if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}}d[0]=A;d[1]=HO;}
