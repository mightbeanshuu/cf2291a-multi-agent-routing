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
static int fbPeriod=0,fbBranches=4,fbLineageStart=8;
'''+s
s=s.replace('int hist;short last', 'int hist,lineage;short last')
s=s.replace('for(int k=0;k<n;k++){\nif(timeUp())', '''
auto groupSelect=[&](const std::vector<int>*input,int P,int cap){
 int ng=0;for(auto&s:cur)ng=std::max(ng,s.lineage+1);
 std::vector<int> counts(ng),keep((size_t)ng*cap,-1),res;res.reserve(ng*cap);
 auto add=[&](int id){int g=cur[props[id]>>9].lineage,*v=keep.data()+(size_t)g*cap,c=counts[g];
  if(c==cap&&pm[id]<=pm[v[c-1]])return;
  int j=std::min(c,cap-1);for(;j>0&&pm[id]>pm[v[j-1]];j--)v[j]=v[j-1];v[j]=id;counts[g]=std::min(cap,c+1);
 };
 if(input)for(int id:*input)add(id);else for(int id=0;id<P;id++)add(id);
 for(int g=0;g<ng;g++)for(int j=0;j<counts[g];j++)res.push_back(keep[(size_t)g*cap+j]);return res;
};
for(int k=0;k<n;k++){
const bool lineage=fbPeriod>1&&k>=fbLineageStart&&k+20<n;
const bool reset=lineage&&(k-fbLineageStart)%fbPeriod==0;
const bool quota=lineage&&!reset;
if(timeUp())''')
s=s.replace('if((int)P<=W2e){', 'if(quota)sel=groupSelect(nullptr,(int)P,2*fbBranches);\nelse if((int)P<=W2e){')
a='if((int)uniq.size()>We){nth_element(uniq.begin(),uniq.begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(We);}'
b='''if(quota)uniq=groupSelect(&uniq,0,fbBranches);
const int selectedWidth=reset?std::max(1,We/fbBranches):We;
if((int)uniq.size()>selectedWidth){nth_element(uniq.begin(),uniq.begin()+selectedWidth,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(selectedWidth);}'''
assert s.count(a)==1;s=s.replace(a,b)
s=s.replace('St&c=nxt.back();const int t=q.t;', 'St&c=nxt.back();if(reset)c.lineage=(int)ui;const int t=q.t;')
(H/'lineage.h').write_text(s)
d=(R/'experiments/codex-923/collision-cache.cpp').read_text().replace('collision-cache.h','lineage.h')
d=d.replace('fbCollision=setting("DB_WEIGHT",0);fbCollisionStart=setting("DB_START",0);','fbPeriod=setting("DB_PERIOD",0);fbBranches=setting("DB_BRANCHES",4);fbLineageStart=setting("DB_START",8);')
d=d.replace('),0,1,.9*100*(n-1),', '),0,setting("DB_LAM",1.3),.9*100*(n-1),')
(H/'lineage.cpp').write_text(d)
