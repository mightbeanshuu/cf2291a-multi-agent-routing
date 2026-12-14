from pathlib import Path
root=Path(__file__).resolve().parent
base=(root/'baseline.cpp').read_text();a=base.index('struct FBIn{');b=base.index('typedef unsigned long long ull;',a);s=base[a:b]
s=s.replace('static double fbAuction=0;', 'static double fbJoint=0;static int fbPairK=48;\nstatic double fbAuction=0;')
s=s.replace('vector<unsigned char> adjacency((size_t)n*n,1);', 'vector<unsigned char> adjacency((size_t)n*n,1),beforeOK((size_t)n*n,1);')
s=s.replace('bool ok=!((reach[y][x>>6]>>(x&63))&1);', 'bool ok=!((reach[y][x>>6]>>(x&63))&1);beforeOK[(size_t)x*n+y]=ok;')
marker='const bool useAllow=fbAllow&&!fbAllow->empty();'
insert='''struct PairBound{float value;short a,b;};vector<vector<PairBound>> joint(n);vector<float> jointBest(n),jointLoss(n),jointOut(n);
if(fbJoint>0){for(int x=0;x<n;x++){
 for(int i=0;i<HK;i++){int a=hIC[(size_t)x*HK+i];if(a<0)break;for(int j=0;j<HK;j++){int b=hOC[(size_t)x*HK+j];if(b<0)break;if(a==b||!beforeOK[(size_t)a*n+b])continue;
 if(max(lR[x],max(lR[a]+1,lR[b]-1))>min(rR[x],min(rR[a]+1,rR[b]-1)))continue;
 joint[x].push_back(PairBound{hIV[(size_t)x*HK+i]+hOV[(size_t)x*HK+j],(short)a,(short)b});}}
 sort(joint[x].begin(),joint[x].end(),[](auto a,auto b){return a.value>b.value;});if((int)joint[x].size()>fbPairK)joint[x].resize(fbPairK);
}}
'''
assert s.count(marker)==1;s=s.replace(marker,insert+marker)
marker='double Hb=0;const uint8_t*aPI=nullptr;'
insert='''double jointTotal=0;
if(fbJoint>0){fill(jointLoss.begin(),jointLoss.end(),0.f);
 for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
 const auto&pairs=joint[x];int best=-1;float fallback=hIF[x]+hOF[x];
 for(int i=0;i<(int)pairs.size();i++)if(!placed(s,pairs[i].a)&&!placed(s,pairs[i].b)){best=i;break;}
 jointBest[x]=best<0?fallback:pairs[best].value;jointTotal+=jointBest[x];
 if(best>=0){for(int endpoint:{int(pairs[best].a),int(pairs[best].b)}){float second=fallback;for(int i=best+1;i<(int)pairs.size();i++){const auto&p=pairs[i];if(p.a==endpoint||p.b==endpoint||placed(s,p.a)||placed(s,p.b))continue;second=p.value;break;}jointLoss[endpoint]+=pairs[best].value-second;}}
 int idx=nxU(s.pl,hOC.data()+(size_t)x*HK,0);jointOut[x]=idx<HK?hOV[(size_t)x*HK+idx]:hOF[x];
 }}
}
'''
assert s.count(marker)==1;s=s.replace(marker,insert+marker)
marker='props.push_back(Pr{reg,pi,(short)t});'
insert='''if(fbJoint>0){double v=base+(wrow?(double)wrow[t]:-dBe[t])-pIn[t]-invB*((double)reg-pRg[t])+fbHT*(jointTotal-jointBest[t]-jointLoss[t]+jointOut[t]);pm.back()=(1-fbJoint)*pm.back()+fbJoint*v;}
'''
assert s.count(marker)==1;s=s.replace(marker,insert+marker)
(root/'beam-joint.h').write_text('#include <vector>\n#include <algorithm>\n#include <numeric>\n#include <cstdint>\n#include <cmath>\n#include <cstring>\n#include <functional>\n'+s)
d=(root/'beam.cpp').read_text().replace('beam-dynamic.h','beam-joint.h').replace('fbDyn=setting("DB_WEIGHT",0);fbDynPeriod=setting("DB_PERIOD",8);','fbJoint=setting("DB_JOINT",0);fbPairK=setting("DB_PAIRK",48);if(fbJoint>0)fbAuction=0;')
(root/'beam-joint.cpp').write_text(d)
