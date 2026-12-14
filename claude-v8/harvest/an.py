#!/usr/bin/env python3
"""an.py : per-test table of all clean pinned samples (results.txt + log/*.json): n, mean, sd, max, and which knob the best used."""
import json,os,statistics as st,collections
H=os.path.dirname(os.path.abspath(__file__));D=collections.defaultdict(list)
for ln in open(H+'/results.txt'):
    f=ln.split();name=f[0]
    if name.startswith('T'):continue
    cfg=json.load(open(H+'/log/%s.json'%name))['cfg']
    for x in f[3:]:
        g=x.split(':');t=g[0];pts=float(g[1]);ms=int(g[2]);mb=int(g[3]) if len(g)>3 else 0
        if t not in cfg or cfg[t][0]==0 or ms>=4590 or mb>=105:continue
        if name in('h0','h1','h2','h3') and int(t) not in(6,19):
            wb=json.load(open(H+'/wbase.json'))[t]
            if ms<2600 and cfg[t][0]>0.8*wb and t not in('8',):pass
        D[int(t)].append((pts,cfg[t],name))
tot=0
for t in sorted(D):
    v=[p for p,_,_ in D[t]];b=max(D[t]);kn='W' if not any(b[1][1:4]) else ('lam%d'%b[1][1] if b[1][1] else ('hg%d'%b[1][2] if b[1][2] else 'hb%d'%b[1][3]))
    tot+=max(v)-st.mean(v)
    print('%2d n=%2d mean %.4f sd %.4f max %.4f (+%.3f over mean) best %s %s'%(t,len(v),st.mean(v),st.pstdev(v),max(v),max(v)-st.mean(v),b[2],kn))
print('sum(max-mean) = %.3f'%tot)
