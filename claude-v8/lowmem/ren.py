#!/usr/bin/env python3
# ren.py IN.cpp OUT.cpp : behaviour-neutral size cut. Renames long local identifiers (main() / beam locals) to unused 3-char names
# in the part short.py shortens (lines 104+). Refuses names used as members (after . -> ::) and any new name already present.
import re,sys
src=open(sys.argv[1]).read().split('\n'); head,body=src[:103],'\n'.join(src[103:])
R=('unconstrained proposalIndex proposals pneighbors sparseGain neighbors prefixO prefixP remember nodeHash exchangeRange predecessorBits '
   'tableSize destination initialState successorBits finishReserve crossingSlack proposalKey pathFam candidate costPressure bidSecond fastLegal '
   'revDirty prefixHash invQuality epochStart costSpread selectedHash maxBlock BeamState increments starts timeout accepted crossed bucket '
   'restricted epochLength constructionScore deadline extrasHash horizon chosenObj feasibleRest startRng weights unif beamLam').split()
strs=re.compile(r'"(?:\\.|[^"\\])*"')
plain=strs.sub('""',body)
alltok=set(re.findall(r'\b[A-Za-z_]\w*\b','\n'.join(head)+plain))
new={};k=0
def nm(i):
    a='abcdefghijklmnopqrstuvwxyz';return 'Z'+a[i//26]+a[i%26]
saved=0
for o in R:
    if re.search(r'(\.|->|::)\s*'+o+r'\b',plain): print('skip member',o);continue
    if not re.search(r'\b'+o+r'\b',plain): print('absent',o);continue
    while nm(k) in alltok: k+=1
    new[o]=nm(k);k+=1
pat=re.compile(r'"(?:\\.|[^"\\])*"|\b(?:'+'|'.join(map(re.escape,new))+r')\b')
out=pat.sub(lambda m:m.group(0) if m.group(0)[0]=='"' else new[m.group(0)],body)
open(sys.argv[2],'w').write('\n'.join(head)+'\n'+out)
print(len(new),'renamed; bytes',len(body)-len(out),'saved')
