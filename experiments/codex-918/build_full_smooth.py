from pathlib import Path
r=Path(__file__).resolve().parent
s=(r/'current-baseline.cpp').read_text()
needle='const int H1=HK+1;'
assert s.count(needle)==1
insert='''const double smooth=getenv("ROUTE_SMOOTH")?atof(getenv("ROUTE_SMOOTH")):.2;
if(useH&&smooth>0){for(int x=0;x<n;x++){float vi=hIF[x],vo=hOF[x];for(int j=HK-1;j>=0;j--){size_t i=(size_t)x*HK+j;if(hIC[i]>=0)vi=(1-smooth)*hIV[i]+smooth*vi;if(hOC[i]>=0)vo=(1-smooth)*hOV[i]+smooth*vo;hIV[i]=vi;hOV[i]=vo;}}}
'''
(r/'smooth-full.cpp').write_text(s.replace(needle,insert+needle))
