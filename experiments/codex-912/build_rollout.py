from pathlib import Path
root=Path(__file__).resolve().parent
base=(root/'baseline.cpp').read_text();a=base.index('struct FBIn{');b=base.index('typedef unsigned long long ull;',a)
s=base[a:b]
s=s.replace('static double fbAuction=0;', 'static double fbRoll=0;static std::vector<int> fbReference;\nstatic double fbAuction=0;')
marker='for(int k=0;k<n;k++){\nif(timeUp())'
insert='''vector<int> referenceRank,refPrev(n),refNext(n);vector<long long> refBeforeO(n),refBeforeP(n);
if(fbRoll>0&&(int)fbReference.size()==n)for(int u:fbReference)referenceRank.push_back(rk[u]);
const double roll=referenceRank.empty()?0:fbRoll;
auto linkValue=[&](int x,int y)->double{return x<0||y<0?0.:(double)Wt[(size_t)x*n+y];};
'''
assert s.count(marker)==1;s=s.replace(marker,insert+marker)
marker='double Hb=0;const uint8_t*aPI=nullptr;'
insert='''double rolloutBase=0;int refFirst=-1;
if(roll>0){long long so=0,sp=0,referenceInput=0,smithInput=0;double edgeValue=0;int prev=last;
 for(int x:referenceRank)if(!placed(s,x)){if(refFirst<0)refFirst=x;refBeforeO[x]=so;refBeforeP[x]=sp;referenceInput+=pR[x]*so;so+=oR[x];sp+=pR[x];refPrev[x]=prev;if(prev>=0&&prev!=last)refNext[prev]=x;edgeValue+=linkValue(prev,x);prev=x;}
 if(prev!=last)refNext[prev]=-1;
 so=0;for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;smithInput+=pR[x]*so;so+=oR[x];}}
 rolloutBase=s.val+edgeValue-(double)(s.cost+referenceInput-smithInput)/(double)I.B;
}
'''
assert s.count(marker)==1;s=s.replace(marker,insert+marker)
marker='props.push_back(Pr{reg,pi,(short)t});'
insert='''if(roll>0){double value=rolloutBase;if(t!=refFirst){int before=refPrev[t],after=refNext[t];value+=linkValue(before,after)+linkValue(last,t)+linkValue(t,refFirst)-linkValue(before,t)-linkValue(t,after)-linkValue(last,refFirst);value-=(double)(oR[t]*refBeforeP[t]-pR[t]*refBeforeO[t])/(double)I.B;}pm.back()=(1-roll)*pm.back()+roll*value;}
'''
assert s.count(marker)==1;s=s.replace(marker,insert+marker)
header='#include <vector>\n#include <algorithm>\n#include <numeric>\n#include <cstdint>\n#include <cmath>\n#include <cstring>\n#include <functional>\n'+s
(root/'beam-rollout.h').write_text(header)
d=(root/'beam-reference.cpp').read_text().replace('beam-dynamic.h','beam-rollout.h')
d=d.replace('fbDyn=setting("DB_WEIGHT",0);fbDynPeriod=setting("DB_PERIOD",8);','fbRoll=setting("REF_ROLL",0);')
d=d.replace('fclose(f);vector<char>done(n,0);','fclose(f);fbReference=ref;vector<char>done(n,0);')
(root/'beam-rollout.cpp').write_text(d)
