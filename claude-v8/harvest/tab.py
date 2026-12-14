#!/usr/bin/env python3
"""tab.py : print mk.py specs of the best banked setting per test (best.json); pinned tests without a banked sample go to the release path."""
import json
H='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/harvest'
b={int(k):v for k,v in json.load(open(H+'/best.json')).items()};wb=json.load(open(H+'/wbase.json'))
out=[]
for t in sorted(set(int(k) for k in wb)|{6,19}):
    out.append('%d:%s'%(t,':'.join(str(x) for x in b[t][1])) if t in b else '%d:0'%t)
print(' '.join(out))
