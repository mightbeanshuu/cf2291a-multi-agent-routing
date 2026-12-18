#!/usr/bin/env python3
"""mk.py: build icb.cpp = champion m7g_hr.cpp (hr1) + band beam (band.h) after the champion's run.
Env knobs at runtime: ICB_F (fraction of time for champion; 1 or unset = off), ICB_D (band), ICB_NP (big passes), ICB_W (max width)."""
import os
D=os.path.dirname(os.path.abspath(__file__))
src=open(D+'/../conv_cd/m7g_hr.cpp').read()
band=open(D+'/band.h').read()
def rep(a,b):
    global src
    assert src.count(a)==1,a
    src=src.replace(a,b)
rep('__attribute__((optimize("O1"))) int main(){',band+'\n__attribute__((optimize("O1"))) int main(){')
rep('wall*limit/wallCap','wall/1.4')
rep('if(n<1||n>500)return 1;','if(n<1||n>500)return 1;const double limitFull=limit;const double icbF=getenv("ICB_F")?atof(getenv("ICB_F")):1.0;const bool icbOn=icbF<1&&n>40;if(icbOn)limit*=icbF;')
rep('elapsed,limit-.02,','elapsed,limitFull-.02,')
rep('k++)cout<<best[k]+1','k++)(void)0;if(icbOn&&Kq3&&valid){const int icbD=getenv("ICB_D")?atoi(getenv("ICB_D")):8,icbNP=getenv("ICB_NP")?atoi(getenv("ICB_NP")):1,icbW=getenv("ICB_W")?atoi(getenv("ICB_W")):20000;'
    'vector<int>nb=icbRun(n,L,B,Q,o,pin,pout,S,R,in,l,r,best,icbD,icbNP,icbW,elapsed,limitFull-.03);'
    'if((int)nb.size()==n){Eval z=eval(nb);vector<int>ps(n,-1);bool ok=z.c<=B;for(int k=0;k<n;k++)ps[nb[k]]=k;for(int u=0;u<n&&ok;u++){ok&=ps[u]>=0&&l[u]<=ps[u]&&ps[u]<=r[u];for(int v:out[u])ok&=ps[u]<ps[v];}'
    'if(ok&&score(z)>score(bestE)){best=nb;bestE=z;}}'
    'fprintf(stderr,"ICB s0 %.9f s1 %.9f imp %d passes %d W %d tband %.3f\\n",icbStat.s0,icbStat.s1,icbStat.improved,icbStat.passes,icbStat.W,icbStat.tBand);}'
    'for(int k=0;k<n;k++)cout<<best[k]+1')
open(D+'/icb.cpp','w').write(src)
print('wrote icb.cpp',len(src))
