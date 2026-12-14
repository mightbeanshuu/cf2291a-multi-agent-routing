#!/usr/bin/env python3
"""rnd.py R : print mk.py specs for exploration round R (seeded).
Each pinned beam test, 50 %: FRESH draw = width 0.86-1.00 of base (continuous); 28 %: cost multiplier, 6 %: list discount .7, 6 %: band 112/128
(kn.py: band 64/80 and discount .4/.5/.8 average -0.05..-0.14 % officially).
50 %: STAGED draw = the banked best setting of that test plus one more width switch (from level L per-mille on, width W' = 0.80-0.99 of the width in force):
the run is identical to the best run up to L, so only its suffix is re-drawn (local sim n70/sim2.py: same yield as fresh draws over 45 runs, 7 of 8 tests improved)."""
import json,sys,random
H='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/harvest'
wb={int(k):v for k,v in json.load(open(H+'/wbase.json')).items()};best={int(k):v for k,v in json.load(open(H+'/best.json')).items()}
R=int(sys.argv[1]);out=[]
for t in sorted(wb):
    rg=random.Random(R*1000+t)
    if t in best and best[t][1][0]>0 and rg.random()<.5:
        c=list(best[t][1]);base=c[:4];sw=[(c[i],c[i+1]) for i in range(4,len(c),2)]
        if len(sw)>=4 or (sw and rg.random()<.5):sw.pop()
        lo=(sw[-1][0]+40) if sw else 150
        if lo>850:sw.pop();lo=(sw[-1][0]+40) if sw else 150
        Wc=sw[-1][1] if sw else base[0]
        sw.append((rg.randrange(lo,871),int(Wc*(0.80+0.19*rg.random()))))
        out.append('%d:'%t+':'.join(str(x) for x in base+[y for s in sw for y in s]));continue
    W=int(wb[t]*(0.86+0.14*rg.random()));lam=hg=hb=0
    u=rg.random()
    if u<.28:lam=rg.choice([110,115,120,125,135,140,150,160])
    elif u<.34:hg=70
    elif u<.40:hb=rg.choice([112,128])
    out.append('%d:%d:%d:%d:%d'%(t,W,lam,hg,hb))
print(' '.join(out))
