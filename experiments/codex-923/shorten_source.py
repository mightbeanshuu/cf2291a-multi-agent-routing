from pathlib import Path
import sys,re,string,json
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[1]
sys.path.insert(0,str(ROOT/'claude-v8/speed/r4'))
from minify import minify
from macro2 import compress
names='''positions pneighbors proposalIndex proposals minRank sparseGain neighbors prefixO prefixP remember predecessorBits maximum exchangeRange processCpuSeconds destination nodeHash tableSize initialState successorBits finishReserve crossingSlack proposalKey pathFam fbAuction backward unconstrained parent bestE gStar gLast crossed candidate refresh auction fastLegal bidSecond starts choice timeout merit delta spIid nodes accepted increments costPressure rounds revDirty proposal fbCollision nearEnd fbClock fbAuctionIterations props power collisionBeam restricted prefixHash invQuality gStrongRow epochStart costSpread anchor slack selectedHash penalty maxBlock maskPred fastBeam trials ordFam offset fbSoft change adjacency BeamState epochLength crossedBits'''.split()
source=HERE/(sys.argv[1] if len(sys.argv)>1 else 'full-packedall.pre.cpp')
s=source.read_text();used=set(re.findall(r'\b[A-Za-z_]\w*\b',s));choices=(a+b for a in string.ascii_lowercase for b in string.ascii_uppercase)
mapping={}
for name in names:
    if name not in used:continue
    replacement=next(x for x in choices if x not in used);used.add(replacement);mapping[name]=replacement
parts=re.split(r'("(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\')',s)
pattern=re.compile(r'\b(?:'+ '|'.join(map(re.escape,mapping))+r')\b')
for i in range(0,len(parts),2):parts[i]=pattern.sub(lambda m:mapping[m[0]],parts[i])
short=compress(minify(''.join(parts)));target=HERE/(source.name.replace('.pre.cpp','-short.cpp'))
target.write_text(short);target.with_suffix('.names.json').write_text(json.dumps(mapping,indent=2))
print(target.name,len(short.encode()),flush=True)
assert len(short.encode())<=65536
