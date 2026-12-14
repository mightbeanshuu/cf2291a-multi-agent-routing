from pathlib import Path
root=Path(__file__).resolve().parent
s=(root.parent/'codex-915/beam-marginal.h').read_text().replace('static double fbMarginal=0;', 'static double fbBalance=0;\nstatic double fbMarginal=0;')
needle='PP[np++]=Pr{reg,pi,(short)t};'
replacement='''if(inc&&fbBalance!=0){double hi=xD[(size_t)pi*2]-hV[(size_t)t*H1+aPI[t]];double ho=(xD[(size_t)pi*2+1]-aLO[t]-auction[t])*(n-k-1.)/(n-k);PM[np]+=fbHT*fbBalance*fabs(hi-ho);}'''+needle
assert s.count(needle)==2;s=s.replace(needle,replacement)
(root/'beam-balance.h').write_text(s)
d=(root.parent/'codex-915/beam.cpp').read_text().replace('beam-marginal.h','beam-balance.h').replace('fbMarginal=setting("DB_WEIGHT",0);','fbBalance=setting("DB_WEIGHT",0);')
(root/'balance.cpp').write_text(d)
d=(root/'pilot_cycle.py').read_text().replace('c918-cycle','c918-balance').replace('codex-918/cycle','codex-918/balance').replace('[0,.5,1,2]','[0,-1,-.5,.5,1]')
(root/'pilot_balance.py').write_text(d)
