#!/usr/bin/env python3
"""cfix.py IN OUT: compile-time fix (17 Dec). fastBeam was instantiated 4x (one per timer lambda type) -> one shared lambda tuF reading tuEnd;
<windows.h> replaced by two extern "C" prototypes. Mingw GCC compile 33 s -> 18 s (VM, loaded). Behaviour identical."""
import re,sys
s=open(sys.argv[1]).read()
m=re.search(r'auto elapsed=\[&\]\(\)\{[^}]*\};',s); s=s[:m.end()]+'double tuEnd=0;auto tuF=[&](){return elapsed()>tuEnd;};'+s[m.end():]
k=0
for v in ['fbEnd','fbHard']:
    s,c=re.subn(r'fastBeam\(([^;]*?),\[&\]\(\)\{return elapsed\(\)>'+v+r';\}\)',lambda mm,v=v:'(tuEnd='+v+',fastBeam('+mm.group(1)+',tuF))',s);k+=c
assert k==4,k
a=s.find('#define NOMINMAX\n#define WIN32_LEAN_AND_MEAN\n#include <windows.h>\nstatic double processCpuSeconds(){');b=s.find('}\n#else',a)+1;assert a>0
s=s[:a]+'extern "C" int GetProcessTimes(void*,unsigned long long*,unsigned long long*,unsigned long long*,unsigned long long*);extern "C" void*GetCurrentProcess();\nstatic double processCpuSeconds(){unsigned long long c,e,k,u;if(!GetProcessTimes(GetCurrentProcess(),&c,&e,&k,&u))return 0;return double(k+u)*1e-7;}'+s[b:]
open(sys.argv[2],'w').write(s);print('ok',k)
