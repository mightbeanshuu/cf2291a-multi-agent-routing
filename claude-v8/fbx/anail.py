# anail.py RESFILE : interleaved runs; paired differences vs base per seed (all tests / dense t* / other)
import sys, collections, math
R=collections.defaultdict(dict)
for line in open(sys.argv[1]):
    p=line.split('|'); h=p[0].split(); t=p[1].split(); R[h[0]][h[2]]={t[i]:float(t[i+1]) for i in range(0,len(t),2)}
seeds=sorted(R['base'],key=lambda s:int(s[1:])); keys=sorted(R['base'][seeds[0]])
grp={'all':keys,'dense':[k for k in keys if k.startswith('t') and len(k)==4],'other':[k for k in keys if not (k.startswith('t') and len(k)==4)]}
print("seeds",seeds,"base sums",["%.3f"%sum(R['base'][s].values()) for s in seeds])
for c in R:
    if c=='base': continue
    out=[c]
    for g,ks in grp.items():
        if not ks: continue
        d=[sum(R[c][s][k]-R['base'][s][k] for k in ks) for s in seeds if s in R[c]]; m=sum(d)/len(d); sd=math.sqrt(sum((x-m)**2 for x in d)/(len(d)-1)); se=sd/math.sqrt(len(d))
        out.append("%s %+.3f (se %.3f, t %+.1f)"%(g,m,se,m/se if se>0 else 0))
    print("  ".join(out), "| per-seed all:", " ".join("%+.2f"%sum(R[c][s][k]-R['base'][s][k] for k in keys) for s in seeds if s in R[c]))
