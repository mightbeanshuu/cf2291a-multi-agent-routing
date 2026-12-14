from pathlib import Path
root=Path(__file__).resolve().parent
base=(root.parent/'codex-914/baseline.cpp').read_text()
a=base.index('struct FBIn{');b=base.index('typedef unsigned long long ull;',a);s=base[a:b]
s=s.replace('static double fbAuction=0;', 'static long long poolStates=0,poolUnique=0;static int fbPool=1;\nstatic double fbAuction=0;')
s=s.replace('int hist;short last,minRank,dcrit,U;', 'int hist,aux;short last,minRank,dcrit,U;')
s=s.replace('vector<HE> ht(HT,HE{0,-1,0});','vector<HE> ht(HT,HE{0,-1,0}),auxht(HT,HE{0,-1,0});')
s=s.replace('for(size_t i=0;i<cur.size();i++)fullAux(cur[i],xB.data()+i*AB,xF.data()+i*n,xD.data()+i*2,k>0);', 'vector<char> refreshed(W,0);for(const auto&st:cur){const int i=st.aux;if(refreshed[i])continue;refreshed[i]=1;fullAux(st,xB.data()+(size_t)i*AB,xF.data()+(size_t)i*n,xD.data()+(size_t)i*2,k>0);}')
s=s.replace('xB.data()+(size_t)pi*AB','xB.data()+(size_t)s.aux*AB').replace('xF.data()+(size_t)pi*n','xF.data()+(size_t)s.aux*n').replace('xD[(size_t)pi*2]','xD[(size_t)s.aux*2]').replace('xD[(size_t)pi*2+1]','xD[(size_t)s.aux*2+1]')
s=s.replace('nxt.clear();\nif(fbSelA)', 'nxt.clear();int auxCount=0;\nif(fbSelA)')
s=s.replace('if(inc&&k+1<n){const bool o=', '''poolStates++;
if(inc&&k+1<n){size_t ah=(c.h*0x9E3779B97F4A7C15ULL)>>(64-hb);while(auxht[ah].stamp==k&&auxht[ah].key!=c.h)ah=(ah+1)&(HT-1);
if(fbPool&&auxht[ah].stamp==k){c.aux=auxht[ah].val;continue;}c.aux=auxCount++;poolUnique++;auxht[ah]=HE{c.h,k,c.aux};const int ai=c.aux,pa=cur[q.parent].aux;const bool o=''')
s=s.replace('yB.data()+(size_t)idx*AB','yB.data()+(size_t)ai*AB').replace('yF.data()+(size_t)idx*n','yF.data()+(size_t)ai*n').replace('yD.data()+(size_t)idx*2','yD.data()+(size_t)ai*2')
s=s.replace('xB.data()+(size_t)q.parent*AB','xB.data()+(size_t)pa*AB').replace('xF.data()+(size_t)q.parent*n','xF.data()+(size_t)pa*n').replace('xD[(size_t)q.parent*2]','xD[(size_t)pa*2]').replace('xD[(size_t)q.parent*2+1]','xD[(size_t)pa*2+1]')
(root/'beam-pool.h').write_text('#include <vector>\n#include <algorithm>\n#include <numeric>\n#include <cstdint>\n#include <cmath>\n#include <cstring>\n#include <functional>\n#define FBKMIN 8\n'+s)
d=(root.parent/'codex-912/beam.cpp').read_text().replace('beam-dynamic.h','beam-pool.h').replace('fbDyn=setting("DB_WEIGHT",0);fbDynPeriod=setting("DB_PERIOD",8);','fbPool=setting("DB_POOL",1);fbAuction=setting("DB_AUCTION",1);fbHT=setting("DB_HT",.5);')
d=d.replace('fprintf(stderr,"{\\"seconds\\":%.6f}\\n",double(clock()-start)/CLOCKS_PER_SEC);', 'fprintf(stderr,"{\\"seconds\\":%.6f,\\"states\\":%lld,\\"unique\\":%lld}\\n",double(clock()-start)/CLOCKS_PER_SEC,poolStates,poolUnique);')
(root/'pool.cpp').write_text(d)
(root/'pool-full.cpp').write_text(base[:a]+s+base[b:])
