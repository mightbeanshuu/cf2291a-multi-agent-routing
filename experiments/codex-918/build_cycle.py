from pathlib import Path
root=Path(__file__).resolve().parent
s=(root.parent/'codex-915/beam-marginal.h').read_text().replace('static double fbMarginal=0;', 'static double fbCycle=0;\nstatic double fbMarginal=0;')
s=s.replace('vector<float> lossIn(n),maxIn(n);','vector<float> lossIn(n),maxIn(n),cyLoss(n);vector<int> cyVisit(n),cyStack;cyStack.reserve(n);')
marker='int w=s.minRank>>6;if(w>=WD)continue;'
insert='''double cycleTotal=0;
if(fbCycle>0&&inc){fill(cyLoss.begin(),cyLoss.end(),0.f);fill(cyVisit.begin(),cyVisit.end(),0);int epoch=0;
const uint8_t*q1=aPI+n;
for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){int start=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;if(cyVisit[start])continue;++epoch;cyStack.clear();int x=start;
while(x>=0&&!cyVisit[x]){cyVisit[x]=epoch;cyStack.push_back(x);int j=q1[x];x=j<HK?hOC[(size_t)x*HK+j]:-1;}
if(x>=0&&cyVisit[x]==epoch){float loss=1e20f;int z=x;
do{int j=q1[z];const short*oc=hOC.data()+(size_t)z*HK;const float*ov=hOV.data()+(size_t)z*HK;int j2=nxU(s.pl,oc,j+1);loss=min(loss,ov[j]-(j2<HK?ov[j2]:hOF[z]));z=oc[j];}while(z!=x);
cycleTotal+=loss;z=x;do{cyLoss[z]=loss;z=hOC[(size_t)z*HK+q1[z]];}while(z!=x);
}
for(int z:cyStack)cyVisit[z]=-1;
}}}
'''
assert s.count(marker)==1;s=s.replace(marker,insert+marker)
s=s.replace('PP[np++]=Pr{reg,pi,(short)t};','if(fbCycle>0)PM[np]-=fbHT*fbCycle*(cycleTotal-cyLoss[t]);PP[np++]=Pr{reg,pi,(short)t};')
(root/'beam-cycle.h').write_text(s)
d=(root.parent/'codex-915/beam.cpp').read_text().replace('beam-marginal.h','beam-cycle.h').replace('fbMarginal=setting("DB_WEIGHT",0);','fbCycle=setting("DB_WEIGHT",0);')
(root/'cycle.cpp').write_text(d)
