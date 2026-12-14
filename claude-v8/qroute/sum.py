#!/usr/bin/env python3
# sum.py [TAG...] : per-tag family mean delta %, se, n from res.txt
import sys,math,collections
fam=lambda t:'sparse' if t in('t10','t23') or t[0]=='s' else {'t01':'dense','t14':'dense','t05':'prec','t18':'prec','t03':'win','t17':'win'}.get(t,'other')
d=collections.defaultdict(list)
for l in open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/qroute/res.txt'):
    x=l.split()
    if len(sys.argv)>1 and x[0] not in sys.argv[1:]:continue
    d[(x[0],fam(x[1]))].append(float(x[5]))
for k in sorted(d):
    v=d[k];m=sum(v)/len(v);se=math.sqrt(sum((y-m)**2 for y in v)/(len(v)-1)/len(v)) if len(v)>1 else 0
    print('%-12s %-7s n=%2d mean %+.3f %% se %.3f  min %+.3f max %+.3f'%(k[0],k[1],len(v),m,se,min(v),max(v)))
