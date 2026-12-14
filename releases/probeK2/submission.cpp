// probeK2: judge micro-benchmark probe (no output, 0 pts). KERN 1 = float ALU chains, 2 = random gathers over 160 MB, 3 = sequential copy 160 MB
#define KERN 2
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <vector>
#include <chrono>
int main(int argc,char**){volatile float seed=1.0f+0.0001f*argc;
#if KERN==1
  float a[8];for(int k=0;k<8;k++)a[k]=seed+0.0001f*k;
  for(long it=0;it<350000000L;it++){for(int k=0;k<8;k++)a[k]=a[k]*seed*0.99999f+0.00001f;}
  float s=0;for(int k=0;k<8;k++)s+=a[k];if(s==12345.f)printf("x");
#elif KERN==2
  const size_t N=40u*1000*1000; std::vector<float> v(N); for(size_t i=0;i<N;i++)v[i]=(float)(i&1023);
  uint64_t x=88172645463325252ULL; float s=0;
  for(long it=0;it<150000000L;it++){x^=x<<13;x^=x>>7;x^=x<<17; s+=v[x%N];}
  if(s==12345.f)printf("x");
#else
  const size_t N=20u*1000*1000; std::vector<double> a(N,1.0),b(N,2.0);
  double s=0; for(int r=0;r<110;r++){for(size_t i=0;i<N;i++)b[i]=a[i]*1.0000001+b[i]*0.5; s+=b[r];}
  if(s==12345.)printf("x");
#endif
  return 0;}
