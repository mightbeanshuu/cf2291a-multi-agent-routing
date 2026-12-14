from pathlib import Path
root=Path(__file__).resolve().parent
base=(root.parent/'codex-914/baseline.cpp').read_text();a=base.index('struct FBIn{');b=base.index('typedef unsigned long long ull;',a);s=base[a:b]
s=s.replace('static double fbAuction=0;', 'static double fbCarry=0;\nstatic double fbAuction=0;')
s=s.replace('fill(auction.begin(),auction.end(),0.f);int samples=', 'for(auto&v:auction)v*=fbCarry;int samples=')
(root/'beam-carry.h').write_text('#include <vector>\n#include <algorithm>\n#include <numeric>\n#include <cstdint>\n#include <cmath>\n#include <cstring>\n#include <functional>\n#define FBKMIN 8\n'+s)
d=(root.parent/'codex-912/beam.cpp').read_text().replace('beam-dynamic.h','beam-carry.h').replace('fbDyn=setting("DB_WEIGHT",0);fbDynPeriod=setting("DB_PERIOD",8);','fbCarry=setting("DB_CARRY",0);fbAuction=setting("DB_AUCTION",1);fbHT=setting("DB_HT",.5);')
(root/'carry.cpp').write_text(d)
(root/'carry-full.cpp').write_text(base[:a]+s+base[b:])
p=(root/'pilot.py').read_text().replace('c915-marginal','c915-carry').replace("folder=ROOT/'results/c915-carry';rows=[]", "folder=ROOT/'results/c915-carry';folder.mkdir(exist_ok=True);rows=[]").replace("['0','0.5','1','2']","['0','.25','.5','.75']").replace("experiments/codex-915/beam'","experiments/codex-915/carry'").replace("DB_WEIGHT=weight","DB_CARRY=weight")
(root/'pilot_carry.py').write_text(p)
