#include "sa.h"
int main(int argc,char**argv){
  auto t0=chrono::steady_clock::now();double lim=argc>2?atof(argv[2]):1.85;uint64_t seed=argc>3?atoll(argv[3]):2291;
  FILE*f=fopen(argv[1],"r");Inst I=readInst(f);fclose(f);int n=I.n;
  auto el=[&](){return (double)clock()/CLOCKS_PER_SEC;};
  SAParams P;P.fromEnv();SA sa(I,P,seed);
  vector<int>p0=edfOrder(I);if(getenv("SA_WARM"))p0=readOrder(getenv("SA_WARM"),n);
  sa.init(p0);vector<int>hb=sa.run(el,lim-.02);
  for(int k=0;k<n;k++)printf("%d%c",hb[k]+1,k+1==n?'\n':' ');
  Ev z=evalP(I,hb);fprintf(stderr,"points %.4f time %.2f iters %lld valid %d\n",pointsOf(I,z),el(),sa.it,(int)z.ok);
}
