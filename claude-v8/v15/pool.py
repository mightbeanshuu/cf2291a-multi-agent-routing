#!/usr/bin/env python3
"""pool.py TAG[,TAG..] : pool ab_raw.txt rows of the given A/B tags; mean % (B vs A) per family, se over (copy,seed) pairs,
se over copies (copy means), peak RSS per arm."""
import sys,statistics as st,math,collections
tags=set(sys.argv[1].split(','));R={}
for l in open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/v15/ab_raw.txt'):
    t,fam,i,s,arm,p,rss,sec=l.split()
    if t in tags:R.setdefault((fam,i,t,s),{})[arm]=(float(p),float(rss),float(sec))
F=collections.defaultdict(list);C=collections.defaultdict(lambda:collections.defaultdict(list));M=collections.defaultdict(lambda:[0,0]);bad=[]
for (fam,i,t,s),r in R.items():
    if len(r)<2:continue
    if r['A'][0]<=0 or r['B'][0]<=0:bad.append((fam,i,t,s));continue
    d=100*(r['B'][0]/r['A'][0]-1);F[fam].append(d);C[fam][i].append(d)
    M[fam][0]=max(M[fam][0],r['A'][1]);M[fam][1]=max(M[fam][1],r['B'][1])
allv=[]
print('family      pairs  mean%%    se(pairs) se(copies) | peak RSS A / B MB')
for fam in F:
    v=F[fam];allv+=v;cm=[st.mean(x) for x in C[fam].values()]
    sec=st.stdev(cm)/math.sqrt(len(cm)) if len(cm)>1 else float('nan')
    print('%-10s %5d  %+.3f   %.3f     %.3f      | %.0f / %.0f'%(fam,len(v),st.mean(v),st.stdev(v)/math.sqrt(len(v)),sec,*M[fam]))
print('%-10s %5d  %+.3f   %.3f'%('ALL',len(allv),st.mean(allv),st.stdev(allv)/math.sqrt(len(allv))))
if bad:print('INVALID',bad)
