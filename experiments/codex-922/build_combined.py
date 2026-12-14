from pathlib import Path
HERE=Path(__file__).resolve().parent
s=(HERE/'schedule.h').read_text()
v=(HERE/'vulnerability.h').read_text()
a=v.index('if(useH&&fbVulnerability>0)');b=v.index('const int H1=HK+1;',a)
s=s.replace('const int H1=HK+1;',v[a:b]+'const int H1=HK+1;')
s=s.replace('static double fbAuction=0;', 'static double fbVulnerability=0;static int fbVMode=0;\nstatic double fbAuction=0;')
(HERE/'combined.h').write_text(s)
