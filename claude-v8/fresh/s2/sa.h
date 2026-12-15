// Clean re-implementation of the champion's clustered annealer (hbLS) with optional new move types.
#pragma once
#include "common.h"
static double envd(const char*k,double d){const char*s=getenv(k);return s?atof(s):d;}
struct SAParams{
  double T0=15,T1=6,PG=.3,PM=.3; int DM=120,LM=4,K=8,BD=120,TK=6,ML=60,MN=5;
  double PNL=0;   // prob of neighbour-list heat-bath insertion move (taken out of the scan share)
  int NLK=8;      // neighbour list size for NL move
  int NLLM=4;     // max segment length for NL move
  double PSW=0;   // prob of neighbour-guided swap move
  double QF=0;    // final quench fraction (time) to T=QT
  double QT=.5; long long ITERS=0; double KM0=1,KF=.7; double FA=0,FB=0,FP=.5,FR=1; int FSTR=0;
  void fromEnv(){T0=envd("SA_T0",T0);T1=envd("SA_T1",T1);PG=envd("SA_PG",PG);PM=envd("SA_PM",PM);DM=(int)envd("SA_DM",DM);LM=(int)envd("SA_LM",LM);
    PNL=envd("SA_PNL",PNL);NLK=(int)envd("SA_NLK",NLK);NLLM=(int)envd("SA_NLLM",NLLM);PSW=envd("SA_PSW",PSW);QF=envd("SA_QF",QF);QT=envd("SA_QT",QT);ITERS=(long long)envd("SA_ITERS",0);KM0=envd("SA_KM0",1);KF=envd("SA_KF",.7);FA=envd("SA_FA",0);FB=envd("SA_FB",0);FP=envd("SA_FP",.5);FR=envd("SA_FR",1);FSTR=(int)envd("SA_FSTR",0);BD=(int)envd("SA_BD",BD);K=(int)envd("SA_K",K);}
};
struct SA{
  const Inst&I; int n; size_t N; SAParams P;
  vector<float>W,WT,lk; vector<int>p,ps,st; vector<double>PO,PP; double C=0,G=0,E=0,Dq=0,kap=0,T=0; double B;
  bool hasE=false, hasWin=false; uint64_t x;
  vector<int>co,ci; // co: best successors (u->v), ci: best predecessors (v->u)
  vector<float>gu,lg; static const int GM=16383;
  vector<int>bs; double bo=-1e300; long long it=0;
  SA(const Inst&I_,SAParams P_,uint64_t sd):I(I_),n(I_.n),N(I_.n),P(P_){B=(double)I.B;x=88172645463325252ULL^(sd*0x9E3779B97F4A7C15ULL);}
  inline uint32_t rn(){x^=x<<7;x^=x>>9;return (uint32_t)(x>>11);}
  inline int ri(int m){return (int)(((uint64_t)rn()*(uint32_t)m)>>32);}
  inline float w(int a,int b)const{return W[(size_t)a*N+b];}
  void bw(){float lm=(float)(.002*Dq);W.resize(N*N);WT.resize(N*N);for(size_t i=0;i<N*N;i++)W[i]=I.S[i]-lm*I.R[i];for(size_t a=0;a<N;a++)for(size_t b=0;b<N;b++)WT[b*N+a]=W[a*N+b];}
  void rb(int a,int b){for(int k=a;k<b;k++){ps[p[k]]=k;PO[k+1]=PO[k]+I.o[p[k]];PP[k+1]=PP[k]+I.pin[p[k]];}for(int k=max(0,a-1);k<min(n-1,b);k++)lk[k]=W[(size_t)p[k]*N+p[k+1]];}
  void fe(){C=0;G=0;E=0;for(int k=0;k<n;k++){C+=I.pin[p[k]]*(I.L0+PO[k])+I.pout[p[k]]*I.o[p[k]];if(k){G+=I.s(p[k-1],p[k]);E+=I.rr(p[k-1],p[k]);}}}
  // cost delta of rotating [a,b) [b,c) -> [b,c)[a,b)
  inline double rdc(int a,int b,int c)const{return (PO[c]-PO[b])*(PP[b]-PP[a])-(PO[b]-PO[a])*(PP[c]-PP[b]);}
  template<class F> inline double rlT(int Lb,int Mb,int Rb,F f)const{int a=Lb?p[Lb-1]:-1,b1=p[Lb],b2=p[Mb-1],c1=p[Mb],c2=p[Rb-1],d=Rb<n?p[Rb]:-1;double v=(double)f(c2,b1)-f(b2,c1);if(a>=0)v+=(double)f(a,c1)-f(a,b1);if(d>=0)v+=(double)f(b2,d)-f(c2,d);return v;}
  inline double rlW(int Lb,int Mb,int Rb)const{return rlT(Lb,Mb,Rb,[&](int a,int b){return W[(size_t)a*N+b];});}
  bool rf(int Lb,int Mb,int Rb){int lb=Mb-Lb,lc=Rb-Mb;for(int k=Lb;k<Mb;k++)if(k+lc>I.r[p[k]])return false;for(int k=Mb;k<Rb;k++)if(k-lb<I.l[p[k]])return false;if(!hasE)return true;
    if(lb<=lc){for(int k=Lb;k<Mb;k++)for(int v:I.out[p[k]]){int q=ps[v];if(q>=Mb&&q<Rb)return false;}}else{for(int k=Mb;k<Rb;k++)for(int v:I.in[p[k]]){int q=ps[v];if(q>=Lb&&q<Mb)return false;}}return true;}
  void ap(int Lb,int Mb,int Rb,double dC){G+=rlT(Lb,Mb,Rb,[&](int a,int b){return I.s(a,b);});E+=rlT(Lb,Mb,Rb,[&](int a,int b){return I.rr(a,b);});C+=dC;
    rotate(p.begin()+Lb,p.begin()+Mb,p.begin()+Rb);rb(Lb,Rb);if(C<=B){double t=log(I.Q+G)-C/B-.002*E;if(t>bo){bo=t;bs=p;}}}
  void init(const vector<int>&p0){
    p=p0;ps.assign(n,0);st.assign(n,0);PO.assign(n+1,0);PP.assign(n+1,0);lk.assign(n+1,0);
    for(int i=0;i<n;i++)if(!I.out[i].empty())hasE=true;
    for(int i=0;i<n;i++)if(I.l[i]>0||I.r[i]<n-1)hasWin=true;
    double mxs=0;for(int i=0;i<n;i++){float mx=0;for(int j=0;j<n;j++)if(i!=j)mx=max(mx,I.s(i,j));mxs+=mx;}Dq=I.Q+.85*mxs;bw();rb(0,n);fe();
    buildLists();
    gu.resize(GM+1);lg.resize(65536);uint64_t y=12345;for(int i=0;i<=GM;i++){y^=y<<13;y^=y>>7;y^=y<<17;double U=((y>>11)+.5)/9007199254740992.0;gu[i]=(float)(-log(-log(U)));}
    for(int i=0;i<65536;i++)lg[i]=(float)log((i+.5)/65536.);
    bs=p;bo=C<=B?log(I.Q+G)-C/B-.002*E:-1e300;
  }
  void buildLists(){int K=P.K,BD=P.BD;co.assign(N*K,0);vector<int>id(n);
    for(int u=0;u<n;u++){int c=0;for(int v=0;v<n;v++)if(v!=u&&abs(I.rk[u]-I.rk[v])<=BD)id[c++]=v;int k=min(K,c);partial_sort(id.begin(),id.begin()+k,id.begin()+c,[&](int a,int b){return w(u,a)>w(u,b);});for(int t=0;t<K;t++)co[u*K+t]=id[min(t,k-1)];}
    int NK=P.NLK;ci.assign(N*NK,0);vector<int>id2(n);
    for(int u=0;u<n;u++){int c=0;for(int v=0;v<n;v++)if(v!=u&&abs(I.rk[u]-I.rk[v])<=BD)id2[c++]=v;int k=min(NK,c);partial_sort(id2.begin(),id2.begin()+k,id2.begin()+c,[&](int a,int b){return w(a,u)>w(b,u);});for(int t=0;t<NK;t++)ci[u*NK+t]=id2[min(t,k-1)];}
    // NL successor lists stored in cs
    cs.assign(N*NK,0);for(int u=0;u<n;u++){int c=0;for(int v=0;v<n;v++)if(v!=u&&abs(I.rk[u]-I.rk[v])<=BD)id2[c++]=v;int k=min(NK,c);partial_sort(id2.begin(),id2.begin()+k,id2.begin()+c,[&](int a,int b){return w(u,a)>w(u,b);});for(int t=0;t<NK;t++)cs[u*NK+t]=id2[min(t,k-1)];}
  }
  vector<int>cs; vector<int>fs; bool frz=false; double nextRF=0;
  inline bool cutOK(int k)const{return k<=0||k>=n||fs[p[k-1]]!=p[k];}
  void refreeze(){fs.assign(n,-1);vector<float>v(n-1);for(int k=0;k+1<n;k++)v[k]=lk[k];vector<float>tmp=v;float med=0;if(P.FSTR){nth_element(tmp.begin(),tmp.begin()+tmp.size()/2,tmp.end());med=tmp[tmp.size()/2];}
    for(int k=0;k+1<n;k++){if(P.FSTR&&v[k]<med)continue;if(rn()<(uint32_t)(P.FP*4294967295.0))fs[p[k]]=p[k+1];}}
  // window/precedence-legal move of segment [i,i+len) to be inserted so that it ends just before position q (q in [0,n], q<=i or q>=i+len)
  // returns rotation (Lb,Mb,Rb)
  inline bool segRot(int i,int len,int q,int&Lb,int&Mb,int&Rb){if(q<=i){if(q==i)return false;Lb=q;Mb=i;Rb=i+len;}else{if(q<=i+len)return false;Lb=i;Mb=i+len;Rb=q;}return true;}
  vector<int> run(const function<double()>&el,double lim){
    const uint32_t thG=(uint32_t)(P.PG*4294967295.0),thM=(uint32_t)(P.PM*4294967295.0),thNL=(uint32_t)(P.PNL*4294967295.0),thSW=(uint32_t)(P.PSW*4294967295.0);
    const int K=P.K,DM=P.DM,LM=P.LM,TK=P.TK,ML=P.ML,MN=P.MN,NK=P.NLK;
    double t0=el();T=P.T0;kap=Dq/B;const float*Wp=W.data(),*WTp=WT.data(),*gp=gu.data();
    const double qs=1-P.QF;
    for(;;){
      if((it&255)==0){double e=el();if(P.ITERS>0?it>=P.ITERS:e>=lim)break;double f=P.ITERS>0?(double)it/P.ITERS:(e-t0)/max(1e-9,lim-t0);
        if(f<qs||P.QF<=0)T=P.T0*pow(P.T1/P.T0,f/qs>1?1:f/qs);else{double g=(f-qs)/P.QF;T=P.T1*pow(P.QT/P.T1,g);}
        if((it&65535)==0){Dq=I.Q+G;bw();Wp=W.data();WTp=WT.data();rb(0,n);}kap=Dq/B*(P.KM0!=1&&f<P.KF?P.KM0+(1-P.KM0)*f/P.KF:1.0);
        if(P.FB>P.FA){if(f>=P.FA&&f<P.FB){if(!frz||f>=nextRF){refreeze();frz=true;nextRF=f+P.FR*(P.FB-P.FA);}}else if(frz){frz=false;fs.assign(n,-1);}}}
      it++;
      uint32_t r0=(thSW|thNL)?rn():0u;
      if(frz&&r0<thSW+thNL)continue;
      if(r0<thSW){ // neighbour-guided swap: pick u, v in co[u]; swap p[ps[v]] with the agent right after u
        int u=ri(n),v=cs[u*NK+ri(NK)];int a=ps[u]+1,b=ps[v];if(a>=n||a==b)continue;int i=min(a,b),j=max(a,b);
        if(j==i+1){ // adjacent swap == rotate [i,i+1),[i+1,i+2)
          double dC=rdc(i,i+1,i+2),d=rlW(i,i+1,i+2)-kap*dC;if(d<0&&d<T*lg[rn()&65535])continue;if(!rf(i,i+1,i+2))continue;ap(i,i+1,i+2,dC);continue;}
        // general swap of positions i<j: delta link value
        int A=p[i],Bv=p[j];auto Wf=[&](int a_,int b_){return (double)W[(size_t)a_*N+b_];};
        double dW=0;int ai=i?p[i-1]:-1,bi=p[i+1],aj=p[j-1],bj=j+1<n?p[j+1]:-1;
        if(ai>=0)dW+=Wf(ai,Bv)-Wf(ai,A);dW+=Wf(Bv,bi)-Wf(A,bi);dW+=Wf(aj,A)-Wf(aj,Bv);if(bj>=0)dW+=Wf(A,bj)-Wf(Bv,bj);
        // cost delta: A moves from i to j, Bv from j to i, middle M=(i,j)
        double OM=PO[j]-PO[i+1],PM_=PP[j]-PP[i+1];double oA=I.o[A],pA=I.pin[A],oB=I.o[Bv],pB=I.pin[Bv];
        double dC=(oB*pA-oA*pB)+(OM*pA-oA*PM_)+(oB*PM_-OM*pB); // after-before
        double d=dW-kap*dC;if(d<0&&d<T*lg[rn()&65535])continue;
        if(j>I.r[A]||i<I.l[Bv])continue;
        if(hasE){bool bad=false;for(int v2:I.out[A]){int q=ps[v2];if(q>i&&q<=j){bad=true;break;}}if(!bad)for(int v2:I.in[Bv]){int q=ps[v2];if(q>=i&&q<j){bad=true;break;}}if(bad)continue;}
        // apply
        double dG=0,dE=0;auto Sf=[&](int a_,int b_){return (double)I.s(a_,b_);};auto Rf=[&](int a_,int b_){return (double)I.rr(a_,b_);};
        if(ai>=0){dG+=Sf(ai,Bv)-Sf(ai,A);dE+=Rf(ai,Bv)-Rf(ai,A);}dG+=Sf(Bv,bi)-Sf(A,bi);dE+=Rf(Bv,bi)-Rf(A,bi);dG+=Sf(aj,A)-Sf(aj,Bv);dE+=Rf(aj,A)-Rf(aj,Bv);if(bj>=0){dG+=Sf(A,bj)-Sf(Bv,bj);dE+=Rf(A,bj)-Rf(Bv,bj);}
        G+=dG;E+=dE;C+=dC;swap(p[i],p[j]);rb(i,j+1);if(C<=B){double t=log(I.Q+G)-C/B-.002*E;if(t>bo){bo=t;bs=p;}}
        continue;}
      int len=1;while(len<LM&&(rn()&1))len++;
      if(rn()<thG){int u=ri(n),v=co[u*K+ri(K)];int a=ps[u],b=ps[v];if(b==a+1)continue;int Lb,Mb,Rb;bool sd2=rn()&1;
        if(b>a){if(sd2){Lb=a+1;Mb=b;Rb=min(n,b+len);}else{Lb=max(0,a-len+1);Mb=a+1;Rb=b;}}else{if(sd2){Lb=b;Mb=min(a,b+len);Rb=a+1;}else{Lb=b;Mb=max(b+1,a-len+1);Rb=a+1;}}
        if(!(Lb<Mb&&Mb<Rb))continue;if(frz&&(!cutOK(Lb)||!cutOK(Mb)||!cutOK(Rb)))continue;double dC=rdc(Lb,Mb,Rb),d=rlW(Lb,Mb,Rb)-kap*dC;if(d<0&&d<T*lg[rn()&65535])continue;if(!rf(Lb,Mb,Rb))continue;ap(Lb,Mb,Rb,dC);continue;}
      if(r0>=thSW&&r0-thSW<thNL){ // neighbour-list heat-bath insertion of a short segment
        int ln=1;while(ln<P.NLLM&&(rn()&1))ln++;int i=ri(n-ln+1);int x1=p[i],xl=p[i+ln-1],a=i?p[i-1]:-1,b=i+ln<n?p[i+ln]:-1;
        double rm=0;if(a>=0)rm-=w(a,x1);if(b>=0)rm-=w(xl,b);if(a>=0&&b>=0)rm+=w(a,b);
        double OX=PO[i+ln]-PO[i],PX=PP[i+ln]-PP[i];float Tf=(float)T;float bv=gp[rn()&GM]*Tf;int bq=-1;
        // candidate insertion points q (segment ends right before q, i.e. sits between p[q-1] and p[q])
        int cand[64];int nc=0;for(int t=0;t<NK;t++){int v=ci[x1*NK+t];int q=ps[v]+1;cand[nc++]=q;int v2=cs[xl*NK+t];cand[nc++]=ps[v2];}
        for(int c=0;c<nc;c++){int q=cand[c];if(q>=i&&q<=i+ln)continue;int pa=q-1,pb=q; // neighbours after removal: p[q-1], p[q] (indices in current array, both outside segment)
          float in=0;if(pa>=0)in+=w(p[pa],x1);if(pb<n)in+=w(xl,p[pb]);if(pa>=0&&pb<n)in-=lk[pa];
          double dC=q<i?(OX*(PP[i]-PP[q])-(PO[i]-PO[q])*PX):((PO[q]-PO[i+ln])*PX-OX*(PP[q]-PP[i+ln]));
          float v=(float)(rm+in-kap*dC)+gp[rn()&GM]*Tf;if(v>bv){bv=v;bq=q;}}
        if(bq<0)continue;int Lb,Mb,Rb;if(!segRot(i,ln,bq,Lb,Mb,Rb))continue;if(!rf(Lb,Mb,Rb))continue;ap(Lb,Mb,Rb,rdc(Lb,Mb,Rb));continue;}
      int i;if(rn()<thM){int a=-1;float av=1e30f;for(int t=0;t<TK;t++){int q=1+ri(n-1);if(lk[q-1]<av){av=lk[q-1];a=q;}}int b=-1;float bv2=1e30f;for(int t=0;t<TK;t++){int q=a+MN+ri(ML-MN+1);if(q>n)continue;float v=q<n?lk[q-1]:0.f;if(v<bv2){bv2=v;b=q;}}if(b<0)continue;i=a;len=b-a;}else i=ri(n-len+1);
      if(frz){while(i>0&&!cutOK(i))i--;int e=i+len;while(e<n&&!cutOK(e))e++;len=e-i;if(len>2*ML)continue;}
      int x1=p[i],xl=p[i+len-1],a=i?p[i-1]:-1,b=i+len<n?p[i+len]:-1;double rm=0;if(a>=0)rm-=w(a,x1);if(b>=0)rm-=w(xl,b);if(a>=0&&b>=0)rm+=w(a,b);
      double OX=PO[i+len]-PO[i],PX=PP[i+len]-PP[i];int lo=-n,hi=n;const int sp=(int)it;for(int k=i;k<i+len;k++){int y=p[k];lo=max(lo,I.l[y]-k);hi=min(hi,I.r[y]-k);st[y]=sp;}
      const float*rx1=WTp+(size_t)x1*N,*rxl=Wp+(size_t)xl*N;float Tf=(float)T,bv=gp[rn()&GM]*Tf;int bj=-1;double bd=0;float frm=(float)rm,fk=(float)kap;
      {double dC=0;int jm=min(n-1,i+len-1+DM);for(int j=i+len;j<=jm;j++){int y=p[j];if(j-len<I.l[y])break;if(hasE){bool bad=false;for(int u:I.in[y])if(st[u]==sp){bad=true;break;}if(bad)break;}
        dC+=I.o[y]*PX-OX*I.pin[y];int s=j-len+1-i;if(s>hi)break;if(s<lo)continue;if(frz&&!cutOK(j+1))continue;float in=rx1[y];if(j+1<n)in+=rxl[p[j+1]]-lk[j];float v=frm+in-fk*(float)dC+gp[rn()&GM]*Tf;if(v>bv){bv=v;bj=j;bd=dC;}}}
      {double dC=0;int jm=max(0,i-DM);for(int j=i-1;j>=jm;j--){int y=p[j];if(j+len>I.r[y])break;if(hasE){bool bad=false;for(int u:I.out[y])if(st[u]==sp){bad=true;break;}if(bad)break;}
        dC+=OX*I.pin[y]-I.o[y]*PX;int s=j-i;if(s<lo)break;if(s>hi)continue;if(frz&&!cutOK(j))continue;float in=rxl[y];if(j)in+=rx1[p[j-1]]-lk[j-1];float v=frm+in-fk*(float)dC+gp[rn()&GM]*Tf;if(v>bv){bv=v;bj=j;bd=dC;}}}
      if(bj<0)continue;if(bj>=i+len)ap(i,i+len,bj+1,bd);else ap(bj,i,i+len,bd);
    }
    return bo>-1e299?bs:vector<int>();
  }
};
static vector<int> edfOrder(const Inst&I){int n=I.n;vector<int>l=I.l,r=I.r;vector<int>p;vector<bool>used(n);
  for(int t=0;t<n;t++){int a=-1;for(int u=0;u<n;u++)if(!used[u]&&l[u]<=t&&(a<0||r[u]<r[a]||(r[u]==r[a]&&I.o[u]*I.pin[a]<I.o[a]*I.pin[u])))a=u;used[a]=true;p.push_back(a);}return p;}
