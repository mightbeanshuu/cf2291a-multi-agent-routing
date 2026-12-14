// tiny SIGPROF PC sampler: writes hex PCs (main image, minus slide) or dylib symbol names to $PCPROF at exit
#include <signal.h>
#include <sys/time.h>
#include <sys/ucontext.h>
#include <mach-o/dyld.h>
#include <dlfcn.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
static unsigned long long pcbuf[1<<20];static volatile int pcn=0;
static void pch(int,siginfo_t*,void*uc){ucontext_t*u=(ucontext_t*)uc;if(pcn<(1<<20))pcbuf[pcn++]=u->uc_mcontext->__ss.__pc;}
static void pcdump(){const char*f=getenv("PCPROF");if(!f)return;FILE*o=fopen(f,"w");unsigned long long sl=_dyld_get_image_vmaddr_slide(0);const char*me=_dyld_get_image_name(0);
for(int i=0;i<pcn;i++){Dl_info d;if(dladdr((void*)pcbuf[i],&d)&&d.dli_fname&&strcmp(d.dli_fname,me)!=0)fprintf(o,"LIB:%s\n",d.dli_sname?d.dli_sname:"?");else fprintf(o,"%llx\n",pcbuf[i]-sl);}fclose(o);}
struct PCInit{PCInit(){if(!getenv("PCPROF"))return;struct sigaction sa{};sa.sa_sigaction=pch;sa.sa_flags=SA_SIGINFO|SA_RESTART;sigaction(SIGPROF,&sa,nullptr);itimerval t{{0,100},{0,100}};setitimer(ITIMER_PROF,&t,nullptr);atexit(pcdump);}} pcinit;
