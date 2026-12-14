from pathlib import Path
H=Path(__file__).resolve().parent;R=H.parents[1]
s=(R/'claude-v8/compact/c5.cpp').read_text();s=s[s.index('struct FBIn{'):s.index('typedef unsigned long long ull;')]
s='''#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <functional>
#include <numeric>
#include <vector>
static bool fbExactFinish=true;
'''+s
s=s.replace('double val;int hist;', 'double val,gain;int hist;')
a='if(c.last>=0)c.val+=Wt[(size_t)c.last*n+t];'
b='if(c.last>=0){c.val+=Wt[(size_t)c.last*n+t];c.gain+=I.S[(size_t)sm[c.last]*n+sm[t]];}'
assert s.count(a)==1;s=s.replace(a,b)
a='double v=cur[i].val-(double)cur[i].cost/(double)I.B;'
b=a+'if(fbExactFinish)v+=log(std::max(1e-100,I.Q+cur[i].gain))-alpha*cur[i].gain;'
assert s.count(a)==1;s=s.replace(a,b)
(H/'exact-finish.h').write_text(s)
d=(H/'lineage.cpp').read_text().replace('lineage.h','exact-finish.h')
d=d.replace('fbPeriod=setting("DB_PERIOD",0);fbBranches=setting("DB_BRANCHES",4);fbLineageStart=setting("DB_START",8);','fbExactFinish=setting("DB_FINAL",1);')
d=d.replace('.9*100*(n-1)', 'setting("DB_GF",.9)*100*(n-1)')
(H/'exact-finish.cpp').write_text(d)
