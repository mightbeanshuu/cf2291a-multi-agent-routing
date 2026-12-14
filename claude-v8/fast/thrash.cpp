#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <chrono>
#include <thread>
// cache thrasher: random 64-bit read-modify-writes over MB megabytes for SEC seconds on T threads
int main(int c,char**v){size_t mb=c>1?atoi(v[1]):256;double sec=c>2?atof(v[2]):30;int T=c>3?atoi(v[3]):1;
auto t0=std::chrono::steady_clock::now();std::vector<std::thread> th;
for(int i=0;i<T;i++)th.emplace_back([=]{size_t n=mb*1024*1024/8;std::vector<uint64_t> a(n,1);uint64_t x=88172645463325252ULL+i,s=0;
for(;;){for(int k=0;k<200000;k++){x^=x<<13;x^=x>>7;x^=x<<17;size_t j=x%n;s+=a[j];a[j]=s;}
if(std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count()>sec)break;}
fprintf(stderr,"%llu\n",(unsigned long long)s&1);});
for(auto&t:th)t.join();}
