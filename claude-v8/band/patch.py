#!/usr/bin/env python3
# band/patch.py IN OUT PATCHNAME...  construct/patch.py patches adapted to hr1 (m7g_hr.cpp) + band-selection patches.
import sys, importlib.util
spec = importlib.util.spec_from_file_location('cp', '/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/construct/patch.py')
# construct/patch.py runs on import with sys.argv; load its source and exec only the definitions
src0 = open(spec.origin).read().split("for nm in names:")[0]
ns = {'sys': sys, '__name__': 'cp'}
saved = sys.argv; sys.argv = [saved[0], saved[1], '/dev/null']
exec(compile(src0, 'cpatch', 'exec'), ns)
sys.argv = saved
rep = ns['rep']; P = dict(ns['P'])
src = open(sys.argv[1]).read()
names = sys.argv[3:]
FB = 'template<class TU>static std::vector<int>fastBeam'
if 'static int gTN=1;' not in src:
    src = rep(src, FB, 'static int gTN=1;' + FB)
exec(open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/band/bandp.py').read())
for nm in names:
    src = P[nm](src)
src = src.replace('.minRank', '.Kq4')
open(sys.argv[2], 'w').write(src)
