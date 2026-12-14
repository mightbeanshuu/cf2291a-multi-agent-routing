from pathlib import Path
r=Path(__file__).resolve().parent
s=(r.parent/'codex-915/beam-marginal.h').read_text().replace('static double fbMarginal=0;', 'static double fbCurve=0;\nstatic double fbMarginal=0;')
assert 'double val;' in s;s=s.replace('double val;','double val,gain;')
needle='PP[np++]=Pr{reg,pi,(short)t};'
assert s.count(needle)==2
s=s.replace(needle,'if(fbCurve>0){double gp=s.gain+(last>=0?I.S[(size_t)sm[last]*n+sm[t]]:0);double dx=alpha*(gp-Gest*k/(n-1));PM[np]-=.5*fbCurve*dx*dx;}'+needle)
needle='c.cost+=q.reg;'
s=s.replace(needle,needle+'if(c.last>=0)c.gain+=I.S[(size_t)sm[c.last]*n+sm[t]];')
(r/'beam-curvature.h').write_text(s)
d=(r.parent/'codex-915/beam.cpp').read_text().replace('beam-marginal.h','beam-curvature.h').replace('fbMarginal=setting("DB_WEIGHT",0);','fbCurve=setting("DB_WEIGHT",0);')
(r/'curvature.cpp').write_text(d)
d=(r/'pilot_cycle.py').read_text().replace('c918-cycle','c918-curvature').replace('codex-918/cycle','codex-918/curvature').replace('[0,.5,1,2]','[0,.5,1,2]')
(r/'pilot_curvature.py').write_text(d)
