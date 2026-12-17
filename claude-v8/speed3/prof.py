#!/usr/bin/env python3
# prof.py IN_h.cpp OUT.cpp : add per-phase beam timers (stderr "PROF full gen sel child states props") to a harness build
import sys
s=open(sys.argv[1]).read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a,s.count(a));s=s.replace(a,b)
rep('static int fbW0=0,fbCtl=1;','static double gPf[4];static long long gPs,gPp;static inline double pNow(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}static int fbW0=0,fbCtl=1;')
rep('for(int k=0;k<n;k++){if(timeUp())','for(int k=0;k<n;k++){double pT0=pNow();gPs+=cur.size();if(timeUp())')
rep('static decltype(&fbGen<0>) gTab','double pT1=pNow();gPf[0]+=pT1-pT0;static decltype(&fbGen<0>) gTab')
rep('}const size_t P=np;totalProps+=P;','}const size_t P=np;totalProps+=P;gPp+=P;double pT2=pNow();gPf[1]+=pT2-pT1;')
rep('for(size_t ui=0;ui<uniq.size();ui++){','double pT3=pNow();gPf[2]+=pT3-pT2;for(size_t ui=0;ui<uniq.size();ui++){')
rep('if(nxt.empty())return{};cur.swap(nxt);','if(nxt.empty())return{};cur.swap(nxt);gPf[3]+=pNow()-pT3;')
rep('fprintf(stderr,"FBT %.4f\\n",fbSecUsed);','fprintf(stderr,"FBT %.4f\\n",fbSecUsed);fprintf(stderr,"PROF %.3f %.3f %.3f %.3f %lld %lld\\n",gPf[0],gPf[1],gPf[2],gPf[3],gPs,gPp);')
open(sys.argv[2],'w').write(s)
