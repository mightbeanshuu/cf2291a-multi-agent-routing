#!/usr/bin/env python3
"""an.py TAG [BASE=hr1]: per variant mean paired % gain vs base over copies (per copy seed-mean, then mean over copies), se over copies; acceptance."""
import sys,collections,statistics as st
tag=sys.argv[1];base=sys.argv[2] if len(sys.argv)>2 else 'hr1'
L=collections.defaultdict(dict);A=collections.defaultdict(list)
for l in open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/icb/kt.csv'):
    t,v,c,s,p,s0,s1=l.strip().split(',')
    if t!=tag:continue
    L[(v,c)][int(s)]=float(p)
    if s0:A[v].append(float(s1)-float(s0))
cs=sorted({c for v,c in L});vs=sorted({v for v,c in L if v!=base})
for v in vs:
    per=[]
    for c in cs:
        d=[100*(L[(v,c)][s]-L[(base,c)][s])/L[(base,c)][s] for s in L[(v,c)] if s in L[(base,c)]]
        if d:per.append((c,st.mean(d)))
    m=st.mean(x for _,x in per);se=st.stdev([x for _,x in per])/len(per)**.5 if len(per)>1 else 0
    acc=A[v];na=sum(1 for x in acc if x>1e-12)
    print('%-8s gain %+.3f%% se %.3f | acc %d/%d mean dlog %.5f | %s'%(v,m,se,na,len(acc),st.mean(acc) if acc else 0,' '.join('%s %+.3f'%(c,x) for c,x in per)))
