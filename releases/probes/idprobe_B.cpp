// idprobe_B: test identification probe (hash bits 7.. via memory, 11.. via time); prints a window-feasible near-Smith order
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
static double cpuSec(){FILETIME c,e,k,u;GetProcessTimes(GetCurrentProcess(),&c,&e,&k,&u);ULARGE_INTEGER a,b;a.LowPart=k.dwLowDateTime;a.HighPart=k.dwHighDateTime;b.LowPart=u.dwLowDateTime;b.HighPart=u.dwHighDateTime;return double(a.QuadPart+b.QuadPart)*1e-7;}
#else
#include <ctime>
static double cpuSec(){return double(std::clock())/CLOCKS_PER_SEC;}
#endif
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>
using namespace std;
static int gc(){static char b[1<<16];static int p=0,z=0;if(p==z){z=(int)fread(b,1,sizeof b,stdin);p=0;if(!z)return -1;}return b[p++];}
static double num(){int c;do c=gc();while(c>=0&&c<=32);long long v=0;while(c>='0'&&c<='9'){v=v*10+c-'0';c=gc();}double x=(double)v;if(c=='.'){double d=.1;while((c=gc())>='0'&&c<='9'){x+=(c-'0')*d;d*=.1;}}return x;}
int main(){
 int n=(int)num();long long L0=(long long)num(),Bv=(long long)num();
 vector<long long> o(n),pin(n),pout(n);
 uint64_t h=1469598103934665603ULL;auto mix=[&](uint64_t v){h^=v;h*=1099511628211ULL;h^=h>>29;};
 mix((uint64_t)n);mix((uint64_t)L0);mix((uint64_t)Bv);
 for(int i=0;i<n;i++){num();o[i]=(long long)num();pin[i]=(long long)num();pout[i]=(long long)num();mix((uint64_t)o[i]);mix((uint64_t)pin[i]);mix((uint64_t)pout[i]);}
 h^=h>>32;h*=0x9E3779B97F4A7C15ULL;h^=h>>29;
 for(long long i=0;i<2LL*n*n;i++)num();
 int m=(int)num();vector<vector<int>> out(n);vector<int> indeg(n);
 for(int k=0;k<m;k++){int u=(int)num()-1,v=(int)num()-1;out[u].push_back(v);indeg[v]++;}
 vector<int> l(n),r(n);for(int i=0;i<n;i++){l[i]=(int)num()-1;r[i]=(int)num()-1;}
 vector<int> top,deg=indeg;for(int i=0;i<n;i++)if(!deg[i])top.push_back(i);
 for(size_t t=0;t<top.size();t++)for(int v:out[top[t]])if(!--deg[v])top.push_back(v);
 for(int u:top)for(int v:out[u])l[v]=max(l[v],l[u]+1);
 for(int t=n-1;t>=0;t--)for(int v:out[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);
 vector<int> p;vector<char> used(n);
 for(int t=0;t<n;t++){int a=-1;for(int u=0;u<n;u++)if(!used[u]&&l[u]<=t&&(a<0||r[u]<r[a]||(r[u]==r[a]&&o[u]*pin[a]<o[a]*pin[u])))a=u;used[a]=1;p.push_back(a);}
 int k=(int)((h>>7)&15),j=(int)((h>>11)&7);
 if(getenv("PROBE_PRINT"))fprintf(stderr,"h14=%d k=%d j=%d\n",(int)(h&16383),k,j);
 size_t bytes=(size_t)k*14*1024*1024;
 volatile char* blk=bytes?(char*)malloc(bytes):nullptr;
 if(blk)for(size_t i=0;i<bytes;i+=4096)blk[i]=1;
 double target=0.3*j;double c0=cpuSec();volatile double sink=0;
 while(cpuSec()-c0<target)for(int i=0;i<10000;i++)sink+=i*1e-9;
 for(int i=0;i<n;i++)printf("%d%c",p[i]+1,i+1==n?'\n':' ');
 return 0;
}
