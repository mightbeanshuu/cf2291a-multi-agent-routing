#!/usr/bin/env python3
"""short2.py IN.cpp OUT.cpp : extra macro shortening on top of m7/short.py (whole-word tokens outside strings and preprocessor lines)."""
import re,sys
s=open(sys.argv[1]).read().split('\n')
words=['uint32_t','backward','false','short','unconstrained','positions','found','minRank','proposalIndex','proposals','pneighbors','while','first','sparseGain','parent','prefixO','unsigned','neighbors','mask','prefixP','limit','__int128','true','resize','gStar','remember','state','nodeHash','bucket','tableSize','number','length','pathFam','exchangeRange','crossed','destination','assign','__builtin_prefetch','order','size','data','else']
names=['Y'+c for c in 'abcdefghijklmnopqrstuvwxyz']+['Z'+c for c in 'abcdefghijklmnopqrstuvwxyz']
txt='\n'.join(s)
for nm in names:assert not re.search(r'\b'+nm+r'\b',txt),nm
mp=dict(zip(words,names))
tok=re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])\'|\b(?:'+'|'.join(map(re.escape,words))+r')\b')
last=max(i for i,l in enumerate(s) if re.match(r'#define X[a-z] ',l))
out=s[:last+1]+['#define %s %s'%(mp[w],w) for w in words]
for l in s[last+1:]:
    if l.lstrip().startswith('#'):out.append(l);continue
    out.append(tok.sub(lambda m:m.group(0) if m.group(0)[0] in '"\'' else mp[m.group(0)],l))
open(sys.argv[2],'w').write('\n'.join(out));print(sys.argv[2],len('\n'.join(out).encode()),'bytes')
