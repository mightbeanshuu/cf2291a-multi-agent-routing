#!/usr/bin/env python3
# port.py HDR OUT [--avx2] : strip debug macros from hbv.h, minify, and splice into m7g_unshort.cpp in place of hbLS.
import re, sys
ROOT = '/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8'
hdr, out = sys.argv[1], sys.argv[2]
avx = '--avx2' in sys.argv
h = open(hdr).read()
# resolve preprocessor: HV_BW2=1, KOE=0
lines = h.split('\n'); res = []; stack = []
def active(): return all(stack)
for ln in lines:
    s = ln.strip()
    if s.startswith('#ifndef'): stack.append(False); continue
    if s.startswith('#define'): continue
    if s.startswith('#if '):
        cond = s[4:].strip()
        stack.append({'HV_BW2': True, '!HV_BW2': False}[cond]); continue
    if s == '#else': stack[-1] = not stack[-1]; continue
    if s == '#endif': stack.pop(); continue
    if active(): res.append(ln)
h = '\n'.join(res)
h = h.replace('if (hasE && !KOE)', 'if (hasE)')
h = re.sub(r'\n\s*static const long long HBIT = [^\n]*', '', h)
h = h.replace('if (HBIT ? it >= HBIT : e >= lim) break;', 'if (e >= lim) break;')
h = h.replace('double f = HBIT ? (double)it / HBIT : (e - t0) / max(1e-9, lim - t0);', 'double f = (e - t0) / max(1e-9, lim - t0);')
h = re.sub(r'\n\s*long long nSc = 0;', '', h)
h = re.sub(r'\n\s*nSc \+= [^\n]*', '', h)
h = re.sub(r'\n\s*if \(getenv\("HBSTAT"\)\)[^\n]*', '', h)
assert 'HBIT' not in h and 'nSc' not in h and 'KOE' not in h and '#' not in h, [l for l in h.split('\n') if '#' in l or 'HBIT' in l]
# minify: drop comments, collapse whitespace
h = re.sub(r'//[^\n]*', '', h)
toks = re.findall(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_0-9.]+|<<=|>>=|\+\+|--|->|<<|>>|<=|>=|==|!=|&&|\|\||\+=|-=|\*=|/=|&=|\|=|\^=|::|\S', h)
o = ''
for t in toks:
    if o and (o[-1].isalnum() or o[-1] in '_.') and (t[0].isalnum() or t[0] in '_.'): o += ' '
    elif o and o[-1] in '+-&|<>=/' and t[0] in '+-&|<>=/': o += ' '
    o += t
src = open(ROOT + '/m7/m7g_unshort.cpp').read()
i = src.find('static std::vector<int>hbLS(')
j = src.find('}__attribute__((optimize("O1"))) int main(')
assert i > 0 and j > i
if avx: o = '\n#pragma GCC push_options\n#pragma GCC target("avx2")\n' + o + '\n#pragma GCC pop_options\n'
new = src[:i] + o + src[j + 1:]
open(out, 'w').write(new)
print('hbLS old %d B new %d B; file %d -> %d B' % (j + 1 - i, len(o), len(src), len(new)))
