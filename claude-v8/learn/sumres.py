#!/usr/bin/env python3
# sumres.py RES... : mean/se/wins + recipe split (A = wf .75 recipes, B = wf .50 spread recipes)
import sys,statistics as st
A={'t03','t09','t22','t16','w03','w09','w22','w16'}
for r in sys.argv[1:]:
    G={};al=[]
    for ln in open(r):
        p=ln.split();t=p[0][:3] if p[0][0]!='h' else p[0][1:4];d=100*(float(p[3])/float(p[2])-1);al.append(d);G.setdefault('A' if t in A else 'B',[]).append(d)
    print('%-24s N %2d mean %+.4f se %.4f wins %d/%d | '%(r,len(al),st.mean(al),st.stdev(al)/len(al)**.5,sum(x>0 for x in al),sum(x!=0 for x in al))+' '.join('%s n%d %+.3f se %.3f'%(k,len(v),st.mean(v),st.stdev(v)/len(v)**.5) for k,v in sorted(G.items())))
