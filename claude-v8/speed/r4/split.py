# split.py IN OUT : put every statement of fastBeam on its own line (profiling builds only)
import sys
s=open(sys.argv[1]).read();a=s.index('template<class TU> static std::vector<int> fastBeam');b=s.index('typedef unsigned long long ull;')
body=s[a:b];out=[];dep=0;i=0;q=None;line=''
while i<len(body):
    c=body[i];line+=c
    if q:
        if c=='\\':line+=body[i+1];i+=1
        elif c==q:q=None
    elif c in '"\'':q=c
    elif c=='(':dep+=1
    elif c==')':dep-=1
    elif c=='\n':out.append(line[:-1]);line=''
    elif dep==0 and c in ';{}':out.append(line);line=''
    i+=1
out.append(line)
open(sys.argv[2],'w').write(s[:a]+'\n'.join(x for x in out if x.strip())+'\n'+s[b:])
