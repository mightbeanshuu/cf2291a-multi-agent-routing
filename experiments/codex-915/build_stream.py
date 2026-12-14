from pathlib import Path
root=Path(__file__).resolve().parent
base=(root.parent/'codex-914/baseline.cpp').read_text()
a=base.index('struct FBIn{');b=base.index('typedef unsigned long long ull;',a)
s=base[a:b]
s=s.replace('static double fbAuction=0;', 'static double fbStream=8;\nstatic double fbAuction=0;')
s=s.replace('size_t np=0;','size_t np=0;double pruneThreshold=-1e300;vector<int> pruneIndex;\nconst int pruneCap=max(128,(int)(fbStream*W2e));size_t nextPrune=pruneCap;')
needle='const St&s=cur[pi];'
insert='''if(fbStream>0&&np>nextPrune){pruneIndex.resize(np);iota(pruneIndex.begin(),pruneIndex.end(),0);
nth_element(pruneIndex.begin(),pruneIndex.begin()+W2e,pruneIndex.end(),[&](int a,int b){return pm[a]>pm[b];});pruneThreshold=pm[pruneIndex[W2e]];
size_t nk=0;for(size_t j=0;j<np;j++)if(pm[j]>=pruneThreshold){props[nk]=props[j];pm[nk++]=pm[j];}np=nk;nextPrune=max((size_t)pruneCap,2*np);}
'''
# unique parent main loop marker
marker='for(int pi=0;pi<(int)cur.size();pi++){\n'+needle
assert s.count(marker)==1;s=s.replace(marker,'for(int pi=0;pi<(int)cur.size();pi++){\n'+insert+needle)
needle='PP[np++]=Pr{reg,pi,(short)t};'
assert s.count(needle)==2;s=s.replace(needle,'if(PM[np]>=pruneThreshold)'+needle)
(root/'beam-stream.h').write_text('#include <vector>\n#include <algorithm>\n#include <numeric>\n#include <cstdint>\n#include <cmath>\n#include <cstring>\n#include <functional>\n#define FBKMIN 8\n'+s)
d=(root.parent/'codex-912/beam.cpp').read_text().replace('beam-dynamic.h','beam-stream.h').replace('fbDyn=setting("DB_WEIGHT",0);fbDynPeriod=setting("DB_PERIOD",8);','fbStream=setting("DB_STREAM",8);fbAuction=setting("DB_AUCTION",1);fbHT=setting("DB_HT",.5);')
(root/'stream.cpp').write_text(d)
full=base[:a]+s+base[b:]
(root/'stream-full.cpp').write_text(full)
