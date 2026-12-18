#!/usr/bin/env python3
# port.py IN OUT GROUPS : exact speed patches on the hr1 (m7g_hr) beam. GROUPS: comma list of
#  p7  trimmed unrestricted gen loop (speed2 p7)
#  p5  maintained lookahead indices (speed2 p5, packed J1|J2<<4 rows as in v15) + p8 branch-free fbFull in-part
#  m1  untouched (non-zero-filled) big arrays: xF, xM, hp, ha
import sys
s=open(sys.argv[1]).read();G=sys.argv[3].split(',')
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a[:80],s.count(a));s=s.replace(a,b)
if 'p7' in G:
    rep('else{uint64_t bits=~pl[w]&(~0ULL<<(Kq4&63));while(true){while(!bits){if(++w>=WD)goto done;bits=~pl[w];}const int t=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;const long long o=OP[2*t],q=OP[2*t+1],reg=o*aP-q*aO;FBEMIT aO+=o;aP+=q;cnt++;if(cnt>=D2&&Kq3>=FBKMIN)break;}}',
        'else{uint64_t bits=~pl[w]&(~0ULL<<(Kq4&63));size_t wb=(size_t)w<<6;uint64_t fw=(F&2)?fm[w]:0;const U4 ph=(U4)pi<<9;\n'
        '#define FBNXT while(!bits){if(++w>=WD)goto done;bits=~pl[w];wb=(size_t)w<<6;if(F&2)fw=fm[w];}const unsigned b=(unsigned)__builtin_ctzll(bits);bits&=bits-1;const size_t t=wb+b;const long long*op=OP+2*t;const long long o=op[0],q=op[1],reg=o*aP-q*aO;bool ok=true;if(F&2)ok=(fw>>b)&1;if((F&4)&&ok){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}if(ok){Kq3++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=ph|(U4)t;}}aO+=o;aP+=q;cnt++;\n'
        'for(;cnt<D2;){FBNXT}if(Kq3<FBKMIN)while(true){FBNXT if(Kq3>=FBKMIN)break;}}\n#undef FBNXT\n')
if 'p5' in G:
    rep('static void fbFull(const FBX&X,const uint64_t*__restrict pl,const int Kq4,short*__restrict G,double*__restrict d){',
        'static void fbFull(const FBX&X,const uint64_t*__restrict pl,const int Kq4,short*__restrict G,double*__restrict d,uint8_t*__restrict M,const bool ini){')
    rep('double A=0,HO=0;memcpy(G+Kq4,X.g0+Kq4,(n-Kq4)*2);','double A=0,HO=0;memcpy(G+Kq4,X.g0+Kq4,(n-Kq4)*2);uint8_t*__restrict MI=M,*__restrict MJ=M+n;')
    rep('const FBR r=X.r[x];if(r.i<0||FBPL(r.i)){const int i=fbNx(pl,hIC+(size_t)x*HK,0,HK);A+=hV[x*H1+i];G[x]+=qV[x*H1+i]-qV[x*H1];}else A+=r.h;',
        'const FBR r=X.r[x];int i;if(ini){i=(r.i<0||FBPL(r.i))?fbNx(pl,hIC+(size_t)x*HK,0,HK):0;MI[x]=(uint8_t)i;}else i=MI[x];A+=hV[x*H1+i];G[x]+=qV[x*H1+i]-qV[x*H1];')
    rep('if(a0<0)HO+=r.s;\nelse if(!FBPL(a0)&&(a1<0||!FBPL(a1))){G[a0]+=r.d;HO+=r.s;}\nelse{const short*oc=hOC+(size_t) x*HK;const float*ov=hOV+(size_t) x*HK;const int j=fbNx(pl,oc,0,HK);if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}}d[0]=A;d[1]=HO;}',
        'if(a0<0){HO+=r.s;MJ[x]=(uint8_t)(HK|HK<<4);}\nelse if(!FBPL(a0)&&(a1<0||!FBPL(a1))){G[a0]+=r.d;HO+=r.s;MJ[x]=(uint8_t)((a1<0?HK:1)<<4);}\nelse{const short*oc=hOC+(size_t) x*HK;const float*ov=hOV+(size_t) x*HK;const int j=fbNx(pl,oc,0,HK);int j2=HK;if(j<HK){j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];MJ[x]=(uint8_t)(j|j2<<4);}}}d[0]=A;d[1]=HO;}')
    i=s.index('static void fbUpd(');j=s.index('template<class TU>static std::vector<int>fastBeam(')
    s=s[:i]+('static void fbUpd(const FBX&X,const uint64_t*__restrict pl,const int t,short*__restrict G,double*__restrict d,uint8_t*__restrict M){const int*__restrict qV=X.qV,*__restrict qO=X.qO,*__restrict qF=X.qF;\n'
    'const int n=X.n,HK=X.HK,H1=X.H1;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC,*__restrict rIx=X.rIx,*__restrict rOx=X.rOx;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc;const int*__restrict rIs=X.rIs,*__restrict rOs=X.rOs;const uint8_t*__restrict rIi=X.rIi,*__restrict rOi=X.rOi;uint8_t*__restrict MI=M,*__restrict MJ=M+n;double d0=d[0],d1=d[1];\n'
    '{d0-=hV[(size_t)t*H1+MI[t]];const short*oc=hOC+(size_t)t*HK;const float*ov=hOV+(size_t)t*HK;const int j=MJ[t]&15,j2=MJ[t]>>4;\n'
    'if(j<HK){G[oc[j]]-=qO[t*HK+j]-(j2<HK?qO[t*HK+j2]:qF[t]);d1-=ov[j]+auc[t];}else d1-=hOF[t]+auc[t];}\n'
    'for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[3*e],idx=rIi[e];if(FBPL(x)|(MI[x]!=idx))continue;const int ni=fbNx(pl,hIC+(size_t)x*HK,idx+1,HK);\n'
    'd0+=hV[(size_t)x*H1+ni]-hV[(size_t)x*H1+idx];G[x]+=qV[x*H1+ni]-qV[x*H1+idx];MI[x]=(uint8_t)ni;}\n'
    'for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const int x=rOx[3*e],idx=rOi[e];if(FBPL(x))continue;const int j1=MJ[x]&15,j2=MJ[x]>>4;\n'
    'if(j1==idx){const short*oc=hOC+(size_t)x*HK;const float*ov=hOV+(size_t)x*HK;if(j2<HK){const int j3=fbNx(pl,oc,j2+1,HK);G[oc[j2]]+=qO[x*HK+j2]-(j3<HK?qO[x*HK+j3]:qF[x]);d1+=ov[j2]-ov[idx];MJ[x]=(uint8_t)(j2|j3<<4);}else{d1+=hOF[x]-ov[idx];MJ[x]=(uint8_t)(HK|j2<<4);}}\n'
    'else if(j2==idx){const short*oc=hOC+(size_t)x*HK;const int nj=fbNx(pl,oc,idx+1,HK);G[oc[j1]]+=qO[x*HK+idx]-(nj<HK?qO[x*HK+nj]:qF[x]);MJ[x]=(uint8_t)(j1|nj<<4);}}\n'
    'd[0]=d0;d[1]=d1;}\n'
    'static void fbUpdI(const FBX&X,const uint64_t*__restrict pl,const int t,uint8_t*__restrict MI){const int HK=X.HK;const short*__restrict hIC=X.hIC,*__restrict rIx=X.rIx;const int*__restrict rIs=X.rIs;const uint8_t*__restrict rIi=X.rIi;\n'
    'for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[3*e],idx=rIi[e];if(FBPL(x)|(MI[x]!=idx))continue;MI[x]=(uint8_t)fbNx(pl,hIC+(size_t)x*HK,idx+1,HK);}}')+s[j:]
    rep('vector<short>xF;vector<double>xD;vector<int>fr,pc;','vector<short>xF;vector<double>xD;vector<uint8_t>xM;vector<int>fr,pc;')
    rep('if(inc){xF.resize((size_t) 2*W*n);','if(inc){xF.resize((size_t) 2*W*n);xM.resize((size_t) 4*W*n);')
    rep('fbFull(X,cur[i].pl,cur[i].Kq4,xF.data()+z*n,xD.data()+z*2);','fbFull(X,cur[i].pl,cur[i].Kq4,xF.data()+z*n,xD.data()+z*2,xM.data()+z*2*n,k==0);')
    rep('if(o){if(!own){const int m0=c.Kq4;memcpy(lo+m0,xF.data()+z0*n+m0,(n-m0)*sizeof(short));d[0]=xD[z0*2];d[1]=xD[z0*2+1];}fbUpd(X,c.pl,t,lo,d);}}',
        'uint8_t*mo=xM.data()+z*2*n;const uint8_t*mp=xM.data()+z0*2*n;const int m0=c.Kq4,m1=cur[q.parent].Kq4;if(o){if(!own){memcpy(lo+m0,xF.data()+z0*n+m0,(n-m0)*sizeof(short));d[0]=xD[z0*2];d[1]=xD[z0*2+1];memcpy(mo+m1,mp+m1,n-m1);memcpy(mo+n+m1,mp+n+m1,n-m1);}fbUpd(X,c.pl,t,lo,d,mo);}else{if(!own)memcpy(mo+m1,mp+m1,n-m1);fbUpdI(X,c.pl,t,mo);}}')
if 'p6' in G:  # p5-lite: one byte per x per slot (MI low nibble = first unplaced in-cand, J1 high nibble = first unplaced out-cand)
    rep('static void fbFull(const FBX&X,const uint64_t*__restrict pl,const int Kq4,short*__restrict G,double*__restrict d){',
        'static void fbFull(const FBX&X,const uint64_t*__restrict pl,const int Kq4,short*__restrict G,double*__restrict d,uint8_t*__restrict M,const bool ini){')
    rep('const FBR r=X.r[x];if(r.i<0||FBPL(r.i)){const int i=fbNx(pl,hIC+(size_t)x*HK,0,HK);A+=hV[x*H1+i];G[x]+=qV[x*H1+i]-qV[x*H1];}else A+=r.h;',
        'const FBR r=X.r[x];int i;if(ini)i=(r.i<0||FBPL(r.i))?fbNx(pl,hIC+(size_t)x*HK,0,HK):0;else i=M[x]&15;A+=hV[x*H1+i];G[x]+=qV[x*H1+i]-qV[x*H1];')
    rep('if(a0<0)HO+=r.s;\nelse if(!FBPL(a0)&&(a1<0||!FBPL(a1))){G[a0]+=r.d;HO+=r.s;}\nelse{const short*oc=hOC+(size_t) x*HK;const float*ov=hOV+(size_t) x*HK;const int j=fbNx(pl,oc,0,HK);if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}}}d[0]=A;d[1]=HO;}',
        'int jj=0;if(a0<0){HO+=r.s;jj=HK;}\nelse if(!FBPL(a0)&&(a1<0||!FBPL(a1))){G[a0]+=r.d;HO+=r.s;}\nelse{const short*oc=hOC+(size_t) x*HK;const float*ov=hOV+(size_t) x*HK;const int j=fbNx(pl,oc,0,HK);jj=j;if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]+=qO[x*HK+j]-(j2<HK?qO[x*HK+j2]:qF[x]);HO+=ov[j]+auc[x];}else HO+=hOF[x]+auc[x];}M[x]=(uint8_t)(i|jj<<4);}}d[0]=A;d[1]=HO;}')
    i=s.index('static void fbUpd(');j=s.index('template<class TU>static std::vector<int>fastBeam(')
    s=s[:i]+('static void fbUpd(const FBX&X,const uint64_t*__restrict pl,const int t,short*__restrict G,double*__restrict d,uint8_t*__restrict M){const int*__restrict qV=X.qV,*__restrict qO=X.qO,*__restrict qF=X.qF;\n'
    'const int HK=X.HK,H1=X.H1;const short*__restrict hIC=X.hIC,*__restrict hOC=X.hOC,*__restrict rIx=X.rIx,*__restrict rOx=X.rOx;const float*__restrict hV=X.hV,*__restrict hOV=X.hOV,*__restrict hOF=X.hOF,*__restrict auc=X.auc;const int*__restrict rIs=X.rIs,*__restrict rOs=X.rOs;const uint8_t*__restrict rIi=X.rIi,*__restrict rOi=X.rOi;double d0=d[0],d1=d[1];\n'
    '{d0-=hV[(size_t)t*H1+(M[t]&15)];const short*oc=hOC+(size_t)t*HK;const float*ov=hOV+(size_t)t*HK;const int j=M[t]>>4;\n'
    'if(j<HK){const int j2=fbNx(pl,oc,j+1,HK);G[oc[j]]-=qO[t*HK+j]-(j2<HK?qO[t*HK+j2]:qF[t]);d1-=ov[j]+auc[t];}else d1-=hOF[t]+auc[t];}\n'
    'for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[e],idx=rIi[e];if(FBPL(x)|((M[x]&15)!=idx))continue;const int ni=fbNx(pl,hIC+(size_t)x*HK,idx+1,HK);\n'
    'd0+=hV[(size_t)x*H1+ni]-hV[(size_t)x*H1+idx];G[x]+=qV[x*H1+ni]-qV[x*H1+idx];M[x]=(uint8_t)((M[x]&240)|ni);}\n'
    'for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const int x=rOx[e],idx=rOi[e];if(FBPL(x))continue;const int j1=M[x]>>4;if(j1>idx)continue;const short*oc=hOC+(size_t)x*HK;\n'
    'if(j1==idx){const float*ov=hOV+(size_t)x*HK;const int j2=fbNx(pl,oc,idx+1,HK);if(j2<HK){const int j3=fbNx(pl,oc,j2+1,HK);G[oc[j2]]+=qO[x*HK+j2]-(j3<HK?qO[x*HK+j3]:qF[x]);d1+=ov[j2]-ov[idx];}else d1+=hOF[x]-ov[idx];M[x]=(uint8_t)((M[x]&15)|j2<<4);}\n'
    'else{const int j2=fbNx(pl,oc,j1+1,HK);if(j2>idx)G[oc[j1]]+=qO[x*HK+idx]-(j2<HK?qO[x*HK+j2]:qF[x]);}}\n'
    'd[0]=d0;d[1]=d1;}\n'
    'static void fbUpdI(const FBX&X,const uint64_t*__restrict pl,const int t,uint8_t*__restrict M){const int HK=X.HK;const short*__restrict hIC=X.hIC,*__restrict rIx=X.rIx;const int*__restrict rIs=X.rIs;const uint8_t*__restrict rIi=X.rIi;\n'
    'for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[e],idx=rIi[e];if(FBPL(x)|((M[x]&15)!=idx))continue;M[x]=(uint8_t)((M[x]&240)|fbNx(pl,hIC+(size_t)x*HK,idx+1,HK));}}')+s[j:]
    rep('rx.resize(3*st[n]);','rx.resize(st[n]);')
    rep('short*r=&rx[3*fp[y]];r[0]=(short)x;r[1]=i<m?n:C[(size_t)x*HK];r[2]=i<m?n:C[(size_t)x*HK+m-1];ri[fp[y]++]=(uint8_t)i;','rx[fp[y]]=(short)x;ri[fp[y]++]=(uint8_t)i;')
    rep('vector<short>xF;vector<double>xD;vector<int>fr,pc;','vector<short>xF;vector<double>xD;vector<uint8_t>xM;vector<int>fr,pc;')
    rep('if(inc){xF.resize((size_t) 2*W*n);','if(inc){xF.resize((size_t) 2*W*n);xM.resize((size_t) 2*W*n);')
    rep('fbFull(X,cur[i].pl,cur[i].Kq4,xF.data()+z*n,xD.data()+z*2);','fbFull(X,cur[i].pl,cur[i].Kq4,xF.data()+z*n,xD.data()+z*2,xM.data()+z*n,k==0);')
    rep('if(o){if(!own){const int m0=c.Kq4;memcpy(lo+m0,xF.data()+z0*n+m0,(n-m0)*sizeof(short));d[0]=xD[z0*2];d[1]=xD[z0*2+1];}fbUpd(X,c.pl,t,lo,d);}}',
        'uint8_t*mo=xM.data()+z*n;const int m1=cur[q.parent].Kq4;if(!own)memcpy(mo+m1,xM.data()+z0*n+m1,n-m1);if(o){if(!own){const int m0=c.Kq4;memcpy(lo+m0,xF.data()+z0*n+m0,(n-m0)*sizeof(short));d[0]=xD[z0*2];d[1]=xD[z0*2+1];}fbUpd(X,c.pl,t,lo,d,mo);}else fbUpdI(X,c.pl,t,mo);}')
if 'm1' in G:
    rep('struct FBR{short i,a,b,d;float h,s;};','template<class T>struct Rq{T*p=0;~Rq(){delete[]p;}void resize(size_t m){delete[]p;p=new T[m];}T*data(){return p;}T&operator[](size_t i){return p[i];}};struct FBR{short i,a,b,d;float h,s;};')
    rep('vector<int>hp((size_t) n*W);vector<short>ha((size_t) n*W);','Rq<int>hp;hp.resize((size_t) n*W);Rq<short>ha;ha.resize((size_t) n*W);')
    rep('vector<short>xF;','Rq<short>xF;')
    if 'p5' in G: rep('vector<uint8_t>xM;','Rq<uint8_t>xM;')
if 'pf' in G:
    rep('if(inc){const size_t z=f.hist;__builtin_prefetch(xF.data()+z*n+f.Kq4);__builtin_prefetch(xF.data()+z*n+f.Kq4+32);}',
        'if(inc){const size_t z=f.hist;__builtin_prefetch(xF.data()+z*n+f.Kq4);__builtin_prefetch(xF.data()+z*n+f.Kq4+32);__builtin_prefetch(xM.data()+z*2*n+f.Kq4);__builtin_prefetch(xM.data()+z*2*n+n+f.Kq4);}')
if 'sf' in G:  # chunked selection filter
    rep('size_t m=0;for(size_t i=0;i<P;i++){q[m]=(int)i;m+=pp[i]>=thr;}sel.assign(q,q+m);}',
        'size_t m=0,i=0;for(;i+8<=P;i+=8){int a=0;for(int j=0;j<8;j++)a|=pp[i+j]>=thr;if(a)for(int j=0;j<8;j++){q[m]=(int)(i+j);m+=pp[i+j]>=thr;}}for(;i<P;i++){q[m]=(int)i;m+=pp[i]>=thr;}sel.assign(q,q+m);}')
if 'dd' in G:  # dedup: compact parent hash array + precomputed keys + slot prefetch
    rep('vector<int>sel,uniq,sB;vector<double>samp;','vector<int>sel,uniq,sB;vector<double>samp;vector<uint64_t>hh,kk;')
    rep('fbSC=fbSF=0;for(int pi=0;pi<(int)cur.size();pi++){','fbSC=fbSF=0;hh.resize(cur.size());for(int pi=0;pi<(int)cur.size();pi++){')
    rep('const St&s=cur[pi];const int last=s.last,dc=s.dcrit;','const St&s=cur[pi];hh[pi]=s.h;const int last=s.last,dc=s.dcrit;')
    rep('for(int id:sel){const FBQ q=fbQ(props[id]);const uint64_t key=((cur[q.parent].h^zh[q.t])+zl[q.t])*0x9E3779B97F4A7C15ULL;size_t slot=key>>(64-hl);',
        'const size_t SS=sel.size();kk.resize(SS);for(size_t i=0;i<SS;i++){const FBQ q=fbQ(props[sel[i]]);kk[i]=((hh[q.parent]^zh[q.t])+zl[q.t])*0x9E3779B97F4A7C15ULL;}for(size_t i=0;i<SS;i++){if(i+16<SS)__builtin_prefetch(&ht[kk[i+16]>>(64-hl)]);const int id=sel[i];const uint64_t key=kk[i];size_t slot=key>>(64-hl);')
if 'ub' in G:  # reverse lists stride 1 (p5 no longer reads r[1],r[2]) + gather hits before updating
    rep('rx.resize(3*st[n]);','rx.resize(st[n]);')
    rep('short*r=&rx[3*fp[y]];r[0]=(short)x;r[1]=i<m?n:C[(size_t)x*HK];r[2]=i<m?n:C[(size_t)x*HK+m-1];ri[fp[y]++]=(uint8_t)i;','rx[fp[y]]=(short)x;ri[fp[y]++]=(uint8_t)i;')
    rep('for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[3*e],idx=rIi[e];if(FBPL(x)|(MI[x]!=idx))continue;const int ni=fbNx(pl,hIC+(size_t)x*HK,idx+1,HK);',
        'int hs[512],nh=0;for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[e];hs[nh]=e;nh+=!FBPL(x)&(MI[x]==rIi[e]);}for(int h=0;h<nh;h++){const int e=hs[h],x=rIx[e],idx=rIi[e];const int ni=fbNx(pl,hIC+(size_t)x*HK,idx+1,HK);')
    rep('for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const int x=rOx[3*e],idx=rOi[e];if(FBPL(x))continue;const int j1=MJ[x]&15,j2=MJ[x]>>4;',
        'nh=0;for(int e=rOs[t],ee=rOs[t+1];e<ee;e++){const int x=rOx[e],v=MJ[x],idx=rOi[e];hs[nh]=e;nh+=!FBPL(x)&(((v&15)==idx)|((v>>4)==idx));}for(int h=0;h<nh;h++){const int e=hs[h],x=rOx[e],idx=rOi[e];const int j1=MJ[x]&15,j2=MJ[x]>>4;')
    rep('for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[3*e],idx=rIi[e];if(FBPL(x)|(MI[x]!=idx))continue;MI[x]=(uint8_t)fbNx(pl,hIC+(size_t)x*HK,idx+1,HK);}}',
        'for(int e=rIs[t],ee=rIs[t+1];e<ee;e++){const int x=rIx[e],idx=rIi[e];if(FBPL(x)|(MI[x]!=idx))continue;MI[x]=(uint8_t)fbNx(pl,hIC+(size_t)x*HK,idx+1,HK);}}')
if 'rr' in G:  # restricted gen: same-word gap fast path (placed bits between consecutive eligible items)
    rep('cnt+=t-p;for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;while(x){const int y=(v<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}',
        'cnt+=t-p;if((p>>6)==ww){uint64_t x=pl[ww]&((1ULL<<(t&63))-1)&(~0ULL<<(p&63));while(x){const int y=(ww<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}else for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;while(x){const int y=(v<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}')
if 'bt' in G:  # restricted gen: byte-table masked sums of oR/pR over placed bits in the gap (tables BT[(byte<<8|mask)*2+{0,1}], built once per beam)
    rep('const long long*__restrict OP,','const long long*__restrict OP,const long long*__restrict BT,')
    rep('cO2.data(),cP2.data(),OPv.data(),','cO2.data(),cP2.data(),OPv.data(),BTv.data(),')
    rep('for(int d=max(0,lR[t]);d<n;d++)FM[(size_t) d*WD+(t>>6)]|=1ULL<<(t&63);}',
        'for(int d=max(0,lR[t]);d<n;d++)FM[(size_t) d*WD+(t>>6)]|=1ULL<<(t&63);}vector<long long>BTv((size_t)WD<<12,0);for(int b=0;b<WD*8;b++){long long*T=BTv.data()+((size_t)b<<9);for(int m=1;m<256;m++){const int y=8*b+__builtin_ctz(m);const long long*u=T+2*(m&(m-1));T[2*m]=u[0]+(y<n?oR[y]:0);T[2*m+1]=u[1]+(y<n?pR[y]:0);}}')
    rep('if((p>>6)==ww){uint64_t x=pl[ww]&((1ULL<<(t&63))-1)&(~0ULL<<(p&63));while(x){const int y=(ww<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}else for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;while(x){const int y=(v<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}',
        'if((p>>6)==ww){uint64_t x=pl[ww]&((1ULL<<(t&63))-1)&(~0ULL<<(p&63));if(x){cnt-=__builtin_popcountll(x);const long long*B=BT+((size_t)ww<<12);do{const int s=__builtin_ctzll(x)&56;const long long*e=B+((s<<6)|(int)(((x>>s)&255)<<1));aO-=e[0];aP-=e[1];x&=~(255ULL<<s);}while(x);}}else for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;if(x){cnt-=__builtin_popcountll(x);const long long*B=BT+((size_t)v<<12);do{const int s=__builtin_ctzll(x)&56;const long long*e=B+((s<<6)|(int)(((x>>s)&255)<<1));aO-=e[0];aP-=e[1];x&=~(255ULL<<s);}while(x);}}')
if 'bn' in G:  # like bt but 4-bit (nibble) tables: BN[(nib<<4|mask)*2+{0,1}], WD*4 KB
    rep('const long long*__restrict OP,','const long long*__restrict OP,const long long*__restrict BT,')
    rep('cO2.data(),cP2.data(),OPv.data(),','cO2.data(),cP2.data(),OPv.data(),BTv.data(),')
    rep('for(int d=max(0,lR[t]);d<n;d++)FM[(size_t) d*WD+(t>>6)]|=1ULL<<(t&63);}',
        'for(int d=max(0,lR[t]);d<n;d++)FM[(size_t) d*WD+(t>>6)]|=1ULL<<(t&63);}vector<long long>BTv((size_t)WD<<9,0);for(int b=0;b<WD*16;b++){long long*T=BTv.data()+((size_t)b<<5);for(int m=1;m<16;m++){const int y=4*b+__builtin_ctz(m);const long long*u=T+2*(m&(m-1));T[2*m]=u[0]+(y<n?oR[y]:0);T[2*m+1]=u[1]+(y<n?pR[y]:0);}}')
    rep('if((p>>6)==ww){uint64_t x=pl[ww]&((1ULL<<(t&63))-1)&(~0ULL<<(p&63));while(x){const int y=(ww<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}else for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;while(x){const int y=(v<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];cnt--;}}',
        'if((p>>6)==ww){uint64_t x=pl[ww]&((1ULL<<(t&63))-1)&(~0ULL<<(p&63));if(x){cnt-=__builtin_popcountll(x);const long long*B=BT+((size_t)ww<<9);do{const int s=__builtin_ctzll(x)&60;const long long*e=B+((s<<3)|(int)(((x>>s)&15)<<1));aO-=e[0];aP-=e[1];x&=~(15ULL<<s);}while(x);}}else for(int v=p>>6;v<=(t-1)>>6&&p<t;v++){uint64_t x=pl[v];if(v==(p>>6))x&=~0ULL<<(p&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;if(x){cnt-=__builtin_popcountll(x);const long long*B=BT+((size_t)v<<9);do{const int s=__builtin_ctzll(x)&60;const long long*e=B+((s<<3)|(int)(((x>>s)&15)<<1));aO-=e[0];aP-=e[1];x&=~(15ULL<<s);}while(x);}}')
open(sys.argv[2],'w').write(s)
