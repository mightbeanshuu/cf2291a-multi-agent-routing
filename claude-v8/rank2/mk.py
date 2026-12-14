#!/usr/bin/env python3
# mk.py OUT.cpp feature1 feature2 ...   builds variant from champ_fmt.cpp
import sys
D='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/rank2/'
s=open(D+'champ_fmt.cpp').read()
feats=sys.argv[2:]
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,('NOTFOUND',a[:80],s.count(a))
    s=s.replace(a,b)
import patches
for f in feats:
    s=getattr(patches,f)(s,rep)
open(sys.argv[1],'w').write(s)
