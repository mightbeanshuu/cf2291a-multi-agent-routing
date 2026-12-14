// fc.h: hbLS speed variant: transposed W (row-local reads), maintained link array, no precedence loops when m==0, small Gumbel table. env knobs for research.
static double ev(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}
static std::vector<int> hbLS(int n,long long L0,long long Bl,double Q,const std::vector<long long>&o,const std::vector<long long>&pn,const std::vector<long long>&po,const std::vector<std::vector<double>>&S0,const std::vector<std::vector<double>>&R0,const std::vector<std::vector<int>>&sc,const std::vector<std::vector<int>>&pr,const std::vector<int>&l,const std::vector<int>&r,const std::function<double()>&el,double lim,unsigned long long sd,std::vector<int> p){
using namespace std;const double B=(double)Bl;const size_t N=n;vector<float> S(N*N),R(N*N),W(N*N),WT(N*N),lk(N+1,0);for(int a=0;a<n;a++)for(int b=0;b<n;b++){S[a*N+b]=(float)S0[a][b];R[a*N+b]=(float)R0[a][b];}
bool hasE=false;for(int i=0;i<n;i++)if(!sc[i].empty())hasE=true;
uint64_t x=88172645463325252ULL^(sd*0x9E3779B97F4A7C15ULL);auto rn=[&](){x^=x<<7;x^=x>>9;return (uint32_t)(x>>11);};auto ri=[&](int m){return (int)(((uint64_t)rn()*(uint32_t)m)>>32);};
vector<int> ps(n),st(n,0);vector<double> PO(n+1,0),PP(n+1,0);double C=0,G=0,E=0;
auto rb=[&](int a,int b){for(int k=a;k<b;k++){ps[p[k]]=k;PO[k+1]=PO[k]+o[p[k]];PP[k+1]=PP[k]+pn[p[k]];}for(int k=max(0,a-1);k<min(n-1,b);k++)lk[k]=W[p[k]*N+p[k+1]];};
auto fe=[&](){C=0;G=0;E=0;for(int k=0;k<n;k++){C+=pn[p[k]]*(L0+PO[k])+po[p[k]]*o[p[k]];if(k){G+=S[p[k-1]*N+p[k]];E+=R[p[k-1]*N+p[k]];}}};
double Dq=0;for(int i=0;i<n;i++){float mx=0;for(int j=0;j<n;j++)if(i!=j)mx=max(mx,S[i*N+j]);Dq+=mx;}Dq=Q+.85*Dq;
auto bw=[&](){float lm=(float)(.002*Dq);for(size_t i=0;i<N*N;i++)W[i]=S[i]-lm*R[i];for(size_t a=0;a<N;a++)for(size_t b=0;b<N;b++)WT[b*N+a]=W[a*N+b];};bw();
rb(0,n);fe();if(C>B)return vector<int>();
auto w=[&](int a,int b){return W[a*N+b];};
const double T0=ev("LS_T0",15),T1=ev("LS_T1",6),PG=ev("LS_PG",.3);const int DM=(int)ev("LS_D",120),LM=(int)ev("LS_L",4),K=8,BD=(int)ev("LS_BAND",120);const uint32_t thG=(uint32_t)(PG*4294967295.0),thM=(uint32_t)(ev("LS_PM",.05)*4294967295.0);const uint32_t thB=(uint32_t)(ev("LS_PB",.2)*4294967295.0);const uint32_t thW=(uint32_t)(ev("LS_GW",0)*4294967295.0);const int TK=(int)ev("LS_TK",6),ML=(int)ev("LS_ML",100),MN=(int)ev("LS_MN",5);
vector<int> rk(n),so(n),co(N*K);iota(so.begin(),so.end(),0);sort(so.begin(),so.end(),[&](int a,int b){double u=(double)o[a]*pn[b],v=(double)o[b]*pn[a];return u!=v?u<v:a<b;});for(int i=0;i<n;i++)rk[so[i]]=i;
{vector<int> id(n);for(int u=0;u<n;u++){int c=0;for(int v=0;v<n;v++)if(v!=u&&abs(rk[u]-rk[v])<=BD)id[c++]=v;int k=min(K,c);partial_sort(id.begin(),id.begin()+k,id.begin()+c,[&](int a,int b){return w(u,a)>w(u,b);});for(int t=0;t<K;t++)co[u*K+t]=id[min(t,k-1)];}}
const int GM=16383;vector<float> gu(GM+1),lg(65536);{uint64_t y=12345;for(int i=0;i<=GM;i++){y^=y<<13;y^=y>>7;y^=y<<17;double U=((y>>11)+.5)/9007199254740992.0;gu[i]=(float)(-log(-log(U)));}for(int i=0;i<65536;i++)lg[i]=(float)log((i+.5)/65536.);}
vector<int> bs=p;double bo=C<=B?log(Q+G)-C/B-.002*E:-1e300;double T=T0,kap=Dq/B;long long it=0;const double t0=el();
auto rdc=[&](int a,int b,int c){return (PO[c]-PO[b])*(PP[b]-PP[a])-(PO[b]-PO[a])*(PP[c]-PP[b]);};
auto rl=[&](int Lb,int Mb,int Rb,const vector<float>&F){int a=Lb?p[Lb-1]:-1,b1=p[Lb],b2=p[Mb-1],c1=p[Mb],c2=p[Rb-1],d=Rb<n?p[Rb]:-1;double v=(double)F[c2*N+b1]-F[b2*N+c1];if(a>=0)v+=(double)F[a*N+c1]-F[a*N+b1];if(d>=0)v+=(double)F[b2*N+d]-F[c2*N+d];return v;};
auto rf=[&](int Lb,int Mb,int Rb){int lb=Mb-Lb,lc=Rb-Mb;for(int k=Lb;k<Mb;k++)if(k+lc>r[p[k]])return false;for(int k=Mb;k<Rb;k++)if(k-lb<l[p[k]])return false;if(!hasE)return true;
 if(lb<=lc){for(int k=Lb;k<Mb;k++)for(int v:sc[p[k]]){int q=ps[v];if(q>=Mb&&q<Rb)return false;}}else{for(int k=Mb;k<Rb;k++)for(int v:pr[p[k]]){int q=ps[v];if(q>=Lb&&q<Mb)return false;}}return true;};
auto ap=[&](int Lb,int Mb,int Rb,double dC){G+=rl(Lb,Mb,Rb,S);E+=rl(Lb,Mb,Rb,R);C+=dC;rotate(p.begin()+Lb,p.begin()+Mb,p.begin()+Rb);rb(Lb,Rb);if(C<=B){double t=log(Q+G)-C/B-.002*E;if(t>bo){bo=t;bs=p;}}};
const float*Wp=W.data();const float*WTp=WT.data();const float*gp=gu.data();
auto wk=[&](int lo2,int hi2){int q=-1;if(hi2<lo2)return -1;float bv3=1e30f;for(int t=0;t<TK;t++){int z=lo2+ri(hi2-lo2+1);if(z>=n)continue;if(lk[z-1]<bv3){bv3=lk[z-1];q=z;}}return q;};
for(;;){if((it&255)==0){double e=el();if(e>=lim)break;double f=(e-t0)/max(1e-9,lim-t0);T=T0*pow(T1/T0,f);if((it&65535)==0){Dq=Q+G;bw();rb(0,n);}kap=Dq/B;}
 it++;int len=1;while(len<LM&&(rn()&1))len++;
 if(rn()<thG){int u=ri(n),v=co[u*K+ri(K)];int a=ps[u],b=ps[v];if(b==a+1)continue;int Lb,Mb,Rb;bool sd2=rn()&1;if(rn()<thW){int q=sd2?wk(b+1,min(n-1,b+ML)):wk(max(1,a-ML+1),a);if(q>0)len=max(1,sd2?q-b:a+1-q);}
  if(b>a){if(sd2){Lb=a+1;Mb=b;Rb=min(n,b+len);}else{Lb=max(0,a-len+1);Mb=a+1;Rb=b;}}else{if(sd2){Lb=b;Mb=min(a,b+len);Rb=a+1;}else{Lb=b;Mb=max(b+1,a-len+1);Rb=a+1;}}
  if(!(Lb<Mb&&Mb<Rb))continue;double dC=rdc(Lb,Mb,Rb),d=rl(Lb,Mb,Rb,W)-kap*dC;if(d<0&&d<T*lg[rn()&65535])continue;if(!rf(Lb,Mb,Rb))continue;ap(Lb,Mb,Rb,dC);continue;}
 if(!hasE&&rn()<thB){int a=wk(1,n-3),b=a<0?-1:wk(a+1,min(n-2,a+ML)),c=b<0?-1:wk(b+1,min(n-1,b+DM/2)),d=c<0?-1:wk(c+1,min(n-1,c+ML));
  if(!(a>0&&b>a&&c>b&&d>c&&d<=n))continue;
  double OX=PO[b]-PO[a],PX=PP[b]-PP[a],OM=PO[c]-PO[b],PM=PP[c]-PP[b],OY=PO[d]-PO[c],PY=PP[d]-PP[c];double dC=OM*PX-OX*PM+OY*PX-OX*PY+OY*PM-OM*PY;
  int pa=p[a-1],x1=p[a],xl=p[b-1],b1=p[b],bl=p[c-1],y1=p[c],yl=p[d-1],sd=d<n?p[d]:-1;
  auto dl=[&](const vector<float>&F){double v=(double)F[pa*N+y1]-F[pa*N+x1]+F[yl*N+b1]-F[xl*N+b1]+F[bl*N+x1]-F[bl*N+y1];if(sd>=0)v+=(double)F[xl*N+sd]-F[yl*N+sd];return v;};
  double dd=dl(W)-kap*dC;if(dd<0&&dd<T*lg[rn()&65535])continue;
  int lx=b-a,lm=c-b,ly=d-c;bool ok=true;for(int k=a;k<b&&ok;k++)ok=k+lm+ly<=r[p[k]];for(int k=b;k<c&&ok;k++)ok=k+ly-lx>=l[p[k]]&&k+ly-lx<=r[p[k]];for(int k=c;k<d&&ok;k++)ok=k-lx-lm>=l[p[k]];if(!ok)continue;
  G+=dl(S);E+=dl(R);C+=dC;vector<int> tq(p.begin()+c,p.begin()+d);tq.insert(tq.end(),p.begin()+b,p.begin()+c);tq.insert(tq.end(),p.begin()+a,p.begin()+b);copy(tq.begin(),tq.end(),p.begin()+a);rb(a,d);
  if(C<=B){double t=log(Q+G)-C/B-.002*E;if(t>bo){bo=t;bs=p;}}continue;}
 int i;if(rn()<thM){int a=-1;float av=1e30f;for(int t=0;t<TK;t++){int q=1+ri(n-1);if(lk[q-1]<av){av=lk[q-1];a=q;}}int b=-1;float bv2=1e30f;for(int t=0;t<TK;t++){int q=a+MN+ri(ML-MN+1);if(q>n)continue;float v=q<n?lk[q-1]:0.f;if(v<bv2){bv2=v;b=q;}}if(b<0)continue;i=a;len=b-a;}
 else i=ri(n-len+1);int x1=p[i],xl=p[i+len-1],a=i?p[i-1]:-1,b=i+len<n?p[i+len]:-1;
 double rm=0;if(a>=0)rm-=w(a,x1);if(b>=0)rm-=w(xl,b);if(a>=0&&b>=0)rm+=w(a,b);
 double OX=PO[i+len]-PO[i],PX=PP[i+len]-PP[i];int lo=-n,hi=n;const int sp=(int)it;for(int k=i;k<i+len;k++){int y=p[k];lo=max(lo,l[y]-k);hi=min(hi,r[y]-k);st[y]=sp;}
 const float*rx1=WTp+x1*N,*rxl=Wp+xl*N;float Tf=(float)T,bv=gp[rn()&GM]*Tf;int bj=-1;double bd=0;float frm=(float)rm,fk=(float)kap;
 {double dC=0;int jm=min(n-1,i+len-1+DM);for(int j=i+len;j<=jm;j++){int y=p[j];if(j-len<l[y])break;if(hasE){bool bad=false;for(int u:pr[y])if(st[u]==sp){bad=true;break;}if(bad)break;}
  dC+=o[y]*PX-OX*pn[y];int s=j-len+1-i;if(s>hi)break;if(s<lo)continue;float in=rx1[y];if(j+1<n)in+=rxl[p[j+1]]-lk[j];
  float v=frm+in-fk*(float)dC+gp[rn()&GM]*Tf;if(v>bv){bv=v;bj=j;bd=dC;}}}
 {double dC=0;int jm=max(0,i-DM);for(int j=i-1;j>=jm;j--){int y=p[j];if(j+len>r[y])break;if(hasE){bool bad=false;for(int u:sc[y])if(st[u]==sp){bad=true;break;}if(bad)break;}
  dC+=OX*pn[y]-o[y]*PX;int s=j-i;if(s<lo)break;if(s>hi)continue;float in=rxl[y];if(j)in+=rx1[p[j-1]]-lk[j-1];
  float v=frm+in-fk*(float)dC+gp[rn()&GM]*Tf;if(v>bv){bv=v;bj=j;bd=dC;}}}
 if(bj<0)continue;if(bj>=i+len)ap(i,i+len,bj+1,bd);else ap(bj,i,i+len,bd);}
if(getenv("LS_V"))fprintf(stderr,"it %lld bo %.5f\n",it,bo);return bo>-1e299?bs:vector<int>();}
