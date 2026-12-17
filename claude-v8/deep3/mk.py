#!/usr/bin/env python3
# mk.py OUT.cpp PATCH... : apply named patches (from patches.py) to basin/big.cpp (release beam with BIGSEC/BIGW caps)
import sys,importlib.util
D='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/'
spec=importlib.util.spec_from_file_location('patches',D+'deep3/patches.py');P=importlib.util.module_from_spec(spec);spec.loader.exec_module(P)
s=open(D+'basin/big.cpp').read()
for name in sys.argv[2:]:
    for old,new in getattr(P,name):
        c=s.count(old)
        if c!=1: sys.exit(f'patch {name}: anchor count {c}: {old[:60]!r}')
        s=s.replace(old,new)
open(sys.argv[1],'w').write(s)
