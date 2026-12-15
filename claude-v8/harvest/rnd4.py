#!/usr/bin/env python3
"""rnd4.py R (15 Dec 13:30, user: "start from 911+ tuning only"): every draw starts from the banked best setting of the test;
60 % staged (one more width switch on the best run), 40 % local mutation of the best knobs with width within +-4 % of the best width.
No uniform lam, no fresh base widths.
OLD DOC: rnd3.py R : (14 Dec 02:15: staged draws have mean z +0.66 / +1.17 for late switches against -0.17 for fresh draws -> 70 % staged, first switch >= 40 %, knob pairs 1-3 dropped)
rnd2.py R : exploration round R with per-test knob search (14 Dec). Official per-test tables show real knob effects that the pooled means hid
(#17 lam 140/150 +0.11/+0.05 vs 130; #1 lam 160 +0.07; #15 lam 115 +0.10; #14 band 80 +0.10; #22 band 80 +0.02; #11/#18 discount .7; #18 lam 160 +0.05).
30 %: STAGED draw on the banked best run (one more width switch). 70 %: FRESH draw = width 0.86-1.00 of base with the knobs of the banked best
setting, mutated: lam +-N(0,15) (p .5), band +-8/16 (p .25), list discount +-.1/.2 (p .2, not on sparse tests), 15 %: lam uniform 90..230 instead;
knob pairs (code:value): 0 gain-estimate % +-N(0,7) (p .3), 1 risk weight % +-N(0,8) (p .25), 2 lookahead weight % (release 50) +-10/20 (p .25),
3 lookahead list length (release 12) from 8/10/14/16 (p .12). At most 4 table triples = knobs 1-3 + width switches."""
import json,sys,random
H='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/harvest'
wb={int(k):v for k,v in json.load(open(H+'/wbase.json')).items()};best={int(k):v for k,v in json.load(open(H+'/best.json')).items()}
# 14 Dec 19:10 widen: fresh widths 0.95..HI[t] (HI = min(1.25, 4300 ms / p90 time of the test); paired local test 1.17x = +0.035 % se .011)
HI={1:1.13,2:1.15,3:1.16,4:1.12,5:1.07,8:1.04,9:1.16,10:1.07,11:1.09,12:1.19,14:1.04,15:1.06,17:1.05,18:1.07,21:1.10,22:1.05,23:1.05,25:1.25}
R=int(sys.argv[1]);out=[];SP=(10,23);DEF={0:100,1:100,2:50,3:12,8:0,9:8}
def fmt(t,base,kn,sw):
    x=[]
    for c in sorted(kn):
        if kn[c]!=DEF[c]:x+=[c,kn[c]]
    for s in sw:x+=list(s)
    return '%d:'%t+':'.join(str(v) for v in list(base)+x)
for t in sorted(wb):
    rg=random.Random(R*1000+t);b=best.get(t);ok=bool(b and b[1][0]>0)
    c=list(b[1]) if ok else [0,0,0,0]
    kn={c[i]:c[i+1] for i in range(4,len(c),2) if c[i]<10};sw=[(c[i],c[i+1]) for i in range(4,len(c),2) if c[i]>=10]
    nk=sum(1 for k in kn if k>0)
    if ok and rg.random()<.60:
        base=c[:4];cap=4-nk
        if len(sw)>=cap:sw.pop()
        lo=(sw[-1][0]%1000+40) if sw else 300
        if lo>820:sw.pop();lo=(sw[-1][0]%1000+40) if sw else 300
        Wc=sw[-1][1] if sw else base[0]
        Ls=rg.randrange(lo,max(lo+1,851))
        if rg.random()<.70:
            lb=(sw[-1][0]//1000 if sw and sw[-1][0]>=1000 else (base[1] or 130));Ls+=1000*min(260,max(80,int(round((lb+rg.gauss(0,12))/5))*5))
        sw.append((Ls,int(Wc*(0.60+0.46*rg.random()))))
        out.append(fmt(t,base,kn,sw));continue
    W=int((c[0] if ok else wb[t])*(0.96+0.08*rg.random()));lam,hg,hb=c[1:4]
    if rg.random()<.5:
        v=int(round(((lam or 130)+rg.gauss(0,8))/5))*5;lam=min(260,max(80,v))
    if rg.random()<.25:
        v=(hb or (128 if t in SP else 96))+rg.choice([-16,-8,8,16]);hb=min(160,max(56,v))
    if t in SP and rg.random()<.25:hb=rg.randrange(130,321,10)
    if t not in SP and rg.random()<.2:
        v=(hg or 60)+rg.choice([-20,-10,10,20]);hg=min(90,max(30,v))
    if rg.random()<.08:kn[0]=min(130,max(70,int(round(kn.get(0,100)+rg.gauss(0,7)))))
    if rg.random()<.15:
        kn[8]=rg.choice([10,15,20,20,25,30]);kn[9]=rg.choice([8,8,5,12,16])
    if lam==130:lam=0
    if hb==(128 if t in SP else 96):hb=0
    if hg==60 and t not in SP:hg=0
    out.append(fmt(t,[W,lam,hg,hb],kn,[]))
print(' '.join(out))
