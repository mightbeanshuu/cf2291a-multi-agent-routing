# p3: G quantised to int16 (scale q from a safe per-auction bound), all contributions pre-quantised -> exact integer incremental maintenance
import sys
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a,s.count(a));s=s.replace(a,b)
rep('const float*d01,*s0;int n,HK,H1,WD;}','const float*d01,*s0;const int*qV,*qO,*qF,*qA,*qD;double q;int n,HK,H1,WD;}')
# fbFull
rep('static void fbFull(const FBX&X,const uint64_t*__restrict pl,const int minRank,float*__restrict G,','static void fbFull(const FBX&X,const uint64_t*__restrict pl,const int minRank,short*__restrict G,')
rep('double A=0,HO=0;for(int x=minRank;x<n;x++)G[x]=auc[x];','const int*__restrict qV=X.qV,*__restrict qO=X.qO,*__restrict qF=X.qF,*__restrict qA=X.qA,*__restrict qD=X.qD;double A=0,HO=0;for(int x=minRank;x<n;x++)G[x]=(short)qA[x];')
rep('const float hv=hV[(size_t)x*H1+fbNx(pl,hIC+(size_t)x*HK,0,HK)];A+=hv;G[x]+=hv;','const int hi=x*H1+fbNx(pl,hIC+(size_t)x*HK,0,HK);A+=hV[hi];G[x]+=qV[hi];')
rep('{G[a0]+=d01[x];HO+=s0[x];}','{G[a0]+=qD[x];HO+=s0[x];}')
rep('if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=ov[j]-(j2<HK?ov[j2]:hOF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}}',
    'if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}}')
# fbUpd
rep('const int t,float*__restrict G,double*__restrict d,const bool o){','const int t,short*__restrict G,double*__restrict d,const bool o){const int*__restrict qV=X.qV,*__restrict qO=X.qO,*__restrict qF=X.qF;')
rep('if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]-=ov[j]-(j2<HK?ov[j2]:hOF[t]);d1-=ov[j]+auc[t];}',
    'if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]-=qO[t*HK+j]-(j2<HK?qO[t*HK+j2]:qF[t]);d1-=ov[j]+auc[t];}')
rep('const float dv=hV[(size_t)x*H1+ni]-hV[(size_t)x*H1+idx];d0+=dv;G[x]+=dv;}','d0+=hV[(size_t)x*H1+ni]-hV[(size_t)x*H1+idx];G[x]+=qV[x*H1+ni]-qV[x*H1+idx];}')
rep('if(jn>idx){if(jn<HK){const int j3=fbNx(pl,oc,jn+1,HK);G[oc[jn]]+=ov[jn]-(j3<HK?ov[j3]:hOF[x]);',
    'if(jn>idx){if(jn<HK){const int j3=fbNx(pl,oc,jn+1,HK);G[oc[jn]]+=qO[x*HK+jn]-(j3<HK?qO[x*HK+j3]:qF[x]);')
rep('if(j2>idx)G[oc[jn]]+=ov[idx]-(j2<HK?ov[j2]:hOF[x]);}}','if(j2>idx)G[oc[jn]]+=qO[x*HK+idx]-(j2<HK?qO[x*HK+j2]:qF[x]);}}')
# kernel + call
rep('const float*__restrict aG,','const short*__restrict aG,')
rep('const float*,const float*,double','const float*,const short*,double')
rep('invB,fbHT,room','invB,fbHT*X.q,room')
rep('const float*aLO=nullptr;','const short*aLO=nullptr;')
rep('prefetch(xF.data()+z*n+f.minRank+32)','prefetch(xF.data()+z*n+f.minRank+64)')
rep('prefetch(xF.data()+z*n+f.minRank+16)','prefetch(xF.data()+z*n+f.minRank+32)',2)
rep('vector<float> xF;','vector<short> xF;')
rep('float*lo=','short*lo=')
rep('sizeof(float)','sizeof(short)')
# mkX: quantised tables. bound per target x: max|hV row| + |auc| + sum over y with x in out-list of (max-min of y's out values incl. fallback)
rep('auto mkX=[&](){','vector<int> qV((size_t)n*H1),qO((size_t)n*HK),qF(n),qA(n),qD(n);vector<double> qB(n);auto mkX=[&](){double q=0;fill(qB.begin(),qB.end(),0.);for(int x=0;x<n;x++){float a=hOF[x],b=a;for(int i=0;i<HK&&hOC[(size_t)x*HK+i]>=0;i++){a=min(a,hOV[(size_t)x*HK+i]);b=max(b,hOV[(size_t)x*HK+i]);}for(int i=0;i<HK&&hOC[(size_t)x*HK+i]>=0;i++)qB[hOC[(size_t)x*HK+i]]+=b-a;}for(int x=0;x<n;x++){double m=0;for(int i=0;i<H1;i++)m=max(m,(double)fabs(hV[(size_t)x*H1+i]));q=max(q,qB[x]+m+fabs(auction[x]));}q=max(q,1e-30)/30000;auto Q=[&](float v){return (int)lrint(v/q);};for(size_t i=0;i<qV.size();i++)qV[i]=Q(hV[i]);for(size_t i=0;i<qO.size();i++)qO[i]=Q(hOV[i]);for(int x=0;x<n;x++){qF[x]=Q(hOF[x]);qA[x]=Q(auction[x]);qD[x]=qO[(size_t)x*HK]-(HK>1&&hOC[(size_t)x*HK+1]>=0?qO[(size_t)x*HK+1]:qF[x]);}')
rep('xc0.data(),xc1.data(),xd01.data(),xs0.data(),n,HK,H1,WD};};','xc0.data(),xc1.data(),xd01.data(),xs0.data(),qV.data(),qO.data(),qF.data(),qA.data(),qD.data(),q,n,HK,H1,WD};};')
open(sys.argv[2],'w').write(s)
