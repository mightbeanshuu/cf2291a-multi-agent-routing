from pathlib import Path
import sys
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[1]
s=(ROOT/'claude-v8/why/tailbeam.cpp').read_text()
s=s.replace('#include <bits/stdc++.h>','''#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <numeric>
#include <vector>
#include <functional>''')
a=s.index('struct St{');s=s[:a]+(HERE/('linear_augment.h' if '--linear' in sys.argv else 'sparse_augment.h')).read_text()+'\n'+s[a:]
a=' // precedence among tail agents, windows'
assert s.count(a)==1;s=s.replace(a,'''const int sparseK=getenv("TB_K")?atoi(getenv("TB_K")):24;
apEdges.resize(MM);apFallback.assign(MM,0.);
for(int i=0;i<MM;i++){
 vector<pair<double,int>> choices;for(int j=0;j<MM;j++)if(cost[(size_t)i*MM+j]<0)choices.emplace_back(cost[(size_t)i*MM+j],j);
 sort(choices.begin(),choices.end());if((int)choices.size()>sparseK)choices.resize(sparseK);
 for(int j=0;j<MM;j++)cost[(size_t)i*MM+j]=apFallback[i];
 for(auto [co,j]:choices){cost[(size_t)i*MM+j]=co;apEdges[i].emplace_back(j,co);}
}
'''+a)
s=s.replace('augment(u,v,RM,CM,i);','sparseAugment(u,v,RM,CM,i);').replace('C+=augment(su.data(),sv.data(),sRM.data(),sCM.data(),r1);','C+=sparseAugment(su.data(),sv.data(),sRM.data(),sCM.data(),r1);')
(HERE/('linear_assignment.cpp' if '--linear' in sys.argv else 'sparse_assignment.cpp')).write_text(s)
