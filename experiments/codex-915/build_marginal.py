from pathlib import Path
root=Path(__file__).resolve().parent
base=(root.parent/'codex-914/baseline.cpp').read_text()
a=base.index('struct FBIn{');b=base.index('typedef unsigned long long ull;',a)
s=base[a:b]
s=s.replace('static double fbAuction=0;', 'static double fbMarginal=0;\nstatic double fbAuction=0;')
# Cache summed and maximum losses of the incoming bound, for each removed source.
needle='double Hb=0;const uint8_t*aPI=nullptr;const float*aLO=nullptr;'
new=needle+'\nvector<float> lossIn, maxIn;'
# Allocate once, outside parent loop.
s=s.replace('size_t np=0;', 'vector<float> lossIn(n),maxIn(n);\nsize_t np=0;')
needle='int w=s.minRank>>6;if(w>=WD)continue;'
insert='''if(fbMarginal>0&&inc){fill(lossIn.begin(),lossIn.end(),0.f);fill(maxIn.begin(),maxIn.end(),0.f);
for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;const int j=aPI[x];if(j>=HK)continue;
const short*ic=hIC.data()+(size_t)x*HK;int j2=nxU(s.pl,ic,j+1);float gap=hV[(size_t)x*H1+j]-hV[(size_t)x*H1+j2];lossIn[ic[j]]+=gap;maxIn[ic[j]]=max(maxIn[ic[j]],gap);}}}
'''
assert s.count(needle)==1;s=s.replace(needle,insert+needle)
needle='PP[np++]=Pr{reg,pi,(short)t};'
assert s.count(needle)==2
s=s.replace(needle,'if(fbMarginal>0)PM[np]-=fbHT*fbMarginal*(lossIn[t]-maxIn[t]);'+needle)
(root/'beam-marginal.h').write_text('#include <vector>\n#include <algorithm>\n#include <numeric>\n#include <cstdint>\n#include <cmath>\n#include <cstring>\n#include <functional>\n#define FBKMIN 8\n'+s)
d=(root.parent/'codex-912/beam.cpp').read_text().replace('beam-dynamic.h','beam-marginal.h').replace('fbDyn=setting("DB_WEIGHT",0);fbDynPeriod=setting("DB_PERIOD",8);','fbMarginal=setting("DB_WEIGHT",0);fbAuction=setting("DB_AUCTION",1);fbHT=setting("DB_HT",.5);')
(root/'beam.cpp').write_text(d)
