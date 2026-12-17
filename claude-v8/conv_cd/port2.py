#!/usr/bin/env python3
# port2.py HDR OUT [DEF=..] [--avx2] : resolve #ifdef blocks (only names in DEF= list are defined), minify, splice into
# m7g_unshort.cpp in place of hbLS. Example: port2.py hbr.h m7g_hr.cpp DEF=HR_SELR
import re, sys
ROOT = '/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8'
hdr, out = sys.argv[1], sys.argv[2]
avx = '--avx2' in sys.argv
defs = set()
for a in sys.argv[3:]:
    if a.startswith('DEF='): defs |= set(x for x in a[4:].split(',') if x)
st = []; res = []
for ln in open(hdr).read().split('\n'):
    s = ln.strip()
    if s.startswith('#ifdef '): st.append(s.split()[1] in defs); continue
    if s.startswith('#ifndef '): st.append(s.split()[1] not in defs); continue
    if s.startswith('#define '): continue
    if s.startswith('#if '): st.append({'VB == 8': False}[s[4:].strip()]); continue
    if s == '#else': st[-1] = not st[-1]; continue
    if s == '#endif': st.pop(); continue
    if all(st): res.append(ln)
h = '\n'.join(res)
h = re.sub(r'\bVB\b', '4', h)
h = re.sub(r'\bHR_PG\b', '1288490188u', h)
h = re.sub(r'\bHR_PM\b', '1288490188u', h)
h = re.sub(r'//[^\n]*', '', h)
assert '#' not in h and 'getenv' not in h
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
