#!/usr/bin/env python3
"""kn.py : pooled knob effects over all clean official pinned samples (per-test mean removed, in % of the test mean)."""
import json,os,statistics as st,collections
H=os.path.dirname(os.path.abspath(__file__));D=collections.defaultdict(list)
wb0={"1":8165,"2":6046,"3":5650,"4":7606,"5":7740,"8":11934,"9":7749,"10":3738,"11":12000,"12":8686,"14":6975,"15":5003,"17":6868,"18":6874,"21":9181,"22":8164,"23":3887,"25":6949}
for ln in open(H+'/results.txt'):
    f=ln.split();name=f[0]
    if name.startswith('T'):continue
    cfg=json.load(open(H+'/log/%s.json'%name))['cfg']
    for x in f[3:]:
        g=x.split(':');t=g[0];pts=float(g[1]);ms=int(g[2]);mb=int(g[3]) if len(g)>3 else 0
        if t not in cfg or cfg[t][0]<=0 or ms>=4590 or mb>=105:continue
        if t=='10' and pts<36:continue
        D[t].append((pts,cfg[t]))
K=collections.defaultdict(list)
for t,v in D.items():
    mu=st.mean(p for p,_ in v)
    for p,c in v:
        z=100*(p-mu)/mu
        kn='W' if not any(c[1:4]) else ('lam%d'%c[1] if c[1] else ('hg%d'%c[2] if c[2] else 'hb%d'%c[3]))
        K[kn].append(z);K[kn[:2]+'*'].append(z)
        r=c[0]/wb0[t];K['width %.2f-%.2f'%(int(r*20)/20,int(r*20)/20+.05)].append(z)
for k in sorted(K):
    v=K[k];print('%-16s n=%3d mean %+.4f %% se %.4f max %+.3f'%(k,len(v),st.mean(v),st.pstdev(v)/max(1,len(v))**.5,max(v)))
