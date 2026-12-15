// pt.h: parallel tempering over lsx-style replicas (heat-bath segment insertion + guided segment moves + weak-link macro moves).
// Objective per replica (linearised, S units): F = G - lm*E - kap*C, lm=.002*Dq, kap=CM*Dq/B. Exact best tracked by log objective.
// knobs (env): PT_K replicas, PT_TLO, PT_THI ladder ends, PT_M moves per replica per round, PT_COOL (final ladder scale, 1 = fixed)
#include <functional>
static double envd(const char*k,double v){const char*s=getenv(k);return s?atof(s):v;}
static long long lxIt=0,lxCnt[8],lxAcc[8];
struct PTI{int n;size_t N;std::vector<float> S,R,W,WT;std::vector<double> o,pn;std::vector<int> l,r,co;const std::vector<std::vector<int>>*sc,*pr;bool hasE;int K;std::vector<float> gu,lg;};
struct Rep{
 const PTI*I;std::vector<int> p,ps,st;std::vector<double> PO,PP;std::vector<float> lk;double C=0,G=0,E=0,T=10;uint64_t x;int sp=0;
 uint32_t rn(){x^=x<<7;x^=x>>9;return (uint32_t)(x>>11);}
 int ri(int m){return (int)(((uint64_t)rn()*(uint32_t)m)>>32);}
 void rb(int a,int b){const int n=I->n;const size_t N=I->N;for(int k=a;k<b;k++){ps[p[k]]=k;PO[k+1]=PO[k]+I->o[p[k]];PP[k+1]=PP[k]+I->pn[p[k]];}
  for(int k=std::max(0,a-1);k<std::min(n-1,b);k++)lk[k]=I->W[p[k]*N+p[k+1]];}
 void init(const PTI*ii,const std::vector<int>&p0,uint64_t sd,long long L0,const std::vector<long long>&po){I=ii;int n=I->n;p=p0;ps.assign(n,0);st.assign(n,0);PO.assign(n+1,0);PP.assign(n+1,0);lk.assign(n+1,0);
  x=88172645463325252ULL^(sd*0x9E3779B97F4A7C15ULL);for(int i=0;i<5;i++)rn();rb(0,n);C=0;G=0;E=0;
  for(int k=0;k<n;k++){C+=I->pn[p[k]]*(L0+PO[k])+(double)po[p[k]]*I->o[p[k]];if(k){G+=I->S[p[k-1]*I->N+p[k]];E+=I->R[p[k-1]*I->N+p[k]];}}}
 double rdc(int a,int b,int c)const{return (PO[c]-PO[b])*(PP[b]-PP[a])-(PO[b]-PO[a])*(PP[c]-PP[b]);}
 double rl(int Lb,int Mb,int Rb,const std::vector<float>&F)const{const int n=I->n;const size_t N=I->N;int a=Lb?p[Lb-1]:-1,b1=p[Lb],b2=p[Mb-1],c1=p[Mb],c2=p[Rb-1],d=Rb<n?p[Rb]:-1;
  double v=(double)F[c2*N+b1]-F[b2*N+c1];if(a>=0)v+=(double)F[a*N+c1]-F[a*N+b1];if(d>=0)v+=(double)F[b2*N+d]-F[c2*N+d];return v;}
 bool rf(int Lb,int Mb,int Rb)const{int lb=Mb-Lb,lc=Rb-Mb;for(int k=Lb;k<Mb;k++)if(k+lc>I->r[p[k]])return false;for(int k=Mb;k<Rb;k++)if(k-lb<I->l[p[k]])return false;if(!I->hasE)return true;
  if(lb<=lc){for(int k=Lb;k<Mb;k++)for(int v:(*I->sc)[p[k]]){int q=ps[v];if(q>=Mb&&q<Rb)return false;}}else{for(int k=Mb;k<Rb;k++)for(int v:(*I->pr)[p[k]]){int q=ps[v];if(q>=Lb&&q<Mb)return false;}}return true;}
 void ap(int Lb,int Mb,int Rb,double dC){G+=rl(Lb,Mb,Rb,I->S);E+=rl(Lb,Mb,Rb,I->R);C+=dC;std::rotate(p.begin()+Lb,p.begin()+Mb,p.begin()+Rb);rb(Lb,Rb);}
 // one move; kap in S-units per cost unit
 void step(double kap,int DM,int LM,uint32_t thG,uint32_t thM,int TK,int ML,int MN){
  const int n=I->n;const size_t N=I->N;const int K=I->K;int len=1;while(len<LM&&(rn()&1))len++;uint32_t mv=rn();
  if(mv<thG){int u=ri(n),v=I->co[u*K+ri(K)];int a=ps[u],b=ps[v];if(b==a+1)return;int Lb,Mb,Rb;bool sd2=rn()&1;
   if(b>a){if(sd2){Lb=a+1;Mb=b;Rb=std::min(n,b+len);}else{Lb=std::max(0,a-len+1);Mb=a+1;Rb=b;}}else{if(sd2){Lb=b;Mb=std::min(a,b+len);Rb=a+1;}else{Lb=b;Mb=std::max(b+1,a-len+1);Rb=a+1;}}
   if(!(Lb<Mb&&Mb<Rb))return;double dC=rdc(Lb,Mb,Rb),d=rl(Lb,Mb,Rb,I->W)-kap*dC;if(d<0&&d<T*I->lg[rn()&65535])return;if(!rf(Lb,Mb,Rb))return;lxAcc[1]++;ap(Lb,Mb,Rb,dC);return;}
  int i;
  if(rn()<thM){int a=-1;float av=1e30f;for(int t=0;t<TK;t++){int q=1+ri(n-1);if(lk[q-1]<av){av=lk[q-1];a=q;}}int b=-1;float bv2=1e30f;for(int t=0;t<TK;t++){int q=a+MN+ri(ML-MN+1);if(q>n)continue;float v=q<n?lk[q-1]:0.f;if(v<bv2){bv2=v;b=q;}}if(b<0)return;i=a;len=b-a;}
  else i=ri(n-len+1);
  const float*W=I->W.data();const float*WT=I->WT.data();const float*gp=I->gu.data();const int GM=16383;
  int x1=p[i],xl=p[i+len-1],a=i?p[i-1]:-1,b=i+len<n?p[i+len]:-1;
  double rm=0;if(a>=0)rm-=W[a*N+x1];if(b>=0)rm-=W[xl*N+b];if(a>=0&&b>=0)rm+=W[a*N+b];
  double OX=PO[i+len]-PO[i],PX=PP[i+len]-PP[i];int lo=-n,hi=n;++sp;for(int k=i;k<i+len;k++){int y=p[k];lo=std::max(lo,I->l[y]-k);hi=std::min(hi,I->r[y]-k);st[y]=sp;}
  const float*rx1=WT+x1*N,*rxl=W+xl*N;float Tf=(float)T,bv=gp[rn()&GM]*Tf;int bj=-1;double bd=0;float frm=(float)rm,fk=(float)kap;
  {double dC=0;int jm=std::min(n-1,i+len-1+DM);for(int j=i+len;j<=jm;j++){int y=p[j];if(j-len<I->l[y])break;if(I->hasE){bool bad=false;for(int u:(*I->pr)[y])if(st[u]==sp){bad=true;break;}if(bad)break;}
    dC+=I->o[y]*PX-OX*I->pn[y];int s=j-len+1-i;if(s>hi)break;if(s<lo)continue;float in=rx1[y];if(j+1<n)in+=rxl[p[j+1]]-lk[j];
    float v=frm+in-fk*(float)dC+gp[rn()&GM]*Tf;if(v>bv){bv=v;bj=j;bd=dC;}}}
  {double dC=0;int jm=std::max(0,i-DM);for(int j=i-1;j>=jm;j--){int y=p[j];if(j+len>I->r[y])break;if(I->hasE){bool bad=false;for(int u:(*I->sc)[y])if(st[u]==sp){bad=true;break;}if(bad)break;}
    dC+=OX*I->pn[y]-I->o[y]*PX;int s=j-i;if(s<lo)break;if(s>hi)continue;float in=rxl[y];if(j)in+=rx1[p[j-1]]-lk[j-1];
    float v=frm+in-fk*(float)dC+gp[rn()&GM]*Tf;if(v>bv){bv=v;bj=j;bd=dC;}}}
  if(bj<0)return;lxAcc[0]++;if(bj>=i+len)ap(i,i+len,bj+1,bd);else ap(bj,i,i+len,bd);}
};
static std::vector<int> lsxRun(int n,long long L0,long long Bl,double Q,const std::vector<long long>&o,const std::vector<long long>&pn,const std::vector<long long>&po,const std::vector<std::vector<double>>&S0,const std::vector<std::vector<double>>&R0,const std::vector<std::vector<int>>&sc,const std::vector<std::vector<int>>&pr,const std::vector<int>&l,const std::vector<int>&r,const std::function<double()>&el,double lim,unsigned long long sd,std::vector<int> p){
 using namespace std;const double B=(double)Bl;PTI I;I.n=n;const size_t N=n;I.N=N;I.S.resize(N*N);I.R.resize(N*N);I.W.resize(N*N);I.WT.resize(N*N);
 for(int a=0;a<n;a++)for(int b=0;b<n;b++){I.S[a*N+b]=(float)S0[a][b];I.R[a*N+b]=(float)R0[a][b];}
 I.o.assign(o.begin(),o.end());I.pn.assign(pn.begin(),pn.end());I.l=l;I.r=r;I.sc=&sc;I.pr=&pr;I.hasE=false;for(int i=0;i<n;i++)if(!sc[i].empty())I.hasE=true;
 const int KR=(int)envd("PT_K",8),PM_=(int)envd("PT_M",20000);const double TLO=envd("PT_TLO",3),THI=envd("PT_THI",16),COOL=envd("PT_COOL",1),CM=envd("LX_CM",1.3);
 const int DM=(int)envd("LX_DM",120),LM=(int)envd("LX_LM",4),K=(int)envd("LX_K",8),BD=(int)envd("LX_BD",120),TK=(int)envd("LX_TK",6),ML=(int)envd("LX_ML",60),MN=(int)envd("LX_MN",5);
 const uint32_t thG=(uint32_t)(envd("LX_PG",.3)*4294967295.0),thM=(uint32_t)(envd("LX_PM",.3)*4294967295.0);const int VB=(int)envd("PT_V",0);
 I.K=K;double Dq=0;for(int i=0;i<n;i++){float mx=0;for(int j=0;j<n;j++)if(i!=j)mx=max(mx,I.S[i*N+j]);Dq+=mx;}Dq=Q+.85*Dq;
 auto bw=[&](){float lm=(float)(.002*Dq);for(size_t i=0;i<N*N;i++)I.W[i]=I.S[i]-lm*I.R[i];for(size_t a=0;a<N;a++)for(size_t b=0;b<N;b++)I.WT[b*N+a]=I.W[a*N+b];};bw();
 {vector<int> rk(n),so(n);iota(so.begin(),so.end(),0);sort(so.begin(),so.end(),[&](int a,int b){double u=(double)o[a]*pn[b],v=(double)o[b]*pn[a];return u!=v?u<v:a<b;});for(int i=0;i<n;i++)rk[so[i]]=i;
  I.co.resize(N*K);vector<int> id(n);for(int u=0;u<n;u++){int c=0;for(int v=0;v<n;v++)if(v!=u&&abs(rk[u]-rk[v])<=BD)id[c++]=v;int k=min(K,c);
   partial_sort(id.begin(),id.begin()+k,id.begin()+c,[&](int a,int b){return I.W[u*N+a]>I.W[u*N+b];});for(int t=0;t<K;t++)I.co[u*K+t]=id[min(t,k-1)];}}
 I.gu.resize(16384);I.lg.resize(65536);{uint64_t y=12345;for(int i=0;i<16384;i++){y^=y<<13;y^=y>>7;y^=y<<17;double U=((y>>11)+.5)/9007199254740992.0;I.gu[i]=(float)(-log(-log(U)));}for(int i=0;i<65536;i++)I.lg[i]=(float)log((i+.5)/65536.);}
 vector<Rep> rp(KR);for(int k=0;k<KR;k++)rp[k].init(&I,p,sd*1000+k,L0,po);if(rp[0].C>B)return vector<int>();
 vector<double> Tl(KR);for(int k=0;k<KR;k++)Tl[k]=KR>1?TLO*pow(THI/TLO,(double)k/(KR-1)):TLO;
 vector<int> bs=p;double bo=log(Q+rp[0].G)-rp[0].C/B-.002*rp[0].E;const double t0=el();long long it=0,xa=0,xt=0;vector<long long> xacc(KR,0),xtry(KR,0);
 auto Fv=[&](const Rep&q,double kap){return q.G-.002*Dq*q.E-kap*q.C;};
 for(int round=0;;round++){double e=el();if(e>=lim)break;double f=(e-t0)/max(1e-9,lim-t0);double sc_=pow(COOL,f);
  if(round%8==0&&round){bw();for(auto&q:rp)q.rb(0,n);}
  double kap=CM*Dq/B;
  for(int k=0;k<KR;k++){Rep&q=rp[k];q.T=Tl[k]*sc_;for(int m=0;m<PM_;m++)q.step(kap,DM,LM,thG,thM,TK,ML,MN);it+=PM_;
   if(q.C<=B){double t=log(Q+q.G)-q.C/B-.002*q.E;if(t>bo){bo=t;bs=q.p;Dq=Q+q.G;}}}
  for(int k=(round&1);k+1<KR;k+=2){double Fa=Fv(rp[k],kap),Fb=Fv(rp[k+1],kap);double Ta=rp[k].T,Tb=rp[k+1].T;double z=(Fb-Fa)*(1/Ta-1/Tb);xtry[k]++;
   if(z>=0||z>log((rp[0].rn()+.5)/4294967296.0)){swap(rp[k].p,rp[k+1].p);swap(rp[k].ps,rp[k+1].ps);swap(rp[k].PO,rp[k+1].PO);swap(rp[k].PP,rp[k+1].PP);swap(rp[k].lk,rp[k+1].lk);
    swap(rp[k].C,rp[k+1].C);swap(rp[k].G,rp[k+1].G);swap(rp[k].E,rp[k+1].E);xacc[k]++;}}}
 lxIt=it;if(VB){fprintf(stderr,"best %.6f it %lld xacc:",bo,it);for(int k=0;k+1<KR;k++)fprintf(stderr," %.2f",xtry[k]?(double)xacc[k]/xtry[k]:0.);fprintf(stderr,"\n F:");
  for(int k=0;k<KR;k++)fprintf(stderr," %.0f",rp[k].G-.002*Dq*rp[k].E-CM*Dq/B*rp[k].C);fprintf(stderr,"\n");}
 return bs;}
