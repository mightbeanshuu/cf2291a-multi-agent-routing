#include "common.h"
int main(int argc,char**argv){FILE*f=fopen(argv[1],"r");Inst I=readInst(f);double kr=atof(argv[2]);int n=I.n,N=n+1;
 for(int band:{10,20,30,50,75,100,150,450}){vector<double>c((size_t)N*N,0);
  for(int a=0;a<N;a++)for(int b=0;b<N;b++){double v;if(a==b)v=-1e6;else if(a==n||b==n)v=0;else if(abs(I.rk[a]-I.rk[b])>band)v=-1e6;else v=I.s(a,b)-kr*I.rr(a,b);c[(size_t)a*N+b]=-v;}
  auto as=hungarianMin(c,N);double val=0;for(int a=0;a<N;a++)val-=c[(size_t)a*N+as[a]];
  vector<int>col(N,-1);int cyc=0;for(int s=0;s<N;s++)if(col[s]<0){int x=s;while(col[x]<0){col[x]=cyc;x=as[x];}cyc++;}
  printf("band %d value/link %.2f cycles %d\n",band,val/(n-1),cyc);}
}
