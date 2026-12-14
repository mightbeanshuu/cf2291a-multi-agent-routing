from pathlib import Path
root=Path(__file__).resolve().parent
s=(root.parent/'codex-915/beam-marginal.h').read_text().replace('static double fbMarginal=0;', 'static double fbSmooth=0;\nstatic double fbMarginal=0;')
marker='const int H1=HK+1;'
insert='''if(useH&&fbSmooth>0){for(int x=0;x<n;x++){float vi=hIF[x],vo=hOF[x];for(int j=HK-1;j>=0;j--){size_t i=(size_t)x*HK+j;if(hIC[i]>=0)vi=(1-fbSmooth)*hIV[i]+fbSmooth*vi;if(hOC[i]>=0)vo=(1-fbSmooth)*hOV[i]+fbSmooth*vo;hIV[i]=vi;hOV[i]=vo;}}}
'''
assert s.count(marker)==1;s=s.replace(marker,insert+marker)
(root/'beam-smooth.h').write_text(s)
d=(root.parent/'codex-915/beam.cpp').read_text().replace('beam-marginal.h','beam-smooth.h').replace('fbMarginal=setting("DB_WEIGHT",0);','fbSmooth=setting("DB_WEIGHT",0);')
(root/'smooth.cpp').write_text(d)
d=(root/'pilot_cycle.py').read_text().replace('c918-cycle','c918-smooth').replace("codex-918/cycle","codex-918/smooth").replace('[0,.5,1,2]','[0,.2,.5,.8]')
(root/'pilot_smooth.py').write_text(d)
