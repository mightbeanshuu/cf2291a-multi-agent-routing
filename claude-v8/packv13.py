#!/usr/bin/env python3
"""packv13.py NAME "COMMENT" DEF=VAL ... -> releases/NAME/submission.cpp
= v12d.cpp with fb.h inlined and the given #defines on top; comments and indentation stripped (Codeforces limit: 65535 chars)."""
import sys, os, re

name, comment = sys.argv[1], sys.argv[2]
defs = [d.split('=', 1) for d in sys.argv[3:]]
here = os.path.dirname(os.path.abspath(__file__))
src = open(os.path.join(here, 'v12d.cpp')).read()
fb = open(os.path.join(here, 'fb.h')).read()
assert src.count('#include "fb.h"') == 1
if 'fbPotentials(' not in src:  # helper only used by the stand-alone beam tool
    a = fb.index('// potentials from a reference order')
    b = fb.index('static double fbHR')
    fb = fb[:a] + fb[b:]
# the release only uses the hard lookahead (fbHR = 0): drop the general soft pass
a = fb.index('   else if(useH){double HIn=0,HOut=0,LIn=0;')
e = '    Hb=fbHT*(hwi*(HIn-LIn)+hwo*HOut);}\n'
b = fb.index(e, a) + len(e)
fb = fb[:a] + fb[b:]
def _strip_dbg(mo):
    return re.sub(r'(?m)^\s*if\(getenv\("ROUTE_DEBUG"\)\)fprintf\(stderr,.*\);\s*\n', '', mo.group(0))
src = re.sub(r'#ifdef PSTAT\n.*?#endif\n', _strip_dbg, src, flags=re.S)  # probe block: drop its debug prints to save bytes
fb = re.sub(r'#ifdef FBX\n.*?#endif\n', '', fb, flags=re.S)  # experimental beam code is not part of the release
body = src.replace('#include "fb.h"', fb)


def strip(line):
    out = []
    i = 0
    q = None
    while i < len(line):
        c = line[i]
        if q:
            out.append(c)
            if c == '\\' and i + 1 < len(line):
                out.append(line[i + 1])
                i += 1
            elif c == q:
                q = None
        elif c in '"\'':
            q = c
            out.append(c)
        elif c == '/' and line[i + 1:i + 2] == '/':
            break
        else:
            out.append(c)
        i += 1
    return ''.join(out).strip()


lines = [strip(l) for l in body.split('\n')]
lines = [l for l in lines if l]
body2 = '\n'.join(lines)
# release: environment overrides of numeric settings are dropped (the default expression stays)
body2 = re.sub(r'getenv\("(\w+)"\)\?ato[fi]\(getenv\("\1"\)\):', '', body2)
lines = [body2]
out = '// %s: %s\n' % (name, comment) + ''.join('#define %s %s\n' % (k, v) for k, v in defs) + '\n'.join(lines) + '\n'
_ls = out.split('\n'); _keep = []
for _l in _ls:  # whole-line debug prints after a finished statement are dropped
    if re.match(r'^\s*if\(getenv\("ROUTE_DEBUG"\)\)fprintf\(stderr,.*\);\s*$', _l) and _keep and _keep[-1].rstrip().endswith((';', '}')):
        continue
    _keep.append(_l)
out = '\n'.join(_keep)
os.makedirs('releases/' + name, exist_ok=True)
open('releases/%s/submission.cpp' % name, 'w').write(out)
print('releases/%s/submission.cpp' % name, len(out))
assert len(out) <= 65535, 'too long for Codeforces'
