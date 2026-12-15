#include "common.h"
#include <functional>
#include "hbls.inc"
int main(int argc,char**argv){
  auto t0=chrono::steady_clock::now();
  double lim=argc>2?atof(argv[2]):1.85; unsigned long long seed=argc>3?atoll(argv[3]):2291;
  if(getenv("SA_ITERS"))HBI=atoll(getenv("SA_ITERS"));FILE*f=fopen(argv[1],"r");Inst I=readInst(f);fclose(f);int n=I.n;
  auto el=[&](){return chrono::duration<double>(chrono::steady_clock::now()-t0).count();};
  vector<vector<double>>S(n,vector<double>(n)),R=S;for(int a=0;a<n;a++)for(int b=0;b<n;b++){S[a][b]=I.s(a,b);R[a][b]=I.rr(a,b);}
  vector<int>l=I.l,r=I.r; // EDF construction
  vector<int>p;vector<bool>used(n);for(int t=0;t<n;t++){int a=-1;for(int u=0;u<n;u++)if(!used[u]&&l[u]<=t&&(a<0||r[u]<r[a]||(r[u]==r[a]&&I.o[u]*I.pin[a]<I.o[a]*I.pin[u])))a=u;used[a]=true;p.push_back(a);}
  vector<int>hb=hbLS(n,I.L0,I.B,I.Q,I.o,I.pin,I.pout,S,R,I.out,I.in,l,r,el,lim-.02,seed,p);
  for(int k=0;k<n;k++)printf("%d%c",hb[k]+1,k+1==n?'\n':' ');
  Ev z=evalP(I,hb);fprintf(stderr,"points %.4f time %.2f\n",pointsOf(I,z),el());
}
