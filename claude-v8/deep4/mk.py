#!/usr/bin/env python3
# mk.py OUT.cpp PATCH... : apply named patches (deep4/patches.py) to deep4/src/dfin.cpp (copy of deep1 dfin)
import sys,importlib.util,os
D=os.path.dirname(os.path.abspath(__file__))
spec=importlib.util.spec_from_file_location('patches',D+'/patches.py');P=importlib.util.module_from_spec(spec);spec.loader.exec_module(P)
s=open(D+'/src/dfin.cpp').read()
for name in sys.argv[2:]:
    for pt in getattr(P,name):
        old,new=pt[0],pt[1];c=s.count(old)
        if (c!=1 and len(pt)==2) or c==0: sys.exit(f'patch {name}: anchor count {c}: {old[:60]!r}')
        s=s.replace(old,new)
open(sys.argv[1],'w').write(s)
