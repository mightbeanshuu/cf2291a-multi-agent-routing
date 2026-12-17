#!/usr/bin/env python3
"""ann.py R : annealer rows for the clustered tests #6 (9M iterations) and #19 (12M). 50 %: fresh seed R. 50 %: STAGED = banked best seed (and its
earlier reseeds) plus one reseed point: pair 4:P 5:V (reseed at P per-mille of the iterations with variant V), second level 6:P2 7:V2."""
import json,sys,random
H='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/harvest'
best={int(k):v for k,v in json.load(open(H+'/best.json')).items()};R=int(sys.argv[1]);out=[]
for t,it in ((6,-9),(19,-12)):
    rg=random.Random(R*977+t);b=best.get(t)
    if b and rg.random()<.5:
        c=list(b[1]);kn={c[i]:c[i+1] for i in range(4,len(c),2)}
        if 4 in kn and (6 in kn or rg.random()<.4):   # re-roll the deepest level or add a second one
            if 6 in kn:
                if rg.random()<.5:kn[6]=rg.randrange(kn[4]+40,941);
                kn[7]=R
            else:kn[6]=rg.randrange(kn[4]+40,941);kn[7]=R
        elif 4 in kn:kn[4]=rg.randrange(350,901);kn[5]=R
        else:kn[4]=rg.randrange(350,901);kn[5]=R
        out.append('%d:%d:%d:%d:0:'%(t,it,c[1],c[2])+':'.join('%d:%d'%(k,kn[k]) for k in sorted(kn)))
    else:out.append('%d:%d:%d:%d:0'%(t,it,1 if rg.random()<.7 else 0,R))
print(' '.join(out))
