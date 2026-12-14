// sink.cpp: fractional permutation relaxation (GPT long shot): X (agent x position) doubly stochastic via Sinkhorn, window mask,
// objective log(Q+G(X)) - C(X)/B - .002E(X) with C exact at vertices (pairwise product form); dual averaging with growing step (entropy annealing);
// rounding by Hungarian on F every SK_ROUND iterations + feasibility repair; best rounded order written.
// usage: sink INSTANCE OUT   env: SK_IT (400), SK_ETA0 (.5), SK_GROW (1.012), SK_ROUND (10), SK_INIT (1 = start from smith order soft)
#include "common.h"
static vector<int> hungarianMax(const vector<double>&A,int N){ // A[i*N+k], maximize
 const double INF=1e18;vector<double> u(N+1,0),v(N+1,0),minv(N+1);vector<int> p(N+1,0),way(N+1,0);vector<char> used(N+1);
 for(int i=1;i<=N;i++){p[0]=i;int j0=0;fill(minv.begin(),minv.end(),INF);fill(used.begin(),used.end(),0);
  do{used[j0]=1;int i0=p[j0],j1=0;double delta=INF;for(int j=1;j<=N;j++)if(!used[j]){double cur=-A[(size_t)(i0-1)*N+j-1]-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}if(minv[j]<delta){delta=minv[j];j1=j;}}
   for(int j=0;j<=N;j++)if(used[j]){u[p[j]]+=delta;v[j]-=delta;}else minv[j]-=delta;j0=j1;}while(p[j0]!=0);
  do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
 vector<int> ord(N);for(int j=1;j<=N;j++)ord[j-1]=p[j]-1;return ord;} // ord[position] = agent
int main(int argc,char**argv){
 readInst(argv[1]);const int IT=(int)envd("SK_IT",400),RND=(int)envd("SK_ROUND",10);double eta=envd("SK_ETA0",.5);const double GROW=envd("SK_GROW",1.012);
 const int N=n;vector<double> F((size_t)N*N,0),X((size_t)N*N),Gd((size_t)N*N);
 vector<char> mask((size_t)N*N,0);for(int i=0;i<N;i++)for(int k=l[i];k<=r[i];k++)mask[(size_t)i*N+k]=1;
 // init: soft smith position
 {vector<int> sm(n);iota(sm.begin(),sm.end(),0);sort(sm.begin(),sm.end(),smithLess);vector<int> rk(n);for(int i=0;i<n;i++)rk[sm[i]]=i;
  double s0=envd("SK_INIT",1);for(int i=0;i<N;i++)for(int k=0;k<N;k++)F[(size_t)i*N+k]=-s0*fabs(k-rk[i])/ (double)N*10;}
 vector<double> du(N,0),dv(N,0);
 auto sinkhorn=[&](){ // log-domain: X = exp(F + du_i + dv_k) on mask
  for(int rep=0;rep<80;rep++){double err=0;
   for(int i=0;i<N;i++){double mx=-1e300;for(int k=0;k<N;k++)if(mask[(size_t)i*N+k])mx=max(mx,F[(size_t)i*N+k]+dv[k]);double s=0;for(int k=0;k<N;k++)if(mask[(size_t)i*N+k])s+=exp(F[(size_t)i*N+k]+dv[k]-mx);du[i]=-(mx+log(s));}
   for(int k=0;k<N;k++){double mx=-1e300;for(int i=0;i<N;i++)if(mask[(size_t)i*N+k])mx=max(mx,F[(size_t)i*N+k]+du[i]);double s=0;for(int i=0;i<N;i++)if(mask[(size_t)i*N+k])s+=exp(F[(size_t)i*N+k]+du[i]-mx);double nv=-(mx+log(s));err=max(err,fabs(nv-dv[k]));dv[k]=nv;}
   if(err<1e-7)break;}
  for(int i=0;i<N;i++)for(int k=0;k<N;k++){size_t q=(size_t)i*N+k;X[q]=mask[q]?exp(F[q]+du[i]+dv[k]):0;}};
 vector<double> SX((size_t)N*N),STX((size_t)N*N),RX((size_t)N*N),RTX((size_t)N*N);
 double bestS=0;vector<int> bestO;int bestIt=-1;double lastJ=0,lastG=0,lastC=0;
 for(int it=0;it<=IT;it++){
  sinkhorn();
  // SX[i][k] = sum_j S[i][j] X[j][k]; STX[i][k] = sum_j S[j][i] X[j][k]
  fill(SX.begin(),SX.end(),0);fill(STX.begin(),STX.end(),0);fill(RX.begin(),RX.end(),0);fill(RTX.begin(),RTX.end(),0);
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){const double s=S[(size_t)i*N+j],rr=R[(size_t)i*N+j];if(s==0&&rr==0)continue;const double*xj=&X[(size_t)j*N];double*a=&SX[(size_t)i*N];double*b=&RX[(size_t)i*N];for(int k=0;k<N;k++){a[k]+=s*xj[k];b[k]+=rr*xj[k];}
   const double*xi=&X[(size_t)i*N];double*c=&STX[(size_t)j*N];double*d=&RTX[(size_t)j*N];for(int k=0;k<N;k++){c[k]+=s*xi[k];d[k]+=rr*xi[k];}}
  double G=0,E=0;for(int i=0;i<N;i++)for(int k=0;k+1<N;k++){G+=X[(size_t)i*N+k]*SX[(size_t)i*N+k+1];E+=X[(size_t)i*N+k]*RX[(size_t)i*N+k+1];}
  vector<double> a(N,0),b(N,0);for(int i=0;i<N;i++)for(int k=0;k<N;k++){a[k]+=o[i]*X[(size_t)i*N+k];b[k]+=pin[i]*X[(size_t)i*N+k];}
  vector<double> sufB(N+1,0),preA(N+1,0);for(int k=N-1;k>=0;k--)sufB[k]=sufB[k+1]+b[k];for(int k=0;k<N;k++)preA[k+1]=preA[k]+a[k];
  double C=0;for(int i=0;i<N;i++)C+=pin[i]*(double)L0+pout[i]*(double)o[i];for(int k=0;k<N;k++)C+=a[k]*sufB[k+1];
  const double al=1/(Q+G);lastJ=log(Q+G)-C/B-.002*E;lastG=G;lastC=C;
  double gmax=0;
  for(int i=0;i<N;i++)for(int k=0;k<N;k++){double g=0;if(k+1<N)g+=al*SX[(size_t)i*N+k+1]-.002*RX[(size_t)i*N+k+1];if(k>0)g+=al*STX[(size_t)i*N+k-1]-.002*RTX[(size_t)i*N+k-1];
   g-=(o[i]*sufB[k+1]+pin[i]*preA[k])/B;Gd[(size_t)i*N+k]=g;}
  // center gradient per row (affine invariance) and scale
  for(int i=0;i<N;i++){double m=0;int c=0;for(int k=0;k<N;k++)if(mask[(size_t)i*N+k]){m+=Gd[(size_t)i*N+k];c++;}m/=max(1,c);for(int k=0;k<N;k++){Gd[(size_t)i*N+k]-=m;gmax=max(gmax,fabs(Gd[(size_t)i*N+k]));}}
  if(it%RND==0||it==IT){vector<double> A2(F);for(size_t q=0;q<A2.size();q++)if(!mask[q])A2[q]=-1e7;vector<int> pa=hungarianMax(A2,N);// pa[agent]=position? hungarian rows=agents cols=positions: p[j]=row -> ord[pos]=agent
   vector<int> od=pa;bool okp=true;{vector<char> seen(N,0);for(int x:od){if(x<0||x>=N||seen[x])okp=false;else seen[x]=1;}}
   if(okp){vector<int> rp=repairOrder(od);double s=scoreo(rp);double s0=scoreo(od);
    // entropy-ish: mean max prob per row
    double mp=0;for(int i=0;i<N;i++){double m=0;for(int k=0;k<N;k++)m=max(m,X[(size_t)i*N+k]);mp+=m;}mp/=N;
    fprintf(stderr,"it %d J=%.5f G/link=%.2f C/B=%.4f maxP=%.3f eta=%.3g | round raw %.4f repaired %.4f\n",it,lastJ,G/(N-1),C/B,mp,eta,s0,s);
    if(s>bestS){bestS=s;bestO=rp;bestIt=it;}}}
  for(size_t q=0;q<F.size();q++)F[q]+=eta*Gd[q]/max(gmax,1e-12);
  eta*=GROW;
 }
 fprintf(stderr,"RESULT best rounded %.4f at it %d\n",bestS,bestIt);
 if(!bestO.empty())writeOrder(argv[2],bestO);
}
