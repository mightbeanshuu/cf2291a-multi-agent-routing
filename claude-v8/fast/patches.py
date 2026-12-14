#!/usr/bin/env python3
# patches.py SRC DST name...  : apply named exact edits to a k1w-style source (documents each accepted/tried edit as code)
import sys
def R(s,a,b,cnt=1):
    assert s.count(a)==cnt,(a[:60],s.count(a))
    return s.replace(a,b)
def p3(s):  # keep reg from fbGen (array pr), drop the cost recomputation loop in expand
    s=R(s,'float*__restrict PM,uint32_t*__restrict PP,size_t np,long long*cf){','float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf){')
    s=R(s,'PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PP[np++]=(uint32_t)pi<<9|t;','PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=(uint32_t)pi<<9|t;')
    s=R(s,'double,double,double,double,long long,int,int,float*,uint32_t*,size_t,long long*);','double,double,double,double,long long,int,int,float*,uint32_t*,long long*,size_t,long long*);')
    s=R(s,'room,D2,pi,pm.data(),props.data(),np,cf);','room,D2,pi,pm.data(),props.data(),pr.data(),np,cf);')
    a='vector<uint32_t> props;vector<float> pm;props.resize((size_t)W*min(n,D2+8));pm.resize((size_t)W*min(n,D2+8));'
    if a in s:s=R(s,a,'vector<uint32_t> props;vector<float> pm;vector<long long> pr;props.resize((size_t)W*min(n,D2+8));pm.resize(props.size());pr.resize(props.size());')
    else:s=R(s,'props.resize((size_t)W*min(n,D2+8));pm.resize((size_t)W*min(n,D2+8));','vector<long long> pr;props.resize((size_t)W*min(n,D2+8));pm.resize(props.size());pr.resize(props.size());')  # newer upstream declares more vectors on this line
    s=R(s,'if(np+n>props.size()){props.resize(2*(np+n));pm.resize(2*(np+n));}','if(np+n>props.size()){props.resize(2*(np+n));pm.resize(2*(np+n));pr.resize(2*(np+n));}')
    s=R(s,'{const St&s=cur[q.parent];long long aO=0,aP=0;const int m=s.minRank;for(int w=m>>6;w<=(t>>6);w++){uint64_t x=~s.pl[w];if(w==(m>>6))x&=~0ULL<<(m&63);if(w==(t>>6))x&=(1ULL<<(t&63))-1;while(x){const int y=(w<<6)+__builtin_ctzll(x);x&=x-1;aO+=oR[y];aP+=pR[y];}}c.cost+=oR[t]*aP-pR[t]*aO;}','c.cost+=pr[id];')
    return s
def dt(s):  # function-pointer table via decltype instead of the 250-byte typedef
    i0=s.index('typedef size_t(*GF)(');i1=s.index('\n',i0)+1
    s=s[:i0]+s[i1:]
    return R(s,'static const GF gTab[16]=','static decltype(&fbGen<0>) gTab[16]=')
def p4(s):  # exact emit-time filter: threshold from a 1/32 parent pre-pass, global proposal index kept so the sampled cut is reproduced exactly; redo unfiltered if not provable
    s=R(s,'PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=(uint32_t)pi<<9|t;','const float v=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PM[np]=v;PR[np]=reg;PP[2*np]=(uint32_t)pi<<9|t;PP[2*np+1]=gi++;np+=v>=lb;')
    s=R(s,'const long long room,const int D2,const int pi,float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf){\nlong long aO=0,aP=0;','const long long room,const int D2,const int pi,const float lb,float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf){\nuint32_t gi=cf[2];long long aO=0,aP=0;')
    s=R(s,'done:cf[0]+=cnt;cf[1]+=found;return np;}','done:cf[0]+=cnt;cf[1]+=found;cf[2]=gi;return np;}')
    s=R(s,'props.resize((size_t)W*min(n,D2+8));pm.resize(props.size());pr.resize(props.size());','pm.resize((size_t)W*min(n,D2+8));pr.resize(pm.size());props.resize(2*pm.size());')
    s=R(s,'if(np+n>props.size()){props.resize(2*(np+n));','if(np+n>pm.size()){props.resize(4*(np+n));')
    assert s.count('props[id]')==3;s=s.replace('props[id]','props[2*id]');s=R(s,'props[uniq[ui+6]]','props[2*uniq[ui+6]]')
    s=R(s,'size_t np=0;const bool useF=fbSF<.45*fbSC;fbSC=fbSF=0;\nfor(int pi=0;pi<(int)cur.size();pi++){',
          'size_t np=0,P;float lb=-1e30f;const bool useF=fbSF<.45*fbSC;auto gt=[](double a,double b){return a>b;};\nfor(int ps=cur.size()<256;;ps++){np=P=0;fbSC=fbSF=0;const int st=ps?1:(int)cur.size()/32;\nfor(int pi=ps?0:st/2;pi<(int)cur.size();pi+=st){')
    s=R(s,'long long cf[2]={0,0};','long long cf[3]={0,0,(long long)P};')
    s=R(s,'room,D2,pi,pm.data(),props.data(),pr.data(),np,cf);','room,D2,pi,lb,pm.data(),props.data(),pr.data(),np,cf);P=cf[2];')
    a=s.index('FBP(2)\nconst size_t P=np;totalProps+=P;');b=s.index('FBP(3)\nuniq.clear();')
    old=s[a:b]
    for frag in ['if(!P)return {};','sel.clear();','if((int)P<=W2e){sel.resize(P);iota(sel.begin(),sel.end(),0);}','const size_t SN=4096;size_t stride=max<size_t>(1,P/SN);samp.clear();for(size_t i=stride/2;i<P;i+=stride)samp.push_back(pm[i]);','size_t want=(size_t)min<double>(samp.size()-1,(double)samp.size()*(1.2*W2e/(double)P)+8);','if((int)sel.size()<W2e){sel.resize(P);iota(sel.begin(),sel.end(),0);}']:
        assert frag in old,frag
    new='''FBP(2)
if(!ps){const size_t r=(size_t)96*W2e/cur.size();if(np>r){samp.assign(pm.begin(),pm.begin()+np);nth_element(samp.begin(),samp.begin()+r,samp.end(),gt);lb=samp[r];}continue;}
totalProps+=P;
#ifdef FBFIX
fbCN[4]+=np;fbCN[5]+=min<double>(P,W2e);
#endif
if(!P)return {};
sel.clear();bool bad=np<P;
if((int)P>W2e){
const size_t stride=max<size_t>(1,P/4096),ns=(P-stride/2+stride-1)/stride,want=(size_t)min<double>(ns-1,(double)ns*(1.2*W2e/(double)P)+8);samp.clear();for(size_t i=0;i<np;i++)if(props[2*i+1]%stride==stride/2)samp.push_back(pm[i]);
if(samp.size()>want){nth_element(samp.begin(),samp.begin()+want,samp.end(),gt);const double thr=samp[want];
{if(sB.size()<np)sB.resize(np);int*q=sB.data();const float*pp=pm.data();size_t m=0;for(size_t i=0;i<np;i++){q[m]=(int)i;m+=pp[i]>=thr;}sel.assign(q,q+m);}
if((int)sel.size()>=W2e)bad=false;
}}
if(!bad)break;lb=-1e30f;
#ifdef FBFIX
fbCN[7]++;
#endif
}
if((int)sel.size()<W2e){sel.resize(P);iota(sel.begin(),sel.end(),0);}
if((int)sel.size()>W2e){nth_element(sel.begin(),sel.begin()+W2e,sel.end(),[&](int a,int b){return pm[a]>pm[b];});sel.resize(W2e);}
'''
    s=s[:a]+new+s[b:]
    # close: remove the old FBP(2) position (end of parent loop) -- parent loop closing braces precede FBP(2) already
    s=R(s,'fprintf(stderr,"scan %.0f found %.0f par_unr %.0f par_res %.0f props %.0f sel %.0f uniq %.0f\\n",fbCN[0],fbCN[1],fbCN[2],fbCN[3],fbCN[4],fbCN[5],fbCN[6]);','fprintf(stderr,"scan %.0f found %.0f par_unr %.0f par_res %.0f props %.0f sel %.0f uniq %.0f redo %.0f\\n",fbCN[0],fbCN[1],fbCN[2],fbCN[3],fbCN[4],fbCN[5],fbCN[6],fbCN[7]);')
    return s
def _lp(s,fa,fb):  # replay the line-level difference fa->fb onto s; each changed block is located by its old text, widened by unchanged neighbour lines until unique
    import difflib
    A=open(fa).read().split('\n');B=open(fb).read().split('\n')
    for tag,i1,i2,j1,j2 in difflib.SequenceMatcher(None,A,B,autojunk=False).get_opcodes():
        if tag=='equal':continue
        k=0
        while s.count('\n'.join(A[i1:i2]))!=1 or i1==i2:
            k+=1;assert k<8,(tag,i1,A[i1][:80])
            if k%2 and i1>0 and A[i1-1]==B[j1-1]:i1-=1;j1-=1
            elif i2<len(A) and j2<len(B) and A[i2]==B[j2]:i2+=1;j2+=1
            elif s.count('\n'.join(A[i1:i2]))==1:break
        s=R(s,'\n'.join(A[i1:i2]),'\n'.join(B[j1:j2]))
    return s
def p2(s):  # 2-byte per agent cache N[x]=i|j<<5|j2<<10 appended to each lookahead row (row n -> 2n shorts)
    return _lp(s,'k1w_p1.cpp','k1w_p2.cpp')
def pd(s):  # guard agents in the reverse lists (no per-state memory): skip entries that cannot matter
    s=R(s,'auto buildRev=[&](const vector<short>&C,vector<int>&st,vector<short>&rx,vector<uint8_t>&ri){','auto buildRev=[&](const vector<short>&C,vector<int>&st,vector<short>&rx,vector<uint8_t>&ri,int m){')
    s=R(s,'rx.resize(st[n]);ri.resize(st[n]);','rx.resize(3*st[n]);ri.resize(st[n]);')
    s=R(s,'rx[fp[y]]=(short)x;ri[fp[y]++]=(uint8_t)i;}};','short*r=&rx[3*fp[y]];r[0]=(short)x;r[1]=i<m?n:C[(size_t)x*HK];r[2]=i<m?n:C[(size_t)x*HK+m-1];ri[fp[y]++]=(uint8_t)i;}};')
    s=R(s,'buildRev(hOC,rOs,rOx,rOi);if(k==0)buildRev(hIC,rIs,rIx,rIi);','buildRev(hOC,rOs,rOx,rOi,2);if(k==0)buildRev(hIC,rIs,rIx,rIi,1);')
    s=R(s,'for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[e],idx=rIi[e];if(FBPL(x))continue;const int ni=','for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const short*r=rIx+3*e;const int x=r[0],idx=rIi[e];if(FBPL(x)|!(FBPL(r[1])|FBPL(r[2])))continue;const int ni=')
    s=R(s,'for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const int x=rOx[e],idx=rOi[e];if(FBPL(x))continue;','for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const short*r=rOx+3*e;const int x=r[0],idx=rOi[e];if(FBPL(x)|!(FBPL(r[1])|FBPL(r[2])))continue;')
    return s
def pg(s):  # 1-byte per agent cache (i|j<<4), stored mirrored after G so the live tail stays contiguous (row 2n -> 3n bytes)
    s=R(s,'double A=0,HO=0;for(int x=minRank;x<n;x++)G[x]=(short)qA[x];','double A=0,HO=0;for(int x=minRank;x<n;x++)G[x]=(short)qA[x];uint8_t*__restrict N=(uint8_t*)(G+n)+n-1;memset(G+n,255,n-minRank);')
    s=R(s,"""const int hi=x*H1+fbNx(pl,hIC+(size_t)x*HK,0,HK);A+=hV[hi];G[x]+=qV[hi];
const int a0=c0[x],a1=c1[x];
if(a0<0)HO+=s0[x];
else if(!FBPL(a0)&&(a1<0||!FBPL(a1))){G[a0]+=qD[x];HO+=s0[x];}
else{const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;const int j=fbNx(pl,oc,0,HK);
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}}""",
"""const int i=fbNx(pl,hIC+(size_t)x*HK,0,HK),hi=x*H1+i;A+=hV[hi];G[x]+=qV[hi];
const int a0=c0[x],a1=c1[x];int j=HK;
if(a0<0)HO+=s0[x];
else if(!FBPL(a0)&&(a1<0||!FBPL(a1))){G[a0]+=qD[x];HO+=s0[x];j=0;}
else{const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;j=fbNx(pl,oc,0,HK);
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}
N[-x]=(uint8_t)(i|j<<4);}}""")
    i0=s.index('static void fbUpd(');i1=s.index('d[0]=d0;d[1]=d1;}',i0)+len('d[0]=d0;d[1]=d1;}')
    new="""static void fbUpd(const FBX&X,const uint64_t*__restrict pl,const int t,const int vt,const int m0,short*__restrict G,double*__restrict d){const int*__restrict qV=X.qV,*__restrict qO=X.qO,*__restrict qF=X.qF;
const int HK=X.HK,H1=X.H1;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC,*__restrict rIx=X.rIx,*__restrict rOx=X.rOx;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc;
const int*__restrict rIs=X.rIs,*__restrict rOs=X.rOs;const uint8_t*__restrict rIi=X.rIi,*__restrict rOi=X.rOi;double d0=d[0],d1=d[1];uint8_t*__restrict N=(uint8_t*)(G+X.n)+X.n-1;
{d0-=hV[(size_t)t*H1+(vt&15)];const short*oc=hOC+(size_t)t*HK;const int j=vt>>4;
if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]-=qO[t*HK+j]-(j2<HK?qO[t*HK+j2]:qF[t]);d1-=hOV[(size_t)t*HK+j]+auc[t];}else d1-=hOF[t]+auc[t];if(t>=m0)N[-t]=255;}
for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[e],idx=rIi[e];if(x<m0)continue;const int v=N[-x];if((v&15)!=idx)continue;const int ni=fbNx(pl,hIC+(size_t)x*HK,idx+1,HK);
d0+=hV[(size_t)x*H1+ni]-hV[(size_t)x*H1+idx];G[x]+=qV[x*H1+ni]-qV[x*H1+idx];N[-x]=(uint8_t)(v+ni-idx);}
for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const int x=rOx[e],idx=rOi[e];if(x<m0)continue;const int v=N[-x],jo=v>>4;if(jo>=HK)continue;const short*oc=hOC+(size_t)x*HK;
if(jo==idx){const float*ov=hOV+(size_t)x*HK;const int jn=fbNx(pl,oc,idx+1,HK);
if(jn<HK){const int j3=fbNx(pl,oc,jn+1,HK);G[oc[jn]]+=qO[x*HK+jn]-(j3<HK?qO[x*HK+j3]:qF[x]);d1+=ov[jn]-ov[idx];}else d1+=hOF[x]-ov[idx];N[-x]=(uint8_t)(v&15|jn<<4);}
else if(idx==jo+1||FBPL(oc[jo+1])){const int j2=fbNx(pl,oc,jo+1,HK);if(j2>idx)G[oc[jo]]+=qO[x*HK+idx]-(j2<HK?qO[x*HK+j2]:qF[x]);}}
d[0]=d0;d[1]=d1;}"""
    s=s[:i0]+new+s[i1:]
    s=R(s,'if(inc){xF.resize((size_t)2*W*n);','const int n2=n+(n+1)/2;if(inc){xF.resize((size_t)2*W*n2);')
    assert s.count('xF.data()+z*n')>=4
    s=s.replace('xF.data()+z*n','xF.data()+z*n2')
    s=R(s,'if(o){if(!own){const int m0=c.minRank;memcpy(lo+m0,xF.data()+z0*n+m0,(n-m0)*sizeof(short));d[0]=xD[z0*2];d[1]=xD[z0*2+1];}fbUpd(X,c.pl,t,lo,d);}}',
          'if(o){const short*lp=xF.data()+z0*n2;const int m0=c.minRank,vt=((const uint8_t*)(lp+n))[n-1-t];if(!own){memcpy(lo+m0,lp+m0,3*(n-m0));d[0]=xD[z0*2];d[1]=xD[z0*2+1];}fbUpd(X,c.pl,t,vt,m0,lo,d);}}')
    s=R(s,'const short*g=xF.data()+(size_t)s.hist*n;','const short*g=xF.data()+(size_t)s.hist*n2;')
    return s
def ht(s):  # dedup hash table: probe only the low 2^hl slots needed for this level (load <= 1/4) instead of the whole 8*W..16*W table (exact: uniq order is first-seen order, independent of table size)
    s=R(s,'FBP(3)\nuniq.clear();','FBP(3)\nint hl=8;while((1<<hl)<4*W2e&&hl<hb)hl++;\nuniq.clear();')
    s=R(s,'size_t slot=key>>(64-hb);','size_t slot=key>>(64-hl);')
    s=R(s,'slot=(slot+1)&(HT-1);','slot=(slot+1)&((1<<hl)-1);')
    return s
def ff(s):  # fbFull fast path: one packed 16-byte record per agent (first in-candidate, first two out-candidates, their default deltas) + prefilled G row; removes c0/c1/s0/qA/qD arrays. Apply AFTER p2/pg.
    s=R(s,'struct FBX{','struct FBR{short i,a,b,d;float h,s;};\nstruct FBX{')
    s=R(s,'const short*c0,*c1;const float*s0;const int*qV,*qO,*qF,*qA,*qD;double q;','const FBR*r;const short*g0;const int*qV,*qO,*qF;double q;')
    i0=s.index('static void fbFull(');i1=s.index('d[0]=A;d[1]=HO;}',i0)
    old=s[i0:i1];pre='';st=''
    if 'memset(G+n,255,2*n);' in old:pre='memset(G+n,255,2*n);';st='G[n+x]=(short)(i|j<<5|j2<<10);'
    elif 'memset(G+n,255,n-minRank);' in old:pre='uint8_t*__restrict N=(uint8_t*)(G+n)+n-1;memset(G+n,255,n-minRank);';st='N[-x]=(uint8_t)(i|j<<4);'
    new="""static void fbFull(const FBX&X,const uint64_t*__restrict pl,const int minRank,short*__restrict G,double*__restrict d){
const int n=X.n,HK=X.HK,H1=X.H1,WD=X.WD;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc;
const int*__restrict qV=X.qV,*__restrict qO=X.qO,*__restrict qF=X.qF;double A=0,HO=0;memcpy(G+minRank,X.g0+minRank,(n-minRank)*2);PRE
for(int ww=minRank>>6;ww<WD;ww++){uint64_t bb=~pl[ww];while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
const FBR r=X.r[x];int i=0,j=HK,j2=HK;if(r.i<0||FBPL(r.i)){i=fbNx(pl,hIC+(size_t)x*HK,0,HK);A+=hV[x*H1+i];G[x]+=qV[x*H1+i]-qV[x*H1];}else A+=r.h;
const int a0=r.a,a1=r.b;
if(a0<0)HO+=r.s;
else if(!FBPL(a0)&&(a1<0||!FBPL(a1))){G[a0]+=r.d;HO+=r.s;j=0;if(a1>=0)j2=1;}
else{const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;j=fbNx(pl,oc,0,HK);
if(j<HK){j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}
STORE}}
""".replace('PRE',pre).replace('STORE',st)
    if not st:
        for a,b in [('int i=0,j=HK,j2=HK;if(r.i<0||FBPL(r.i)){i=fbNx(','if(r.i<0||FBPL(r.i)){const int i=fbNx('),('HO+=r.s;j=0;if(a1>=0)j2=1;}','HO+=r.s;}'),(';j=fbNx(pl,oc,0,HK);',';const int j=fbNx(pl,oc,0,HK);'),('{j2=fbNx(pl,oc,j+1,HK);','{const int j2=fbNx(pl,oc,j+1,HK);'),('HO+=hOF[x]+auc[x];}\n}}','HO+=hOF[x]+auc[x];}}}')]:
            assert new.count(a)==1,a
            new=new.replace(a,b)
    s=s[:i0]+new+s[i1:]
    s=R(s,'vector<short> xc0(n),xc1(n);vector<float> xs0(n);vector<int> qV((size_t)n*H1),qO((size_t)n*HK),qF(n),qA(n),qD(n);','vector<FBR> xr(n);vector<short> xg(n);vector<int> qV((size_t)n*H1),qO((size_t)n*HK),qF(n);')
    s=R(s,'for(int x=0;x<n;x++){qF[x]=Q(hOF[x]);qA[x]=Q(auction[x]);qD[x]=qO[(size_t)x*HK]-(HK>1&&hOC[(size_t)x*HK+1]>=0?qO[(size_t)x*HK+1]:qF[x]);}for(int x=0;x<n;x++){const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;xc0[x]=oc[0];xc1[x]=HK>1?oc[1]:-1;if(oc[0]<0)xs0[x]=hOF[x]+auction[x];else xs0[x]=ov[0]+auction[x];}',
          'for(int x=0;x<n;x++){const short*oc=hOC.data()+(size_t)x*HK;qF[x]=Q(hOF[x]);xg[x]=(short)(Q(auction[x])+qV[(size_t)x*H1]);xr[x]=FBR{hIC[(size_t)x*HK],oc[0],(short)(HK>1?oc[1]:-1),(short)(qO[(size_t)x*HK]-(HK>1&&oc[1]>=0?qO[(size_t)x*HK+1]:qF[x])),hV[(size_t)x*H1],(oc[0]<0?hOF[x]:hOV[(size_t)x*HK])+auction[x]};}')
    s=R(s,'xc0.data(),xc1.data(),xs0.data(),qV.data(),qO.data(),qF.data(),qA.data(),qD.data(),q,','xr.data(),xg.data(),qV.data(),qO.data(),qF.data(),q,')
    return s
def sc(s):  # selection compaction: compare in float (thr is a float value held in a double), saves the per-proposal widening
    s=R(s,'nth_element(samp.begin(),samp.begin()+want,samp.end(),[](double a,double b){return a>b;});const double thr=samp[want];','nth_element(samp.begin(),samp.begin()+want,samp.end(),[](double a,double b){return a>b;});const float thr=samp[want];')
    return s
def sc8(s):  # tried, not kept: skip blocks of 8 proposals without a value above the cut (count loop vectorises, but the per-block branch mispredicts)
    s=R(s,'size_t m=0;for(size_t i=0;i<P;i++){q[m]=(int)i;m+=pp[i]>=thr;}sel.assign(q,q+m);',
          'const float tf=(float)thr;size_t m=0,i=0;for(;i+8<=P;i+=8){int c=0;for(int j=0;j<8;j++)c+=pp[i+j]>=tf;if(c)for(int j=0;j<8;j++){q[m]=(int)(i+j);m+=pp[i+j]>=tf;}}for(;i<P;i++){q[m]=(int)i;m+=pp[i]>=tf;}sel.assign(q,q+m);')
    return s
def ki(s):  # both partial sorts run on (value,index) pairs instead of indices compared through pm[]: same comparisons => same permutation, no dependent random loads
    s=R(s,'struct HE{uint64_t key;int stamp;int val;};','struct KI{float m;int i;};vector<KI> kq;auto kc=[](const KI&a,const KI&b){return a.m>b.m;};struct HE{uint64_t key;int stamp;int val;};')
    s=R(s,'vector<int> sel,uniq,sB;','vector<int> sel,uniq;')
    s=R(s,"""{if(sB.size()<P)sB.resize(P);int*q=sB.data();const float*pp=pm.data();size_t m=0;for(size_t i=0;i<P;i++){q[m]=(int)i;m+=pp[i]>=thr;}sel.assign(q,q+m);}
if((int)sel.size()<W2e){sel.resize(P);iota(sel.begin(),sel.end(),0);}
if((int)sel.size()>W2e){nth_element(sel.begin(),sel.begin()+W2e,sel.end(),[&](int a,int b){return pm[a]>pm[b];});sel.resize(W2e);}""",
"""if(kq.size()<P)kq.resize(P);KI*q=kq.data();const float*pp=pm.data();size_t m=0;for(size_t i=0;i<P;i++){q[m]=KI{pp[i],(int)i};m+=pp[i]>=thr;}
if((int)m<W2e)for(m=0;m<P;m++)q[m]=KI{pp[m],(int)m};
if((int)m>W2e){nth_element(q,q+W2e,q+m,kc);m=W2e;}
sel.resize(m);for(size_t i=0;i<m;i++)sel[i]=q[i].i;""")
    s=R(s,'if((int)uniq.size()>We){nth_element(uniq.begin(),uniq.begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(We);}',
          'if((int)uniq.size()>We){KI*q=kq.data();const size_t m=uniq.size();for(size_t i=0;i<m;i++)q[i]=KI{pm[uniq[i]],uniq[i]};nth_element(q,q+We,q+m,kc);uniq.resize(We);for(int i=0;i<We;i++)uniq[i]=q[i].i;}')
    return s
def inst(s):  # verification instrumentation (FBFIX / FBDIAG / FBP timers) replayed from k1t_orig.cpp -> k1w_base.cpp
    return _lp(s,'k1t_orig.cpp','k1w_base.cpp')
def p1(s):  # skip fbUpd on the level before a full refresh (replayed from k1w_base.cpp -> k1w_p1.cpp)
    return _lp(s,'k1w_base.cpp','k1w_p1.cpp')
_UPL=[r'^if\(\(int\)uniq\.size\(\)>We\)\{.*$',r'^const double FBSEC=.*$',r'^if\(!sprint&&ctl&&k>=8.*$',r'^fill\(auction\.begin\(\),auction\.end\(\),0\.f\);int samples=.*$',r'^static double fbAuction=0;.*$',r'^if\(\(rd>0\|\|.*$']
_st=[]
def upre(s):  # porting to a newer upstream k1t.cpp: temporarily put the old text of upstream-changed lines back so the replayed hunks find their context (upost restores them)
    import re
    O=open('k1t_orig.cpp').read();del _st[:]
    for p in _UPL:
        m=re.findall(p,s,re.M);o=re.findall(p,O,re.M);assert len(m)==1 and len(o)==1,(p,len(m),len(o))
        if m[0]!=o[0]:s=R(s,m[0],o[0]);_st.append((o[0],m[0]))
    return s
def upost(s):
    for o,m in _st:s=R(s,o,m)
    return s
def pz(s):  # proposal buffers grow on demand (the per-parent check already exists) instead of being zero-filled for W*min(n,D2+8) entries up front: same contents, far fewer touched pages. Apply after p3.
    s=R(s,'props.resize((size_t)W*min(n,D2+8));pm.resize(props.size());pr.resize(props.size());','')
    return s
def pz2(s):  # the reg buffer is reserved (untouched pages) and sized on demand in 1.25x steps, instead of being zero-filled for W*min(n,D2+8) entries; props/pm keep the original up-front allocation. Apply after p3.
    s=R(s,'pm.resize(props.size());pr.resize(props.size());','pm.resize(props.size());pr.reserve(props.size());')
    s=R(s,'if(np+n>props.size()){props.resize(2*(np+n));pm.resize(2*(np+n));pr.resize(2*(np+n));}','if(np+n>pr.size()){pr.resize((np+n)*5/4);if(pr.size()>pm.size()){props.resize(pr.size());pm.resize(pr.size());}}')
    return s
if __name__=='__main__':
    s=open(sys.argv[1]).read()
    for nm in sys.argv[3:]:s=globals()[nm](s)
    open(sys.argv[2],'w').write(s)
