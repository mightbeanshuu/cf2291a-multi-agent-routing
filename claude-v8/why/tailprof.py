# tailprof.py INST order... : link-value profile by position; tail/head deficit in % of score vs the mid-level (positions 20%..75%)
import sys, os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from lib import *
I=Inst(sys.argv[1]); n=I.n
res=[]
for f in sys.argv[2:]:
    p=np.array(rd(f)); G=I.S[p[:-1],p[1:]].sum(); lam=0.002*(I.Q+G); w=I.S[p[:-1],p[1:]]-lam*I.R[p[:-1],p[1:]]
    mid=w[int(.2*n):int(.75*n)].mean()
    cuts=[(0,.05),(.05,.1),(.1,.2),(.2,.75),(.75,.8),(.8,.9),(.9,.95),(.95,1)]
    row=[w[int(a*n):max(int(a*n)+1,int(b*(n-1)))].mean() for a,b in cuts]
    td=(mid-w[int(.8*n):]).sum()/(I.Q+G)*100; hd=(mid-w[:int(.1*n)]).sum()/(I.Q+G)*100
    res.append(row+[td,hd,I.stats(p)['pts']])
r=np.array(res); m=r.mean(axis=0)
print('%s n=%d orders=%d pts %.3f | W/link by position: 0-5%% %.1f  5-10%% %.1f  10-20%% %.1f  [20-75%% %.1f]  75-80%% %.1f  80-90%% %.1f  90-95%% %.1f  95-100%% %.1f | tail(last 20%%) deficit %.2f%% of score (sd %.2f), head(first 10%%) deficit %.2f%%'%(sys.argv[1].split('/')[-1],n,len(res),m[10],m[0],m[1],m[2],m[3],m[4],m[5],m[6],m[7],m[8],r[:,8].std(),m[9]))
if len(res)>5: print('   corr(final pts, tail deficit) = %.2f'%np.corrcoef(r[:,10],r[:,8])[0,1])
