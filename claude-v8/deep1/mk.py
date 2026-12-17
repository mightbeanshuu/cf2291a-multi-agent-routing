#!/usr/bin/env python3
# mk.py OUT.cpp PATCH... : apply named patches (from patches.py) to the b3/v8k.cpp base
import sys,importlib.util
spec=importlib.util.spec_from_file_location('patches','/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/deep1/patches.py');P=importlib.util.module_from_spec(spec);spec.loader.exec_module(P)
s=open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/speed/b3/v8k.cpp').read()
for name in sys.argv[2:]:
    for old,new in getattr(P,name):
        c=s.count(old)
        if c!=1: sys.exit(f'patch {name}: anchor count {c}: {old[:60]!r}')
        s=s.replace(old,new)
open(sys.argv[1],'w').write(s)
