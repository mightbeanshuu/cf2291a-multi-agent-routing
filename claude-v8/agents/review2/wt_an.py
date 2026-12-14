import json,sys,collections
by=collections.defaultdict(dict)
for fn in sys.argv[1:]:
    for l in open(fn):
        r=json.loads(l); by[r['inst']][(r['tag'],r['W'])]=r['scores']
tags=sorted({k[0] for d in by.values() for k in d}); Ws=sorted({k[1] for d in by.values() for k in d})
for tag in tags:
    print('tag',tag)
    for W in Ws:
        rows=[d[(tag,W)] for d in by.values() if (tag,W) in d]
        if not rows: continue
        nr=len(rows[0]); s=[sum(r[i] for r in rows) for i in range(nr)]
        print('  W=%5d'%W,' '.join('cfg%d=%.3f'%(i,s[i]) for i in range(nr)),'max=%.3f'%sum(max(r) for r in rows),'n=%d'%len(rows))
