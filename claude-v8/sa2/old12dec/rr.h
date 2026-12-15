// rr.h: SISR-style ruin & recreate annealer (Christiaens & Vanden Berghe 2020 adapted to one path).
// Ruin: seed agent s; remove ks strings (length 1..RR_L) around s and around agents related to s (top-K W partners within Smith band).
// Recreate: removed agents in random order (or by old position), best exact gap (linearised W - kap*dCost) within +-RR_DM of the old
// position, blinks with prob RR_BL; precedence exact; windows checked at the end (reject if violated).
// Accept: SA on linearised F = G - lm*E - kap*C (S units), T0 -> T1 exponential. Best tracked by exact log objective.
#include <functional>
static double envd(const char*k,double v){const char*s=getenv(k);return s?atof(s):v;}
static long long lxIt=0,lxCnt[8],lxAcc[8];
static std::vector<int> lsxRun(int n,long long L0,long long Bl,double Q,const std::vector<long long>&o,const std::vector<long long>&pn,const std::vector<long long>&po,const std::vector<std::vector<double>>&S0,const std::vector<std::vector<double>>&R0,const std::vector<std::vector<int>>&sc,const std::vector<std::vector<int>>&pr,const std::vector<int>&l,const std::vector<int>&r,const std::function<double()>&el,double lim,unsigned long long sd,std::vector<int> p){
 using namespace std;const double B=(double)Bl;const size_t N=n;
 vector<float> S(N*N),R(N*N),W(N*N);for(int a=0;a<n;a++)for(int b=0;b<n;b++){S[a*N+b]=(float)S0[a][b];R[a*N+b]=(float)R0[a][b];}
 const double C_=envd("RR_C",10),T0=envd("RR_T0",4),T1=envd("RR_T1",.3),BL=envd("RR_BL",.01),CM=envd("LX_CM",1.3);
 const int LS=(int)envd("RR_L",8),DM=(int)envd("RR_DM",100),K=(int)envd("RR_K",8),BD=(int)envd("RR_BD",120),ORD=(int)envd("RR_ORD",0),VB=(int)envd("PT_V",0);
 uint64_t x=88172645463325252ULL^(sd*0x9E3779B97F4A7C15ULL);auto rn=[&](){x^=x<<7;x^=x>>9;return (uint32_t)(x>>11);};auto ri=[&](int m){return (int)(((uint64_t)rn()*(uint32_t)m)>>32);};
 auto ru=[&](){return (rn()+.5)/4294967296.0;};
 double Dq=0;for(int i=0;i<n;i++){float mx=0;for(int j=0;j<n;j++)if(i!=j)mx=max(mx,S[i*N+j]);Dq+=mx;}Dq=Q+.85*Dq;
 auto bw=[&](){float lm=(float)(.002*Dq);for(size_t i=0;i<N*N;i++)W[i]=S[i]-lm*R[i];};bw();
 vector<int> rk(n),so(n),co(N*K);iota(so.begin(),so.end(),0);sort(so.begin(),so.end(),[&](int a,int b){double u=(double)o[a]*pn[b],v=(double)o[b]*pn[a];return u!=v?u<v:a<b;});for(int i=0;i<n;i++)rk[so[i]]=i;
 {vector<int> id(n);for(int u=0;u<n;u++){int c=0;for(int v=0;v<n;v++)if(v!=u&&abs(rk[u]-rk[v])<=BD)id[c++]=v;int k=min(K,c);
   // related = best partners in either direction
   partial_sort(id.begin(),id.begin()+k,id.begin()+c,[&](int a,int b){return max(W[u*N+a],W[a*N+u])>max(W[u*N+b],W[b*N+u]);});for(int t=0;t<K;t++)co[u*K+t]=id[min(t,k-1)];}}
 bool hasE=false;for(int i=0;i<n;i++)if(!sc[i].empty())hasE=true;
 // exact evaluation
 auto evx=[&](const vector<int>&q,double&G,double&E,double&C){G=0;E=0;C=0;double ctx=(double)L0;for(int k=0;k<n;k++){int a=q[k];C+=pn[a]*ctx+(double)po[a]*o[a];ctx+=o[a];if(k){G+=S[q[k-1]*N+a];E+=R[q[k-1]*N+a];}}};
 double G,E,C;evx(p,G,E,C);if(C>B)return vector<int>();
 vector<int> bs=p;double bo=log(Q+G)-C/B-.002*E;
 vector<int> ps(n),q;q.reserve(n);vector<char> rem(n,0);vector<int> Rm;Rm.reserve(n);vector<double> PO(n+1),PP(n+1);vector<int> qp(n,-1),SR(n+2),PD(n+2);const int WS=(int)envd("RR_WS",1);
 for(int k=0;k<n;k++)ps[p[k]]=k;
 const double t0=el();long long it=0,acc=0,winrej=0;double T=T0,kap=CM*Dq/B;
 for(;;){
  if((it&63)==0){double e=el();if(e>=lim)break;double f=(e-t0)/max(1e-9,lim-t0);T=T0*pow(T1/T0,f);if((it&16383)==0&&it){Dq=Q+G;bw();}kap=CM*Dq/B;}
  it++;
  // ---- ruin
  Rm.clear();int s=ri(n);int ks=1+ri(max(1,(int)(2*C_/ (LS+1))));double cap=C_*2;
  auto rmString=[&](int a){int L=1+ri(LS);int pa=ps[a];int st=pa-ri(L);if(st<0)st=0;if(st+L>n)st=n-L;for(int k=st;k<st+L;k++){int y=p[k];if(!rem[y]){rem[y]=1;Rm.push_back(y);}}};
  rmString(s);for(int j=1;j<ks&&(double)Rm.size()<cap;j++){int a=co[s*K+ri(K)];if(rem[a])a=co[a*K+ri(K)];if(!rem[a])rmString(a);}
  // ---- partial sequence
  q.clear();for(int k=0;k<n;k++)if(!rem[p[k]])q.push_back(p[k]);
  int m=q.size();
  auto pref=[&](){for(int k=0;k<m;k++){qp[q[k]]=k;PO[k+1]=PO[k]+o[q[k]];PP[k+1]=PP[k]+pn[q[k]];}};pref();
  auto srb=[&](){int v=1<<29;SR[m]=v;for(int k=m-1;k>=0;k--){v=min(v,r[q[k]]-k);SR[k]=v;}int u=-(1<<29);PD[0]=u;for(int k=0;k<m;k++){u=max(u,l[q[k]]-k);PD[k+1]=u;}};srb();
  if(ORD==1)sort(Rm.begin(),Rm.end(),[&](int a,int b){return ps[a]<ps[b];});else if(ORD==2)sort(Rm.begin(),Rm.end(),[&](int a,int b){return rk[a]<rk[b];});
  else for(int i=(int)Rm.size()-1;i>0;i--)swap(Rm[i],Rm[ri(i+1)]);
  bool ok=true;
  for(size_t ii=0;ii<Rm.size();ii++){int y=Rm[ii];
   // gap g = insert before q[g] (g in [0,m]); precedence: after all present preds, before all present succs
   int lo=0,hi=m;if(hasE){for(int u:pr[y])if(qp[u]>=0)lo=max(lo,qp[u]+1);for(int v:sc[y])if(qp[v]>=0)hi=min(hi,qp[v]);}
   // removed but already reinserted agents are in q with rem cleared below
   int rest=(int)Rm.size()-1-(int)ii;lo=max(lo,WS>=2?l[y]:l[y]-rest);hi=min(hi,r[y]);while(hi>=lo&&SR[hi]<1)hi--;if(WS){int g2=lo;while(g2<=hi&&SR[g2]<1)g2++;lo=g2;while(hi>=lo&&PD[hi]>rest)hi--;}
   int c=(int)((double)ps[y]*m/n);lo=max(lo,c-DM);hi=min(hi,c+DM);
   if(lo>hi){ok=false;lxCnt[4]++;break;}
   double Pt=PP[m];int bg=-1;double bv=-1e300;
   for(int g=lo;g<=hi;g++){if(BL>0&&ru()<BL)continue;double v=-kap*(pn[y]*PO[g]+o[y]*(Pt-PP[g]));if(g>0)v+=W[q[g-1]*N+y];if(g<m)v+=W[y*N+q[g]];if(g>0&&g<m)v-=W[q[g-1]*N+q[g]];if(v>bv){bv=v;bg=g;}}
   if(bg<0)bg=lo;
   q.insert(q.begin()+bg,y);m++;rem[y]=0;
   for(int k=bg;k<m;k++){qp[q[k]]=k;PO[k+1]=PO[k]+o[q[k]];PP[k+1]=PP[k]+pn[q[k]];}srb();}
  for(int y:Rm){rem[y]=0;qp[y]=-1;}
  for(int k=0;k<n;k++)qp[k]=-1;
  if(!ok)continue;
  // windows + precedence final check
  for(int k=0;k<n&&ok;k++){int y=q[k];if(k<l[y]){ok=false;lxCnt[1]++;}else if(k>r[y]){ok=false;lxCnt[2]++;}}
  if(!ok){winrej++;continue;}
  if(hasE){for(int k=0;k<n;k++)ps[q[k]]=k;bool bad=false;for(int k=0;k<n&&!bad;k++)for(int v:sc[q[k]])if(ps[v]<k){bad=true;break;}
   if(bad){lxCnt[3]++;for(int k=0;k<n;k++)ps[p[k]]=k;winrej++;continue;}}
  double G2,E2,C2;evx(q,G2,E2,C2);
  double d=(G2-G)-.002*Dq*(E2-E)-kap*(C2-C);
  if(d>=0||d>T*log(ru())){acc++;p.swap(q);G=G2;E=E2;C=C2;for(int k=0;k<n;k++)ps[p[k]]=k;
   if(C<=B){double t=log(Q+G)-C/B-.002*E;if(t>bo){bo=t;bs=p;}}}
  else if(hasE){for(int k=0;k<n;k++)ps[p[k]]=k;}
 }
 lxIt=it;lxAcc[0]=acc;lxCnt[0]=winrej;if(VB)fprintf(stderr,"best %.6f it %lld acc %lld winrej %lld l %lld r %lld prec %lld empty %lld\n",bo,it,acc,winrej,lxCnt[1],lxCnt[2],lxCnt[3],lxCnt[4]);
 return bs;}
