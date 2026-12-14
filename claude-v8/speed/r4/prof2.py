# prof2.py IN OUT : build sub-section timers (cntvct ticks, 24 MHz) on top of prof.py output
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('static double PT[8];','static double PT[8];static unsigned long long QT[8];static inline unsigned long long tk(){return clock_gettime_nsec_np(CLOCK_UPTIME_RAW);}')
rep('for(int id:uniq){const Pr&q=props[id];nxt.push_back(cur[q.parent]);','for(int id:uniq){unsigned long long zq0=tk();const Pr&q=props[id];nxt.push_back(cur[q.parent]);')
rep('if(k+1<n){int d=computeD(c,k+1);','unsigned long long zq1=tk();QT[0]+=zq1-zq0;if(k+1<n){int d=computeD(c,k+1);')
rep('const int idx=(int)nxt.size()-1;hp[','unsigned long long zq2=tk();QT[1]+=zq2-zq1;const int idx=(int)nxt.size()-1;hp[')
rep('fbUpd(X,c.pl,t,b,lo,d,o);}','unsigned long long zq3=tk();QT[2]+=zq3-zq2;fbUpd(X,c.pl,t,b,lo,d,o);QT[3]+=tk()-zq3;}')
rep('build %.3f\\n",','build %.3f | stcopy %.3f computeD %.3f memcpy %.3f updAux %.3f\\n",')
rep('PT[4],PT[5]);','PT[4],PT[5],QT[0]/1e9,QT[1]/1e9,QT[2]/1e9,QT[3]/1e9);')
open(sys.argv[2],'w').write(s)
