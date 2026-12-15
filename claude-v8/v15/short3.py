#!/usr/bin/env python3
"""short3.py IN.cpp OUT.cpp : third macro-shortening pass for v15 (after m7/short.py + harvest/short2.py).
Whole-word tokens outside strings/char literals and preprocessor lines become 2-letter macros V?/U? (checked unused).
Pays for the speed2 patches (+1.5 KB) so a full bank table still fits under 65435 B."""
import re,sys
s=open(sys.argv[1]).read().split('\n')
words=['int','cur','max','min','__builtin_ctzll','pin','len','predecessorBits','end','fbGen','count','bestE','refresh','initialState',
       'fbAuction','candidate','processCpuSeconds','auction','successorBits','starts','finishReserve','crossingSlack','value','merit',
       'fastLegal','delta','bidSecond','timeout','fbClock','proposalKey','score','nodes','accepted','spIid']
names=['V'+c for c in 'abcdefghijklmnopqrstuvwxyz']+['U'+c for c in 'abcdefghijklmnopqrstuvwxyz']
txt='\n'.join(s)
for nm in names[:len(words)]:assert not re.search(r'\b'+nm+r'\b',txt),nm
mp=dict(zip(words,names))
tok=re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])\'|\b(?:'+'|'.join(map(re.escape,words))+r')\b')
last=max(i for i,l in enumerate(s) if re.match(r'#define [XYZ][a-z] ',l))
out=s[:last+1]+['#define %s %s'%(mp[w],w) for w in words]
for l in s[last+1:]:
    if l.lstrip().startswith('#'):out.append(l);continue
    out.append(tok.sub(lambda m:m.group(0) if m.group(0)[0] in '"\'' else mp[m.group(0)],l))
open(sys.argv[2],'w').write('\n'.join(out));print(sys.argv[2],len('\n'.join(out).encode()),'bytes')
