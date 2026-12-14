from pathlib import Path
r=Path(__file__).resolve().parent
for name in ['current-baseline','smooth-full']:
 s=(r/(name+'.cpp')).read_text()
 s=s.replace('fbEnd=fb0+FBSEC','fbEnd=fb0+1e9')
 s=s.replace('fbKill=limit-.06','fbKill=1e9')
 s=s.replace('if(fbCtl){fbW0=Wm;', 'fbCtl=0;Wm=getenv("DB_WIDTH")?atoi(getenv("DB_WIDTH")):3000;if(fbCtl){fbW0=Wm;')
 s=s.replace('return elapsed()>fbEnd;', 'return false;').replace('return elapsed()>fbHard;', 'return false;')
 marker='fbSecUsed=elapsed()-fb0;'
 assert s.count(marker)==1
 s=s.replace(marker,marker+'''if(fbHave){for(int i=0;i<n;i++)cout<<fbBest[i]+1<<(i+1==n?'\\n':' ');fprintf(stderr,"{\\"seconds\\":%.6f}\\n",elapsed());return 0;}''')
 (r/(name+'-fixed.cpp')).write_text(s)
