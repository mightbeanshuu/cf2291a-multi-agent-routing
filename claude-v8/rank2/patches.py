# each patch: f(s,rep) -> s ; rep asserts uniqueness on global s in mk.py, so patches call rep then return mk's s
import sys
def _s(): return sys.modules['__main__'].s

def fixw(s,rep):
    # FIXW=N: main round uses fixed width N, controller off; print beam score
    rep('''        fbWUsed=Wm;
''','''        if(const char*fw=getenv("FIXW")){fbCtl=0;Wm=atoi(fw);}
        fbWUsed=Wm;
''')
    rep('''        const double sr=take(fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,[&](){return elapsed()>fbHard;}));
''','''        const double sr=take(fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,[&](){return elapsed()>fbHard;}));
        if(getenv("FBDIAG"))fprintf(stderr,"BEAM rd=%d Wm=%d sr=%.6f t=%.3f wavg=%.0f\\n",rd,Wm,sr,elapsed()-tr0,fbWavg);
''')
    return _s()

def wmax(s,rep):
    # FBWMAX overridable by env WMAX
    rep('''      const int FBWMAX=FBWMAX0;''','''      const int FBWMAX=getenv("WMAX")?atoi(getenv("WMAX")):FBWMAX0;''')
    return _s()

def thrgen(s,rep):
    # threshold-filtered proposal generation (exact top-W2e preserved; fallback regenerates without filter)
    rep('''float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf){
  long long aO=0,aP=0;''','''float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf,const float thr,size_t*__restrict tot){
  long long aO=0,aP=0;size_t tt=0;''')
    rep('''if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=(uint32_t)pi<<9|t;}}}''',
        '''if(ok){found++;if(reg<=room){const float v_=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);tt++;PM[np]=v_;PR[np]=reg;PP[np]=(uint32_t)pi<<9|t;np+=(v_>=thr);}}}''')
    rep('''  done:cf[0]+=cnt;
  cf[1]+=found;''','''  done:cf[0]+=cnt;
  cf[1]+=found;*tot+=tt;''')
    rep('''    const double pOff=cur[0].val-invB*(double)cur[0].cost;
    size_t np=0;
    const bool useF=fbSF<.45*fbSC;
    fbSC=fbSF=0;
    for(int pi=0;pi<(int)cur.size();pi++){''','''    const double pOff=cur[0].val-invB*(double)cur[0].cost;
    size_t np=0,totP=0;
    const bool useF=fbSF<.45*fbSC;
    const bool canPred=thAbsOk&&!(inc&&(k==0||(fbAuction>0&&k%fbAG==0)))&&!sprint;
    float thrRel=canPred?(float)(thPred-pOff):-INFINITY;
    for(int pass=0;pass<2;pass++){
    np=0;totP=0;
    fbSC=fbSF=0;
    for(int pi=0;pi<(int)cur.size();pi++){''')
    rep('''        np=gTab[F](s.pl,s.minRank,WD,oR.data(),pR.data(),R?EM.data()+(size_t)(restricted?dc:n-1)*WD:nullptr,FM.data()+(size_t)k*WD,cO2.data(),cP2.data(),OPv.data(),pS.data(),pW.data(),pM.data(),wrow,aLO,base,Hb,invB,fbHT*X.q,room,D2,pi,pm.data(),props.data(),pr.data(),np,cf);
        if(!restricted){
          fbSC+=cf[0];
          fbSF+=cf[1];
        }
      }
    }
    const size_t P=np;
    totalProps+=P;''','''        np=gTab[F](s.pl,s.minRank,WD,oR.data(),pR.data(),R?EM.data()+(size_t)(restricted?dc:n-1)*WD:nullptr,FM.data()+(size_t)k*WD,cO2.data(),cP2.data(),OPv.data(),pS.data(),pW.data(),pM.data(),wrow,aLO,base,Hb,invB,fbHT*X.q,room,D2,pi,pm.data(),props.data(),pr.data(),np,cf,thrRel,&totP);
        if(!restricted){
          fbSC+=cf[0];
          fbSF+=cf[1];
        }
      }
    }
    if(thrRel==-INFINITY)break;
    if((totP<=(size_t)W2e&&np<totP)||(totP>(size_t)W2e&&np<(size_t)W2e)){thrRel=-INFINITY;thFail++;thMf*=2;continue;}
    break;
    }
    if(canPred){thTry++;}
    const size_t P=np;
    totalProps+=totP;''')
    # selMul update uses total count
    rep('''      if((int)uniq.size()<We&&(int)P>W2e)selMul=min(4.0,selMul*1.25);''','''      if((int)uniq.size()<We&&(int)totP>W2e)selMul=min(4.0,selMul*1.25);''')
    # prediction update after selection (sel holds exact top-W2e when P>W2e)
    rep('''    int hl=8;
    while((1<<hl)<4*W2e&&hl<hb)hl++;''','''    if(P>(size_t)W2e&&!sel.empty()){
      float cut=1e30f,bst=-1e30f;for(int id:sel){cut=min(cut,pm[id]);bst=max(bst,pm[id]);}
      const double cA=cut+pOff,sp=max(1e-12,(double)bst-cut);
      const double dr=thAbsOk?cA-thPrevCut:0;
      if(getenv("THRDBG")&&W>1000)fprintf(stderr,"k=%d cA=%.6f dr=%.6f sp=%.6f st/need=%.2f tot=%zu canPred=%d\\n",k,cA,dr,sp,(double)np/W2e,totP,(int)canPred);
      thPred=cA+dr-thMf*sp-fabs(dr)*.5;thPrevCut=cA;thAbsOk=true;thSt+=np;thNeed+=W2e;
      thMf=max(.02,thMf*.97);
    }else thAbsOk=false;
    int hl=8;
    while((1<<hl)<4*W2e&&hl<hb)hl++;''')
    rep('''  FBX X;
  bool sprint=false;''','''  FBX X;
  bool thAbsOk=false;double thPred=0,thPrevCut=0,thMf=.3;long long thFail=0,thTry=0;double thSt=0,thNeed=0;
  bool sprint=false;''')
    rep('''  fbWavg=weSum/n;''','''  fbWavg=weSum/n;
  if(getenv("FBDIAG"))fprintf(stderr,"THR W=%d try=%lld fail=%lld stored/need=%.2f mf=%.3f\\n",W,thTry,thFail,thSt/max(1.0,thNeed),thMf);''')
    return _s()

def thrgen2(s,rep):
    # threshold-filtered generation; threshold estimated per depth from a 1/SMP parent sample (exact top-W2e kept; fallback = unfiltered)
    rep('''float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf){
  long long aO=0,aP=0;''','''float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf,const float thr,size_t*__restrict tot){
  long long aO=0,aP=0;size_t tt=0;''')
    rep('''if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=(uint32_t)pi<<9|t;}}}''',
        '''if(ok){found++;if(reg<=room){const float v_=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);tt++;PM[np]=v_;PR[np]=reg;PP[np]=(uint32_t)pi<<9|t;np+=(v_>=thr);}}}''')
    rep('''  done:cf[0]+=cnt;
  cf[1]+=found;''','''  done:cf[0]+=cnt;
  cf[1]+=found;*tot+=tt;''')
    rep('''    const double pOff=cur[0].val-invB*(double)cur[0].cost;
    size_t np=0;
    const bool useF=fbSF<.45*fbSC;
    fbSC=fbSF=0;
    for(int pi=0;pi<(int)cur.size();pi++){''','''    const double pOff=cur[0].val-invB*(double)cur[0].cost;
    size_t np=0,totP=0;
    const bool useF=fbSF<.45*fbSC;
    const int SMP=thSMP;
    const bool doThr=(int)cur.size()>=4*SMP&&SMP>1;
    float thrRel=-INFINITY;
    for(int pass=0;pass<2;pass++){
    np=0;totP=0;thrRel=-INFINITY;
    fbSC=fbSF=0;
    for(int ph=(doThr&&pass==0?0:2);ph<3;ph++){
    if(ph==1){
      // estimate threshold from the sampled parents' proposals
      const size_t nA=np;const double nPar=(double)((cur.size()+SMP-1)/SMP);
      const double estTot=(double)totP*(double)cur.size()/nPar;
      const double r=thQ*(double)W2e*(double)nA/max(1.0,estTot);
      if(r+1<(double)nA&&estTot>thQ*W2e){
        thV.assign(pm.begin(),pm.begin()+nA);
        const size_t rr=(size_t)r;
        nth_element(thV.begin(),thV.begin()+rr,thV.end(),[](float a,float b){return a>b;});
        thrRel=thV[rr];
      }
      continue;
    }
    for(int pi=(ph==0?0:0);pi<(int)cur.size();pi++){
      if(ph==0&&pi%SMP)continue;
      if(ph==2&&doThr&&pass==0&&pi%SMP==0)continue;''')
    rep('''        np=gTab[F](s.pl,s.minRank,WD,oR.data(),pR.data(),R?EM.data()+(size_t)(restricted?dc:n-1)*WD:nullptr,FM.data()+(size_t)k*WD,cO2.data(),cP2.data(),OPv.data(),pS.data(),pW.data(),pM.data(),wrow,aLO,base,Hb,invB,fbHT*X.q,room,D2,pi,pm.data(),props.data(),pr.data(),np,cf);
        if(!restricted){
          fbSC+=cf[0];
          fbSF+=cf[1];
        }
      }
    }
    const size_t P=np;
    totalProps+=P;''','''        np=gTab[F](s.pl,s.minRank,WD,oR.data(),pR.data(),R?EM.data()+(size_t)(restricted?dc:n-1)*WD:nullptr,FM.data()+(size_t)k*WD,cO2.data(),cP2.data(),OPv.data(),pS.data(),pW.data(),pM.data(),wrow,aLO,base,Hb,invB,fbHT*X.q,room,D2,pi,pm.data(),props.data(),pr.data(),np,cf,thrRel,&totP);
        if(!restricted){
          fbSC+=cf[0];
          fbSF+=cf[1];
        }
      }
    }
    }
    if(thrRel==-INFINITY)break;
    thTry++;
    if((totP<=(size_t)W2e&&np<totP)||(totP>(size_t)W2e&&np<(size_t)W2e)){thFail++;continue;}
    thSt+=np;thNeed+=W2e;
    break;
    }
    const size_t P=np;
    totalProps+=totP;''')
    rep('''      if((int)uniq.size()<We&&(int)P>W2e)selMul=min(4.0,selMul*1.25);''','''      if((int)uniq.size()<We&&(int)totP>W2e)selMul=min(4.0,selMul*1.25);''')
    rep('''  FBX X;
  bool sprint=false;''','''  FBX X;
  long long thFail=0,thTry=0;double thSt=0,thNeed=0;vector<float>thV;
  bool sprint=false;''')
    rep('''  fbWavg=weSum/n;''','''  fbWavg=weSum/n;
  if(getenv("FBDIAG"))fprintf(stderr,"THR W=%d try=%lld fail=%lld stored/need=%.2f\\n",W,thTry,thFail,thSt/max(1.0,thNeed));''')
    rep('''#define FBKMIN 8\n''','''#define FBKMIN 8\nstatic int thSMP=getenv("THSMP")?atoi(getenv("THSMP")):16;static double thQ=getenv("THQ")?atof(getenv("THQ")):1.5;\n''')
    return _s()

def canon(s,rep):
    # test only: canonical order of survivors (pm desc, then parent<<9|t asc) so variants are comparable bit-for-bit
    rep('''    if((int)uniq.size()>We){
      nth_element(uniq. begin(),uniq. begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});
      uniq.resize(We);
    }''','''    if((int)uniq.size()>We){
      nth_element(uniq. begin(),uniq. begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});
      uniq.resize(We);
    }
    sort(uniq.begin(),uniq.end(),[&](int a,int b){return pm[a]!=pm[b]?pm[a]>pm[b]:props[a]<props[b];});''')
    return _s()

def canon2(s,rep):
    rep('''        nth_element(sel. begin(),sel. begin()+W2e,sel.end(),[&](int a,int b){return pm[a]>pm[b];});''','''        nth_element(sel. begin(),sel. begin()+W2e,sel.end(),[&](int a,int b){return pm[a]!=pm[b]?pm[a]>pm[b]:props[a]<props[b];});''')
    rep('''        if(pm[u]<pm[id])u=id;''','''        if(pm[u]<pm[id]||(pm[u]==pm[id]&&props[id]<props[u]))u=id;''')
    rep('''      nth_element(uniq. begin(),uniq. begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});''','''      nth_element(uniq. begin(),uniq. begin()+We,uniq.end(),[&](int a,int b){return pm[a]!=pm[b]?pm[a]>pm[b]:props[a]<props[b];});''')
    return _s()

def prof(s,rep):
    rep('#define FBKMIN 8\n','#define FBKMIN 8\n#include <chrono>\nstatic double PT[8];static long long PC[4];static inline double nowS(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}\n')
    rep('''    if(fbAuction>0&&useH&&hardH&&k%fbAG==0){
      fill(auction.''','''    double _t0=nowS();
    if(fbAuction>0&&useH&&hardH&&k%fbAG==0){
      fill(auction.''')
    rep('''    static decltype(&fbGen<0>) gTab[16]={''','''    double _t1=nowS();PT[0]+=_t1-_t0;
    static decltype(&fbGen<0>) gTab[16]={''')
    rep('''    const size_t P=np;''','''    const size_t P=np;
    double _t2=nowS();PT[1]+=_t2-_t1;PC[0]+=cur.size();PC[1]+=P;''')
    rep('''    int hl=8;
    while((1<<hl)<4*W2e&&hl<hb)hl++;''','''    double _t3=nowS();PT[2]+=_t3-_t2;
    int hl=8;
    while((1<<hl)<4*W2e&&hl<hb)hl++;''')
    rep('''    nxt.clear();
    if(fbSelA){''','''    double _t4=nowS();PT[3]+=_t4-_t3;PC[2]+=sel.size();
    nxt.clear();
    if(fbSelA){''')
    rep('''    if(nxt.empty())return{
    }
    ;
    cur.swap(nxt);''','''    PT[4]+=nowS()-_t4;PC[3]+=nxt.size();
    if(nxt.empty())return{
    }
    ;
    cur.swap(nxt);''')
    a='      fbSecUsed=elapsed()-fb0;\n'
    rep(a,a+'      fprintf(stderr,"PROF fbsec=%.3f auc=%.3f gen=%.3f sel=%.3f dedup=%.3f exp=%.3f parents=%lld props=%lld sel=%lld kept=%lld spIid=%d\\\\n",fbSecUsed,PT[0],PT[1],PT[2],PT[3],PT[4],PC[0],PC[1],PC[2],PC[3],(int)spIid);\n')
    return _s()

def ubbreak(s,rep):
    # requires thrgen2. Early exit of a parent's candidate scan when an upper bound on all later candidates < threshold.
    rep('''const float thr,size_t*__restrict tot){
  long long aO=0,aP=0;size_t tt=0;''','''const float thr,size_t*__restrict tot,const float*__restrict SMr,const double*__restrict rho,const double*__restrict omin,const double ubB,long long*ubc){
  long long aO=0,aP=0;size_t tt=0;const bool useUB=SMr&&thr>-INFINITY;const double thrE=(double)thr-1e-6;
  if(useUB&&ubB+SMr[minRank]<thrE){ubc[0]++;return np;}''')
    rep('''        aO+=oR[t];
        aP+=pR[t];
        cnt++;
        p=t+1;''','''        aO+=oR[t];
        aP+=pR[t];
        cnt++;
        p=t+1;
        if(useUB&&ubB+SMr[t+1]-invB*((double)aP-rho[t]*(double)aO)*omin[t+1]<thrE){ubc[1]++;goto done;}''')
    rep('''      aP+=q;
      cnt++;
      if(cnt>=D2&&found>=FBKMIN)break;''','''      aP+=q;
      cnt++;
      if(cnt>=D2&&found>=FBKMIN)break;
      if(useUB&&ubB+SMr[t+1]-invB*((double)aP-rho[t]*(double)aO)*omin[t+1]<thrE){ubc[1]++;break;}''')
    # build SM table on mkX
    rep('''      X=mkX();''','''      X=mkX();
      if(ubOn){
        const double ht=fbHT*X.q;
        for(int t=0;t<n;t++)cbv[t]=(float)(-ht*(double)(X.qV[(size_t)t*H1+HK]+(int)lrint(auction[t]/X.q)));
        for(int a=0;a<=n;a++){
          float*sm_=SMt.data()+(size_t)a*(n+1);const float*w=a<n?Wt.data()+(size_t)a*n:Z.data();
          float m=-INFINITY;sm_[n]=m;
          for(int t=n-1;t>=0;t--){m=max(m,w[t]+cbv[t]);sm_[t]=m;}
        }
      }''')
    rep('''  FBX X;
''','''  FBX X;
  const bool ubOn=inc&&!getenv("NOUB");
  vector<float>SMt(ubOn?(size_t)(n+1)*(n+1):0),cbv(n);
  vector<double>rhoV(n),ominV(n+1,1e300);
  for(int t=0;t<n;t++)rhoV[t]=(double)pR[t]/(double)oR[t];
  for(int t=n-1;t>=0;t--)ominV[t]=min(ominV[t+1],(double)oR[t]);
  long long ubc[2]={0,0};
''')
    rep('''pm.data(),props.data(),pr.data(),np,cf,thrRel,&totP);''','''pm.data(),props.data(),pr.data(),np,cf,thrRel,&totP,ubOn?SMt.data()+(size_t)(last>=0?last:n)*(n+1):nullptr,rhoV.data(),ominV.data(),base+Hb,ubc);''')
    rep('''"THR W=%d try=%lld fail=%lld stored/need=%.2f\\n",W,thTry,thFail,thSt/max(1.0,thNeed));''','''"THR W=%d try=%lld fail=%lld stored/need=%.2f ubpar=%lld ubbrk=%lld\\n",W,thTry,thFail,thSt/max(1.0,thNeed),ubc[0],ubc[1]);''')
    return _s()

def brstore(s,rep):
    rep('''PM[np]=v_;PR[np]=reg;PP[np]=(uint32_t)pi<<9|t;np+=(v_>=thr);''','''if(v_>=thr){PM[np]=v_;PR[np]=reg;PP[np]=(uint32_t)pi<<9|t;np++;}''')
    return _s()

def agenv(s,rep):
    rep('''          fbAuction=1.0;
          fbAG=8;''','''          fbAuction=1.0;
          fbAG=getenv("AG")?atoi(getenv("AG")):8;''')
    return _s()

def disthist(s,rep):
    rep('''      const FBQ q=fbQ(props[id]);
      nxt. push_back(cur[q.parent]);''','''      const FBQ q=fbQ(props[id]);
      if(W>1000){int dd=0;const St&ps_=cur[q.parent];for(int y=ps_.minRank;y<q.t;y++)dd+=!((ps_.pl[y>>6]>>(y&63))&1);HST[min(dd/10,20)]++;}
      nxt. push_back(cur[q.parent]);''')
    rep('''  fbWavg=weSum/n;''','''  fbWavg=weSum/n;
  if(W>1000){fprintf(stderr,"HIST");for(int i=0;i<21;i++)fprintf(stderr," %lld",HST[i]);fprintf(stderr,"\\n");}''')
    rep('''#define FBKMIN 8\n''','''#define FBKMIN 8\nstatic long long HST[21];\n''')
    return _s()

def divstat(s,rep):
    rep('''    if(nxt.empty())return{
    }
    ;
    cur.swap(nxt);''','''    if(W>1000&&k%50==25){
      vector<int>cl(n,0);int dl=0,mx=0;for(auto&c:nxt){if(!cl[c.last]++)dl++;mx=max(mx,cl[c.last]);}
      vector<int>cm(n+1,0);int dm=0;for(auto&c:nxt){if(!cm[c.minRank]++)dm++;}
      fprintf(stderr,"DIV k=%d size=%zu distinctLast=%d maxPerLast=%d distinctMinRank=%d\\n",k,nxt.size(),dl,mx,dm);
    }
    if(nxt.empty())return{
    }
    ;
    cur.swap(nxt);''')
    return _s()

def rankv(s,rep):
    # env knobs: HTL/HTA/HTB lookahead weight bump on depth window; CAPF/CAPMIN per-last cap
    rep('''#define FBKMIN 8\n''','''#define FBKMIN 8\nstatic double rkHTL=getenv("HTL")?atof(getenv("HTL")):0,rkHTA=getenv("HTA")?atof(getenv("HTA")):0,rkHTB=getenv("HTB")?atof(getenv("HTB")):1,rkCAPF=getenv("CAPF")?atof(getenv("CAPF")):0;static int rkCAPMIN=getenv("CAPMIN")?atoi(getenv("CAPMIN")):16,rkSPONLY=getenv("SPONLY")?atoi(getenv("SPONLY")):0;\n''')
    rep('''    const double pOff=cur[0].val-invB*(double)cur[0].cost;''','''    const double pOff=cur[0].val-invB*(double)cur[0].cost;
    const double htk=fbHT*((double)k>=rkHTA*n&&(double)k<rkHTB*n?1+rkHTL:1.0);''')
    rep('''        Hb=fbHT*(xD[z*2]+xD[z*2+1]);''','''        Hb=htk*(xD[z*2]+xD[z*2+1]);''')
    rep('''base,Hb,invB,fbHT*X.q,room,D2,pi,''','''base,Hb,invB,htk*X.q,room,D2,pi,''')
    rep('''    if((int)uniq.size()>We){
      nth_element(uniq. begin(),uniq. begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});
      uniq.resize(We);
    }''','''    if(rkCAPF>0&&(int)uniq.size()>We){
      const int cap=max(rkCAPMIN,(int)(rkCAPF*We));
      sort(uniq.begin(),uniq.end(),[&](int a,int b){return pm[a]>pm[b];});
      vector<int>&cl=capCnt;cl.assign(n,0);capRej.clear();
      size_t m=0;
      for(size_t i=0;i<uniq.size()&&(int)m<We;i++){const int id=uniq[i],t=props[id]&511;if(cl[t]<cap){cl[t]++;uniq[m++]=id;}else capRej.push_back(id);}
      for(size_t i=0;(int)m<We&&i<capRej.size();i++)uniq[m++]=capRej[i];
      uniq.resize(m);
    }
    if((int)uniq.size()>We){
      nth_element(uniq. begin(),uniq. begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});
      uniq.resize(We);
    }''')
    rep('''  FBX X;
''','''  FBX X;
  vector<int>capCnt,capRej;
''')
    return _s()

def d2env(s,rep):
    rep('''      const int FBD1=(spIid?FBD1SP0:FBD),FBD2=(spIid?FBD2SP0:FBD),FBK=(spIid?FBKSP0:0);''','''      const int FBD1=(spIid?(getenv("D2")?atoi(getenv("D2")):FBD1SP0):FBD),FBD2=(spIid?(getenv("D2")?atoi(getenv("D2")):FBD2SP0):FBD),FBK=(spIid?FBKSP0:0);''')
    return _s()

def resv(s,rep):
    # requires rankv (htk). Reserve RESF*We slots for states ranked by pm + RESX * lookahead part
    rep('''#define FBKMIN 8\n''','''#define FBKMIN 8\nstatic double rvRESF=getenv("RESF")?atof(getenv("RESF")):0,rvRESX=getenv("RESX")?atof(getenv("RESX")):1;\n''')
    rep('''    if(rkCAPF>0&&(int)uniq.size()>We){''','''    if(rvRESF>0&&inc&&(int)uniq.size()>We){
      const int Wa=(int)((1-rvRESF)*We);
      nth_element(uniq.begin(),uniq.begin()+Wa,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});
      vector<float>&al=resAl;al.resize(uniq.size());
      for(size_t i=Wa;i<uniq.size();i++){const int id=uniq[i];const int pa=props[id]>>9,t=props[id]&511;const size_t z=cur[pa].hist;
        al[i]=pm[id]+(float)(rvRESX*htk*((xD[z*2]+xD[z*2+1])-X.q*(double)xF[z*n+t]));}
      vector<int>ix(uniq.size()-Wa);iota(ix.begin(),ix.end(),Wa);
      const int Wb=min((int)ix.size(),We-Wa);
      nth_element(ix.begin(),ix.begin()+Wb,ix.end(),[&](int a,int b){return al[a]>al[b];});
      vector<int>nu(uniq.begin(),uniq.begin()+Wa);for(int i=0;i<Wb;i++)nu.push_back(uniq[ix[i]]);
      uniq.swap(nu);
    }
    if(rkCAPF>0&&(int)uniq.size()>We){''')
    rep('''  vector<int>capCnt,capRej;
''','''  vector<int>capCnt,capRej;vector<float>resAl;
''')
    return _s()

def hkenv(s,rep):
    rep('''      fbHK=12;
''','''      fbHK=getenv("HK")?atoi(getenv("HK")):12;
''')
    rep('''          fbHB=FBHBSP0;''','''          fbHB=getenv("HB")?atoi(getenv("HB")):FBHBSP0;''')
    return _s()

def tdiag(s,rep):
    rep('''      const double fb0=elapsed(),fbEnd=fb0+FBSEC;''','''      const double fb0=elapsed(),fbEnd=fb0+FBSEC;
      if(getenv("FBDIAG"))fprintf(stderr,"T fb0=%.3f FBSEC=%.3f spIid=%d\\n",fb0,FBSEC,(int)spIid);''')
    rep('''        const double tr0=elapsed();''','''        const double tr0=elapsed();
        if(getenv("FBDIAG"))fprintf(stderr,"T mainbeam start=%.3f W=%d lam=%.2f\\n",tr0,Wm,fbLam);''')
    return _s()

def fcount(s,rep):
    rep('''#define FBKMIN 8\n''','''#define FBKMIN 8\nstatic long long FCNT[16],FPAR[16];\n''')
    rep('''        long long cf[2]={
          0,0}
        ;''','''        long long cf[2]={
          0,0}
        ;FPAR[F]++;''')
    rep('''        if(!restricted){
          fbSC+=cf[0];''','''        FCNT[F]+=cf[0];
        if(!restricted){
          fbSC+=cf[0];''')
    rep('''  fbWavg=weSum/n;''','''  fbWavg=weSum/n;
  if(W>1000){for(int f=0;f<16;f++)if(FPAR[f])fprintf(stderr,"F=%d parents=%lld cands=%lld\\n",f,FPAR[f],FCNT[f]);}''')
    return _s()

def brless(s,rep):
    # branchless emission in fbGen: identical stored proposals and order
    rep('''#define FBEMIT {bool ok=true;if((F&2)&&!(F&8))ok=(fm[t>>6]>>(t&63))&1;if((F&4)&&ok){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=(uint32_t)pi<<9|t;}}}''',
        '''#define FBEMIT {unsigned ok=1;if((F&2)&&!(F&8))ok=(unsigned)((fm[t>>6]>>(t&63))&1);if(F&4){const int j0=pS[t],e0=pS[t+1];if(__builtin_expect(j0<e0,0)){for(int j=j0;j<e0;j++)if(pM[j]&~pl[pW[j]]){ok=0;break;}}}found+=ok;PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np]=(uint32_t)pi<<9|t;np+=ok&(unsigned)(reg<=room);}''')
    return _s()

def sprenv(s,rep):
    rep('''      const int SPR=SPR0;''','''      const int SPR=getenv("SPR")?atoi(getenv("SPR")):SPR0;''')
    # per-round perturbation for sparse rounds: HT multiplier list via RHT="a,b,c"
    rep('''        if(spIid){
          fbHT=FBHT0;''','''        if(spIid){
          fbHT=getenv("HT")?atof(getenv("HT")):FBHT0;
          if(const char*rh=getenv("RHT")){double v[8];int c=0;const char*q=rh;while(c<8&&*q){v[c++]=atof(q);while(*q&&*q!=':')q++;if(*q)q++;}if(c)fbHT*=v[rd%c];}''')
    return _s()

def fbrenv(s,rep):
    rep('''      int rounds=FBR;''','''      int rounds=FBR;
      if(!spIid&&getenv("DR"))rounds=atoi(getenv("DR"));''')
    return _s()

def aucenv(s,rep):
    rep('''        if(spIid){
          fbHT=getenv("HT")?atof(getenv("HT")):FBHT0;''','''        if(spIid){
          if(getenv("AUCIT"))fbAuctionIterations=atoi(getenv("AUCIT"));
          fbHT=getenv("HT")?atof(getenv("HT")):FBHT0;''')
    rep('''          fbAuction=1.0;
          fbAG=getenv("AG")?atoi(getenv("AG")):8;''','''          fbAuction=getenv("AUC")?atof(getenv("AUC")):1.0;
          fbAG=getenv("AG")?atoi(getenv("AG")):8;''')
    return _s()

def farstrong(s,rep):
    # beyond D2 (non-F&8 path): keep scanning up to D3 unplaced, emitting only candidates in last's top-SK strong-link set
    rep('''float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf){
  long long aO=0,aP=0;''','''float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf,const uint64_t*__restrict sr,const int D3){
  long long aO=0,aP=0;bool ext=false;''')
    rep('''      const long long o=OP[2*t],q=OP[2*t+1],reg=o*aP-q*aO;
      FBEMIT aO+=o;
      aP+=q;
      cnt++;
      if(cnt>=D2&&found>=FBKMIN)break;''','''      const long long o=OP[2*t],q=OP[2*t+1],reg=o*aP-q*aO;
      if(!ext||((sr[t>>6]>>(t&63))&1)){FBEMIT}
      aO+=o;
      aP+=q;
      cnt++;
      if(cnt>=D2&&found>=FBKMIN){if(!sr||cnt>=D3)break;ext=true;}''')
    rep('''pm.data(),props.data(),pr.data(),np,cf);''','''pm.data(),props.data(),pr.data(),np,cf,(fsK>0&&last>=0)?SRm.data()+(size_t)last*WD:nullptr,fsD3);''')
    rep('''  FBX X;
''','''  FBX X;
  const int fsK=getenv("SK")?atoi(getenv("SK")):0,fsD3=getenv("D3")?atoi(getenv("D3")):400;
  vector<uint64_t>SRm(fsK>0?(size_t)n*WD:0,0);
  if(fsK>0){vector<int>ix(n);for(int a=0;a<n;a++){iota(ix.begin(),ix.end(),0);const float*w=Wt.data()+(size_t)a*n;const int kk=min(fsK,n-1);
    partial_sort(ix.begin(),ix.begin()+kk+1,ix.end(),[&](int p,int q){return w[p]>w[q];});
    for(int i=0,c=0;i<=kk&&c<kk;i++){if(ix[i]==a)continue;SRm[(size_t)a*WD+(ix[i]>>6)]|=1ULL<<(ix[i]&63);c++;}}}
''')
    return _s()
