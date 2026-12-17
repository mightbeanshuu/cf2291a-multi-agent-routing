# bandp.py -- exec'd by band/patch.py (needs rep, P, src in scope). Band-selection patches.
# Env knobs (main beam only when knobs patch present, else every beam call):
#  BM  0 off | 1 risk tie-break (pm - BE*accumRisk) | 2 diversity by last agent | 3 diversity by parent
#      | 4 greedy rollout of BK steps (BK=1 = exact 2-step key); score = pm + BE*(rolloutKey - pm)
#      | 5 tiny-beam rollout: width BW, BK steps (score = best key at depth BK)
#      | 6 in-band lookahead reweight pm+BE*(lookahead part) | 7 in-band cost-so-far reweight pm-BE*C | 8 uniform noise BE*1e-4 (control; BK = noise seed)
#  BLO/BHI band = key ranks [BLO*We, BHI*We); BE weight; BK steps; BW mini-beam width
BAND_STATICS = ('static int gBM=getenv("BM")?atoi(getenv("BM")):0,gBK=getenv("BK")?atoi(getenv("BK")):1,gBW=getenv("BW")?atoi(getenv("BW")):4;'
                'static double gBLo=getenv("BLO")?atof(getenv("BLO")):.85,gBHi=getenv("BHI")?atof(getenv("BHI")):1.5,gBE=getenv("BE")?atof(getenv("BE")):1;'
                'static long long gBWork=0,gBLev=0;')

SEL_OLD = 'if((int)uniq.size()>We){nth_element(uniq. begin(),uniq. begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(We);}'
SEL_NEW = r'''if((int)uniq.size()>We){
auto cmpK=[&](int a,int b){return pm[a]>pm[b];};
const int bLo=(int)(We*gBLo),bHi=min((int)uniq.size(),(int)(We*gBHi));
if(gBM&&BGATE&&bLo<We&&bHi>We){
 gBLev++;
 if(bHi<(int)uniq.size())nth_element(uniq.begin(),uniq.begin()+bHi,uniq.end(),cmpK);
 if(bLo>0)nth_element(uniq.begin(),uniq.begin()+bLo,uniq.begin()+bHi,cmpK);
 const int nb=bHi-bLo,need=We-bLo;int*B=uniq.data()+bLo;
 bsc.assign(nb,0.0);
 if(gBM==1){for(int i=0;i<nb;i++){const FBQ q=fbQ(props[B[i]]);const St&s=cur[q.parent];bsc[i]=pm[B[i]]-gBE*(s.rs+(s.last>=0?Rr[(size_t)s.last*n+q.t]:0.f));}}
 else if(gBM==2||gBM==3){
  cntV.assign(gBM==2?n:(int)cur.size(),0);
  for(int i=0;i<bLo;i++){const FBQ q=fbQ(props[uniq[i]]);cntV[gBM==2?q.t:q.parent]++;}
  int dist=0;for(int c:cntV)dist+=c>0;const double mc=max(1.0,(double)bLo/max(1,dist));
  sort(B,B+nb,cmpK);
  for(int i=0;i<nb;i++){const FBQ q=fbQ(props[B[i]]);int&c=cntV[gBM==2?q.t:q.parent];bsc[i]=pm[B[i]]-gBE*1e-4*c/mc;c++;}
 }
 else if(gBM==4||gBM==5){
  const int BWd=gBM==5?max(1,gBW):1;const size_t NS=(size_t)nb*BWd;
  sS.resize(NS);sAl.assign(NS,0);if(inc){sX.resize(NS*n);sD.resize(NS*2);}
  sS2.resize(NS);sAl2.assign(NS,0);if(inc){sX2.resize(NS*n);sD2v.resize(NS*2);}
  vector<double>sKey(nb,-1e30);
  auto applyS=[&](St&c,int t,long long prc,int kk,short*lo,double*dd)->bool{
   c.pl[t>>6]|=1ULL<<(t&63);c.pq[posR[t]>>6]|=1ULL<<(posR[t]&63);c.h^=zh[t];c.cost+=prc;if(c.last>=0)c.val+=Wt[(size_t)c.last*n+t];c.last=(short)t;if(rR[t]==n-1)c.U++;
   int mr=c.Kq4;while(mr<n&&((c.pl[mr>>6]>>(mr&63))&1))mr++;c.Kq4=(short)mr;
   if(kk+1<n){int d=computeD(c,kk+1);if(d<0)return false;c.dcrit=(short)d;}
   if(inc)fbUpd(X,c.pl,t,lo,dd);gBWork++;return true;};
  auto genS=[&](const St&c,int d,const short*lo,const double*dd)->size_t{
   if((c.Kq4>>6)>=WD)return 0;
   const float*wrow=c.last>=0?Wt.data()+(size_t)c.last*n:Z.data();const bool restricted=c.dcrit<n-1;
   const double base=c.val-invB*(double)c.cost-pOff;const long long room=I.B-c.cost;const double Hb=inc?fbHT*(dd[0]+dd[1]):0;
   const bool R=restricted||useF;const int F=(inc?1:0)|(R?8:(maxL>d?2:0))|(anyPred?4:0);long long cf[2]={0,0};
   return gTab[F](c.pl,c.Kq4,WD,oR.data(),pR.data(),R?EM.data()+(size_t)(restricted?c.dcrit:n-1)*WD:nullptr,FM.data()+(size_t)d*WD,cO2.data(),cP2.data(),OPv.data(),pS.data(),pW.data(),pM.data(),wrow,inc?lo:nullptr,base,Hb,invB,fbHT*X.q,room,D2,0,spm.data(),sprops.data(),spr.data(),0,cf);};
  // step 0: materialise band children (slot i*BWd)
  for(int i=0;i<nb;i++){const FBQ q=fbQ(props[B[i]]);const size_t z=(size_t)i*BWd;St c=cur[q.parent];short*lo=inc?&sX[z*n]:nullptr;double*dd=inc?&sD[z*2]:nullptr;
   if(inc){memcpy(lo,xF.data()+(size_t)c.hist*n,n*sizeof(short));dd[0]=xD[(size_t)c.hist*2];dd[1]=xD[(size_t)c.hist*2+1];}
   if(applyS(c,q.t,pr[B[i]],k,lo,dd)){sS[z]=c;sAl[z]=1;}}
  for(int st=0;st<gBK&&k+1+st<n;st++){const int d=k+1+st;const bool last=st+1==gBK||d+1>=n;
   for(int i=0;i<nb;i++){
    cand.clear();
    for(int j=0;j<BWd;j++){const size_t z=(size_t)i*BWd+j;if(!sAl[z])continue;
     const size_t m=genS(sS[z],d,inc?&sX[z*n]:nullptr,inc?&sD[z*2]:nullptr);
     for(size_t u=0;u<m;u++)cand.push_back({spm[u],(int)j,(int)(sprops[u]&511),spr[u]});}
    if(cand.empty()){sKey[i]=-1e30;for(int j=0;j<BWd;j++)sAl[(size_t)i*BWd+j]=0;continue;}
    const int keep=min((int)cand.size(),BWd);
    partial_sort(cand.begin(),cand.begin()+keep,cand.end(),[](const BC&a,const BC&b){return a.k>b.k;});
    sKey[i]=cand[0].k;
    if(last)continue;
    for(int j=0;j<BWd;j++){const size_t z2=(size_t)i*BWd+j;sAl2[z2]=0;if(j>=keep)continue;const BC&b=cand[j];const size_t z=(size_t)i*BWd+b.j;
     St c=sS[z];short*lo=inc?&sX2[z2*n]:nullptr;double*dd=inc?&sD2v[z2*2]:nullptr;
     if(inc){memcpy(lo,&sX[z*n],n*sizeof(short));dd[0]=sD[z*2];dd[1]=sD[z*2+1];}
     if(applyS(c,b.t,b.p,d,lo,dd)){sS2[z2]=c;sAl2[z2]=1;}}
   }
   if(!last){sS.swap(sS2);sAl.swap(sAl2);sX.swap(sX2);sD.swap(sD2v);}
   else break;
  }
  for(int i=0;i<nb;i++)bsc[i]=sKey[i]<-1e29?-1e30:pm[B[i]]+gBE*(sKey[i]-pm[B[i]]);
 }
 else if(gBM==6){for(int i=0;i<nb;i++){const FBQ q=fbQ(props[B[i]]);const St&s=cur[q.parent];const double V=s.val+(s.last>=0?Wt[(size_t)s.last*n+q.t]:0),C=invB*(double)(s.cost+pr[B[i]]);bsc[i]=pm[B[i]]+gBE*(pm[B[i]]-(V-C-pOff));}}
 else if(gBM==7){for(int i=0;i<nb;i++){const FBQ q=fbQ(props[B[i]]);const St&s=cur[q.parent];bsc[i]=pm[B[i]]-gBE*invB*(double)(s.cost+pr[B[i]]);}}
 else if(gBM==8){uint64_t rz=0x9E3779B97F4A7C15ULL*(uint64_t)(k+1+(uint64_t)gBK*1000003);for(int i=0;i<nb;i++){rz^=rz<<13;rz^=rz>>7;rz^=rz<<17;bsc[i]=pm[B[i]]+gBE*1e-4*((double)(rz>>11)/9007199254740992.0-.5);}}
 bord.resize(nb);iota(bord.begin(),bord.end(),0);
 nth_element(bord.begin(),bord.begin()+need,bord.end(),[&](int a,int b){return bsc[a]>bsc[b];});
 btmp.resize(need);for(int i=0;i<need;i++)btmp[i]=B[bord[i]];
 for(int i=0;i<need;i++)B[i]=btmp[i];
}else nth_element(uniq. begin(),uniq. begin()+We,uniq.end(),cmpK);
uniq.resize(We);}'''

def p_band(s):
    s = rep(s, 'static int gTN=1;', 'static int gTN=1;' + BAND_STATICS)
    s = rep(s, 'short last,Kq4,dcrit,U;', 'short last,Kq4,dcrit,U;float rs;')
    s = rep(s, 'if(c.last>=0)c.val+=Wt[(size_t)c.last*n+t];c.last=(short)t;',
            'if(c.last>=0){c.val+=Wt[(size_t)c.last*n+t];if(gBM==1)c.rs+=Rr[(size_t)c.last*n+t];}c.last=(short)t;')
    s = rep(s, 'vector<float> Z(n,0.f);',
            'vector<float> Z(n,0.f);vector<float>Rr;if(gBM==1){Rr.resize((size_t)n*n);for(int a=0;a<n;a++)for(int b=0;b<n;b++)Rr[(size_t)a*n+b]=(float)(.002*I.R[(size_t)sm[a]*n+sm[b]]);}'
            'vector<double>bsc;vector<int>cntV,bord,btmp;vector<St>sS,sS2;vector<char>sAl,sAl2;vector<short>sX,sX2;vector<double>sD,sD2v;'
            'struct BC{float k;int j,t;long long p;};vector<BC>cand;vector<float>spm(n+64);vector<U4>sprops(n+64);vector<long long>spr(n+64);')
    gate = 'gMain' if 'static int gMain=0;' in s else '1'
    s = rep(s, SEL_OLD, SEL_NEW.replace('BGATE', gate))
    if 'if(getenv("DIAG"))fprintf(stderr,"RD %d' in s:
        s = rep(s, 'if(getenv("DIAG"))fprintf(stderr,"RD %d', 'if(getenv("DIAG"))fprintf(stderr,"BAND lev %lld work %lld\\n",gBLev,gBWork);if(getenv("DIAG"))fprintf(stderr,"RD %d')
    if 'if(prM){for(int k=0;k<n;k++)printf(' in s:
        s = rep(s, 'if(prM){for(int k=0;k<n;k++)printf(', 'if(prM){if(getenv("DIAG"))fprintf(stderr,"BAND lev %lld work %lld\\n",gBLev,gBWork);for(int k=0;k<n;k++)printf(')
    return s
P['band'] = p_band

# log FORCEH when the ghost H path had to be forced (= H not selected by the beam's own rule)
def p_fh(s):
    return rep(s, 'if(g==1&&gLog)fprintf(gLog,"FORCEL %d\\n",k);', 'if(gLog)fprintf(gLog,g?"FORCEL %d\\n":"FORCEH %d\\n",k);')
P['fh'] = p_fh

# release-path gate: band only in the main-round beam call (no diag/knobs)
def p_mainflag(s):
    s = rep(s, 'static int gTN=1;', 'static int gTN=1;static int gMain=0;')
    s = rep(s, 'const double sr=take((tuEnd=fbHard,fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,tuF)));',
            'gMain=1;const double sr=take((tuEnd=fbHard,fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,tuF)));gMain=0;')
    return s
P['mainflag'] = p_mainflag

# release-path gate, sparse-iid only
def p_mainflag_sp(s):
    s = rep(s, 'static int gTN=1;', 'static int gTN=1;static int gMain=0;')
    s = rep(s, 'const double sr=take((tuEnd=fbHard,fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,tuF)));',
            'gMain=spIid;const double sr=take((tuEnd=fbHard,fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,tuF)));gMain=0;')
    return s
P['mainflag_sp'] = p_mainflag_sp

# RELEASE form of the sparse last-agent diversity tie-break (BM=2, band .85-1.5, BE = REL_BE), constants, no env.
REL_BE = 3
def p_rel(s):
    s = rep(s, 'template<class TU>static std::vector<int>fastBeam', 'static int gD;template<class TU>static std::vector<int>fastBeam')
    s = rep(s, 'const double sr=take((tuEnd=fbHard,fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,tuF)));',
            'gD=spIid;const double sr=take((tuEnd=fbHard,fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,tuF)));gD=0;')
    new = ('if((int)uniq.size()>We){auto cK=[&](int a,int b){return pm[a]>pm[b];};const int bL=We*.85,bH=min((int)uniq.size(),We*3/2);'
           'if(gD){if(bH<(int)uniq.size())nth_element(uniq.begin(),uniq.begin()+bH,uniq.end(),cK);nth_element(uniq.begin(),uniq.begin()+bL,uniq.begin()+bH,cK);'
           'vector<int>cn(n);int ds=0;for(int i=0;i<bL;i++)ds+=!cn[props[uniq[i]]&511]++;const double mc=%g/max(1.,(double)bL/max(1,ds));'
           'int*B=uniq.data()+bL;const int nb=bH-bL;sort(B,B+nb,cK);vector<pair<double,int>>bs(nb);'
           'for(int i=0;i<nb;i++)bs[i]={mc*cn[props[B[i]]&511]++-pm[B[i]],B[i]};nth_element(bs.begin(),bs.begin()+(We-bL),bs.end());'
           'for(int i=0;i<We-bL;i++)B[i]=bs[i].second;}else nth_element(uniq.begin(),uniq.begin()+We,uniq.end(),cK);uniq.resize(We);}') % (REL_BE*1e-4)
    s = rep(s, SEL_OLD, new)
    return s
P['rel'] = p_rel
