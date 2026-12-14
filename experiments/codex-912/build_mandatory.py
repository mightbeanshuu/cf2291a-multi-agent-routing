from pathlib import Path
r=Path(__file__).resolve().parent
s=(r/'baseline.cpp').read_text();a=s.index('struct FBIn{');b=s.index('typedef unsigned long long ull;',a)
s=s[a:b].replace('static bool fbMandatory=false;','static bool fbMandatory=false;static double fbMandatoryW=1;static bool fbWinReach=false;')
mark='for(int z=0;z<n;z++)for(int x=0;x<n;x++)'
assert s.count(mark)==1
s=s.replace(mark,'if(fbWinReach)for(int x=0;x<n;x++)for(int y=0;y<n;y++)if(rR[x]<lR[y])reach[x][y>>6]|=1ULL<<(y&63);\n'+mark)
s=s.replace('pRg[t]+=(double)(oR[t]*pR[u]-pR[t]*oR[u]);','pRg[t]+=fbMandatoryW*(double)(oR[t]*pR[u]-pR[t]*oR[u]);')
(r/'beam-mandatory.h').write_text('#include <vector>\n#include <algorithm>\n#include <numeric>\n#include <cstdint>\n#include <cmath>\n#include <cstring>\n#include <functional>\n'+s)
driver=(r/'beam.cpp').read_text().replace('beam-dynamic.h','beam-mandatory.h').replace('fbDyn=setting("DB_WEIGHT",0);fbDynPeriod=setting("DB_PERIOD",8);','fbMandatory=setting("DB_MAND",0)>0;fbMandatoryW=setting("DB_MAND",0);fbWinReach=setting("DB_WIN",0)>0;')
(r/'beam-mandatory.cpp').write_text(driver)
