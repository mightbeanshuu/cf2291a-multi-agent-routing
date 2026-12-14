from pathlib import Path
H=Path(__file__).resolve().parent
s=(H/'limited_assignment.cpp').read_text()
s=s.replace('const double fch=s.f+wr[t]-kap*reg;', 'const double fch=s.f+wr[t]-costMult*kap*reg;')
s=s.replace('const double t0=cpu();', 'const double costMult=getenv("TB_REG")?atof(getenv("TB_REG")):1.3;const double t0=cpu();')
s=s.replace('auto it=seen.end();','''auto it=seen.find(key);
   if(it!=seen.end()){if(it->second>=0){St&a=nxt[it->second];if(c.fch>a.f){a.f=c.fch;a.sc=a.f-LAMA*a.C;a.par=c.s;}}continue;}''')
(H/'assignment_v2.cpp').write_text(s)
